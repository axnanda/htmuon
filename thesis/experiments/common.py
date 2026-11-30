"""Shared utilities: model registry, loading, continuation scoring, layer readouts.

All experiments compare matched model pairs from the Spectra suite
(Kaushal et al., ICLR 2025, arXiv:2407.12327): TriLM (ternary weights, trained
with quantization-aware training), FloatLM (fp16) and QuantLM (FloatLM after
post-training quantization to 3/4/6/8 bits). All 54 models share architecture
(LLaMA), tokenizer, data (the same 300B-token subset of SlimPajama) and data
order within a family, so differences isolate the weight format.
"""
from __future__ import annotations

import gc
import json
import os
import shutil
import time
from pathlib import Path

import torch
import torch.nn.functional as F

SIZES = ["99M", "190M", "390M", "560M", "830M", "1.1B", "1.5B", "2.4B", "3.9B"]
CKPT_SIZE_NAME = {"2.4B": "2.3B"}  # the checkpoint repos call the 2.4B models "2.3B"
# Tokens per optimizer step (paper, App. A.3): FloatLM 2M, TriLM 1M.
TOKENS_PER_STEP = {"float": 2_000_000, "tri": 1_000_000}

RESULTS = Path(__file__).resolve().parent / "results"


def repo_id(family: str, size: str, bits: int | None = None, ckpt: bool = False) -> str:
    """Hugging Face repo for a Spectra model.

    family: "tri" (TriLM), "float" (FloatLM), "quant" (QuantLM, needs bits) or
    "ternptq" (FloatLM ternarized after training at load time; see load()).
    ckpt=True gives the repo holding intermediate checkpoints (one git branch
    per step, e.g. revision="step50000").
    """
    if ckpt:
        s = CKPT_SIZE_NAME.get(size, size)
        if family == "tri":
            return f"SpectraSuite/TriLM_{s}_Unpacked_ckpts"
        if family == "float":
            return f"SpectraSuite/FloatLM_{s}_Unpacked_ckpts"
        raise ValueError("checkpoints exist only for tri/float")
    if family == "tri":
        return f"SpectraSuite/TriLM_{size}_Unpacked"
    if family in ("float", "ternptq"):
        return f"SpectraSuite/FloatLM_{size}"
    if family == "quant":
        s = CKPT_SIZE_NAME.get(size, size)
        return f"SpectraSuite/QuantLM_{s}_{bits}bit_Unpacked"
    raise ValueError(family)


def model_tag(family: str, size: str, bits: int | None = None, revision: str | None = None) -> str:
    t = {"tri": "TriLM", "float": "FloatLM", "quant": f"QuantLM{bits}", "ternptq": "TernPTQ"}[family] + "_" + size
    return t + (f"@{revision}" if revision else "")


def pick_device() -> torch.device:
    return torch.device("cuda" if torch.cuda.is_available() else "cpu")


def load(family: str, size: str, bits: int | None = None, revision: str | None = None,
         ckpt: bool = False, dtype: torch.dtype | None = None):
    """Load (model, tokenizer). fp16/bf16 on GPU, fp32 on CPU by default."""
    from transformers import AutoModelForCausalLM, AutoTokenizer

    dev = pick_device()
    if dtype is None:
        dtype = torch.bfloat16 if dev.type == "cuda" else torch.float32
    rid = repo_id(family, size, bits, ckpt=ckpt or revision is not None)
    t0 = time.time()
    tok = AutoTokenizer.from_pretrained(rid, revision=revision)
    model = AutoModelForCausalLM.from_pretrained(rid, revision=revision, dtype=dtype)
    if family == "ternptq":
        ternarize_(model)
    model.to(dev).eval()
    if tok.pad_token_id is None:
        tok.pad_token = tok.eos_token
    print(f"[load] {rid}@{revision or 'main'} on {dev} {dtype} in {time.time()-t0:.0f}s", flush=True)
    return model, tok


@torch.no_grad()
def ternarize_(model) -> None:
    """Post-training ternarization of every Linear layer inside the transformer
    blocks with the absmean quantizer used by BitNet b1.58 / TriLM:
    W <- clip(round(W / mean|W|), -1, 1) * mean|W| (one scale per matrix).
    Embeddings, norms and lm_head stay as they are, as in TriLM. This is the
    "ternarized after training" (PTQ) counterpart of TriLM's "trained ternary"
    (QAT). (Note: Spectra's released FloatLM *_Unpacked_ckpts repos contain
    weights already ternarized in roughly this way, not fp16 checkpoints.)"""
    for name, mod in model.named_modules():
        if isinstance(mod, torch.nn.Linear) and name.startswith("model.layers."):
            W = mod.weight.data.float()
            sc = W.abs().mean().clamp(min=1e-12)
            mod.weight.data.copy_(((W / sc).round().clamp(-1, 1) * sc).to(mod.weight.dtype))


def free(model=None, purge_cache_for: str | None = None):
    """Release memory and optionally delete a downloaded repo from the HF cache
    (useful on small disks when sweeping many models/checkpoints)."""
    del model
    gc.collect()
    if torch.cuda.is_available():
        torch.cuda.empty_cache()
    if purge_cache_for:
        from huggingface_hub import constants
        d = Path(constants.HF_HUB_CACHE) / ("models--" + purge_cache_for.replace("/", "--"))
        shutil.rmtree(d, ignore_errors=True)


