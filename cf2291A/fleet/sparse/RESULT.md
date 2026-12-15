# fleet/sparse — tests 10 and 23 (Q = 0, 80% of S exactly 0)

**Bottom line.**
- **What changed.** `sol_sparse.cpp` is `sol_g4.cpp` plus a deterministic sparse detector: more than half of the
  off-diagonal S entries are exactly 0, counted without touching the RNG. When it fires, the persistence-bonus
  strength GB goes from 0.3·base to **0.45·base**. Nothing else changes.
- **Result.** In concurrent paired A/B against the sol_g4 binary (32 instances × 3 fresh solver seeds) it scores
  **+0.31% ± 0.06 (5.2 se), winning 26 of 32 instances**. On the fresh instance set alone: +0.27% ± 0.09 (3.2 se).
  On the judge-faithful v2 instances: test 10 +0.20–0.24%, test 23 +0.32–0.56%.
- **Value.** About +0.23 judge points on the preliminary set, ×4 on the final.
- **Other tests are byte-identical to g4.** That is 93/93 non-sparse instances under MAXIT, and the detector fires
  on no proxy except p10/p23. It also fires on sample 2, which is N=3, where the bonus is inactive.
- **The suggested directions do not pay, by measurement:**
  - the sparse-aware scan;
  - a zero-free construction;
  - wall-crossing or exchange moves;
  - risk/gain re-weighting;
  - temperature retuning.
  Sections 2–4 give the numbers.

## 1. Facts about the judge's tests 10/23

- **Probes.** N≈500, M=546/508, 80% full windows. Mean Q = 0. Mean S = 9.75/10.15 with zero-fraction 0.801/0.805,
  so the nonzero S average ≈ 50, i.e. uniform. Mean R = 0.496/0.492.
- **R on zero-S pairs.** The probes have no R measurement specific to zero-S pairs; the generators draw R independently
  of S.
- **v2 proxies** (claude/fleet-bb2 fleet/pv2, within ±1% of the judge): `S=sparse:0.8:0:100` and
  `S=sparse:0.8:1.5:98.5`, R band 0.04–0.96 and 0.05–0.95. Here: v2 p10/p23 seeds 1–4 (selection) and 5–8 (fresh);
  v1 (proxy/gen3.py, mk.sh parameters) seeds 1–4 and 5–8. Instances are not committed; see Reproduce.

## 2. What the solutions look like (`zeroedges.py`, v1 t10/t23 from fleet/gap)

| solution | zero-S edges (of 499) | S/edge | S on nonzero | R/edge | C/B |
|---|---|---|---|---|---|
| t10 g4 4.6 s (4 seeds) | 1–5 | 85.4–85.8 | 86.0–86.6 | 0.160–0.167 | 0.697–0.703 |
| t10 300 s / 600 s / 900 s | 2 / 1 / **0** | 85.9 / 86.1 / 86.35 | 86.2–86.35 | 0.160 / 0.156 / 0.154 | 0.687–0.692 |
| t23 g4 4.6 s | 2–3 | 86.1–86.4 | 86.5–86.9 | 0.165–0.168 | 0.712–0.717 |
| t23 best (900 s) | 1 | 87.0 | 87.2 | 0.160 | 0.712 |

- **Zero edges are not the first-order quantity.** Even 4.6 s solutions are almost zero-free. Removing the last 1–5
  zero edges is worth about 0.2% each, roughly a quarter of t10's gap.
- **The rest of the gap** is better nonzero edges (lower R at equal S) and cost (t10).
- **A zero-free path construction cannot start the anneal far ahead.** Its result would be about where 4.6 s already is.

## 3. Why a sparse-aware scan does not help (instrumented g4 on v2 p10/p23 seed 1, 4.6 s)

- **Scan reach.** About 5.1 M heat-bath insertion moves per run. Each scans on average **40 legal positions per side**.
- **Where moves land.** 97% of chosen moves create at least one nonzero edge; 59% create two. Distances of accepted
  moves: 53% at 10–50, 15% at 50–100, 8% beyond 100.
- **What ends a scan, normalised:** a wall, i.e. a windowed agent at its bound, 37%; precedence 32%; the segment's own
  window 26%; the end of the order 5%. The 17% windowed agents have median width 48.
- **Consequence.** The reach is set by legality, not by the scan. A partner-driven scan can only visit the same ~80 legal
  positions, of which ~32 are nonzero-partner gaps. Evaluated scalar, these cost about as much as the AVX2 full scan,
  which is an estimated 15–30% of a ~0.9 µs move. So there is no speed to gain, and no reach to gain without moving the
  walls.
- **Wall-crossing and exchange moves (2 seeds × 16 instances):**

| variant | vs g4 |
|---|---|
| more single-agent hop insertion, SKIPRATE 64 | −0.19% ± 0.09 |
| more single-agent hop insertion, SKIPRATE 128 | −0.51% ± 0.13 |
| more heat-bath swaps, PHS 20 | +0.02% ± 0.13 |
| equal-length block exchange (sol_rev PBX=10) | −0.08% ± 0.12 |

## 4. Risk/gain weighting and temperature

- **The objective weighting is exact.** The linearised matrix is V = S/(Q+G_current) − 0.002R, rebuilt on a 2% drift;
  chosen moves use the exact ln(Q+G) change.
- **Early gain weighting is not the problem.** G starts near 5,800 and ends near 45,000, so early moves weight gain
  about 8× more than late ones. Flooring Q+G at 0.8·(Q + 100(N−1)), i.e. end-of-run weights from the start (knob
  `QGF`, sparse-gated): **+0.04% ± 0.10**, neutral.
