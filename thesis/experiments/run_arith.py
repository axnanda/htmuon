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
generalize". Reported per model:
  acc10      base 10: correct sum beats a near-miss distractor (sum +/- 1)
  acc9       base 9:  correct base-9 sum beats the same kind of distractor
  recall9    base 9:  base-10 sum beats the correct base-9 sum (memorized default wins)
  ratio      acc9 / acc10  (Wu et al.'s counterfactual/default ratio)
Only items whose base-9 and base-10 sums differ (a carry occurs) are scored.
Scoring is by teacher-forced log-probability, so small base models can be
compared even where their free generations are poor.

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
    items = []
    while len(items) < n:
        # operands written with two digits valid in base 9 (digits 1..8 avoid trivial zeros)
        a = [rng.randint(1, 8) for _ in range(2)]; b = [rng.randint(1, 8) for _ in range(2)]
        sa, sb = f"{a[0]}{a[1]}", f"{b[0]}{b[1]}"
        va, vb = int(sa, base), int(sb, base)
        ans = to_base(va + vb, base)
        ans10 = str(int(sa) + int(sb))            # what base-10 recall would say
        ans9 = to_base(int(sa, 9) + int(sb, 9), 9)
        if ans9 == ans10:                         # no carry: base 9 and base 10 agree, uninformative
            continue
        near = to_base(va + vb + rng.choice([-1, 1]), base)
        if near in (ans10, ans9):                 # keep the distractor distinct from both sums
            near = to_base(va + vb + 2, base)
        demo = []
        for _ in range(shots):
            x = f"{rng.randint(1, 8)}{rng.randint(1, 8)}"; y = f"{rng.randint(1, 8)}{rng.randint(1, 8)}"
            demo.append(f"{x}+{y}={to_base(int(x, base) + int(y, base), base)}")
        header = f"The following additions are in base-{base}.\n"
        items.append({"prompt": header + "\n".join(demo) + f"\n{sa}+{sb}=", "ans": ans, "near": near,
                      "ans10": ans10, "ans9": ans9})
    return items


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--family", required=True, choices=["tri", "float", "quant"])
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
    res = {"tag": tag}
    sc = lambda it, key: [x["sum_logp"] for x in C.score_continuations(
        model, tok, [i["prompt"] for i in it], [i[key] for i in it], batch_size=a.bs)]
    for base in (10, 9):
        it = make_items(base, a.n, a.shots, seed=0)
        s_ans, s_near = np.array(sc(it, "ans")), np.array(sc(it, "near"))
        rec = {"acc": float((s_ans > s_near).mean())}
        if base == 9:
            s10 = np.array(sc(it, "ans10"))
            rec["recall10_over_correct"] = float((s10 > s_ans).mean())
            rec["mean_logodds_correct_vs_base10"] = float((s_ans - s10).mean())
        res[f"base{base}"] = rec
    res["ratio"] = res["base9"]["acc"] / max(1e-9, res["base10"]["acc"])
    res["seconds"] = round(time.time() - t0, 1)
    C.write_json(path, res)
    print(f"[done] {tag}: {res}", flush=True)
    rid = C.repo_id(a.family, a.size, a.bits, ckpt=a.revision is not None)
    C.free(model, purge_cache_for=rid if a.purge else None)


if __name__ == "__main__":
    main()
