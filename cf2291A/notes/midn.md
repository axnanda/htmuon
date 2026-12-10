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
