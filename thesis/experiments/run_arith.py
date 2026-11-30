"""Experiment 5: does the model recall or reason? Counterfactual arithmetic.

Extends the knowledge-conflict question from facts to math (thesis draft:
"can a similar judgment be made about more advanced forms of reasoning?").
Following Wu et al. (2024, "Reasoning or Reciting? Exploring the Capabilities
and Limitations of Language Models Through Counterfactual Tasks"): few-shot
two-digit addition in base 10 (the default, heavily memorized task) versus
base 9 (same algorithm, different "facts"). In base 9 the base-10 sum is the
memorized competitor, so for each base-9 item we compare

    log p(correct base-9 sum)  vs  log p(base-10 sum of the same digits)

Choosing the base-10 sum in a base-9 context is "recall where it could
generalize". Reported per model (greedy decoding, exact match, chance ~ 0):
  acc_em         exact-match accuracy of the greedy answer, per base
  recall10_em    base 9: fraction of greedy answers equal to the BASE-10 sum
                 (the memorized default wins over the requested algorithm)
  ratio          acc9 / acc10 (Wu et al.'s counterfactual/default ratio), only
                 reported when base-10 accuracy is clearly above chance
  logodds_*      teacher-forced log p(correct) - log p(competitor) (continuous,
                 usable even for weak models): competitor = base-10 sum (base 9)
                 or a near-miss sum (both bases)
All with bootstrap 95% CIs. Only items whose base-9 and base-10 sums differ
(a carry occurs) are used; test pairs are unique and never among their own demos.

Output: results/arith/<tag>.json
"""
from __future__ import annotations

import argparse
import random
import time
from pathlib import Path

import numpy as np

import common as C


def to_base(n: int, b: int) -> str:
    if n == 0:
        return "0"
    d = []
    while n:
        d.append(str(n % b)); n //= b
    return "".join(reversed(d))


def make_items(base: int, n: int, shots: int, seed: int):
    rng = random.Random(seed + base)
    items, seen = [], set()
    tries = 0
    while len(items) < n and tries < 100 * n:
        tries += 1
        # operands written with two digits valid in base 9 (digits 1..8 avoid trivial zeros)
        a = [rng.randint(1, 8) for _ in range(2)]; b = [rng.randint(1, 8) for _ in range(2)]
        sa, sb = f"{a[0]}{a[1]}", f"{b[0]}{b[1]}"
        if (sa, sb) in seen:
            continue
        va, vb = int(sa, base), int(sb, base)
        ans = to_base(va + vb, base)
        ans10 = str(int(sa) + int(sb))            # what base-10 recall would say
        ans9 = to_base(int(sa, 9) + int(sb, 9), 9)
        if ans9 == ans10:                         # no carry: base 9 and base 10 agree, uninformative
            continue
        near = to_base(va + vb + rng.choice([-1, 1]), base)
        if near in (ans10, ans9):                 # keep the distractor distinct from both sums
            near = to_base(va + vb + 2, base)
        demo, pairs = [], set()
        while len(demo) < shots:
            x = f"{rng.randint(1, 8)}{rng.randint(1, 8)}"; y = f"{rng.randint(1, 8)}{rng.randint(1, 8)}"
            if (x, y) == (sa, sb) or (x, y) in pairs:
                continue
            pairs.add((x, y))
            demo.append(f"{x}+{y}={to_base(int(x, base) + int(y, base), base)}")
        seen.add((sa, sb))
        header = f"The following additions are in base-{base}.\n"
        items.append({"prompt": header + "\n".join(demo) + f"\n{sa}+{sb}=", "ans": ans, "near": near,
                      "ans10": ans10, "ans9": ans9})
    return items


def greedy_numbers(model, tok, prompts: list[str], bs: int, max_new: int = 4) -> list[str]:
    """Greedy continuation, parsed as the leading run of digits ('' if none)."""
    import re
    import torch
    dev = next(model.parameters()).device
    outs = []
    old = tok.padding_side
    tok.padding_side = "left"
    try:
        for b in range(0, len(prompts), bs):
            enc = tok(prompts[b:b + bs], return_tensors="pt", padding=True, add_special_tokens=False).to(dev)
            with torch.no_grad():
                g = model.generate(**enc, max_new_tokens=max_new, do_sample=False,
                                   pad_token_id=tok.pad_token_id)
            for row in g[:, enc["input_ids"].shape[1]:]:
                m = re.match(r"\s*(\d+)", tok.decode(row, skip_special_tokens=True))
                outs.append(m.group(1) if m else "")
    finally:
        tok.padding_side = old
    return outs


def boot(x, n=2000, seed=0):
    x = np.asarray(x, dtype=float)
    rng = np.random.default_rng(seed)
    m = [rng.choice(x, len(x)).mean() for _ in range(n)]
    return [float(x.mean()), float(np.percentile(m, 2.5)), float(np.percentile(m, 97.5))]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--family", required=True, choices=["tri", "float", "quant", "ternptq"])
    ap.add_argument("--size", required=True)
    ap.add_argument("--bits", type=int, default=None)
    ap.add_argument("--revision", default=None)
    ap.add_argument("--n", type=int, default=400)
    ap.add_argument("--shots", type=int, default=8)
    ap.add_argument("--bs", type=int, default=32)
    ap.add_argument("--purge", action="store_true")
    ap.add_argument("--out", default=str(C.RESULTS / "arith"))
    a = ap.parse_args()
    C.set_threads()
    tag = C.model_tag(a.family, a.size, a.bits, a.revision)
    path = Path(a.out) / f"{tag}.json"
    if path.exists():
        print(f"[skip] {path} exists"); return
    t0 = time.time()
    model, tok = C.load(a.family, a.size, a.bits, a.revision)
    res = {"tag": tag, "harness_version": 2}
    sc = lambda it, key: np.array([x["sum_logp"] for x in C.score_continuations(
        model, tok, [i["prompt"] for i in it], [i[key] for i in it], batch_size=a.bs)])
    for base in (10, 9):
        it = make_items(base, a.n, a.shots, seed=0)
        pred = greedy_numbers(model, tok, [i["prompt"] for i in it], a.bs)
        s_ans, s_near = sc(it, "ans"), sc(it, "near")
        rec = {"n": len(it), "acc_em": boot([p == i["ans"] for p, i in zip(pred, it)]),
               "logodds_vs_near": boot(s_ans - s_near),
               "pred_sample": pred[:20]}
        if base == 9:
            s10 = sc(it, "ans10")
            rec["recall10_em"] = boot([p == i["ans10"] for p, i in zip(pred, it)])
            rec["logodds_vs_base10"] = boot(s_ans - s10)
        res[f"base{base}"] = rec
    a10 = res["base10"]["acc_em"]
    res["ratio"] = (res["base9"]["acc_em"][0] / a10[0]) if a10[1] > 0.05 else None
    res["seconds"] = round(time.time() - t0, 1)
    C.write_json(path, res)
    print(f"[done] {tag}: {res}", flush=True)
    rid = C.repo_id(a.family, a.size, a.bits, ckpt=a.revision is not None)
    C.free(model, purge_cache_for=rid if a.purge else None)


if __name__ == "__main__":
    main()
