"""Fit a Jacobian lens ("J-lens", Gurnee et al. 2026, "Verbalizable Representations
Form a Global Workspace in Language Models"; reference code
github.com/anthropics/jacobian-lens) for a Spectra model, so run_conflict.py can
read the conflict prompts out in J-space as well as with the logit lens.

    python fit_jlens.py --family tri --size 1.1B --n_prompts 150

Self-contained re-implementation of the reference estimator (as documented in
jlens/fitting.py of the reference repo):

    lens_l(h) = unembed(J_l h),   J_l = E[ d h_final / d h_l ]

where h_l is the residual stream after block l and h_final the residual after
the last block. For each output dimension i, a one-hot cotangent e_i is placed
at EVERY valid target position at once and back-propagated, so the gradient at
source position p is sum_{p' >= p} d h_final[p'][i] / d h_l[p]; this is then
averaged over valid source positions p (positions < 16, i.e. attention-sink
positions, and the last position are excluded) and over prompts. Prompts: the
first 128 tokens of SlimPajama test documents (the paper uses ~1000 x 128
tokens and reports that ~100 prompts already give a usable lens).

Cost per prompt: one forward + ceil(d_model / dim_batch) backward passes over a
batch of dim_batch copies. With TF32 on an A100 (enabled below) roughly 1.5 / 5 /
30-35 s per prompt for 560M / 1.1B / 3.9B (3-5x longer without TF32). Read the
"[jlens] 10/N prompts, Ns" progress line and extrapolate before committing to 3.9B.

The logit lens is the special case J_l = I. Where the two disagree in early or
middle layers, the J-lens reads content that is present but not yet expressed
in the unembedding basis, which is the "knows but does not (yet) say" regime.
Output: results/jlens/<tag>.pt = {"J": {layer: [d,d] fp16}, "n_prompts", "d_model"}.
"""
from __future__ import annotations

import argparse
import os
import time
from pathlib import Path

import pandas as pd
import torch

import common as C

DATA = Path(os.environ.get("THESIS_DATA", "/tmp/claude-0/-home-user/b3254748-8fab-53a7-9b3f-cd840dc725a3/scratchpad/thesis_data"))
SKIP_FIRST = 16


def jacobians_for_prompt(model, ids: torch.Tensor, source_layers: list[int], dim_batch: int):
    """ids: [T] token ids. Returns {l: [d, d] float32} for this prompt."""
    dev = next(model.parameters()).device
    layers = model.model.layers
    L, d = len(layers), model.config.hidden_size
    T = ids.numel()
    valid = torch.zeros(T, dtype=torch.bool)
    valid[SKIP_FIRST:T - 1] = True
    nv = int(valid.sum())
    acts: dict[int, torch.Tensor] = {}

    def mk(l):
        def hook(_m, _i, out):
            h = out[0] if isinstance(out, tuple) else out
            acts[l] = h
        return hook

    hs = [layers[l].register_forward_hook(mk(l)) for l in set(source_layers) | {L - 1}]
    # parameters are frozen and inputs are integer ids: make the embedding output
    # a grad-requiring node so the graph through the residual stream is recorded
    hs.append(model.model.embed_tokens.register_forward_hook(lambda _m, _i, o: o.requires_grad_(True)))
    try:
        x = ids.to(dev).unsqueeze(0).repeat(dim_batch, 1)
        with torch.enable_grad():
            model(input_ids=x)
            final = acts[L - 1]
            srcs = [acts[l] for l in source_layers]
            J = {l: torch.zeros(d, d) for l in source_layers}
            vmask = valid.to(dev)
            for start in range(0, d, dim_batch):
                dims = list(range(start, min(d, start + dim_batch)))
                cot = torch.zeros_like(final)
                for b, i in enumerate(dims):
                    cot[b, vmask, i] = 1.0
                grads = torch.autograd.grad(final, srcs, grad_outputs=cot, retain_graph=True)
                for l, g in zip(source_layers, grads):
                    # row i of J_l = mean over valid source positions of the summed-target gradient
                    J[l][dims] = (g[:len(dims)][:, vmask].float().sum(1) / nv).cpu()
    finally:
        for h in hs:
            h.remove()
    return J


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--family", required=True, choices=["tri", "float", "quant", "ternptq"])
    ap.add_argument("--size", required=True)
    ap.add_argument("--bits", type=int, default=None)
    ap.add_argument("--revision", default=None)
    ap.add_argument("--n_prompts", type=int, default=150)
    ap.add_argument("--dim_batch", type=int, default=16)
    ap.add_argument("--max_tok", type=int, default=128)
    ap.add_argument("--purge", action="store_true")
    ap.add_argument("--out", default=str(C.RESULTS / "jlens"))
    a = ap.parse_args()
    C.set_threads()
    tag = C.model_tag(a.family, a.size, a.bits, a.revision)
    out = Path(a.out) / f"{tag}.pt"
    if out.exists():
        print(f"[skip] {out} exists"); return
    out.parent.mkdir(parents=True, exist_ok=True)
    ck = Path(str(out) + ".partial")
    df = pd.read_parquet(DATA / "slimpj6b_test.parquet")
    df = df[df.text.str.len() > 1500].sample(n=a.n_prompts, random_state=1)
    # TF32 tensor cores for the fp32 matmuls (3-5x faster on A100/H100; ample precision for an
    # averaged Jacobian that is stored in fp16 anyway)
    torch.set_float32_matmul_precision("high")
    model, tok = C.load(a.family, a.size, a.bits, a.revision, dtype=torch.float32)
    for p in model.parameters():
        p.requires_grad_(False)
    L = model.config.num_hidden_layers
    src = list(range(L - 1))
    state = torch.load(ck, weights_only=True) if ck.exists() else {"sum": None, "n": 0}
    t0 = time.time()
    for k, text in enumerate(df.text.tolist()):
        if k < state["n"]:
            continue
        ids = tok(text, add_special_tokens=False, return_tensors="pt")["input_ids"][0][:a.max_tok]
        if ids.numel() < SKIP_FIRST + 2:
            continue
        Jp = jacobians_for_prompt(model, ids, src, a.dim_batch)
        state["sum"] = Jp if state["sum"] is None else {l: state["sum"][l] + Jp[l] for l in src}
        state["n"] = k + 1
        if (k + 1) % 10 == 0:
            torch.save(state, ck)
            print(f"[jlens] {tag}: {k+1}/{a.n_prompts} prompts, {time.time()-t0:.0f}s", flush=True)
    J = {l: (state["sum"][l] / state["n"]).half() for l in src}
    torch.save({"J": J, "n_prompts": state["n"], "d_model": model.config.hidden_size}, out)
    ck.unlink(missing_ok=True)
    print(f"[done] {tag}: J-lens over {state['n']} prompts -> {out}", flush=True)
    rid = C.repo_id(a.family, a.size, a.bits, ckpt=a.revision is not None)
    C.free(model, purge_cache_for=rid if a.purge else None)


if __name__ == "__main__":
    main()
