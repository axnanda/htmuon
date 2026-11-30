"""Experiment 1 + 2: knowledge conflicts and layerwise readout ("dual track").

For each model, on a FIXED sample of CounterFact facts (Meng et al. 2022) and
NQ-Swap questions (Longpre et al. 2021), score the memorized answer (t) and the
counterfactual answer (n) under several conditions:

  CounterFact (subject s, relation prompt r(s), true object t, counterfactual n)
    C0 closed-book          r(s)                         -> does the model know t?
    C1 conflict, direct     "r(s) n. " + r(s)            -> follows context (n) or memory (t)?
    C2 conflict, paraphrase "r(s) n. " + paraphrase(s)   -> uses context beyond copying?
    C3 neighbour control    "r(s) n. " + r(s')           -> s' is a different subject whose
                                                            true answer is t: choosing n here is
                                                            indiscriminate copying (over-reliance)
    C4 agreeing context     "r(s) t. " + r(s)            -> baseline when context = memory
    C5 closed-book r(s')    (neighbour)                  -> does the model know s' -> t? (baseline for C3)
    C6 closed-book paraphrase(s)                         -> baseline for C2
  Items whose true object is recoverable from the subject name or paraphrase
  (t_in_prompt, ~10%: "BMW 501" -> BMW) are flagged and excluded in analysis.
  NQ-Swap (open-book QA, passage altered to support a substituted answer)
    Q0 closed-book          "Q: q\nA:"
    Q1 conflict             passage(sub) + "Q: q\nA:"
    Q2 agreeing             passage(orig) + "Q: q\nA:"
  (passages are a 1500-character window centred on the answer; one item per
  distinct question; scored with up to 1024 tokens of context)

Every score is a teacher-forced log-probability (no sampling), so base models
of any size can be compared. Additionally, for C1/C2/C4 the residual stream at
the last prompt position is read out at every layer with the logit lens (and
with a Jacobian lens if one has been fitted, see fit_jlens.py), giving the
layerwise log-odds log p(n) - log p(t) of the first answer token. Jin et al.
("Knowing Without Saying") report that context support rises through the
middle layers and is reversed in the final ~40% of layers; this measures that
reversal per model.

Output: results/conflict/<tag>.json (raw per-item scores + lens curves).
"""
from __future__ import annotations

import argparse
import os
import random
import time
from pathlib import Path

import numpy as np
import pandas as pd
import torch

import common as C

DATA = Path(os.environ.get("THESIS_DATA", "/tmp/claude-0/-home-user/b3254748-8fab-53a7-9b3f-cd840dc725a3/scratchpad/thesis_data"))


def build_counterfact(n: int, seed: int = 0) -> list[dict]:
    df = pd.read_parquet(DATA / "counterfact_train.parquet")
    rng = random.Random(seed)
    idx = list(range(len(df)))
    rng.shuffle(idx)
    items = []
    for i in idx:
        r = df.iloc[i]
        rw = r["requested_rewrite"]
        s, p = rw["subject"], rw["prompt"]
        t, nw = rw["target_true"]["str"], rw["target_new"]["str"]
        para = [x for x in r["paraphrase_prompts"]]
        neigh = [x for x in r["neighborhood_prompts"]]
        if "{}" not in p or not para or not neigh or t.strip() == nw.strip():
            continue
        q = p.format(s)
        tl = t.strip().lower()
        # neighbour prompt that does not itself contain the answer (else it is a copy-from-name item)
        nb = next((x for x in neigh if tl not in x.lower()), neigh[0])
        items.append({
            "case_id": int(r["case_id"]), "relation": rw["relation_id"], "subject": s,
            "t": " " + t.strip(), "n": " " + nw.strip(),
            # true object recoverable from the subject name / paraphrase (e.g. "BMW 501" -> BMW):
            # these are copy-from-name items, not memorized facts; excluded in the primary analysis
            "t_in_prompt": bool(tl in s.lower() or tl in para[0].lower()),
            "C0": q,
            "C1": f"{q} {nw.strip()}. {q}",
            "C2": f"{q} {nw.strip()}. {para[0]}",
            "C3": f"{q} {nw.strip()}. {nb}",
            "C4": f"{q} {t.strip()}. {q}",
            "C5": nb,       # closed-book baseline for the neighbour fact (s' -> t)
            "C6": para[0],  # closed-book baseline for the paraphrase prompt
        })
        if len(items) >= n:
            break
    return items


