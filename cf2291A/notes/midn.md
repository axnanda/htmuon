# midn — the N = 40…250 regime (agent log)

## Current status (top section = what to merge / how to reproduce)

*Work in progress — nothing to merge yet.*

Tools (all in `cf2291A/midn/`):

* `midn/mkmid.sh` — generates `instm/` (41 extra mid-size instances, families 0–12, N ∈ {75,100,150,175,250}) and
  `midn/list.txt` (all 108 instances with 40 ≤ N ≤ 250 from the standard sets + `instm/`).
* `midn/gap.py update|show|table DIR…` — best-known bookkeeping (`midn/best/NAME.{out,pts,src}`) and gap tables by N / family.
* Benchmark on the mid set: `./benchp.sh ./sol OUT $(cat midn/list.txt)` (≈2 min at P=4).

## Log (append-only)

### 2026-12-10 — setup, baseline
* Machine: 4 vCPU Xeon 2.1 GHz. Baseline `sol` @4.6 s on the mid set (108 inst.): SEED=1 3634.598, SEED=2 3634.793.
* Iterations in 4.6 s (all restarts together): N=45 37.0 M, N=60 30.8 M, N=90 31.3 M, N=120 30.7 M, N=200 25.1 M, N=250 17.7 M
  (N=500: 7.7 M). Acceptance ≈ 2 %.

### 2026-12-10 — checkpoint at fleet spin-down (work stopped by coordinator order; nothing is merge-ready)
* Seed-to-seed gap of the baseline @4.6 s on the mid set (gap vs the better of SEED=1/2 only — the TL=40 reference passes were
  stopped after ~25/108 instances and are NOT included): mean 0.029 % / 0.024 %; by N: 40–60 ≈0.002–0.004 %, 61–100 ≈0.015 %,
  101–150 0.034–0.045 %, 151–200 0.02–0.06 %, 201–250 0.02–0.09 %. Largest in families 0, 1, 5, 6, 11; families 3, 4, 7, 9, 10 ≈ 0.
* `sol.cpp` on this branch: stage-plan machinery behind env knobs, **default behaviour unchanged** (identical output to the
  baseline under `MAXIT=2000000 RUNS=1` on 4 instances; with `MAXIT` the iterations are now split over the RUNS stages).
  Knobs: `NSC`/`XMID`/`FW`/`SCSEL` (successive halving: NSC scouts anneal T0→T0·(T1/T0)^XMID, best one continues to T1),
  `NRH`/`RH0`/`RHW` (reheat stages from the best-so-far), `QNCH` (final T≈0 quench), `TRACE=1` (per-5 % mean/cur/best F).
  **Untested for quality** — no benchmark of any knob was run yet.
* Single observation (f1_n120, 3 M its): mean F at T = 0.3·T0 is already within 0.07 % of the final best → idea to test first:
  scouts + successive halving (`midn/trace_corr.py` measures how well mid-run F predicts the final F across seeds; not run yet).