- **The sparse anneal runs hot, and should.** It runs at T/base ≈ 0.24–0.33, about twice the dense p15
  (0.12–0.16), at the same acceptance targets. Changing the targets hurts in both directions:

| acceptance targets (A0 / A1) | vs default |
|---|---|
| 0.015 / 0.002 | −0.55% ± 0.14 |
| 0.01 / 0.0013 | −1.88% ± 0.16 |
| 0.045 / 0.006 | −0.45% ± 0.13 |
| 0.03 / 0.006 (A1 only) | −0.18% ± 0.13 |
| 0.03 / 0.002 (A1 only) | +0.03% ± 0.08 |

- **What the hot schedule breaks.** The persistence bonus, which holds settled edges cold while the rest anneals, is
  scaled by base, not by T. GB/T is therefore ≈ 1.2 on sparse instances vs ≈ 2.3 on dense ones. Raising GB to 0.45–0.6
  ·base restores it. This is also the value fleet/h1 had found (+0.23 ± 0.06 on p10/p23, unconfirmed then).

## 5. The bonus change: selection and confirmation

**Selection** (16 instances × 2 seeds, sequential): GBS 0.45 vs 0.3 +0.44% ± 0.08; 0.6 vs 0.3 +0.32% ± 0.11.

**Caveat on sequential batches.** Re-running an identical configuration 13 minutes later moved −0.28% ± 0.08, so
sequential A/B on this machine drifts. Every confirmation below is a **concurrent pair**: A and B run at the same time
on adjacent cores with alternating parity (`abpair.py` / `abstat.py`).

| concurrent comparison | instances × seeds | result |
|---|---|---|
| GBS 0.45 vs 0.3, fresh instances, seeds 3–5 | 16 × 3 | **+0.39% ± 0.10 (3.7 se)**, 13/16 wins |
| GBS 0.6 vs 0.45, selection set, seeds 1–3 | 16 × 3 | +0.08% ± 0.06 (flat; optimum broad, kept 0.45) |
| **sol_sparse vs sol_g4 binaries**, fresh instances, seeds 9–11 | 16 × 3 | **+0.27% ± 0.09 (3.2 se)**, 12/16 |
| sol_sparse vs sol_g4, selection instances, seeds 9–11 | 16 × 3 | +0.35% ± 0.08 (4.1 se), 14/16 |
| pooled | 32 × 3 | **+0.31% ± 0.06 (5.2 se)**, 26/32 |

**Per group, final pairs:**

| group | fresh | selection |
|---|---|---|
| v2 p10 | +0.24 | +0.20 |
| v2 p23 | +0.32 | +0.56 |
| v1 p10 | +0.17 | +0.46 |
| v1 p23 | +0.35 | +0.17 |

**Gates, all passed:**
- 58,842 bytes; compiles with x86_64-w64-mingw32-g++ 13.2 `-O2 -std=c++20`.
- Samples 14.0714859355 + 0.1836316438.
- zero_or_invalid = 0 on tight, pinned, small and all 50 proxies.
- Stress 600 × N ≤ 14 and 200 × N ≤ 130: 0 bad.
- Byte-identical to g4 under MAXIT on 93/93 non-sparse instances: all 46 non-sparse proxies plus main/tight/pinned/small
  samples.
- The detector fires only on proxy p10/p23 (v1 and v2) and on sample 2 (N=3, where the bonus is off: it needs N ≥ 200).
  The probes put every other judge test at ≤ 1.2% zero S.

## What I would do next

- **Merge.** One line of logic, gated: `sparseS` ⇒ GB = 0.45·base. If merged with sol_rev's N < 200 changes, there is no
  interaction, since the bonus is N ≥ 200 only. Re-minify and re-verify as usual.
- **Scale the bonus with temperature everywhere.** The same GB/T argument suggests scaling the bonus with T rather than
  base, for any instance whose controller runs hot. Candidates are the dense-precedence 12/25 family, which pxb found
  sitting at its temperature cap. That would change other tests and needs the full v2 A/B; not done here.
- **The remaining +1.3 points on 10/23** need more accepted restructuring per second, not cheaper scans. Moves are
  confined by walls and precedence to ~80-position rooms, and the better solutions differ in ~60% of edges.

## Reproduce (from cf2291A/)

```
git show origin/claude/fleet-bb2:cf2291A/fleet/pv2/gen5.py > /tmp/gen5.py
for s in 1 2 3 4; do python3 /tmp/gen5.py fleet/sparse/inst/v2p10_s$s.txt 500 546 0.80 0.613 0.630 S=sparse:0.8:0:100 Q0=1 R=band:0.04:0.96 seed=$s
  python3 /tmp/gen5.py fleet/sparse/inst/v2p23_s$s.txt 500 508 0.80 0.629 0.632 S=sparse:0.8:1.5:98.5 Q0=1 R=band:0.05:0.95 seed=$s
  python3 proxy/gen3.py fleet/sparse/inst/v1p10_s$s.txt 500 546 0.80 0.613 0.701 S=sparse R=unif Q0=1 seed=$s
  python3 proxy/gen3.py fleet/sparse/inst/v1p23_s$s.txt 500 508 0.80 0.629 0.719 S=sparse R=unif Q0=1 seed=$s; done   # seeds 5-8 -> instf/
g++ -O2 -std=c++20 -o fleet/sparse/bin/sol_sparse sol_sparse.cpp
cd fleet/sparse && python3 abpair.py OUT.csv ../../sol_g4 - bin/sol_sparse - 9-11 instf/*.txt && python3 abstat.py OUT.csv
```
Knobs (sparse instances only): `GBS` (default 0.45), `QGF` (off), `SPARSE=0/1` forces the detector.
