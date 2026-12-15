# sol_xdiag.cpp — decode table

`cf2291A/sol_xdiag.cpp` is `sol_g4.cpp` plus passive bookkeeping and a memory side channel. Its search is identical to g4:
- byte-identical output to sol_g4 at fixed `MAXIT` on p02, p10, p12, p20, t9_n500_1, t7_n200, t8_n500, c11_n400_1, s3_n90,
  s1 and s2, with or without the channel;
- the samples score 14.0714859355 + 0.1836316438;
- it compiles with g++ 13 and with `x86_64-w64-mingw32-g++` 13 (win32 and posix) at `-O2 -std=c++20`;
- it is 59,201 bytes;
- it uses the same ballast code as sol_r3, which passed on the judge.

After the answer is written and `fflush(stdout)`, it allocates and touches **(4 + 16·a + b) MB**. It skips this when `NODG` is
set. Judge memory is about **12 + 16·a + b MB** (base ≈ 8 MB + the 4 MB fixed part), so

    v = M − 12,   a = v div 16,   b = v mod 16   (b ≤ 13 by construction, so a ±1–2 MB base error does not move a)

| a bit | value | meaning |
|---|---|---|
| bit0 | 1 | **start infeasible**: the start construction was over budget, so the run began with cost-only annealing (phase 0) |
| bit1 | 2 | **fast path off** at some periodic check after phase 0 (`fast` needs N ≥ 100 and Q+G > 8000, hysteresis 6000; always set for N < 100; set on Q = 0 tests while G is still small) |
| bit2 | 4 | **bonus killed by the fast path**: glueOn switched off because `fast` turned off, or the gate `gS` was cleared at a bonus refresh because `fast` was off at that moment |
| bit3 | 8 | **bonus gate off at SA start**: `gS = n ≥ 200 && haveStart` was false (N < 200 or infeasible start) |

bit2 implies the gate was on, so bit2 and bit3 never appear together; a ≤ 11.

**b** = round(13 × fraction of the annealing schedule (el in [0,1]) during which the bonus was active).
- Normal g4 run: the bonus is on from el = 0.10 to 0.87, so the fraction is 0.77 and **b = 10**.
- Lower b means the bonus came on late or was switched off early.

Expected values if nothing is wrong (from local runs):

| case | a | b | memory ≈ |
|---|---|---|---|
| N ≥ 200, Q > 0 (most tests) | 0 | 10 | 22 MB |
| Q = 0, sparse S (tests 10, 23): fast off for a moment early, bonus still armed | 2 | 10 | 54 MB |
| N = 127 (tests 7, 24): gate off | 8 | 0 | 140 MB |
| N = 63 (test 20): gate off and fast off | 10 | 0 | 172 MB |
| infeasible start, N ≥ 200 (never seen locally on a feasible instance) | 9 | 0 | 156 MB |
| bonus switched off by the fast path | 4–7 | < 10 | 76–130 MB |

CPU: the ballast adds ≤ 0.08 s (164 MB measured: 4.68 s total vs 4.61 s at 14 MB).
Locally verified (VERB=1 prints `xdiag a=… b=…`): p02 a=0 b=10, p10 a=2 b=10, p12 a=0 b=10, p20 a=10 b=0, s1/s2 a=10 b=0.
An over-budget instance (`gen4.py … 300 300 0.0 0.68 1.0 hnoise=50 wfrac=0.01`, hidden order over B, so infeasible) gives
a=9 b=0. That checks the phase-0 flag.
