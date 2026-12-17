# fleet/ref: referee harness for the CF2291A engine tournament

```
cf2291A/fleet/ref/ref.sh CAND.cpp            # default: 68 large instances x 1 seed   (68 jobs x ~5.1 s  ~ 6 min)
cf2291A/fleet/ref/ref.sh CAND.cpp quick      # 17 instances (one per family) x 1 seed (~1.5 min; smoke test, se is useless)
cf2291A/fleet/ref/ref.sh CAND.cpp full       # 68 instances x 3 seeds                 (~18 min)
cf2291A/fleet/ref/ref.sh CAND.cpp 2          # an integer N = N seeds
cf2291A/fleet/ref/ref.sh CAND.cpp small      # validity check: 20 small (N <= 120) + 16 tight + 24 pinned instances (~5 min)
```
Needs: 4 free cores, g++ (C++20), python3, xz. Nothing else may run on the machine while it measures (a warning prints if the
load average is above 0.8 at start). Get it with `git fetch origin claude/fleet-ref && git checkout origin/claude/fleet-ref -- cf2291A/fleet/ref`.
Compiled binaries, decompressed instances and per-run outputs go to `fleet/ref/.cache/` (git-ignored; override with `REF_CACHE=dir`).
Optional env: `CAND_ENV="TL=4.75 KEY=v"` extra environment for the two candidate arms (e.g. a candidate that reads `TL`);
`BASE_ENV` likewise for the baseline arms.

## Protocol (same as `fleet/merge/q4.sh`, Audit 2)
- Every job (instance, seed) runs 4 arms at the same time, one per core (`sched_setaffinity`), with the arm-to-core assignment
  rotated per job: baseline, candidate, baseline duplicate, candidate duplicate. `SEED=<1000+k>` is set for all four; `TL` and
  `MAXIT` are unset.
- Candidate: your file, `g++ -O2 -std=gnu++20`. It must stop by 4.75 s CPU on its own; the harness never changes its clock.
- Baseline: `base/sol_final.cpp` (= `origin/claude/fleet-mid:cf2291A/sol_final.cpp`, sha1 prefix 9c4418ef) built with
  `wallSlack=3.75 -> 100`, so its clock is CPU-only and TL is its default 4.75 s.
- Scorer: `small/local_scorer.cpp` (the tournament scorer). A candidate run counts as invalid if the scorer gives 0, the exit code is
  not 0, or the run exceeds 9 s wall (killed).
- Each run records user and sys CPU (`wait4` rusage) and max RSS.

## Instances
- `inst/pNN_sK.txt.xz`: 17 tests with N >= 350 on the judge (tests 02 03 04 05 06 09 10 12 13 14 15 17 18 21 22 23 25) x 4 instance
  seeds K = 1..4, generated with pv3's refit generator (`gen/gen6.py`, `gen/specs_v3.txt`, `gen/mk_v3.sh`; fleet/pv3 RESULT.md).
  Regenerate: `OUT=dir SEEDS="1 2 3 4" TESTS="02 03 ..." gen/mk_v3.sh` (needs numpy; the compressed files are the reference).
- `small` mode: generated from `small/gen.cpp` with the same ids as `cf2291A/mkinst.sh`: `s{fam}_n{20,60,90}` (20 instances, family 6
  without n90), `t7 t8 t9` (16 tight-budget, `inst2`), `c10 c11 c12` (24 pinned / narrow windows, `inst3`).

## Reading the table
```
family     n  base pts  cand pts  gain% cand-base   gain% 2+2 arms    floor base2-base  floor cand2-cand
```
- `family`: judge test number the stand-in imitates. `n`: jobs in the row (instances x seeds); with n = 1 the se is n/a.
- `base pts` / `cand pts`: mean points (average of the two copies of each arm).
- **`gain% cand-base`**: mean over jobs of 100 ln(cand / base), the first candidate arm against the first baseline arm, paired per
  job, with the standard error of the mean over jobs. This is the number to report. TOTAL gives every job equal weight.
- `gain% 2+2 arms`: the same with both copies of each arm (mean of the two logs): same expectation, smaller noise. Use it for
  confirmation, not instead of the first.
- **`floor base2-base`** / `floor cand2-cand`: baseline against its own duplicate (and the candidate against its own). Expected 0
  within about 1-2 se. If the TOTAL floor is more than 2 se away from 0, the machine was loaded or noisy: do not trust that run.
- `total gain ... = k se`: gain / se. Win condition of the tournament: >= +0.3% at >= 3 se and 0 invalid.
- Last lines: invalid count per arm (the candidate must be 0), max user CPU per arm (flag: any run > 4.9 s user, listed), max RSS.
- Raw rows (`pts, user, sys, rss_mb, wall, rc, core` per arm and job): `.cache/runs/<tag>/results.tsv`.
- Measured noise (see `RESULT.md`): per-job sd of the paired gain is about 0.2 % (baseline against itself, 68 jobs: se 0.025), so the
  default run resolves about +0.075 % at 3 se, and `full` (204 jobs) about +0.04 %. The duplicate floor is the check on that.

## Self-test
See `RESULT.md`.
