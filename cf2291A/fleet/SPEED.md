# Throughput round (round 4, started 17 Dec 21:40 UTC)

Read first: `PROBLEM.md`, the last two status blocks of `FLEET.md`, then this file.

## Why this round exists
- Judge: single run of the current solver about 909.3–909.6; leaders 915. Every search idea is closed (FLEET.md lists them;
  do not reopen any).
- The one lever that is known to pay and has no noise in its validation is speed. The annealer's time curve is
  +0.22 % per doubling of run time from 2.4 s to 4.75 s (about +2 board points per doubling, +8 on the final 100 tests).
  So 1.15x more steps per second is worth about +0.4 board points, 1.4x about +1.0.
- Earlier speed work (15 Dec, on a much older base) found 1.18x. Since then the code gained a Metropolised-Gibbs kernel,
  record harvest, family gates, a beam and several controllers. Nobody has profiled the current base.
- The round-2 review measured: the AVX2 scan kernels are 46–52 % of the time at N = 500; "preparation" (legal range,
  per-step set-up, sampling, bookkeeping) is the rest. About 20M heat-bath iterations in 4.75 s at N = 500, and only
  about 1.9 % of them move anything.

## Base
`cf2291A/sol_final_r3_readable.cpp` (1,322 lines; the upload is its minified twin `sol_final_r3.cpp`, produced by
`python3 tools/minify.py`). Build exactly as the judge does: `g++ -O2 -std=c++20` (no `-march`; the file carries
`#pragma GCC target("avx2")`). Codeforces compiles with MinGW-w64 g++ 13.2:
`-Wall -Wextra -Wconversion -static -DONLINE_JUDGE -Wl,--stack=268435456 -O2 -std=c++20`.
The judge CPU is unknown: measured 0.83–1.32x the speed of our containers. Do not assume cache sizes, AVX-512, BMI2 or FMA.
Anything beyond AVX2 must be dispatched at run time (`__builtin_cpu_supports`) and must not change results.

Env knobs: `MAXIT=<n> SEED=<s>` runs a fixed number of iterations with a fixed seed (deterministic output, no clock in the
trajectory). `TL=<seconds>` changes the time limit of the normal time-based mode.

## Tier 1 (the main job): same trajectory, fewer nanoseconds
A change is tier 1 if the output is byte-identical to the base for `MAXIT=300000 SEED=37` and `MAXIT=3000000 SEED=5` on
every stand-in (all 17 families x 4 instances, plus the two samples `s1.txt`, `s2.txt` and a handful of N < 200 inputs).
Tier-1 changes need no statistics: report iterations per second, base vs yours, per family, measured as CPU time of a
fixed-`MAXIT` run (take the minimum of 5 runs, one process per core, nothing else running; also report `perf stat`
instructions and cycles if `perf` is available, since instruction counts are stable where times are not).
Floating-point results must not change: no `-ffast-math`-style pragmas, no reassociation of sums that feed decisions
unless you prove the outputs stay identical on all inputs above.

Where to look (your prompt names your half):
- **Half K — the scan kernels** (everything inside the AVX2 insertion scans and the sampling that consumes their output):
  data layout (row/column copies of the combined weight matrix, alignment, element width), loop structure, masked tails,
  the exp/threshold evaluation, how the sampled position is extracted, redundant passes over the same range, prefetch,
  what `-O2` fails to do here that `O3`/explicit intrinsics would (check the generated assembly, not the source).
- **Half P — everything else in a step**: legal-range computation from precedence and windows, prefix/cost bookkeeping,
  the Metropolised-Gibbs second draw, acceptance controller, record harvest, glue bonus, RNG, rebuilds, the move itself
  (memmove of the order), branch mispredictions, plus one-off costs: input parsing (1 MB of reals), set-up, the final beam.
  Start from a profile (`perf record` if available, otherwise manual `rdtsc` counters under an `#ifdef`), not from reading.
The two halves are owned by different workers. Stay in your half; if you find something in the other half, write it in
your RESULT.md and message the coordinator instead of patching it.

## Tier 2 (only after tier 1 is delivered): speed-ups that change the sampling law
Examples: 16-bit quantised weights, approximate exp, skipping scans by a cheap bound. Each needs a paired test at equal
CPU time on fresh instances and fresh seeds (harness below), win line +0.05 % at >= 3 se over the 17 families, 0 invalid.
Exact thinning, candidate-restricted scans and O(1)-proposal kernels were tested before and lost: do not rebuild them.

## Measurement
- Stand-ins and harness: `git fetch origin claude/fleet-ref && git checkout origin/claude/fleet-ref -- cf2291A/fleet/ref`,
  read `fleet/ref/README.md`. Generator for fresh instances: `git ls-tree -r origin/claude/fleet-pv3 | grep -i gen`
  (`gen6.py` + `specs_v3.txt`).
- The harness rotates arms over cores; a known flaw makes its se about 1.27x too small. Use core = (i + k + k // nfiles) % 4.
- Time-based mode check at the end: your build at `TL=4.75` against the base, >= 2 seeds x 68 stand-ins, paired
  100 ln(cand/base). Expect about +0.22 % x log2(speed ratio); report what you get. Max user CPU must stay <= 4.76 s and
  every output valid (checker in the harness; an invalid output scores 0).
- Also confirm: compiles with the exact Codeforces command line with no new errors (MinGW is at
  `x86_64-w64-mingw32-g++` if installed; `apt-get install -y g++-mingw-w64-x86-64` otherwise), runs under wine if present
  (`/usr/lib/wine/wine64`, needs `env -i HOME=... PATH=... WINEPREFIX=...`), peak RSS <= 110 MB, minified size <= 60,000 B.

## Deliverable
- `cf2291A/fleet/<key>/`: a patch script or full readable file against `sol_final_r3_readable.cpp`, the minified upload,
  `RESULT.md` with the per-family iterations-per-second table, the identity check, and every null.
- Keep the patch as a sequence of independent steps with the speed-up of each, so the two halves can be merged.
- Push to your own branch `claude/fleet-<key>` early and often. Never push to another branch. No pull requests. No model
  names in commits or code.
- Report to the coordinator session with `send_message` after 45 minutes (profile + plan, three to ten lines), then at each
  delivered step worth >= 3 %, and when you finish. Stop only programs you started.
