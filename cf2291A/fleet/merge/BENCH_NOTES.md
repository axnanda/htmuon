# benchmark log (simultaneous pairs, pair.sh; A and B on neighbouring cores, same file, same seed)
B1 old proxies (50 + 8 pinned mid), seeds 31-34, sol_g4 -> sol_merge: ALL +0.222 +/- 0.024 (166/232); mid +0.242 +/- 0.034; loo+scan +0.519 +/- 0.066;
   scan +0.054 +/- 0.042; rev -0.018 +/- 0.018; none (spd2 only) +0.044 +/- 0.027; 0 invalid
B2 proxy v2 (100), seeds 31-32, sol_g4 -> sol_merge: ALL +0.144 +/- 0.022 (125/200); mid +0.173 +/- 0.044; loo+scan +0.382 +/- 0.058;
   px13+scan +0.136 +/- 0.029 (7/8); scan +0.075 +/- 0.027; rev -0.000 +/- 0.024; none (spd2 only) -0.016 +/- 0.026; 0 invalid
B3 old proxies, seeds 31-32, spd2 -> sol_merge: ALL +0.137 +/- 0.026; mid +0.210 +/- 0.045; loo+scan +0.223 +/- 0.063; scan +0.063 +/- 0.056;
   rev +0.010 +/- 0.017; none +0.015 +/- 0.045 (identical decisions: timing noise only)
earlier (spd base, before spd2/scan), seeds 21-23, sol_g4 -> merge: ALL +0.148 +/- 0.028 (176 pairs); mid +0.201; loo +0.267; rev +0.010; none +0.047
B4 proxy v2 (100), seeds 31-32, spd2 -> sol_merge: ALL +0.106 +/- 0.020 (116/200); mid +0.142 +/- 0.040 (p03 +0.44); loo+scan +0.306 +/- 0.052;
   px13+scan +0.126 +/- 0.030 (7/8); scan -0.050 +/- 0.046; rev -0.045 +/- 0.023; none +0.019 +/- 0.026; 0 invalid
B5 loo on top of scan (build without loo -> sol_merge), loose n>=350: ALL +0.181 +/- 0.057 (36/52); old (s1-2) +0.248 +/- 0.095 (28),
   v2 (s3-4) +0.104 +/- 0.050 (24). (v2 s1-2 were lost to the pair.sh name collision, fixed afterwards.)
R1 rev dedicated (p07, p24; old 4 files + v2 8 files x seeds 41-48), build without rev -> sol_merge: -0.002 +/- 0.012 (45/96);
   old -0.013 +/- 0.021, v2 +0.003 +/- 0.014. Neutral: rev is a robustness fix, not a score gain.
R2 scan alone on loose N<350 (p01, p11, p19), build without scan -> sol_merge: +0.001 +/- 0.017 (58/108); old +0.004 +/- 0.032,
   v2 -0.001 +/- 0.020. Neutral there; scan's gain is on N>=350 where loo also fires.
S3 scan with loo present (loose n>=350; ref_noscan = merge without scan -> sol_merge), seeds 51-54: old +0.076 +/- 0.034 (62/112),
   v2 +0.164 +/- 0.037 (66/96); all +0.117 +/- 0.025. Per test: 02 +0.03, 06 +0.05, 10 +0.25, 13 -0.11 (old only), 14 +0.07, 15 +0.04, 23 +0.36. Keep scan.
X1 xfer inside the merge, phase 0 forced (BADSTART=1 both sides; A = XFIX=0), v2 04 05 09 12 17 18 22 25 x s1-4, seeds 61-62:
   all +0.194 +/- 0.037 (46/64); tests entering phase 0 (04 09 17 22) +0.379 +/- 0.045 (29/32): 04 +0.33, 09 +0.26, 17 +0.64, 22 +0.29;
   feasible controls (05 12 18 25) +0.009 +/- 0.035. 0 invalid.
V3 sparse (v2 -> v3 on p10/p23, old + v2 x s1-4, seeds 71-78; on these files v3 = v2 + sparse): v2 +0.221 +/- 0.056 (46/64;
   p10 +0.121 +/- 0.072, p23 +0.322 +/- 0.084); old -0.006 +/- 0.076 (33/64; p10 -0.055, p23 +0.042). Keep (v2 3.9 se).
V3 gls (v2 -> v3 on the 136 constrained n>=200 files: old 03 04 05 08 09 12 16 17 18 21 22 25 incl. mid seeds 5-8, v2 same tests,
   pinned p03q/p16q; seeds 71-72; on these files v3 = v2 + gls): all +0.034 +/- 0.012 (152/272); old +0.033 +/- 0.015, v2 +0.035 +/- 0.017;
   none class +0.056 +/- 0.019, mid +0.018 +/- 0.014; per test 03 +0.06, 03q +0.08, 04 -0.02, 05 +0.06, 08 +0.02, 09 +0.05, 12 +0.02,
   16 +0.01, 16q +0.11, 17 -0.03, 18 +0.11, 21 +0.01, 22 +0.02, 25 +0.09. Keep (2.8 se, positive on v2).
