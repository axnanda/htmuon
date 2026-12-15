# fleet/scan — more value per heat-bath scan in sol_g4 (loose family)

**Bottom line.**
- **Most of the heat-bath's time is not spent scanning.** The AVX2 scan kernels take only about 25% of runtime. The fixed cost of
  each segment heat-bath call is larger: tournament, pickCut, constraint limits, orientation set-up. Scans are also short
  (about 46 gaps per direction) because agents with narrow windows pinned at a window edge stop them.
- **The scan-reuse ideas are negative or noise.**
  - Multi-length joint scanning: −0.15% ± 0.06.
  - Masking gaps inside persistent chains: ≤ 4% more iterations, score ±0.08% (noise).
- **What does help a little:** spending less per call on loose instances. `sol_scan.cpp` changes three defaults, only for
  "mixed/open" instances with N ≥ 200:
  - pickCut tries 9 → 5;
  - no scalar skip-path heat-bath;
  - segment tournament of 3 instead of 2.
- **Result on fresh seeds:** **+0.08% ± 0.03 (t = 2.7)** on the 20 affected loose proxies. Almost all of it is on the sparse-S
  tests p10 and p23 (+0.2..+0.6%), plus p06; the other loose tests are about 0.
- Every other proxy, and every non-loose instance, runs byte-identically to g4.

The expected judge effect is about +0.3 points (tests 1, 2, 6, 10, 11, 13, 14, 15, 19, 23). It is safe, but small.

## 1. Where sol_g4's time goes (rdtsc accounting, `profile_patch.py`; p02_s1 and p10_s1, 4.6 s)

Share of total time by move type:

| move type | p02 | p10 | cycles/call (p02) |
|---|---|---|---|
| segment heat-bath (`fastHB`) | 67% | 64% | 860–1000 |
| skip-path single-agent heat-bath (scalar) | 11% | 12% | 1700–2200 |
| heat-bath swaps | 15% | 16.5% | about 1050 |
| other moves | 7% | 7% | |

Inside `fastHB`, as a share of *total* time:

| component | share |
|---|---|
| AVX2 scan kernels (`filtInsR/L`) | 24.6–28% |
| per-call set-up: tournament (4%), pickCut (8–9%), segment limits (13–14%), orientation/set-up rest | about 30% |
| Boltzmann sampling | 2.4–3% |
| applying the move | 0.8% |

Further facts:
- Scan kernels run at 3.9–4.8 cycles per gap over 45–49 gaps per call (one direction).
- 73–77% of `fastHB` calls end with no move. Non-null calls keep about 170–310 candidates above the cut (−14T), so the sampling
  is broad.
- Instruction counts (callgrind) agree: the kernels are 17% of instructions, the swap scans 11%, pickCut 8.5%.

Consequence: a perfect 2× faster scan would give only about 1.14× more iterations. For scale, 4× more time gives +0.22–0.5%.

**Measurement caveat.** Machine speed in this container drifts by up to about 30% within minutes: the same binary and instance
gave 7.5 M and then 4.9 M heat-bath calls. Each sequential benchmark (baseline first, variant later) therefore carries extra
noise, and possibly bias, of about ±0.1% per file at a fixed seed. Identical code on unaffected files showed ±0.1–0.3% per-file
differences. `ab_inter.sh` runs A and B at the same moment and is the fair test.

## 2. Ideas from the brief

| # | idea | result |
|---|---|---|
| 1 | **Multi-length reuse.** One `fastHB` call scores lengths 1, 2 and 3 from the same start, both orientations, and samples jointly over (L, orientation, gap). Set-up is shared; the scans are not fused. | `MLP=128` (always): **−0.154% ± 0.061** (t −2.5). `MLP=64`: −0.074% ± 0.076. The joint step costs about 1.7× a single step. With moves this rare, its move probability is about the sum of the separate ones, so it yields fewer moves per CPU second (accepted moves −38%, iterations −42%). A fused kernel would save at most the shared head gather, about one of two gathers per extra length. Not enough to turn the result positive. Off by default (`MLP=0`). |
| 2 | **Joint sampling over several starts.** | Not built. It has the same economics as #1 with no shared work, so it is negative by the same argument. |
| 3 | **Stale-gap caching.** | Not built. Every accepted move shifts the cost term (prefix sums) of every gap between source and destination, so a cached summary goes stale on most moves. The approximate version is sol_n1's priority idea (−0.05%). |
| 4 | **Choose segments by an O(1) potential.** | sol_n1 already measured −0.05%. A bigger tournament (`TOURK=3`) is part of the combo below. Alone it gives +0.09% ± 0.07 (2 seeds, n.s.). |
| 5 | **Skip gaps inside high-presence chains.** In the persistence phase, 55–65% of scanned gaps lie between two agents whose edge carries the persistence bonus, yet only 9.5–12% of sampled moves land there. | Built as lane masking plus skipping of fully persistent 8-gap blocks (`PZP`; flags `pz[]` maintained with eV). Iterations +0.6..4% only: chains rarely fill whole blocks, and the kernels are 25% of time. Score: `PZP=128` −0.082% ± 0.058, `PZP=64` +0.067% ± 0.050 (noise). A fully compacted scan would save at most ~15% of time while forbidding the ~10% of moves that break chains. Off by default. |