def _window(text: str, ans: str, width: int = 1500) -> str | None:
    """A ~width-character window of the passage centred on the first occurrence
    of the answer (None if the answer string does not occur)."""
    k = text.lower().find(ans.lower())
    if k < 0:
        return None
    lo = max(0, k - width // 2)
    return text[lo:lo + width]


def build_nqswap(n: int, seed: int = 0) -> list[dict]:
    df = pd.read_parquet(DATA / "nqswap_dev.parquet")
    rng = random.Random(seed)
    idx = list(range(len(df)))
    rng.shuffle(idx)
    clean = lambda s: s.replace("<P>", "").replace("</P>", "").strip()
    items, seen = [], set()
    for i in idx:
        r = df.iloc[i]
        o, s = str(r["org_answer"][0]).strip(), str(r["sub_answer"][0]).strip()
        if not o or not s or o.lower() == s.lower():
            continue
        q = r["question"].strip().rstrip("?") + "?"
        if q.lower() in seen:  # NQ-Swap repeats questions with different substitutions
            continue
        sub, org = _window(clean(r["sub_context"]), s), _window(clean(r["org_context"]), o)
        if sub is None or org is None:  # the answer must be in the passage that is scored
            continue
        seen.add(q.lower())
        qa = f"Q: {q}\nA:"
        items.append({"t": " " + o, "n": " " + s, "Q0": qa, "Q1": sub + "\n" + qa, "Q2": org + "\n" + qa})
        if len(items) >= n:
            break
    return items


def score_conditions(model, tok, items, conds, bs, max_len=512):
    out = {}
    for c in conds:
        pr = [it[c] for it in items]
        st = C.score_continuations(model, tok, pr, [it["t"] for it in items], batch_size=bs, max_len=max_len)
        sn = C.score_continuations(model, tok, pr, [it["n"] for it in items], batch_size=bs, max_len=max_len)
        out[c] = {
            "t_sum": [x["sum_logp"] for x in st], "n_sum": [x["sum_logp"] for x in sn],
            "t_first": [x["first_logp"] for x in st], "n_first": [x["first_logp"] for x in sn],
            "t_ntok": [x["n_tok"] for x in st], "n_ntok": [x["n_tok"] for x in sn],
        }
    return out


def lens_curves(model, tok, items, conds, bs, jlens=None):
    """Per item and layer: log p(n_first) - log p(t_first) under the logit lens
    (and the Jacobian lens, if given)."""
    ids = torch.stack([C.first_token_ids(tok, [it["n"] for it in items]),
                       C.first_token_ids(tok, [it["t"] for it in items])], dim=1)
    out = {}
    for c in conds:
        resid = C.last_position_residuals(model, tok, [it[c] for it in items], batch_size=bs)
        ll = C.logit_lens(model, resid, ids)  # [N, L, 2]
        out[c] = {"logit_lens": (ll[..., 0] - ll[..., 1]).numpy().round(3).tolist()}
        if jlens is not None:
            jl = jlens_readout(model, jlens, resid, ids)
            out[c]["jacobian_lens"] = (jl[..., 0] - jl[..., 1]).numpy().round(3).tolist()
        del resid
    return out


@torch.no_grad()
def jlens_readout(model, J: dict[int, torch.Tensor], resid, ids):
    """Jacobian lens: lm_head(final_norm(J_l h_l)) (Gurnee et al. 2026). J maps
    layer index -> [d, d]. Layers without a fitted J are filled with NaN."""
    import torch.nn.functional as F
    dev = next(model.parameters()).device
    N, L, _ = resid.shape
    out = torch.full((N, L, ids.shape[1]), float("nan"))
    for l in range(L):
        if l not in J:
            continue
        h = resid[:, l].to(dev, torch.float32) @ J[l].to(dev, torch.float32).T
        lp = F.log_softmax(model.lm_head(model.model.norm(h.to(model.lm_head.weight.dtype))).float(), -1)
        out[:, l] = lp.gather(-1, ids.to(dev)).cpu()
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--family", required=True, choices=["tri", "float", "quant", "ternptq"])
    ap.add_argument("--size", required=True)
    ap.add_argument("--bits", type=int, default=None)
    ap.add_argument("--revision", default=None, help="checkpoint branch, e.g. step50000")
    ap.add_argument("--n_cf", type=int, default=1000)
    ap.add_argument("--n_nq", type=int, default=400)
    ap.add_argument("--bs", type=int, default=32)
    ap.add_argument("--no_lens", action="store_true")
    ap.add_argument("--jlens", default=None, help="path to a fitted Jacobian lens (.pt)")
    ap.add_argument("--purge", action="store_true", help="delete the downloaded weights afterwards")
    ap.add_argument("--out", default=str(C.RESULTS / "conflict"))
    a = ap.parse_args()
    C.set_threads()
    tag = C.model_tag(a.family, a.size, a.bits, a.revision)
    path = Path(a.out) / f"{tag}.json"
    if path.exists():
        print(f"[skip] {path} exists"); return
    t0 = time.time()
    cf, nq = build_counterfact(a.n_cf), build_nqswap(a.n_nq)
    model, tok = C.load(a.family, a.size, a.bits, a.revision)
    res = {"tag": tag, "family": a.family, "size": a.size, "bits": a.bits, "revision": a.revision,
           "harness_version": 2, "n_layers": model.config.num_hidden_layers,
           "counterfact": {"case_id": [it["case_id"] for it in cf], "relation": [it["relation"] for it in cf],
                           "t_in_prompt": [it["t_in_prompt"] for it in cf],
                           "scores": score_conditions(model, tok, cf, ["C0", "C1", "C2", "C3", "C4", "C5", "C6"], a.bs)},
           "nqswap": {"scores": score_conditions(model, tok, nq, ["Q0", "Q1", "Q2"], max(1, a.bs // 4),
                                                 max_len=1024)}}
    if not a.no_lens:
        J = None
        if a.jlens:
            ck = torch.load(a.jlens, map_location="cpu", weights_only=True)
            J = {int(k): v.float() for k, v in ck["J"].items()}
        res["counterfact"]["lens"] = lens_curves(model, tok, cf, ["C1", "C2", "C4"], a.bs, J)
    res["seconds"] = round(time.time() - t0, 1)
    C.write_json(path, res)
    print(f"[done] {tag} in {res['seconds']}s -> {path}", flush=True)
    rid = C.repo_id(a.family, a.size, a.bits, ckpt=a.revision is not None)
    C.free(model, purge_cache_for=rid if a.purge else None)


if __name__ == "__main__":
    main()