--- TL=8.8 (judge ~1.9x faster: judge 4.6 s ~ local 8.8 s). Concurrent pairs on proxy v2; A = v3 readable build with the piece's knob off, B = as is.
T88 loo (LAMG=0): +0.170 +/- 0.036 (35/48); 02 +0.02, 06 +0.25, 10 +0.28, 14 +0.04, 15 +0.06, 23 +0.38
T88 mid (MIDF=0), seeds 81-82: +0.031 +/- 0.026 (27/48); 03 +0.22, 04 +0.02, 08 -0.00, 16 +0.00, 17 -0.06, 21 +0.00
T88 mid parts (seeds 85-86, A = one part reverted in test build v3mk): A0 0.07 vs 0.03 +0.053 +/- 0.021 (33/48); move mix (MMV=0)
   +0.043 +/- 0.021 (30/48); bonus to 0.94 vs 0.87 +0.004 +/- 0.020; A0 0.07 vs 0.05 +0.006 +/- 0.019
T88 sparse (SPARSE=0), seeds 81-84: +0.208 +/- 0.061 (25/32); 10 +0.24, 23 +0.18
T88 scan (SCANDEF=0): v2 +0.053 +/- 0.022 (49/80): n>=350 with loo +0.079 +/- 0.034, N<350 +0.021 +/- 0.022, v2 p13 -0.001;
   true test-13 model (gen4 S=corr:0.97, 8 inst) +0.010 +/- 0.018 (16 pairs)
T88 spd2 (sol_g4 -> ref_spd2), all 25 tests x s1-2: +0.037 +/- 0.024 (26/50)
T88 gls (GQD=0): +0.001 +/- 0.018 (46/96); mid -0.013 +/- 0.026, none +0.016 +/- 0.024 -> dropped in v4
T88 rev (FQ=0 PBX=0): seeds 81-82 -0.018 +/- 0.016 (6/24); seeds 83-84 +0.013 +/- 0.020; FQ=0 alone +0.001 +/- 0.017; PBX=0 alone -0.005 +/- 0.010
T88 xfer (BADSTART=1, XFIX=0 vs 1): +0.554 +/- 0.085 (16/16); 04 +0.70, 09 +0.37, 17 +0.63, 22 +0.52
T88 px13: dcb=0 on 8/8 true test-13 model instances (inert) -> dropped in v4
T88 v3 vs sol_g4 (100 v2 files, seed 81): +0.173 +/- 0.035 (71/100); mid +0.090, loo+scan(+sparse) +0.508, scan +0.124, rev +0.027, none +0.017
T88 v4 vs sol_g4 (100 v2 files + 8 true test-13 instances, seed 82): v2 +0.161 +/- 0.033 (69/100); mid +0.099, loo+scan+sparse +0.520,
   none +0.044, rev +0.001, scan +0.014; true t13 (c13) +0.018 +/- 0.034 (6/8). 0 invalid.
T88 mid (MIDF=0) rerun, seeds 85-86: +0.069 +/- 0.032 (23/48); 03 +0.43, 04 -0.02, 08 +0.03, 16 -0.07, 17 +0.04, 21 +0.01; pooled with 81-82: +0.050 +/- 0.021 (96 pairs)
--- v5 candidates at TL=8.8 on proxy v2.1 (bb2 3b00717 specs_v21), knob off (A) vs on (B) in the v5 candidate readable build, 6 tests x 4 inst x seeds 91-92:
V5 gap60 (GAP60=0), sparse present: +0.070 +/- 0.052 (29/48); 02 -0.06, 06 -0.01, 10 +0.10, 14 -0.03, 15 +0.19, 23 +0.24 -> kept
V5 mid-gate widening (MIDW=0), 05 09 12 18 22 25: +0.042 +/- 0.021 (29/48); 05 +0.03, 09 +0.02, 12 +0.01, 18 +0.14, 22 +0.04, 25 +0.01 -> kept
V5 termT (TERMT=0, old mid gate only), 03 04 08 16 17 21: -0.004 +/- 0.025 (19/48); 03 +0.09, 04 -0.03, 08 -0.04, 16 -0.00, 17 -0.03, 21 -0.00 -> not kept
V5 vs sol_g4 at TL=8.8, all 100 v2.1 files, seed 93: +0.168 +/- 0.039 (61/100); loose n>=350 +0.570 +/- 0.120, mid (old gate) +0.104 +/- 0.040,
   widened mid +0.067 +/- 0.032, rev -0.005 +/- 0.020, scan-only (01 11 19 13) -0.059 +/- 0.043. 0 invalid.
