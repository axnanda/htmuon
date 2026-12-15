# fleet/mid working notes

## Setup
- proxies seeds 1-4 (proxy/mk.sh), pinned variants pinst/p03q_s*, p16q_s* (gen3p.py: gen3 + 3.3% agents pinned l=r=hidden pos,
  judge tests 3 and 16 have pinned fraction 0.033 per probe5; proxies p03/p16 have ~0).
- tools: decomp.py (pts, C/B, S/e, R/e, paired), screen.sh/queue.sh/showq.sh/cmp.py (paired screens), mkinstr.py (move stats),
  inst_stats.py, solcmp.py, variant_inst.py (cost-only / no-cost variants), mkv1.py/mkv2.py (knob prototypes, default == g4 at MAXIT)

## Time headroom g4 (SEED=1), 24 mid proxies
- 60 s vs 4.6 s: +0.388% +/- 0.059 (p03 +0.85, p04 +0.34, p08 +0.15, p16 +0.15, p17 +0.62, p21 +0.22)
  decomposition: dC/B -0.0006, dS/e +0.21, dR/e -0.0021 (p03: mostly R/e -0.006)
- pinned p03q: 60 s +1.54 / +1.17 (s1/s2): much less converged than unpinned p03.

## Frontier (p03_s1): min C/B under windows+prec 0.880 (Smith 0.848), ours 0.905; no-cost max S/e 88.5 (4.6 s) / 89.0 (60 s),
   ours 88.1 -> gain side within ~1 S unit of its window-limited ceiling.

## Move statistics (g4, 4.6 s, instrumented)
- p03_s1 cycles: linHB1-3 50%, HBswap 14%, skipHB 12%, linHBlong 3%, Metropolis (block X, 3cycle, swap, reverse) 7% with ~0 accepted.
- p03q (pinned): skipHB 45% (skipRate=128 since >=2% tight), linHB(len2-3) 23%, HBswap 12%.
- scans are already restricted to the feasible range (window slack + precedence + first blocker); zero-range proposals 0.7% (p08) / 3.4% (p03q).
- 43-47% of HB proposals have no candidate within dF > -14T; the rest mostly pick "stay"; ~2% move.
- controller keeps T/base ~0.2 constant from el 0.05 to 0.87 (acceptance falls naturally with the target).
- best-so-far: p08 plateaus at el~0.5; p03/p03q still improving at 0.85.

## 300 s (65x) vs 4.6 s, g4 SEED=1
p03 +0.92/+1.03 (60 s +0.59/+0.85); p03q +2.17 (60 s +1.54); p04 +0.58; p08 +0.20 (60 s +0.18: saturated); p16 +0.15; p16q +0.50;
p17 +0.48 (60 s +0.61); p21 +0.17 (60 s +0.16: saturated).
=> tests 8, 16, 21 are converged within ~0.2% of what this annealer reaches with unlimited time; p03q (judge test 3 has 3.3% pinned)
   has by far the most headroom. Long-run gains on p03/p04/p17/p03q are mostly lower R/e (and some S/e); on p08/p21 S/e up, R/e up.

## Skip move: chosen moves that actually hop over an immovable agent (MAXIT run, SEED 1)
- p03q (pinned): hop 1056 (831 over a pinned agent, mean dist 19) vs plain 62871 (mean dist 12): 1.6% hops.
- p03: hop 117 vs plain 14585 (0.8%). Skip scans ~105 positions/proposal (scalar), candidates mostly within 24.
=> skip moves are 98% plain shifts at 2-3x the cost of the AVX2 insertion; their value is the rare hop.

## Screen q1 (mid_v1 knobs vs b0 = g4, 32 files x 2 seeds)
- A1=0.002 +0.006 +/- 0.026; A1=0.001 -0.115 +/- 0.033 (colder end hurts)
- A1=0.006: +0.062 +/- 0.030 (s1-2), +0.029 +/- 0.024 (s3-4) -> weak; A1=0.008 +0.007; A1=0.002 +0.006.
- A0=0.02 -0.177 +/- 0.029; A0=0.05 +0.089 +/- 0.024 (p03q +0.33); A0=0.07 +0.085 +/- 0.030 (p03q +0.28); A0=0.10 +0.070 +/- 0.029 (p03q +0.40)
  -> the hotter early phase is the lever: with A0=0.07 T/base starts at 0.26 and cools to 0.20 by el=0.5 instead of a flat 0.20.
- remaining knobs re-based on A0=0.07 (q13.txt, base = a0_07).

## Screen q13/q14 (on top of A0=0.07 unless noted; 32 files x seeds 1-2; vs a0_07)
- A0=0.07 + A1=0.008 -0.061 +/- 0.017; GBM 0.45 -0.039; GBM 0.2 -0.045; ETH 0.3 +0.014; FU 0.20 -0.031
- skip rate 64 +0.014; skip cap 48 +0.016; segment swap 6% +0.011, 12% -0.044 (dropped)
- no Metropolis (PHB 82 PHS 18) +0.053 +/- 0.021; FU 0.06 (bonus to 0.94) +0.047 +/- 0.018; skip rate 0 +0.078 +/- 0.028 (p03q +0.32)
- combos vs g4 (b0): c1 = A0 .07 + nomet + skip0: +0.184 +/- 0.037; c2 = c1 + FU .06: +0.194 +/- 0.036 (51/64);
  c3 = A0 .07 + skip0 + FU .06: +0.189 +/- 0.034 (53/64). Pinned p03q +0.67..0.79.
- seeds 3-4 vs g4: a0_07 +0.043 +/- 0.026; +skip0 +0.135 +/- 0.024; +nomet +0.065; +fu06 +0.049; c2 +0.130 +/- 0.029; c1 +0.138 +/- 0.029
- pooled seeds 1-4 (128 pairs) vs g4: a0_07 +0.064 +/- 0.020; c2 +0.162 +/- 0.023 (98/128); c1 +0.161 +/- 0.024 (91/128)
  components on top of A0=0.07 (pooled): skip0 ~+0.085, nomet ~+0.037, fu06 ~+0.027 (weak). Candidate = c2 (sol_mid_c2).

## Fresh-seed confirmation (instance seeds 5-8, never used for selection; solver seeds 11-13), sol_mid (c2) vs sol_g4
+0.139% +/- 0.025 (96 pairs, 70 wins); per seed +0.179 / +0.103 / +0.134; per family p03 +0.30, p03q +0.38, p04 +0.08,
p08 +0.07, p16 +0.03, p16q +0.09, p17 +0.11, p21 +0.06. Decomposition: dC/B -0.0001, dS/e +0.02, dR/e -0.0020 (gain is lower risk).

## Pinned-only A0 sweep (p03q+p16q x seeds 1-4, 8 solver seeds = 64 pairs), full c2 config vs g4
A0 0.07 +0.320 +/- 0.040 (p03q +0.55, p16q +0.09); 0.10 +0.281; 0.15 +0.318; 0.10 vs 0.07 -0.039 +/- 0.030; 0.15 vs 0.07 -0.002.
-> flat in 0.07..0.15: no pinned-specific A0 needed.
