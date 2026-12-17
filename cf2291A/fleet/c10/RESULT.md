# c10 SPARSE (judge tests 10, 23): family specialist, round 3 — WORK IN PROGRESS

Status 16:10 UTC: screening done, confirmation on fresh instances pending. Numbers below are screens
(16 instances = p10/p23 s1..s8 x 2 seeds = 32 paired jobs, 4 arms per job: base + 3 variants, CPU clock, TL 4.75).
Per-job sd of a paired gain on this class is about 0.36 %, so one screen has se about 0.065 %.

## Headroom (step 0)
sol_final_r2, CPU clock, one seed, 8 stand-ins: TL 4.75 -> 60 s: +0.56 % (p10) / +0.60 % (p23); -> 300 s: +0.75 % / +0.60 %.
The long-run gain is mostly the risk term (E +0.70 % mean), lnG -0.13 %, cost +0.10 %. Not converged.

## Leading candidate
`mkcand.py` (2 bytes): inside the existing sparseS&&tl6 gate, pHB 66 -> 84, pHS 12 -> 6, fU 0.128558 -> 0.06.