V5 scan on/off (SCANDEF=0) at TL=8.8 on v2.1 01 11 19 13 x s1-4, seeds 94-95: -0.021 +/- 0.025 (15/32); 01 -0.04, 11 -0.03, 13 -0.02, 19 +0.00 (neutral)
--- v6: tune's loose-sparse set on top of v5, TL=8.8, proxy v2.1 p10/p23; A = v6 candidate with TLSB=0 TLSR=0 (== v5), B = variant
V6 whole (s1-4, seeds 101-108): +0.050 +/- 0.041 (35/64); 10 +0.07, 23 +0.03. tune's own whole run (8 inst, seeds 801-806): +0.126 +/- 0.037 (96)
V6 bonus only (GB 0.551*base): -0.075 +/- 0.046 (26/64); 10 -0.09, 23 -0.06
V6 rest only (bonus kept at v5's 0.45*unscaled base): +0.125 +/- 0.042 (43/64); 10 +0.14, 23 +0.11
V6b fresh instances s5-8, seeds 111-118: rest +0.211 +/- 0.037 (50/64; 10 +0.27, 23 +0.15); whole +0.084 +/- 0.039 (34/64)
-> rest pooled +0.168 +/- 0.028 (128 pairs) -> v6 = v5 + rest (tunelsr)
--- TL=5.0 re-decision (judge ~1.0-1.2x these containers), proxy v2.1, on top of v5, test build t5 (all candidates switchable; off == v5), seeds 121-124
T50 tune sparse set: whole +0.127 +/- 0.051 (37/64); bonus only -0.064 +/- 0.059 (30/64); rest (no bonus raise) +0.236 +/- 0.054 (45/64; 10 +0.32, 23 +0.15)
T50 gls (GQD): -0.004 +/- 0.017 (53/96) -> out.   T50 termT (old gate): +0.008 +/- 0.033 (27/48) -> out
T50 gap60: +0.074 +/- 0.040 (36/48).   T50 mid-gate widening: +0.100 +/- 0.023 (36/48).   T50 scan: +0.040 +/- 0.033 (21/40)  -> all stay
--- v7: tune's c6b sparse set (response-surface round on v5), TL=5.0, v2.1 p10/p23 s1-8
V7 c6b vs v6 (v6 -> v7), seeds 131-138: +0.085 +/- 0.032 (80/128; 10 +0.09, 23 +0.08). c6b vs v5, seeds 141-144: +0.219 +/- 0.053 (44/64)
--- gap60 on loo's clustered test-6 stand-ins (gen6, test-06 spec + R=band:0.02:0.98), TL=5.0, GAP60=0 vs on in v7
GC clc=2:0.7 rank=1 (corr(S_ij,S_ji)=0.63), 8 inst x 8 seeds: +0.012 +/- 0.024 (34/64); clc=4:0.6 (symmetry 0.46/-0.25/0.00/0.08), 4 x 8: +0.022 +/- 0.045 (21/32)
FN mid-gate widening on test 12 (v2.1 p12 s1-8 x 8 seeds, TL=5.0, MIDW=0 vs on): +0.024 +/- 0.014 (36/64)
FN final-form time constants (TL 4.75, wallSlack 3.0) vs v7 (4.6, 1.0), built-in defaults, all 100 v2.1 files x 2 seeds: -0.005 +/- 0.013 (96/200), 0 invalid
--- audit 2 protocol (q4.sh: all 4 arms concurrently per job, rotated cores, CPU-only clock bench builds), TL 4.6, v2.1, seeds 211-213
Q4 v7 - v1: +0.065 +/- 0.018 (124/234); sparse +0.499, loose n>=350 +0.060, widened mid +0.052, old-gate mid -0.003, scan-only -0.030, rev -0.030 (v1==v7 at fixed MAXIT there)
Q4 v7 - v7dup: +0.009 +/- 0.012 (234). scan on-off on scan files: +0.051 +/- 0.023 (58/102); scan-off as 2nd dup on other files +0.006 +/- 0.013
contention (2 copies on one core, p03q, TL 4.75): wallSlack 3.75 -> 4.23 s user; 4.25 -> 4.46-4.49 s; 4.5 -> 4.60-4.61 s; all valid
Q4 union move (box 7715420) on v7, TL 4.75, 200 jobs (v7, v7dup, un, undup): union - v7 +0.016 +/- 0.009 (115/200) -> not taken (< 2.5 se); loose n>=350 +0.041 +/- 0.023
sol_final (v7, TL 4.75, wallSlack 3.75): gates pass; contention 2-on-1-core 4.205/4.217 s user, valid
