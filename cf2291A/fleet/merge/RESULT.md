# fleet/merge: one submission file from the verified, independent gains

## Result

**`cf2291A/sol_merge.cpp`** (v7, 61,606 bytes, under the 64,000 limit with about 2.4 KB to spare). v7 is v5 plus tune's
improved sparse-class set c6b; it replaces v6's set.
- At TL 5.0 on proxy v2.1, tests 10/23, c6b beats v6's set by **+0.085 ± 0.032** (128 pairs) and v5 by **+0.219 ± 0.053**.
- v6 was v5 plus tune's first loose-sparse set without its bonus raise: +0.236 ± 0.054 vs v5 at TL 5.0, +0.168 ± 0.028 at
  8.8. The bonus raise alone is negative. v5 was v4 plus final100's
mid-gate widening and gap60's thermal candidate set. Each was kept because it is non-negative at TL 8.8 on proxy v2.1;
termT was not kept. v4 was v3 without px13 and gls, dropped after re-measuring at TL = 8.8 (the judge is about 1.9×
faster than these containers; see the TL = 8.8 sections). The pieces:

| feature | branch / pinned commit | what it does | where it acts |
|---|---|---|---|
| spd2 (base) | claude/fleet-spd e6db1cc | sol_spd plus a global AVX2 target and inlined kernels; same algorithm as g4, about 1.18 × 1.047 iterations | everywhere |
| scan | claude/fleet-pxb 74ffe1c | loose defaults: pickCut 5 tries instead of 9, no skip-path move, tournament of 3 | loose (mixed/openRoute) N ≥ 200, not mid |
| ~~px13~~ (dropped in v4) | claude/fleet-px13 29ad995 | temperature base from the double-centred S/R spread | additive (row + column) S/R structure. It does not fire on the true test-13 model (Gaussian copula, ρ = 0.97), and the judge probes find no additive structure in any test |
| rev | claude/fleet-rev 57c6459 | exact-wall final phase and equal-length block exchange | N < 200 |
| mid | claude/fleet-mid (this branch) | A0 0.07, no skip moves, no Metropolis moves, bonus to 0.94 | mid family (tests 3, 4, 8, 16, 17, 21) |
| loo | claude/fleet-loo 4751e66 | cost weight ×1.5 until 40% of the schedule, back to 1 at 80% | loose family, n ≥ 350, corr(S,R) ≤ 0.15 |
| xfer | claude/fleet-pxb 44b9496 | the bonus gate is armed when phase 0 ends (g4 left it off for the whole run); a bonus refresh that finds the fast path off waits for the next 5% mark instead of switching the bonus off for good | only when the start is over budget (phase 0) or the fast path is off at a refresh: on no local file |
| sparse | claude/fleet-rev 8b18eb2 | bonus strength 0.45·base instead of 0.3·base | more than half of the off-diagonal S exactly 0 (tests 10, 23), not mid |
| ~~gls~~ (dropped in v4) | claude/fleet-loo 6066537 | each persistent edge's bonus × max(0, 1 − deficit/0.5); deficit = the edge's reduced cost in the startup windowed assignment (duals exported), in units of base | < 60% full windows, not sparse. +0.034 at 4.6 s, +0.001 ± 0.018 at TL 8.8 |
| mid gate widened (v5) | claude/fleet-rev 92437d1 (final100 midgate.patch) | mid's gate without `m/n ≤ 4` and `(full ≥ 37.5% or Smith/B < 0.87)` | adds tests 5, 9, 12, 18, 22, 25 to the mid family |
| gap60 (v5) | claude/fleet-gap60 b45a46d | thermal candidate set: edge counts sampled every 0.5% over 5-35% of the schedule; edges seen in ≥ 5% of samples get a bonus 0.2·base·share from 35% to 87% | loose (looseF: n ≥ 350, ≥ 60% full windows, corr(S,R) ≤ 0.15) |
| ~~termT~~ (not kept) | claude/fleet-px13 fleet/termT | loo's cost-weight schedule also on mid (applied under the old mid gate only) | -0.004 ± 0.025 at TL 8.8 on top of the merge |
| tune's sparse set c6b (v7) | claude/fleet-tune c6b5.json (response-surface round on v5) | as the v6 row below, with A0 .0436522, base ×1.25 (bonus 0.359994·base = 0.45·old base), presence threshold .3505, LENMAX 32, and loo's cost-weight multiplier 1.40825 instead of 1.5 (where loo is on) | sparseS: tests 10, 23 |
| ~~tune's sparse set (v6)~~ (replaced in v7) | claude/fleet-tune 6ccc687 (ls row, mkknob5.py knobs) | base ×1.39754 (all temperature bounds); A0 .0394442, A1 .00456341, AHI 2.77916, AHI1 25.6; heat-bath cutoff 8.19491·T (v5 14); pickCut weight ×1.29255, frequency ×0.946772; bonus end 1-0.128558, 253 presence samples, presence threshold 0.34; LENMAX 31; PHB 66. The bonus stays at v5's 0.45·(unscaled base) | sparseS (> 1/2 of S exactly 0, not mid): tests 10, 23 |

Versions:
- **v1** (c6215e3) had the first six rows.
- **v2** (90913ac) adds xfer. It keeps scan after a direct test with loo present (below). v2 gives the same output as v1 on
  all 335 local files at a fixed MAXIT, because xfer's paths never fire there, so v1's paired results carry over to v2.
- **v3** (9cdcb3e) adds sparse and gls. On the 184 local files where neither acts (n < 200, or neither gate fires), v3
  gives the same output as v2 at a fixed MAXIT. Their effect was measured as v3 against v2 where they act (below).
- **v4** (bf3353d) is v3 without gls and px13. At a fixed MAXIT it equals the v3 readable build run with `GQD=0 DCB=0` on
  all 399 local files.
- **v5** (96d86d8) is v4 + the mid-gate widening + gap60. With both switched off by their knobs (`MIDW=0 GAP60=0`) it equals
  v4 on all 499 local files, including proxy v2.1.
- **v6** (9129828) is v5 + tune's loose-sparse constants without the bonus raise. With them switched off (`TLSB=0 TLSR=0`)
  it equals v5 on all 507 local files; as is it differs from v5 only on the 32 sparse files.
- **v7** (this one) is v5 + tune's c6b sparse set, in place of v6's set. With it switched off (`TL6=0`) v7 equals v5 on all
  507 local files; as is it differs only on the 32 sparse files. At a fixed MAXIT it equals tune's mkknob5 build with the
  c6b env on 20 sparse files.