## 3. What helped: less overhead per call on loose instances

These knobs were each tested alone on the loose proxies (2–5 seeds; mean of 100·ln(variant/g4)):

| knob | result |
|---|---|
| `TRY=0` (no pickCut) | −0.162% ± 0.047 (pickCut is worth its cost) |
| `TRY=5` | +0.113% (seeds 1–2), +0.004% (seeds 3–5) |
| `SKIP=0` | +0.088% (seeds 1–2), +0.045% (seeds 3–5) |
| `SKIPRATE=13` | +0.066% |
| `TOURK=3` | +0.092% |
| `PHS=6` | −0.005% |
| `A1=0.003` | 0.00% |
| `A1=0.006` | +0.089% (seeds 1–2), −0.108% (seeds 3–5) |

Every single knob regressed to noise.

The combination `TRY=5 SKIP=0 TOURK=3`:

| run | n | result |
|---|---|---|
| seeds 1–5, selection | 90 | +0.069% ± 0.033 |
| **seeds 6–9, sequential, fresh** | 72 | **+0.123% ± 0.047** |
| **seeds 10–13, interleaved A/B, fresh** | 80 | **+0.050% ± 0.036** |
| fresh seeds pooled | 152 | **+0.08% ± 0.03 (t ≈ 2.7)** |
| all 50, seeds 6–7 | 100 | +0.011% ± 0.026 (the 30 unaffected files are identical code, so they differ only by timing noise) |

Per-test fresh-seed means:

| set | p01 | p02 | p06 | p10 | p11 | p13 | p14 | p15 | p19 | p23 |
|---|---|---|---|---|---|---|---|---|---|---|
| seeds 6–9 (p13 not run) | +0.03 | +0.05 | +0.31 | +0.16 | −0.01 | – | −0.06 | +0.10 | −0.14 | +0.67 |
| seeds 10–13 | +0.04 | −0.08 | +0.15 | +0.20 | −0.01 | −0.09 | +0.06 | +0.14 | −0.09 | +0.19 |

`sol_scan.cpp` applies the combination by default only when (openRoute or mixed) and N ≥ 200, which is exactly the loose
family plus p13. Every other instance takes byte-identical g4 code paths (checked by MD5 at fixed MAXIT on all 50 proxies).
`SCANDEF=0` restores g4 completely.

Validity:
- samples 14.0714859355 + 0.1836316438 = 14.2551175793;
- zero_or_invalid = 0 on tight, pinned, small and all runs above;
- size 59,927 bytes (g4 58,390; the multi-length and `pz` code could be dropped for submission);
- no new headers or intrinsics beyond g4's (MinGW not available here to test).

## 4. What I would do next

- The per-call set-up (limits, orientation, pickCut) is bigger than the scan. Things to try:
  - flat CSR succ/pred arrays and `pos` prefetches for the segment limits;
  - pickCut with prefetched V rows;
  - skip the reversed-orientation set-up when len ≥ 2 unless a cheap test passes.

  Each should be a few percent of time, about +0.01–0.03%. None is worth much alone.
- **Benchmark with interleaved A/B runs (`ab_inter.sh`).** Sequential baselines pick up machine-speed drift; that is likely why
  many earlier ±0.1% "effects" did not replicate.
- The sparse-S tests p10/p23 react most to *anything* that changes the search. They have the biggest run-to-run variance and
  respond to exploration. They are where a family-specific schedule could still pay (g4 at 60 s is +1.7% there).

## Files (`fleet/scan/`, plus `cf2291A/sol_scan.cpp`)

| file | purpose |
|---|---|
| `sol_scan.cpp` | g4 + gated loose defaults (`SCANDEF`) + experimental multi-length (`MLP`, `MLMAX`) and persistent-gap masking (`PZP`) |
| `ab_env.sh` | sequential paired runs vs cached g4 baselines (`loose` / `all` / file list) |
| `ab_inter.sh` | interleaved A/B |
| `profile_patch.py` | rdtsc time accounting for any g4-derived file |

To reproduce the confirmation:
```
fleet/scan/ab_inter.sh ./sol_g4 ./sol_scan "10 11 12 13" proxy/inst/p{01,02,06,10,11,13,14,15,19,23}_s{1,2}.txt
```
