# lg3 — long-run gap round, angle: the objective itself (families p01, p11, p24 loose; p16 windowed; all at N = 450)

Status: step 1 in progress (this file is updated at each checkpoint).

## Setup
- Stand-ins: `fleet/pv3/gen6.py` with the `specs_v3.txt` lines of tests 01, 11, 24, 16, N raised to 450 and M scaled with N
  (01: M 440; 11: M 553; 24: M 620; 16: M 527), seeds 1-4. Exact commands: `data/gen_cmds.txt`.
  At N = 450 the solver's family flags are: p01/p11/p24 -> looseF + ldF (cost weight x1.5 until el 0.4, ramp to 1 at 0.8;
  glue until el 0.886; gap60 edge bonus el 0.35-0.87); p16 -> midF + c3F (the test-3 path; the judge's test 16 has N = 200).
- Solver: `sol_final_r3_readable.cpp` with `wallSlack=100` (CPU clock) = `r3cpu.cpp`. `v1.cpp` = r3cpu + env overrides
  (LAML/LAMP/LAME/LAMF cost-weight schedule, RW/RWP/RWE risk-weight schedule) + TRACE; byte-identical output to r3cpu at fixed
  MAXIT with no overrides.
- Short: TL 4.75, SEED 1-4. Long: TL 600, SEED 101/102. One process per core.
