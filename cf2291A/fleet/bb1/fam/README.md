# bb1 budget-bound family (12 instances, N=400-500)

Built by `../mkbase.sh` (base instance from `../gen_bb.py` = proxy/gen3.py + B override, then a 2x10 s cost-only
phase-0 run of sol_g4 against an unreachable budget estimates the minimum feasible cost `mc`) and `../calib.sh`
(B = ceil(mc / target)). `minC/B` below is therefore the target (the true minimum can only be lower, by ~1e-4).
Instances are git-ignored (regenerate with `../mkfam.sh`).

| file | structure | gen_bb args | minC/B |
|---|---|---|---|
| a450_t99 | loose: 80% full windows, M=N (budget alone binds) | 450 450 0.80 0.95 0.97 seed=11 | 0.99 |
| b400_t97 | test-9-like: 25% full, M=N, hidden/smith=1.10 | 400 410 0.25 0.906 1.0 seed=12 | 0.97 |
| b400_t99 | same | same | 0.99 |
| c450_t97 | test-12-like: 50% full, M=11N, span 1.0 | 450 4941 0.50 0.976 1.0 seed=13 | 0.97 |
| c450_t99 | same | same | 0.99 |
| c450_t998 | same | same | 0.998 |
| e440_t97 | narrow windows: 25% full, wfrac 0.03, M=N | 440 449 0.25 0.891 1.0 wfrac=0.03 seed=15 | 0.97 |
| e440_t99 | same | same | 0.99 |
| g500_t99 | windows + local precedence: wfrac 0.05, span 0.05, M=N | 500 500 0.25 0.95 1.0 wfrac=0.05 span=0.05 seed=17 | 0.99 |
| j420_t99 | local precedence: M=3N, span 0.06 | 420 1260 0.25 0.95 1.0 span=0.06 seed=20 | 0.99 |
| k479_t99 | local precedence: M=11N, span 0.3 | 479 4960 0.50 0.988 1.0 span=0.3 seed=21 | 0.99 |
| i450_t99 | local precedence: M=11N, span 0.15 (precedence-dominated control) | 450 4941 0.50 0.976 1.0 span=0.15 seed=19 | 0.99 |

Further sets (also regenerable, `../mkcliff.sh`): `../cliff/` (16 instances, min feasible / B = 0.999–0.9998 on the bases above; the
selection set for sol_bb1's cliff mode) and `../conf/` (24 instances from 8 fresh bases B1–B8 incl. span-0.3 p12/p25 structures and
an N=319 loose base, each at 0.999 / 0.9995 / 0.9998; the confirmation set). `../px/` holds the span-0.15/0.2/0.3 variants of
p12/p25 (`proxy/gen3.py ... span=X seed=1`).