**Status 05:30 (paused at the coordinator's 05:25 request):** `cf2291A/sol_final.cpp` (878a446) is unchanged and is still
the accepted final candidate. The sections just below cover the work since then:
- pv3's v3 stand-ins: every gated piece re-measured;
- tune's ld set: ported and passed (+0.058 ± 0.008, 7.1 se);
- gapsym: earned on symmetric S;
- opt's gum patch: +0.019 ± 0.009, below the bar, and it does not stack with ld.

Recommended next candidate: sol_final + ld + gapsym (not built into `cf2291A/`, not gated).

### pv3's refit stand-ins (v3): every gated piece of sol_final, off vs on

Instances: claude/fleet-pv3 8bc6dca, `OUT=proxy3/inst SPECS=fleet/merge/pv3/specs_v3.txt fleet/merge/pv3/mk_v3.sh`, 200 files,
8 per family (not committed; the generator copy is in `pv3/`). Protocol: `q4.sh`, TL 4.75 from the build, CPU-only clock
(`bin/finbf` = `sol_final_full.cpp` with `wallSlack` 100), duplicated base, one queue per class (`bench_v3pieces.sh`), seed 231,
analysis `anv3.py`. Effects are on − off in % (100·ln ratio). "Points" is the sum over families of the mean
point difference, so each family stands in for one judge test. "Weighted" applies pv3's transfer rule: time effects ×0.5 on
the constrained families 5 7 8 9 12 13 16 18 21 25 and ×0.7 on 6/19. The weighting is applied to every piece here, which is
conservative for the constrained families. 0 invalid in every arm.

| piece (switch) | where it acts on v3 | jobs | on − off | points raw / weighted | per family |
|---|---|---|---|---|---|
| mid, old gate (`MIDF=0`) | 03 04 08 16 17 21 | 48 | **+0.080 ± 0.026 (3.1 se)** | +0.169 / +0.153 | 03 +0.39, 16 +0.04, 04 +0.04, 08 +0.03, 21 +0.02, 17 -0.04 ± 0.05 |
| mid-gate widening (`MIDW=0`) | 05 09 12 18 22 25 | 48 | **+0.064 ± 0.017 (3.7 se)** | +0.114 / +0.063 | 05 +0.15, 18 +0.14, 09 +0.04, 22 +0.04, 12 +0.02, 25 -0.01 ± 0.03 |
| loo + gap60 (`LAMG=0` = looseF off) | 02 06 10 14 15 23 | 48 | **+0.134 ± 0.049 (2.8 se)** | +0.321 / +0.338 | 10 +0.56, 15 +0.27, 23 +0.10, 14 +0.03, 02 -0.01, **06 -0.15 ± 0.06** |
| loo alone (gap60 off in both) | same | 48 | +0.080 ± 0.042 (1.9 se) | | 10 +0.30, 15 +0.19, 02 +0.06, 06 -0.01, 14 -0.01, 23 -0.05 |
| gap60 alone (`GAP60=0`) | same | 48 | +0.054 ± 0.041 (1.3 se) | +0.125 / +0.140 | 10 +0.26, 23 +0.15, 15 +0.08, 14 +0.03, 02 -0.07, **06 -0.13 ± 0.08** |
| scan (`SCANDEF=0`) | 01 02 06 10 11 13 14 15 19 23 | 78 | **+0.103 ± 0.025 (4.2 se)** | +0.409 / +0.422 | 10 +0.40, 23 +0.27, 15 +0.25, 14 +0.11, 02 +0.04, 11 +0.03, 01 -0.01, 06 -0.01, 19 -0.04, **13 -0.04 ± 0.01** |
| sparse 0.45 (`SPARSE=0`), c6b (`TL6=0`) | 10 23 | - | not run: queued last, stopped by the pause at 05:25 | | |

Duplicate floors (base − dup, same binary): mid -0.010 ± 0.025, widening -0.035 ± 0.025, loose +0.020 ± 0.035, scan +0.032
± 0.021.

- **No class is negative.** Every measured piece is positive over its class. All are above 2.5 se except loo alone and
  gap60 alone, which are measured inside the loose class.
- `LAMG=0` sets looseF off, so it switches gap60 off as well (gap60 needs looseF). loo alone is read from the gap60-off arm
  against the `LAMG=0` arm.
- **06 (symmetric S, clc=2:0.7) and gap60.** 32 more jobs on 06 (seeds 232-235; arms base, `LAMG=0`, `GAP60=0`, `LAMG=0
  GAP60=0`), pooled with the 8 above: **gap60 alone -0.072 ± 0.036 (-2.0 se, 40 jobs)**, loo alone +0.011 ± 0.028, both
  -0.062 ± 0.035. My earlier clc stand-ins at TL 5.0 read +0.012 ± 0.024 for gap60. The judge had v5 at -0.55% against v1
  and v3 on test 6, and gap60 is the only piece that differs there. At the coordinator's 2 se rule the recommended next candidate
  takes **gapsym**: gap60 off where corr(S_ij, S_ji) > 0.3. That is 0.63 on every v3 06 and 19 file and about 0 on every other
  family, v2.1's 06 included. It changes nothing outside loose files with symmetric S, so on the judge it acts on test 6
  only. 19 is never loose (n = 319), so loo and gap60 do not act there; scan does.
- **13 and scan.** -0.04 ± 0.01 on 8 jobs. That is small (about -0.015 points) and comes from one seed per instance. A
  24-job replication was queued but not run (pause). Scan stays: +4.2 se over its class.

### tune's loose-dense set (ld): ported, verified, passes (not yet in sol_final)

tune's audit 5(b) result (claude/fleet-tune, `port5ld.json`, `v5knob2.cpp`): at TL 4.8 under q4 on 28 fresh v2.1 instances,
full set − v5 is +0.085 ± 0.013, and +0.059 ± 0.014 without 06/19.

**Port: merge rule `tuneld`.** It fires on the loose-dense class n ≥ 200 && !midF && !sparseS. The values:
- A0 0.045, A1 0.00499931, AHI 1.77828, AHI1 22.2333;
- base × 1.08123, applied right after the 1e-7 floor;
- heat-bath cut 10.5923·T; pickCut weight × 1.15609; TRYMAX × 1.10621;
- bonus end 1 − 0.11371, presence threshold 0.343;
- LENMAX 27, PHB 68, PCY 23, PLONG 14;
- GFLOOR 0.457305 and ZHI 9.66913.
- DS 12 in `port5ld.json` is the default.

GFLOOR is used in the base computation, so the sparse test moves ahead of it. The test reads only S and midF, and draws no
random numbers. PLONG/PHB/LENMAX/PCY are used only in the SA loop and are set after the class block. `LD=0` switches the
set off in the readable build.

**Identity** (`verify_ld.sh`, MAXIT 300000, seed 37):
- It equals tune's `v5knob2` with the `port5ld.json` env on all 239 ld=1 local files.
- With `LD=0` it equals sol_final on all 723 local files.
- Compact equals readable on all 723.
- As is it differs from sol_final only on ld=1 files: 231 of 239. The other 8 are tiny-budget inst2/inst3 files where the
  output does not move.

**q4** (TL 4.75, `bin/ldbf`: LD on ×2 against `LD=0` ×2; v3 = 8 families × 8 instances × seeds 241-242, plus 13 × seeds
243-244; v2.1 = the ld files × seeds 221-222; 0 invalid):

| set | jobs | ld − off | without 06/19 | 13 |
|---|---|---|---|---|
| v3 | 144 | +0.054 ± 0.009 (5.8 se) | +0.040 ± 0.010 (4.1 se) | +0.022 ± 0.011 |
| v2.1 | 64 | +0.066 ± 0.016 (4.1 se) | +0.058 ± 0.018 (3.3 se) | +0.033 ± 0.016 |
| **pooled** | **208** | **+0.058 ± 0.008 (7.1 se)** | **+0.045 ± 0.009 (5.3 se)** | **+0.025 ± 0.009** |

- Per family on v3: 02 +0.12, 06 +0.11, 19 +0.10, 11 +0.06, 01 +0.04, 14 +0.04, 13 +0.02, 15 -0.02 ± 0.04.
- Points: v3 +0.195 ± 0.033 raw, +0.167 weighted; v2.1 +0.223 ± 0.059 raw, +0.199 weighted.
- Duplicate floors -0.002 ± 0.013 (v3) and -0.028 ± 0.019 (v2.1).
- tune measured 13 at TL 4.75 separately: +0.038 ± 0.008 (64 jobs). 13 stays in the gate.

### opt's threshold-first heat-bath (gum): tested as a 2 × 2 with ld

Patch: claude/fleet-rev d68dff4, `fleet/opt/gum/mkgum.py`, which uses threshold-first Gumbel sampling in the insertion, swap and
skip-insertion kernels. It reproduces opt's `sol_final_gum.cpp` (62,709 B) byte for byte from sol_final 878a446. It applies
unchanged to the readable file and to the ld build, so merge.py now runs it as the last step (feature `gum`, pinned).
opt's numbers: ×1.255 iterations, +0.046 ± 0.013 on 150 fresh triples, and a chi-square check that the sampler is exact.

**Design** (one q4 queue, compact bench builds with `wallSlack` 100, TL 4.75): arms sol_final, ld, gum, ld + gum.
- Jobs: v2.1 100 files (4 per family) × seed 221 and v3 100 files (s1-s4 per family) × seed 241, 200 in all.
- Per job, gum effect = ((gum − final) + (ld+gum − ld)) / 2, and ld effect the other way.
- Interaction = (ld+gum − gum) − (ld − final).
- Outside the ld class, ld ≡ final and ld+gum ≡ gum at a fixed MAXIT (checked), so there the design is gum ×2 against final ×2.

**Result** (200 jobs, 0 invalid; `anfact.py`; runs/GUM21 + runs/GUM3):

| | all 200 | v2.1 (100) | v3 (100) | ld-class files (64) |
|---|---|---|---|---|
| **gum effect** | **+0.019 ± 0.009 (2.0 se)** | +0.013 ± 0.014 | +0.025 ± 0.012 | +0.008 ± 0.013 |
| ld × gum interaction | | | | **-0.074 ± 0.029 (-2.5 se)** |
| ld + gum − final | +0.034 ± 0.015 | | | +0.033 ± 0.019 |

- Family-summed gum effect: v2.1 +0.109 points raw / +0.050 weighted; v3 +0.190 / +0.172.
- By class (pooled): constrained +0.019 ± 0.008, ld class +0.008 ± 0.013, others +0.030 ± 0.025.
- **gum is below the 2.5 se bar, so it is not taken.** opt measured +0.046 ± 0.013 on its own fresh triples, which used a
  different protocol (consecutive A/B/A2, not simultaneous arms).
- **ld and gum do not stack.** On the ld files, ld − final is about +0.062 without gum but about -0.012 with gum present;
  gum − final is about +0.045 without ld but about -0.029 with ld present. The two touch the same lever: ld lowers the
  heat-bath cut to 10.59·T, and gum's threshold-first scan sets its cut from the stay Gumbel.
- So the stack ld + gum (+0.033 ± 0.019 on ld files) is worse there than ld alone (+0.058 ± 0.008 in the dedicated runs).
- Throughput check: on the 136 non-ld files, ld − final and ld+gum − gum compare binaries that are byte-identical in output
  at a fixed MAXIT. They read +0.032 ± 0.020 and -0.012 ± 0.017, so binary layout adds no bias at 2 se.

### State at the pause (coordinator 05:25: user-requested pause; nothing new started, sol_final unchanged)

- **`cf2291A/sol_final.cpp` (878a446) is unchanged and is still the accepted final.**
- **Recommended next candidate: sol_final + tuneld + gapsym** (no gum). It is not built into `cf2291A/` and not gated yet.
  - Command: `merge.py --feats rev,mid,loo,scanlite,xfer,sparselite,midgate,gap60,tunels6,tuneld,gapsym --tl 4.75
    --wallslack 3.75 --name <name>`. The compact file is 62,260 bytes; `build/` is not committed.
  - Still to run before it can replace sol_final: `verify_fin3.sh`-style identity (gapsym forced open ≡ ld build; compact
    ≡ readable) and all gates (`gates_v.sh`, including stress, forced, MinGW and contention ≥ 4.2 s).
- The ld + gapsym + gum stack builds as `--feats ...,tuneld,gapsym,gum` (63,361 B). It is not recommended because of the
  interaction above.
- Not run because of the pause: the v3 sparse/c6b queue (48 jobs) and the 13 scan replication (24 jobs). Their job and arm
  files are in `runs/`, and `chain4.sh` shows the order.

### v7: tune's c6b sparse set (TL 5.0, proxy v2.1, tests 10/23)

tune ran one response-surface round on v5 for the sparse class at TL 8.8 and verified the half step c6b: +0.163 ± 0.033 vs
v5 (96 pairs), +0.069 ± 0.031 over its port set.
- c6b's total bonus is v5's 0.45·old base (`GBS` 0.359994 × `BASEM` 1.25). This agrees with the halves above: the raise is
  what hurt.
- Compared with v6's set: A0 0.0437, base ×1.25 instead of ×1.398, presence threshold 0.3505, LENMAX 32, and loo's
  multiplier 1.408 instead of 1.5.

Decided at TL 5.0 (`bench_v7.sh`):

| comparison | pairs | result |
|---|---|---|
| **c6b against v6's set** (v6 → v7) | 10/23 × 8 instances × seeds 131-138 = 128 | **+0.085 ± 0.032** (80/128; 10 +0.09, 23 +0.08) |
| c6b against v5 | 10/23 × 8 × seeds 141-144 = 64 | **+0.219 ± 0.053** (44/64; 10 +0.21, 23 +0.23) |

Independent confirmation (tune, audit 2 item 5a, with `q4.sh`): CPU-only builds of the compacted v5/v6/v7, 16 fresh v2.1
sparse instances (seeds 9-16) × run seeds 901-906, 96 jobs, 0 invalid.
- TL 4.8: **v7 - v6 +0.109 ± 0.040** (10 +0.158, 23 +0.060); v7 - v5 +0.407 ± 0.038; v6 - v5 +0.298 ± 0.039; duplicate
  floor +0.044.
- TL 2.4: v7 - v6 +0.029 ± 0.047; v7 - v5 +0.679.

c6b stays in v7 and `sol_final.cpp`.

### Audit 2: benchmark protocol, v7 vs v1 regression run, final time path

**Protocol** (`q4.sh`, from now on):
- One queue. Every job (file, seed) runs all four arms at the same time, one per core, with the arm-to-core assignment
  rotated per job. The machine has 4 cores and no SMT siblings.
- A duplicated base arm.
- Bench builds use a CPU-only clock (`wallSlack` 100, so `now()` is CPU time), so machine load cannot turn into score.
- `anq4.py` / `anq4u.py` analyse the runs.

**v7 against v1** (c6215e3). TL 4.6, proxy v2.1. 100 files × seeds 211-212, plus the 34 files where scan acts × seed 213:
234 jobs, 0 invalid. Arms: v1, v7, v7 duplicate, v7 with `SCANDEF=0`.

| class (v7's gates) | v7 - v1 | wins |
|---|---|---|
| **all** | **+0.065 ± 0.018 (3.6 se)** | 124/234 |
| sparse (10/23) | +0.499 ± 0.113 | 22/24 |
| loose n ≥ 350 | +0.060 ± 0.028 | 29/45 |
| mid, widened (05 09 12 18 22 25) | +0.052 ± 0.024 | 31/48 |
| mid, old gate | -0.003 ± 0.023 | 24/48 |
| scan only (01 11 13 19) | -0.030 ± 0.023 | 13/39 |
| rev (n < 200) | -0.030 ± 0.016 | 3/24 |

- **No class is below v1 at 2 se.** On the scan-only and rev stand-ins (p01 p11 p19 p07 p20 p24, and p13 and p08 before),
  v1 and v7 are byte-identical at a fixed MAXIT, so they can differ only in throughput. Single-run iteration counts swing
  ±3% between repeats, and the v1/v4/v5/v6/v7 differences have no fixed sign, so these -0.03 are noise.
- **Duplicate floor:** v7 against its duplicate is +0.009 ± 0.012 (234). The scan-off arm on files where scan is inactive
  is a second duplicate: +0.006 ± 0.013.
- **Scan on - off: +0.051 ± 0.023 (2.2 se, 58/102)** on the scan files. It is above 2 se, so scan stays. Per test: 15
  +0.19, 10 +0.14, 23 +0.08, 06 +0.06, 14 +0.05, 19 +0.03, 11 +0.02, 02 0.00, 13 -0.03, 01 -0.04.

**Final time path.** `merge.py --tl 4.75 --wallslack X`, contention gate: 2 copies pinned to one core (p03q, N=500), every
order valid.

| wallSlack (wall guard) | user CPU per copy | gate ≥ 4.5 s |
|---|---|---|
| 3.75 (8.5 s, judge-proven) | 4.23 s | fails |
| 4.25 (9.0 s) | 4.46-4.49 s | fails by a hair |
| 4.5 (9.25 s) | 4.60-4.61 s | passes |

Each copy gets about half the core, so CPU ≈ guard / 2: the 8.5 s guard and a 4.5 s gate cannot both hold. The choice is
the coordinator's. `gates.sh` now ends with the contention case (`CG_MIN`, default 4.5).

**box's union move on v7** (claude/fleet-box 7715420). `mkship.py` was applied to v7's readable file; with `UNION=0` it
equals v7 at a fixed MAXIT, and compacted equals readable. Protocol run: arms v7, v7 duplicate, union, union duplicate; TL
4.75; 100 v2.1 files × seeds 221-222 = 200 jobs; 0 invalid.
- **union - v7 = +0.016 ± 0.009 (1.8 se, 115/200). Below the 2.5 se bar, so it is not taken.** box measured +0.014 ± 0.009.
- By class: loose n ≥ 350 +0.041 ± 0.023, sparse +0.036 ± 0.071, others within ±0.02.
- Duplicate floors: v7 -0.004 ± 0.015, union +0.015 ± 0.013.

**Final candidate: `cf2291A/sol_final.cpp`** (61,608 bytes; `merge.py --tl 4.75 --wallslack 3.75 --name sol_final`).
- What it is: table-free and time-based, v7 with TL 4.75 and the judge-proven 8.5 s wall guard. A diff against
  `sol_merge.cpp` shows only these two constants. No gapsym (waiting for the judge's test-6 draw) and no union move.
- Gates (`gates_v.sh`, contention minimum 4.2):
  - size 61,608;
  - tight / pinned / small 0 invalid (348.82 / 743.79 / 1662.50), also with gates forced;
  - samples 14.2551175793;
  - stress 0 bad, plain, forced and `BADSTART`;
  - CPU 4.72-4.75 s user + 0.01-0.04 s sys; RSS ≤ 15.9 MB;
  - 0 aligned ymm stack moves; MinGW OK; only `TL`/`SEED`/`MAXIT` read;
  - **contention: 4.21 / 4.22 s user, valid**.
- With `wallSlack` 4.5 (guard 9.25 s) the contention case reaches 4.6 s; that is one rebuild.
- **Coordinator, 04:30: `wallSlack` 3.75 / 8.5 s guard, contention gate at ≥ 4.2 s (judge-proven over unproven); `sol_final`
  878a446 is the current final candidate.** `gates.sh` now defaults to `CG_MIN` 4.2.

### gap60 and judge test 6 (clustered, symmetric S)

The judge scored v5 on test 6 at 38.112, 38.167 and 38.171, against 38.387 for v1 and 38.38 for the deterministic v3: about
-0.55%. Of v5's additions, only gap60 fires on test 6, and the probes found that tests 6 and 19 have symmetric S
(corr(S_ij, S_ji) in [0.5, 0.7)), which the iid p06 proxy lacks.

Stand-ins: loo's `gen6.py` (claude/fleet-loo, fleet/v3) with v2.1's test-06 spec plus `R=band:0.02:0.98` and either
`clc=2:0.7 rank=1` or `clc=4:0.6` (`instclc/`, not committed). At TL 5.0, gap60 off vs on in v7 (`bench_gapclc.sh`):

| stand-in | corr(S_ij, S_ji) | gap60 on - off |
|---|---|---|
| clc=2:0.7 rank=1, 8 instances × 8 seeds | 0.63 on every instance, as on the judge | **+0.012 ± 0.024** (34/64) |
| clc=4:0.6, 4 instances × 8 seeds | 0.46, -0.25, 0.00, 0.08: not a clean stand-in | +0.022 ± 0.045 (21/32) |

px13 doesn't fire on these stand-ins or on p06, so locally gap60 is the only v3 → v5 difference on test 6, and it is
neutral there. **The stand-ins do not reproduce the judge's drop, so v7 keeps gap60.**

Prepared alternative (`alt/sol_merge_v8_gapsym.cpp`, 61,916 bytes; `merge.py --feats ...,tunels6,gapsym`):
- What it does: v7 plus a symmetric-S gate. corr(S_ij, S_ji) is computed once over all pairs i<j, and gap60 is switched
  off above 0.3.
- Where it fires: on no proxy (max 0.225, on the local main sets f5/g5), and on all c2 stand-ins.
- Checks (`verify_v8.sh`): with the gate forced open (`GSYM=1`) it equals v7 on all 519 local files, and compacted equals
  readable. As is, it differs from v7 only on the 9 files where the gate closes.
- Gates (`gates_v.sh`, the same as `gates.sh` for any build):
  - tight / pinned / small 0 invalid (348.83 / 743.64 / 1662.42), also with gates forced;
  - samples 14.2551175793;
  - stress 0 bad, including forced gates and `BADSTART`;
  - CPU about 4.60 s, RSS ≤ 16.1 MB;
  - MinGW OK, 0 aligned ymm stack moves;
  - only `TL`/`SEED`/`MAXIT` read from the environment.
- Use: swap it in if pxb's judge round with gap60 off on test 6 confirms the drop.

### Time limits (for the final file)

`sol_merge.cpp` (v6, v7 and the alternative alike) has `TL = 4.6` (env `TL` overrides) and `wallSlack = 1.0`, with
`now() = max(CPU, wall - 1.0)`. So the run stops at 4.6 s of CPU or 5.6 s of wall, whichever comes first.

Recommendation for the final file:
- `TL 4.75`: the judge has taken 4.75 s of CPU safely for five rounds.
- `wallSlack 3.0`: CPU stays the binding limit unless wall time runs more than 3 s ahead. With 1.0, about 3/25 judge runs
  were cut by the wall cap.
- Not unbounded, because the judge's own wall limit is unknown.

Built on request with `merge.py --tl 4.75 --wallslack 3.0` as `alt/sol_merge_v7_final.cpp` (61,607 bytes); it differs from
v7 only in those two constants.
- Paired against v7, each at its built-in limit (4.75 vs 4.6, no `TL` env), all 100 v2.1 files × 2 seeds:
  **-0.005 ± 0.013** (96/200 wins, 0 invalid). The extra 0.15 s is worth nothing measurable.
- CPU 4.73-4.74 s user + 0.02-0.03 s sys. Samples 14.0714859355 + 0.1836316438. MinGW OK.

### Judge tests lower for v7 than v1 (6, 8, 10, 12, 13)

v1 (c6215e3) against v7 at a fixed MAXIT on their v2.1 stand-ins (s1, s2):
- **Tests 8 and 13: byte-identical.** No merged piece acts there differently from v1, so the judge differences are noise
  or run conditions.
- **Test 6:** only gap60 differs. See the gap60 section above.
- **Test 10:** sparse 0.45, gap60 and c6b differ, all positive locally at TL 5.0. Test 10 is the known proxy-to-judge
  transfer outlier.
- **Test 12:** only the mid-gate widening differs (m/n ≈ 11 now passes the gate). Locally at TL 5.0, 8 instances × 8
  seeds: **+0.024 ± 0.014** (36/64). Excluding m/n > 4 from the widening would restore v1's behaviour on 12 exactly, if
  the judge keeps 12 lower.

### TL = 5.0: re-decision after the judge-speed correction

A direct throughput measurement put the judge at only about 1.0-1.2× these containers, not 1.9×, so judge 4.6 s ≈ local
TL 4.6-5.3. The TL 8.8 decisions therefore overstate the time budget. Every piece whose verdict could change between 4.6 and
8.8 was re-decided at **TL 5.0 on proxy v2.1, on top of v5**, keeping a piece only if it reaches at least +1 se.

Method: one test build (`merge.py --feats ...,gls,tunels,termt --name t5`) with every candidate behind its own switch.
With all of them off it equals v5. A = candidate off, B = on, concurrent pairs, seeds 121-124 (`bench_t50.sh`).

| candidate | files | at TL 5.0 | at TL 8.8 | decision |
|---|---|---|---|---|
| tune's sparse set, everything except the bonus raise | 10/23 × 8 instances × 4 seeds | **+0.236 ± 0.054** (45/64; 10 +0.32, 23 +0.15) | +0.168 ± 0.028 | **in (v6)** |
| tune's sparse set, whole | same | +0.127 ± 0.051 | +0.050 / +0.084 | the variant above is better |
| tune's sparse set, bonus raise only | same | **-0.064 ± 0.059** | -0.075 ± 0.046 | out |
| gls | 12 constrained tests × 4 × 2 | -0.004 ± 0.017 (96 pairs) | +0.001 ± 0.018 | **out** |
| termT (old mid gate only) | 6 old-mid tests × 4 × 2 | +0.008 ± 0.033 | -0.004 ± 0.025 | **out** |
| gap60 | 6 loose tests × 4 × 2 | **+0.074 ± 0.040** (36/48) | +0.070 ± 0.052 | in |
| mid-gate widening | 05 09 12 18 22 25 × 4 × 2 | **+0.100 ± 0.023** (36/48; 18 +0.23, 22 +0.14, 25 +0.14) | +0.042 ± 0.021 | in |
| scan | 10 loose tests × 4 × 1 | +0.040 ± 0.033 (21/40) | +0.053 ± 0.022 | in |

The remaining pieces were not retested at TL 5.0, because they are positive at both 4.6 s and 8.8, which bracket 5.0:
loo, sparse (0.45), mid and each of its parts, xfer, spd2. rev is neutral at both. px13 was dropped for the test-13
model, not for time.

**Result: v6 (9129828) stands unchanged at TL 5.0.** tune's loose-dense set is being measured by tune at TL 5.0 on top
of v5. If it reaches +1 se it will be ported the same way as the sparse set.

### v6: tune's loose-sparse set on top of v5 (TL 8.8, proxy v2.1, tests 10/23)

Split with tune: tune ported its constants onto v5 as env knobs (`mkknob5.py`) and measured the whole set, while I baked
the set into merge.py (rule `tunels`/`tunelsr`, gated on v5's `sparseS`, tune's exact literals) and measured the halves.
At a fixed MAXIT the baked build equals tune's knob build with tune's env on 20 sparse files: whole, bonus-only and
rest-only.

| variant (vs v5) | instances, seeds | result |
|---|---|---|
| whole set (tune's run) | 10/23 × 8 instances, seeds 801-806 | +0.126 ± 0.037 (96 pairs) |
| whole set | s1-4, seeds 101-108 | +0.050 ± 0.041 (35/64) |
| **bonus level only** (0.45 → 0.551·base) | s1-4, seeds 101-108 | **-0.075 ± 0.046** (26/64) |
| **everything except the bonus raise** | s1-4, seeds 101-108 | **+0.125 ± 0.042** (43/64; 10 +0.14, 23 +0.11) |
| confirmation, fresh instances s5-8 and seeds 111-118: rest | 64 pairs | **+0.211 ± 0.037** (50/64; 10 +0.27, 23 +0.15) |
| same: whole | 64 pairs | +0.084 ± 0.039 (34/64) |

The rest without the bonus raise is **+0.168 ± 0.028** over 128 pairs, and better than the whole set in both runs. The
bonus raise alone is negative, probably because v5 already has sparse's 0.45·base bonus and gap60's thermal bonus on
these tests (not tested further). So v6 takes the set without the raise: with base ×1.39754, the bonus coefficient
becomes 0.321994, which keeps it at 0.45·(unscaled base). gap60's thB = 0.2·base does scale with base there, as it did
in tune's runs.

### v5 candidates at TL 8.8 on proxy v2.1

Proxy v2.1 is claude/fleet-bb2 3b00717 `fleet/pv2/specs_v21.txt`, generated with `fleet/merge/pv21/mk.sh` into
`cf2291A/proxy21/inst`. Method: concurrent pairs at `TL=8.8`, A = the v5 candidate build with one piece switched off by
its knob, B = the same build as is; 6 tests × 4 instances × seeds 91-92.

| candidate (knob) | tests | result | decision |
|---|---|---|---|
| gap60 (`GAP60=0`), with sparse present on 10/23 | 02 06 10 14 15 23 | **+0.070 ± 0.052** (29/48); 15 +0.19, 23 +0.24, 10 +0.10, 02 -0.06, 06 -0.01, 14 -0.03 | **keep**. Its author had +0.146 ± 0.029 over 120 pairs against v1, which has no sparse. Here 10 gains less (+0.10 vs +0.33), likely because sparse already raises the bonus there (not tested separately) |
| mid-gate widening (`MIDW=0`) | 05 09 12 18 22 25 | **+0.042 ± 0.021** (29/48); 18 +0.14, every test ≥ +0.01 | **keep** |
| termT, midF line only (`TERMT=0`) | 03 04 08 16 17 21 | -0.004 ± 0.025 (19/48); 03 +0.09, others -0.04..0 | **not kept**: no gain on top of the merge at TL 8.8 |

termT was applied under the OLD mid gate only, so even with the wider gate the cost schedule could not switch on for
05 09 12 18 22 25 (termT found test 18 loses 0.24 with it).

**v5 against sol_g4 at TL 8.8 on all of proxy v2.1** (100 files, seed 93): **+0.168 ± 0.039** (61/100 wins, 0 invalid).
- loose n ≥ 350: +0.570 ± 0.120 (10 +1.45, 23 +1.09, 06 +0.41, 15 +0.37, 14 +0.13, 02 -0.03)
- mid under the old gate: +0.104 ± 0.040
- the newly gated mid tests: +0.067 ± 0.032
- rev: -0.005 ± 0.020
- the scan-only tests (01 11 19 13): -0.059 ± 0.043

A direct scan on/off check on those scan-only files at TL 8.8 on v2.1 gives -0.021 ± 0.025 (32 pairs). With the v2
results (+0.021 at N < 350, +0.010 on the true test-13 model), scan is neutral where it acts alone. Its gain is on the
loose n ≥ 350 tests next to loo, so no change was made.

**bb1 was left out because of size.** With bb1 the compacted file is 64,949 bytes before loo was added, and 65,754 bytes
with loo (spd base). Removing newlines could make it fit, but it would leave no room for later winners. bb1 is inert on all current
tests (insurance for budget-cliff siblings), so it is the right one to drop. `merge.py --feats px13,rev,mid,loo,bb1` still
builds it.

### TL = 8.8: every piece re-measured at judge-equivalent time

The judge is about 1.9× faster than these containers (bb2 timecal: fit 1.91, CI 1.57-2.39), so judge 4.6 s ≈ local TL 8.8.

Method:
- Concurrent pairs at `TL=8.8` on proxy v2.
- Each piece is switched off by its own env knob in the same v3 readable binary (A), against that binary as is (B), on the
  files where the piece acts. Positive means the piece helps.
- spd2 is compared as sol_g4 against spd2 alone.
- The true test-13 model is pxb's `gen4.py OUT 500 526 0.8 0.613 0.70 S=corr:0.97`, seeds 1-8 (`inst13c/`, not committed).

| piece (knob) | files | at 4.6 s (earlier, v2) | **at TL 8.8** | decision |
|---|---|---|---|---|
| spd2 (sol_g4 → spd2) | all 25 tests × 2 | -0.016 ± 0.026 (none class) | **+0.037 ± 0.024** (26/50) | keep |
| mid (`MIDF=0`) | 03 04 08 16 17 21 × 4, seeds 81-82 and 85-86 | +0.142 ± 0.040 | +0.031 ± 0.026 and +0.069 ± 0.032; **pooled +0.050 ± 0.021** (96 pairs); 03 +0.22 / +0.43, rest ≈ 0 | keep: all of its parts hold (next rows) |
| · mid's A0 0.07 (A0 0.03) | same, seeds 85-86 | | **+0.053 ± 0.021** (33/48) | keep; A0 0.05 vs 0.07: +0.006 ± 0.019, no change |
| · mid's move mix: no skip, no Metropolis (`MMV=0`) | same | | **+0.043 ± 0.021** (30/48) | keep |
| · mid's bonus to 0.94 (0.87) | same | | +0.004 ± 0.020 | neutral, kept |
| loo (`LAMG=0`) | 02 06 10 14 15 23 × 4, 2 seeds | +0.104 ± 0.050 | **+0.170 ± 0.036** (35/48); 06 +0.25, 10 +0.28, 23 +0.38 | keep |
| scan (`SCANDEF=0`) | loose 01 02 06 10 11 13 14 15 19 23 × 4, 2 seeds | +0.164 ± 0.037 (n ≥ 350) | **+0.053 ± 0.022** (49/80); n ≥ 350 +0.079 ± 0.034, N < 350 +0.021, true t13 +0.010 ± 0.018 | keep |
| sparse (`SPARSE=0`) | 10 23 × 4, 4 seeds | +0.221 ± 0.056 | **+0.208 ± 0.061** (25/32) | keep |
| xfer, phase 0 forced (`XFIX=0`, both `BADSTART=1`) | 04 09 17 22 × 2, 2 seeds | +0.379 ± 0.045 | **+0.554 ± 0.085** (16/16) | keep |
| rev (`FQ=0 PBX=0`) | 07 20 24 × 4, seeds 81-84 | +0.003 ± 0.014 | -0.018 ± 0.016 and +0.013 ± 0.020 (two seed pairs); FQ alone +0.001, PBX alone -0.005 | neutral, kept as the robustness fix it is |
| gls (`GQD=0`) | 12 constrained tests × 4, 2 seeds | +0.035 ± 0.017 | **+0.001 ± 0.018** (46/96); mid -0.013, none +0.016 | **dropped**: the gain vanishes |
| px13 | true test-13 model, 8 instances | +0.126 ± 0.030 (old additive p13) | does not fire (dcb = 0 on 8/8) | **dropped**: inert on the true model, 971 bytes |

**Overall at TL 8.8** (concurrent pairs, proxy v2, 100 files):
- v3 against sol_g4: **+0.173 ± 0.035** (71/100 wins, 0 invalid). By class: mid +0.090, loo+scan+sparse +0.508 (10
  +1.19, 23 +1.01), scan-only +0.124, rev +0.027, none +0.017.
- v4 against sol_g4 (seed 82): **+0.161 ± 0.033** (69/100 wins, 0 invalid). By class: mid +0.099 ± 0.049,
  loo+scan+sparse +0.520 ± 0.093 (23/24; 10 +0.79, 23 +1.16), none +0.044 ± 0.021, rev +0.001, scan-only +0.014. On the
  true test-13 model (8 instances): +0.018 ± 0.034. Within noise of v3's number on another seed. gls was ≈ 0 at 8.8,
  and px13 only acts on the old additive p13.
- On the judge, v1 scored 907.978 against sol_g4's 3-run mean of 906.4, i.e. +0.17%: close to these numbers.

**px13 trade-off.**
- It costs nothing on the judge if the probes are right (it never fires there).
- If some judge test did have additive S/R structure, px13 would gain about +0.15% on it: on the old additive p13 it gave
  +0.17 at TL 8.8 in v3.
- v4 follows the rule and leaves it out, which saves 971 bytes. `merge.py --feats px13,rev,mid,loo,scanlite,xfer,sparselite`
  puts it back.

Nothing reverses at TL 8.8.
- **Smaller:** mid as a whole, gls (to zero) and scan.
- **Larger:** loo and xfer.

mid's whole-piece number is lower than the sum of its parts. Checked: this is not scan switching on when mid is off, since
scan stays off on all 24 v2 mid files with `MIDF=0`. The gap (about 1.6 se) is noise or parts that do not add up. Each
of mid's parts, taken out of v3 alone, still pays. Rerun as a whole on the parts' seeds (85-86), mid is +0.069 ± 0.032
(03 +0.43). Pooled with the first run, **mid at TL 8.8 is +0.050 ± 0.021 over 96 pairs (2.4 se)**. Test 3 carries it,
as it does at 4.6 s; the other mid tests are about 0.

### Paired benchmarks against sol_g4

Method: A and B run at the same time on neighbouring cores, on the same file with the same seed (`pair.sh`, method from
fleet/loo). Solver seeds 31-34 were never used before. Values are % in log score, mean ± se.

| set | pairs | all | mid | loo+scan | px13+scan | scan only (loose N<350) | rev (N<200) | nothing gated (spd2 only) |
|---|---|---|---|---|---|---|---|---|
| old proxies (50 + 8 pinned mid), 4 seeds | 232 | **+0.222 ± 0.024** (166 wins) | +0.242 ± 0.034 | +0.519 ± 0.066 | n/a | +0.054 ± 0.042 | -0.018 ± 0.018 | +0.044 ± 0.027 |
| proxy v2 (100 files), 2 seeds | 200 | **+0.144 ± 0.022** (125 wins) | +0.173 ± 0.044 | +0.382 ± 0.058 | +0.136 ± 0.029 | +0.075 ± 0.027 | -0.000 ± 0.024 | -0.016 ± 0.026 |

Zero invalid outputs in every run (about 1,100 pairs including the earlier spd-based build: +0.148 ± 0.028 over 176 pairs).

**Per piece.** Each piece was isolated by benchmarking against a build without it; the gated pieces act on disjoint
instance classes.

| piece | old proxies | proxy v2 | verdict |
|---|---|---|---|
| mid (vs spd2 alone) | +0.210 ± 0.045 | +0.142 ± 0.040 (test 3 +0.44) | keep |
| loo (on top of scan) | +0.248 ± 0.095 | +0.104 ± 0.050 | keep (smaller on v2, as expected for a cost-related gain, still positive) |
| loo+scan together (vs spd2) | +0.223 ± 0.063 | +0.306 ± 0.052 | keep |
| scan with loo present (loose n ≥ 350: merge without scan → merge, seeds 51-54) | +0.076 ± 0.034 (112 pairs) | **+0.164 ± 0.037** (96 pairs, 66 wins) | keep: proxy v2 supports it at 4.4 se |
| scan alone on loose N<350 (dedicated, 6 seeds) | +0.004 ± 0.032 | -0.001 ± 0.020 | neutral there; its gain is on n ≥ 350, where loo also fires |
| xfer, phase 0 forced (`BADSTART=1` on both sides, A = `XFIX=0`; v2, seeds 61-62) | n/a | **+0.379 ± 0.045** on the 4 tests that enter phase 0 (04 +0.33, 09 +0.26, 17 +0.64, 22 +0.29; 29/32 wins); +0.009 ± 0.035 on the 4 that stay feasible | keep: zero cost where it does not fire (identical outputs on all 335 local files) |
| sparse on top of v2 (p10/p23, 4 instances each, seeds 71-78; v2 → v3) | -0.006 ± 0.076 (64 pairs, 33 wins) | **+0.221 ± 0.056** (64 pairs, 46 wins; p10 +0.12, p23 +0.32) | keep: 3.9 se on the judge-calibrated set. Null on the v1 instances, where its author measured +0.17..0.46 on top of g4; not investigated |
| gls on top of v2 (all 136 constrained n ≥ 200 files, seeds 71-72; v2 → v3) | +0.033 ± 0.015 (176 pairs) | +0.035 ± 0.017 (96 pairs) | keep: **+0.034 ± 0.012 over 272 pairs (2.8 se)**, 152 wins; none class +0.056 ± 0.019, mid +0.018 ± 0.014 (mid already takes part of it); 12 of 14 test groups positive, 04 -0.02 and 17 -0.03 |
| px13 (+scan) on test-13 shape | n/a (no old proxy) | +0.126 ± 0.030 (7/8) | keep |
| rev (dedicated, p07/p24, 8 seeds) | -0.013 ± 0.021 | +0.003 ± 0.014 | neutral. It is a robustness fix (1152/1152 optimal on rev's exact checker vs 1147 for g4), not a score gain. Kept |
| spd2 base (classes where nothing is gated, vs g4) | +0.044 ± 0.027 | -0.016 ± 0.026 | throughput only, same decisions; keep |

**No piece turns negative on proxy v2, so nothing was dropped on that criterion.** The only piece left out is bb1, for
size. On scan: another worker's v2 A/B of sol_scan alone against sol_g4 was not significant (+0.069 ± 0.045). Measured where
it acts in the merge (loose n ≥ 350, with loo present, removing only scan), it is +0.164 ± 0.037 on v2 and
+0.076 ± 0.034 on the old proxies (+0.117 ± 0.025 over all 208 pairs). So it stays.

xfer inside the merge also covers mid tests: v2 04 and 17 are mid-family and enter phase 0 under `BADSTART`, so
mid's longer bonus window (to 0.94) runs with xfer's late arming there. They gain the most (+0.33, +0.64).

sparse and gls, compared with their authors' numbers against g4 / sol_loo, are smaller on top of the merge:
- sparse: v2 +0.22 vs +0.2..0.56. On the old v1 instances it is null.
- gls: +0.034 vs +0.06..0.07.

A likely reason, not tested separately: the pieces that already act on the same tests overlap with them (loo+scan on
10/23, mid on the mid tests). Neither turns negative on proxy v2.

Rough judge expectation if the proxies carry over: about +0.15..0.2% over sol_g4 overall, i.e. +1.3..1.8 points on the
25-test set. The largest gains are on the loose tests with sparse S (10, 23), test 3 and the other mid tests.

Averaged over the 25 tests, v3 adds about +0.03% to v2: sparse +0.22 on 2 tests, gls +0.034 on about 12. On proxy v2
that puts it near +0.18% over sol_g4.

## How the merge is built (scripted, repeatable)

`python3 fleet/merge/merge.py` writes two files:
- `sol_merge_full.cpp`: readable, with every env knob and the VERB diagnostics.
- `sol_merge.cpp`: compacted, the submission.

The default pieces (v5) are `rev,mid,loo,scanlite,xfer,sparselite,midgate,gap60` on sol_spd2.
- `midgate` and `termt` are one-line rules (`RULES` in merge.py).
- gap60 is ported from its diff against merge v1 (`BASEOF`).
- `--feats rev,mid,loo,scanlite,xfer,sparselite` rebuilds v4, and `--feats px13,rev,mid,loo,scanlite,xfer,sparselite,gls`
  rebuilds v3.

The steps:
1. **Pinned sources.** Each feature file is copied from its pinned commit into `fleet/merge/src/` (git-ignored). The
   commits are in `PIN` in merge.py.
2. **Porting.** `port.py G4 FEATURE TARGET OUT` turns each feature's line diff against sol_g4 into string replacements
   and applies them to the current target, starting from sol_spd2. Each replacement carries enough unchanged g4 context to
   match exactly once, and is asserted to. If another feature changed the lines on one side, it anchors on the other
   side. All features were written against sol_g4, so this works for any later g4-based winner.
3. **Seam fixes.** These are rewrites with assertions:
   - **Precedence-position slots.** sol_spd keeps per-agent precedence-position slots (`PPs`) that are valid only if
     every position change goes through `setPos(v,x)`. rev's block exchange wrote `pos[v]=x` directly. That leaves stale
     slots, and the precedence kernel would then work with wrong positions, which can produce invalid orders. All raw
     `pos[]=` stores are rewritten to `setPos`, and the script asserts that none remain outside `setPos` itself.
   - **Float prefix sums.** sol_spd keeps `POf/PPf` next to `POd/PPd` for its float prefilter. rev's exact-wall reset
     (and bb1's phase-0 rescue) refreshed only the double copies. Every such refresh now updates both, and the script
     asserts that every `POd/PPd` store has its float twin.
   - **Disjoint gates.** mid's gate allowed up to 65% full windows and loo's needs at least 60%, so for 60-65% both could
     fire. mid now requires < 60%; its judge tests have 25% and 50%.
   - **scan vs mid.** Both switch skip moves off. scan's loose defaults could in principle also fire on a mid-family
     instance with weak precedence (mixed is true when ≤ 50% of the tightened windows are narrow). scan now requires
     `!midF`, so only tested combinations run. No judge test or proxy is affected.
   - **scan as a parameter-only port.** sol_scan's kernel changes (pz masks, multi-length scans) are off at its default
     settings. Only its three loose defaults were ported (`mkscanlite.py`). On all 27 proxy files at 1M iterations this
     is output-identical to sol_scan.
   - **xfer needed no seam fix.** Its four hunks port unchanged: the `XFIX` switch, the `BADSTART` test start, the arming at
     phase-0 end, and the refresh skip. Setting `gS=1` late is safe in the merge for these reasons:
     - the bonus arrays (`gn`, `cand`, `gw`, `ema`), `lastEma` and `gE2` are set unconditionally before the loop, and
       phase 0 does not touch them;
     - mid only moves the bonus window's end (0.94 instead of 0.87);
     - rev's N < 200 never arms (n ≥ 200 in both places);
     - the `double gS` in px13's double-centring block is a different, inner-scope variable.

     `BADSTART` rebuilds through `rebuildAll()`, which uses `setPos`, before the first `POd/POf` initialisation.
   - **sparse as a parameter-only port** (`mksparselite.py`). The detector and `GB=0.45*base` sit on lines no other
     piece touches; sol_sparse's `QGF` floor is off by default and was not ported. It is output-identical to sol_sparse
     on the sparse files.
   - **sparse vs mid, and gls vs sparse.** All three change the bonus: mid its window, sparse its strength, gls its
     per-edge weight. Sparse instances are loose in practice (80% full windows), so neither mid (< 60%) nor gls (< 60%)
     fires there. They are now disjoint by construction: sparse requires `!midF`, and gls requires `!sparseS`.
     - gls+scan and gls+px13 act through different mechanisms (move parameters, temperature scale). No local file has
       both, and they were not made disjoint.
     - gls never acts below n = 200, because the bonus is off there.
   - **gls is written against sol_loo**: it uses loo's `fullW`. merge.py ports it from the sol_loo diff (`BASEOF`) and
     asserts that loo comes first.
   - The readable build prints one `GATES` line under `VERB` (mid, loo, scan, sparse, gls, px13). The per-file checks
     use it to choose the reference build; compaction drops it.
4. **Compaction.** `compact.py` removes comments, every env knob except `TL`/`SEED`/`MAXIT`, the VERB diagnostics and
   indentation. Test switches written as blocks (`if(getenv("K")){...}`, xfer's `BADSTART`) are dropped with their block.
   Default behaviour is unchanged: outputs are identical to the full build at a fixed MAXIT (see (a)).

To add a later winner `sol_X.cpp` (g4-based, or based on another piece via `BASEOF`):
1. Add it to `PIN` and to the default feature list in merge.py, and rerun.
2. Add its gate flag to the `GATES` line and a class to `verify_v3.sh` (or `verify_a.sh`): the files where X acts, compared
   with `merge.py --feats <the pieces acting there> --name ref_...`.
3. Rerun `pair.sh` / `cmpp.py` / `split_ov.py` (new build against the previous one, where X acts) and `gates.sh`.

If the winner changes shared per-move state the way spd did, extend the seam rules.

## Verification

**(a) Equality at a fixed MAXIT** (`verify_a.sh`). The spd-based build was run at 0.3M iterations seed 3 and 2M iterations
seeds 11 and 5; the final spd2-based build at 1M iterations seed 7, over 82 files including proxy v2. The merged build was
compared, per instance class, with the build that has only the firing pieces on the same base:

| class | files | merge vs reference | compacted vs readable |
|---|---|---|---|
| mid proxies (p03 p04 p08 p16 p17 p21 + pinned p03q p16q) | 8 | 0 differences | 0 |
| test-13 stand-ins (px13's gen13 families A, R) | 4 | 0 | 0 |
| loose n ≥ 350 (p02 p06 p10 p13 p14 p15 p23) | 9 | 0 | 0 |
| N < 200 (p07 p20 p24, small, tight, pinned, samples) | 28 | 0 | 0 |
| none fires (other proxies, main/tight/pinned n ≥ 400) | 17-24 | 0 (merge = sol_spd / sol_spd2) | 0 |
| final build: scan only (loose N<350), loo+scan, px13+scan (incl. v2 p13) | 6 / 14 / 6 | 0 | 0 |

Each spd-based single-feature build was also compared with its g4-based original, and spd2 with spd and g4. They are identical, with one
exception: px13 on R_s1 at 2M iterations, seed 5. That exception disappears with `SKIPRATE=0`, so it is sol_spd's
documented rounding-level skip-stretch change (about 3% of fixed-MAXIT runs diverge), not a porting error.

**xfer** (`verify_x.sh`, `verify_x2.sh`, 1M iterations, seed 9):
- **Unforced runs.** Merge v2 against v1 (the same merge without xfer) on all 335 local files: 0 differences. The files are
  old proxies with mid seeds, proxy v2, pinned mid, tight, pinned, small, the test-13 stand-ins and the samples. Compacted
  against readable: 0 differences.
- **Phase 0 forced** (`BADSTART=1`). The comparisons are merge against spd2+xfer (none class: v2 05 09 12 18 22 25, old
  09 22) and merge against spd2+mid+xfer (mid class: 04, 17). 44 files were run and 28 entered phase 0.
  - Phase 0's temperature cycle runs on wall-clock time even at a fixed MAXIT, so these runs are not repeatable. With
    plain builds run 4 at a time, 14 files differed between builds. Rerun one at a time, the first of them (old p09_s3)
    matched.
  - `mkdet.py` makes test-only builds where that cycle counts iterations, with the same patch in every build compared.
    With those builds: repeat runs 0 differences, merge against the firing-piece reference 0 differences, spd2+xfer against
    the g4-based sol_xfer 0 differences (32 files).
- **Seam checker** on the merge with `BADSTART=1` (v2 04 09 17 22, 2 instances each, full time): 0 mismatches in
  156,296 checks.

**v2 against the per-class references:** `verify_a.sh` at 1M iterations, seed 7, rerun on the final file. Every class
(scan 6, px13+scan 6, mid 14, loo+scan 14, rev 22, none 18 files) has 0 differences against its firing-piece reference,
and compacted against readable is also 0. All port checks (scan, rev, mid, loo, px13, spd2 vs spd vs g4) are 0 as well.

**v3** (`verify_v3.sh`, 1M iterations, seed 11). Every local file (391: old proxies, v2, pinned mid, main, tight, pinned,
small, the test-13 stand-ins, samples) was compared with the build that has only the pieces acting on it. The `GATES`
line chooses that build.

| files | reference | differ | compacted vs readable |
|---|---|---|---|
| 184 with n < 200, or with neither sparse nor gls | v2 | 0 | 0 |
| 16 sparse (p10, p23, old and v2) | spd2+loo+scan+sparse | 0 | 0 |
| 80 mid+gls | spd2+mid+loo+gls | 0 | 0 |
| 111 gls only | spd2+loo+gls | 0 | 0 |

Port checks:
- spd2+sparse against sol_sparse: 0 of 16 differ.
- The g4-based parameter-only sparse against sol_sparse: 0 differ.
- spd2+loo+gls against sol_gls: 2 of 155 differ (tight t8_n200, t8_n500). With `SKIPRATE=0` both are identical, and on
  t8_n200 spd2 already differs from g4 without gls. So these are sol_spd's documented skip-stretch rounding, not porting
  errors.

Seam checker on v3: 16 runs (sparse, gls, mid, pinned mid, tight, pinned, and `BADSTART` on 04/09/17/22), 0
mismatches in about 340k checks.

**v4** (`verify_v4.sh`, 1M iterations, seed 13). v4 only removes two pieces, so it must equal the v3 readable build with
those two pieces switched off by their knobs (`GQD=0 DCB=0`). Checked on every local file (399: old proxies, v2, pinned
mid, main, tight, pinned, small, the gen13 stand-ins, the 8 true test-13 instances, samples): 0 differences. The
compacted v4 also equals the readable v4 on all of them.

**v6** (`verify_v6q.sh`, `verify_v6.sh`, 1M iterations, seeds 19 and 23):
- On 20 sparse files (p10/p23 of v2, v2.1 and old), the baked set equals tune's mkknob5 build of v5 with tune's env: whole,
  bonus-only (`TLSR=0` vs `GBS=0.551134`) and rest-only (`TLSB=0` vs the rest with `GBS=0.321994`).
- With both switches off, v6 equals v5 on all 507 local files; compacted equals readable.
- v6 as is differs from v5 on 32 files, all with sparseS = 1.

**v5** (`verify_v5.sh`, 1M iterations, seed 17):
- The v5 readable build with `GAP60=0 MIDW=0` equals v4 on every local file: 499, now including proxy v2.1. 0
  differences.
- Compacted v5 equals readable v5 on all of them.
- The new pieces change the output on 156 files.
- gap60 port check: spd2 + v1's pieces + gap60 against sol_gap60 on 31 loose files, 0 differences.

**(d) Seams, checked at run time.** `mkdbg.py` builds a test binary that checks, every 1024 iterations:
- POd/PPd/POf/PPf against PO/PP;
- pos against p;
- sl/sr/pl;
- every precedence slot against pos of its agent;
- the exact cost.

About 200k checks ran across all feature classes, including tight-budget N < 200 runs where rev's reset fires: 0
mismatches. The same checker on the merge *without* the setPos fix finds 27 mismatches on p07, so the fix is required
and the checker works.

Code read of every seam:
- the order of the gates before window tightening;
- the midF overrides on variables that exist in spd;
- rev's block exchange: bounds, sentinels, precedence checks, and the state update through `setPos` and `syncFast`, which
  in spd also refreshes the float sums;
- px13's arrays, which are MAXN-sized; n = 1 exits earlier;
- loo's `invB` factor, which only applies while μ = 1, with integer budget checks unchanged.
- v3:
  - gls's duals `apU/apV[MAXN]` are written for i ≤ n ≤ 500 < MAXN = 502.
  - `apOK` is set only after the Hungarian loop has finished; if the assignment did not run or ran out of time, the top-8
    fallback is used.
  - The bonus `b` gls writes into V is ≤ GB·gw, so spd's `vMaxAbs` bound, which adds GB, still holds; the same goes for
    sparse's larger GB.
  - `computeDef` runs once, at the first bonus refresh, O(n²).
  - The sparse detector reads W only, with no RNG.

No issues remain.

**(c) Gates on sol_merge.cpp v7** (`gates.sh`):
- Size 61,606 bytes.
- tight / pinned / small: zero_or_invalid = 0 (348.82 / 743.87 / 1662.51). With the gates forced on the readable build
  (`MIDF=1 LAMG=1 SPARSE=1`; `SPARSE=1` also forces c6b), also 0 invalid.
- Samples 14.2551175793. Stress, plain, forced and `BADSTART=1`: 0 bad in every run.
- CPU 4.555-4.579 s user + 0.024-0.047 s sys (about 4.60 s). Peak RSS 15.1-16.1 MB.
- MinGW g++ 13 compiles and links; `chkw.sh` 0 aligned ymm stack moves (113 unaligned). Only `TL`, `SEED` and `MAXIT` are
  read from the environment.
- Seam checker on v7, 8 sparse files: 0 mismatches in about 148k checks.

**Gates on v6** (`gates.sh`):
- Size 61,632 bytes.
- tight / pinned / small: zero_or_invalid = 0 (348.83 / 743.66 / 1662.22). With the gates forced on the readable build
  (`MIDF=1 LAMG=1 SPARSE=1`; `SPARSE=1` also forces tune's sparse set), also 0 invalid.
- Samples 14.2551175793. Stress, plain, forced and `BADSTART=1`: 0 bad in every run.
- CPU 4.567-4.583 s user + 0.020-0.036 s sys (about 4.60 s). Peak RSS 15.1-16.0 MB.
- MinGW g++ 13 compiles and links; `chkw.sh` 0 aligned ymm stack moves (117 unaligned). Only `TL`, `SEED` and `MAXIT` are
  read from the environment.
- Seam checker on v6, 8 sparse files (v2.1 s1/s6/s7, v2, old): 0 mismatches in about 147k checks.

**Gates on v5** (`gates.sh`):
- Size 61,129 bytes.
- tight / pinned / small: zero_or_invalid = 0 (348.84 / 743.53 / 1662.40). With the gates forced on the readable build
  (`MIDF=1 LAMG=1 SPARSE=1`; `LAMG=1` also forces gap60), also 0 invalid.
- Samples: 14.0714859355 + 0.1836316438 = 14.2551175793.
- Stress, plain, forced and `BADSTART=1`: 0 bad in every run.
- CPU 4.563-4.576 s user + 0.028-0.040 s sys (about 4.60 s in total). Peak RSS 15.0-15.8 MB; gap60's 0.5 MB count table
  is touched only on loose instances.
- MinGW g++ 13 compiles and links. `chkw.sh`: 0 aligned ymm stack moves (119 unaligned).
- Only `TL`, `SEED` and `MAXIT` are read from the environment.
- Seam checker on v5: 8 runs on v2.1 (gap60 + sparse on 10/23; gap60 on 06/15; widened mid on 05/09/12/18): 0
  mismatches in about 157k checks.
- On v2.1, v2, tight and pinned, no file has the widened mid gate firing below n = 200, so rev and mid still never act
  together.

**Gates on v4** (`gates.sh`, the later steps rerun with `gates_rest.sh` after a worker restart):
- Size 60,594 bytes.
- tight / pinned / small: zero_or_invalid = 0 (348.79 / 743.60 / 1662.42). With every gate forced on the readable build
  (`MIDF=1 LAMG=1 SPARSE=1`; v4 has no `DCTH`/`GQD`), also 0 invalid.
- Samples: 14.0714859355 + 0.1836316438 = 14.2551175793.
- Stress: 600 × n ≤ 14 at TL 0.03 and 200 × n ≤ 130 at TL 0.15 give 0 bad, with and without the forced gates.
- Stress with `BADSTART=1`: 80 × n ≤ 500 at TL 0.3 and 200 × n ≤ 130 at TL 0.15 give 0 bad, as does sol_xfer.
- CPU 4.544-4.591 s user + 0.012-0.059 s sys (about 4.60 s in total) on p03q, p06, p13, p25 and a test-13 stand-in.
  Peak RSS 15.0-15.5 MB.
- MinGW g++ 13 `-O2 -std=c++20` compiles and links (PE32+). `chkw.sh`: 0 aligned ymm stack moves (117 unaligned).
- Only `TL`, `SEED` and `MAXIT` are read from the environment.

**Gates on v3** (`gates.sh`; v1's and v2's numbers were the same within noise):
- Size 62,834 bytes.
- tight / pinned / small: zero_or_invalid = 0 (348.79 / 743.44 / 1662.39). With every gate forced on the readable build
  (`MIDF=1 LAMG=1 DCTH=10 SPARSE=1 GQD=0.5`), also 0 invalid.
- Samples: 14.0714859355 + 0.1836316438 = 14.2551175793.
- Stress (`fleet/mid/stressb.sh`): 600 × n ≤ 14 at TL 0.03 and 200 × n ≤ 130 at TL 0.15 give 0 bad, with and without the
  forced gates.
- Stress with phase 0 forced (`BADSTART=1`): 80 × n ≤ 500 at TL 0.3 and 200 × n ≤ 130 at TL 0.15 give 0 bad, as does
  sol_xfer on the same instances.
- CPU 4.555-4.580 s user + 0.024-0.048 s sys (about 4.60 s in total) on N=500 files (p03q, p06, p13, p25, a test-13
  stand-in). Peak RSS 15.0-15.6 MB.
- `x86_64-w64-mingw32-g++ -O2 -std=c++20` (GCC 13-posix) compiles and links (PE32+). `chkw.sh` (from fleet/spd): 0 aligned
  ymm stack moves; all 122 ymm stack moves are unaligned (vmovups), which is safe under the Windows ABI.
- Only `TL`, `SEED` and `MAXIT` are read from the environment.

## Files

`fleet/merge/`:
- `merge.py`, `port.py`, `compact.py`: the build.
- `verify_a.sh`: fixed-MAXIT equality.
- `verify_x.sh`, `verify_x2.sh`, `mkdet.py`: xfer checks; `mkdet.py` makes test builds where phase 0 is repeatable.
- `verify_v3.sh`: per-file checks of v3 (reference chosen from the `GATES` line, `runs/gates_class.txt`).
- `mkscanlite.py`, `mksparselite.py`: parameter-only versions of sol_scan and sol_sparse.
- `bench_v3.sh`, `bench_v3b.sh`: v2 against v3 where sparse and gls act.
- `bench_t88.sh`, `bench_t88m.sh`, `bench_t88m2.sh`, `bench_t88r.sh`, `bench_t88v4.sh`: the TL = 8.8 runs (per piece,
  mid's and rev's parts, v4 against sol_g4).
- `verify_v4.sh`: v4 against v3 with `GQD=0 DCB=0`. `gates_rest.sh` holds the later gate steps, for rerunning after an
  interruption.
- `tools/gen4.py` (from fleet/pxb): the true test-13 model (`S=corr:0.97`).
- `pv21/` (from claude/fleet-bb2 3b00717): the proxy v2.1 generator (`mk.sh`, `gen5.py`, `gen13.py`, `specs_v21.txt`).
- `bench_v5.sh`, `verify_v5.sh`: the v5 candidates at TL 8.8 on v2.1, and the v5 identity and port checks.
- `bench_v6.sh`, `bench_v6b.sh`, `verify_v6q.sh`, `verify_v6.sh`: tune's sparse set (whole and halves, confirmation on fresh
  instances) and the v6 checks. tune's `mkknob5.py` is copied into `src/` (not committed) for the identity reference.
- `bench_t50.sh`: the TL 5.0 re-decision. `bench_v7.sh`, `verify_v7.sh`: c6b against v6 and v5, and the v7 checks.
- `mkdbg.py`: seam checker.
- `pair.sh`, `cmpp.py`, `split_ov.py`: simultaneous paired benchmark, method from fleet/loo.
- `bench_s3.sh` (scan with loo present), `bench_x.sh` (xfer with phase 0 forced), plus the earlier `bench_*.sh`.
  Numbers are in `BENCH_NOTES.md`.
- `gates.sh`: validity.
- `chkw.sh`: from fleet/spd, MinGW ymm stack alignment.
- `tools/gen13.py`, `tools/mk13.sh`: from fleet/px13, for the stand-ins.

`cf2291A/sol_merge.cpp` is the submission; `cf2291A/sol_merge_full.cpp` is the same with knobs and diagnostics.
