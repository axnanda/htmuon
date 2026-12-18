# best4 test 13: why the row did not replay (investigation, 18 Dec)

Judge (paste16.txt, state 16): best4 (sol_seed_best4.cpp, md5 524c643d, r5 base) replayed 23 of 24 rows exactly. Test 13
(row 8/200/0.863162, r2 mode, banked round 8: 25.4417320666) read **25.4369291731 at 3031 ms** (DIFFERENT, -0.0048).
The same det run read 4.72 s (round 8), 4.05 s (best2) and 4.27 s (best3) on the judge, all exact.

## No code-level divergence found

Every check compares best3 (r3 base) and best4 (r5 base) running the test-13 row. Tools are in this directory; inputs come from
px13's gen13.py, pxb's gen4.py and fmt.py.

| check | inputs | result |
|---|---|---|
| finals, forced test-13 row, real guards, full length (`pair13.py`) | 57: pv3 p13 s1-s4; gen13 A/R/N x3; gen4 copula corr .97/.5 x4; 36 value-format variants | 54 hits: identical 54/54 (same maxIt, same iteration count, ended on maxIt); 3 malformed inputs (`-0.000` written by fmt.py `cancel`) no hit in both |
| same sources, MinGW 13 with the Codeforces command line, run under wine | the same 57 | 50 hits: best3 wine = best3 Linux 50/50, best4 wine = best4 Linux 50/50, best3 = best4 50/50. The 4 CRLF variants miss under Windows (text-mode stdin turns CRLF into LF, so the fingerprint changes): both files run time-based, which is expected |
| det round builds r3det vs r5det, VR 200 (`hunt.py`) | N 495-511 (gen13 A), MAXIT 1.5M SEED 13 | identical for N <= 501; differ for N >= 502. That is out of bounds (MAXN 502, `W[n*ST+j]` overruns) and the statement guarantees N <= 500; decoded "502" is the top N bucket |
| same | 44 gen4/format variants, MAXIT 1.5M SEED 13 | 44/44 |
| same | 19 variants: full windows .3-.95 (dense kernel below .65), chain/near/layer DAGs, hubs with 12-40 successors, logu costs, pins, Q=0; MAXIT 8.6M SEED 8 | 19/19 |
| same | 40 random generator settings (`random_specs.txt`), MAXIT 10M SEED 8 | 40/40 |
| uninitialised stack: `-ftrivial-auto-var-init=pattern` / `zero` builds of r3det, r5det (`autoinit_cmp.py`) | 5 inputs, MAXIT 8.6M SEED 8 | all 6 builds identical |
| ASan + UBSan builds of r3det, r5det | A_s1, MAXIT 2M | clean (valgrind cannot translate the 1,300-line main: VEX storage limit) |
| the uploaded minified files, only the key (68,10) replaced by a stand-in's fingerprint (`upl.py`) | 8 inputs, Linux g++ -O2 -std=c++20; 6 inputs, MinGW + wine | identical 8/8 and 6/6; same scores as the regenerated builds |

Static read of best4:
- Every clock read is either a guard or unused in det mode: el, ph and restarts are iteration-based, the assignment deadline is
  1e30, and S8's throttled `tnow` only feeds time-mode quantities.
- S3 is exact. W holds the parsed 3-decimal floats and is never rescaled; the correlation rescale changes only `base`. Every
  value is a multiple of 2^-33 and every sum stays below 2^20.
- S1 is exact: logtab is a float table of a monotone log, T > 0, and the NaN and -inf cases give the same boolean.
- The S10, S11 and S12 claims were checked against the code.
- The spk dense kernel is selected only below 65 % full windows; tests 6/10/15/23 share test 13's window and precedence
  structure and replayed under r5.

## What the judge numbers fit

- **The CPU guard cannot read 3.03 s.** The only other early exit in a det run is the wall guard (WGUARD 8.5 s since program
  start). It would need the wall clock to run at least 5.5 s ahead of CPU during that run (CPU starvation, VM steal or an I/O
  stall). best3 and the time-based path (`now() = max(cpu, wall - 3.75)`) have exactly the same exposure.
- **Simulated stops fit the score drop.** `cut.py` stops best4's det run at a fraction f of maxIt (17 test-13 stand-ins,
  score change against the full run):

  | f | median | mean | min |
  |---|---|---|---|
  | 0.78 | -0.014 % | -0.035 % | -0.17 % |
  | 0.85 | -0.004 % | -0.030 % | -0.17 % |

  The judge's drop was -0.019 %. A stop at ~0.8 of maxIt also matches 3.03 s against the 3.8-4.4 s a full r5 run of this test
  should read: r5/r3 on the same-structure tests is 0.91-0.99 on the judge, and this test's own full readings are 4.05-4.72 s.
- **Not proven.** A full-length run on a different trajectory (an input-specific path no stand-in exercises) would give a
  similar score. The timing argument is weak because the same run already varied 17 % on the judge.

Either way the output is a feasible best-so-far order (bestP passes the budget and evaluateOrder checks; the judge said OK).
It can be a different valid output, never an invalid one. Nothing found affects sol_final_r5's time-based path: its kernels are
the same code, trajectory-identical at fixed MAXIT.

## Discriminating upload: sol_seed_best4d.cpp (diagnostic, not a final)

best4 plus an exit-reason memory tell that runs after the output is flushed. Judge memory is about base + 16*xR + 2*round(wall - CPU s) MB:
- xR 1 = det run completed maxIt;
- xR 2 = CPU guard;
- xR 3 = wall guard;
- xR 4 = guard in phase 0;
- xR 0 = no table hit (time-based run).

Base is 9 MB here (48 MB on test 21).

Build:
- md5 29876f8d, 53,534 B, minifier verification passed (identical assembly and executables on g++ and MinGW).
- Gates: 0 invalid in 162 runs, max CPU 4.756 s, RSS 87 MB, samples correct.
- Outputs identical to best4: forced test-13 row 3/3 on Linux and 3/3 under wine; unknown path 18/18 (MAXIT 300k/1.5M).
- Tell checked locally: 15.4 MB becomes 31.4 MB on a completed run; a WGUARD = 1 s build gives +48 MB.

Reading test 13:

| result | meaning |
|---|---|
| 25.4417, about 25 MB | replays; the earlier miss was a one-off |
| 25.4369, about 25 MB | completed run on another trajectory: a real input-specific divergence |
| xR = 3 | the wall guard again; it would need an explanation from the judge's wall/CPU behaviour on this test |