# ---------------------------------------------------------------- scoring ----

def encode_pairs(tok, prompts: list[str], conts: list[str]):
    """Token ids for prompt and continuation separately (continuation is
    tokenized in context, i.e. with its leading space)."""
    out = []
    for p, c in zip(prompts, conts):
        pi = tok(p, add_special_tokens=False)["input_ids"]
        full = tok(p + c, add_special_tokens=False)["input_ids"]
        # robust split: continuation = tokens of full beyond the prompt prefix
        k = len(pi)
        if full[:k] != pi:  # merge across the boundary; fall back to separate tokenization
            ci = tok(c, add_special_tokens=False)["input_ids"]
            full = pi + ci
        out.append((full, k))
    return out


@torch.no_grad()
def score_continuations(model, tok, prompts: list[str], conts: list[str], batch_size: int = 32,
                        max_len: int = 512) -> list[dict]:
    """Teacher-forced log-probability of each continuation given its prompt.

    Returns per item: sum_logp (all continuation tokens), first_logp (first
    token only), n_tok.
    """
    dev = next(model.parameters()).device
    enc = encode_pairs(tok, prompts, conts)
    res: list[dict] = [None] * len(enc)  # type: ignore
    order = sorted(range(len(enc)), key=lambda i: len(enc[i][0]))
    pad = tok.pad_token_id
    for b in range(0, len(order), batch_size):
        idx = order[b:b + batch_size]
        seqs = [enc[i][0][-max_len:] for i in idx]
        cut = [enc[i][1] - (len(enc[i][0]) - len(seqs[j])) for j, i in enumerate(idx)]
        L = max(len(s) for s in seqs)
        ids = torch.full((len(seqs), L), pad, dtype=torch.long)
        att = torch.zeros((len(seqs), L), dtype=torch.long)
        for j, s in enumerate(seqs):
            ids[j, :len(s)] = torch.tensor(s)
            att[j, :len(s)] = 1
        logits = model(input_ids=ids.to(dev), attention_mask=att.to(dev)).logits.float()
        lp = F.log_softmax(logits[:, :-1], dim=-1)
        tgt = ids[:, 1:].to(dev)
        tok_lp = lp.gather(-1, tgt.unsqueeze(-1)).squeeze(-1).cpu()
        for j, i in enumerate(idx):
            k, n = cut[j], len(seqs[j])
            v = tok_lp[j, k - 1:n - 1]
            res[i] = {"sum_logp": float(v.sum()), "first_logp": float(v[0]), "n_tok": int(n - k)}
    return res


# ------------------------------------------------------- layer readouts ----

class ResidualRecorder:
    """Forward hooks capturing the residual stream after each decoder block."""

    def __init__(self, model):
        self.layers = model.model.layers
        self.out: list[torch.Tensor] = []
        self.handles = []

    def __enter__(self):
        def hook(_m, _inp, output):
            h = output[0] if isinstance(output, tuple) else output
            self.out.append(h)
        self.out = []
        self.handles = [l.register_forward_hook(hook) for l in self.layers]
        return self

    def __exit__(self, *a):
        for h in self.handles:
            h.remove()


@torch.no_grad()
def last_position_residuals(model, tok, prompts: list[str], batch_size: int = 32) -> torch.Tensor:
    """Residual stream after every block at the LAST prompt position.

    Returns float32 tensor [n_prompts, n_layers, d_model] on CPU (left padding
    so that the last position is aligned)."""
    dev = next(model.parameters()).device
    outs = []
    old_side = tok.padding_side
    tok.padding_side = "left"
    try:
        for b in range(0, len(prompts), batch_size):
            batch = tok(prompts[b:b + batch_size], return_tensors="pt", padding=True,
                        add_special_tokens=False)
            with ResidualRecorder(model) as rec:
                model(input_ids=batch["input_ids"].to(dev),
                      attention_mask=batch["attention_mask"].to(dev))
            outs.append(torch.stack([h[:, -1].float().cpu() for h in rec.out], dim=1))
    finally:
        tok.padding_side = old_side
    return torch.cat(outs)


@torch.no_grad()
def logit_lens(model, resid: torch.Tensor, token_ids: torch.Tensor) -> torch.Tensor:
    """Logit-lens logits of selected tokens: lm_head(final_norm(h_l)).

    resid [N, L, d]; token_ids [N, K] -> [N, L, K] (float32). Uses the full
    log-softmax over the vocabulary so values are comparable across layers."""
    dev = next(model.parameters()).device
    norm, head = model.model.norm, model.lm_head
    N, L, _ = resid.shape
    out = torch.empty(N, L, token_ids.shape[1])
    for l in range(L):
        h = resid[:, l].to(dev, dtype=head.weight.dtype)
        lp = F.log_softmax(head(norm(h)).float(), dim=-1)
        out[:, l] = lp.gather(-1, token_ids.to(dev)).cpu()
    return out


def first_token_ids(tok, words: list[str]) -> torch.Tensor:
    return torch.tensor([tok(w, add_special_tokens=False)["input_ids"][0] for w in words])


def write_json(path: Path, obj) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(path.suffix + ".tmp")
    tmp.write_text(json.dumps(obj, separators=(",", ":")))
    os.replace(tmp, path)


def set_threads():
    if not torch.cuda.is_available():
        torch.set_num_threads(int(os.environ.get("NTHREADS", os.cpu_count() or 4)))
