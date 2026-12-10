# lns — late-phase intensification (checkpoint at fleet spin-down, 2026-12-10; NOTHING merge-ready)
- Baseline reproduced on this 4-core container (P=4, TL=4.6): `big` = 965.67 (SEED=1) / 965.89 (SEED=2).
- Code: `lns/lab.cpp` = sol.cpp + warm start (`INITP=file`) + polish stage (`PTL` s reserved; `POL` 1=window DP, 2=assignment LNS, 3=both; `PW`, `PL`, `PQ`); procedures in `lns/polish.inc`. Build `g++ -O2 -std=c++17 -o lns/lab lns/lab.cpp`; isolation run `INITP=x.out MAXIT=1 TL=2 POL=1 PW=10 VERB=1 ./lns/lab < inst`.
- Every polish move goes through `applyWindow()` (exact window / precedence / budget / objective re-check). Not stress-tested, not run on any instance set.
- All evidence below is ONE instance (inst/f0_n500, SA@4.6s SEED=1 output, 43.816 pts) — a first probe, not a result.
- Window subset-DP (Held–Karp over w consecutive positions, linearised gain, exact cost): 0 improvements for w=6/8/10 (501/375/300 windows); w=12: 2 of 419 windows, dF=+2.85e-4 (43.816→43.829) in 57 ms.
- Assignment neighbourhood (remove an independent set from a window of L positions, optimal reinsertion ≤1 per gap, Hungarian): 0 accepted in ~2 s for L=60/120/200/250, q=30/50/100 (27k–246k solves); every candidate with positive linearised gain was rejected by the exact validity or exact-gain check.
- Sanity on a TL=0.3 solution (42.297 pts): assignment L=60 +3.40e-3 (10 moves), L=200 +4.12e-3 (13 moves), all within 0.2 s, then stalls; DP w=10 +1.2e-4, w=12 +4.7e-4.
- Open / undiagnosed: in that sanity run 2474 of 2484 assignment candidates were rejected as invalid (window/precedence) — possibly a flaw in the approximate feasibility filter, so the assignment numbers are provisional.
- Tentative reading (inference only; untested on other instances, families, seeds): SA@4.6s output looks locally optimal for windows ≤10, so the 60 s headroom is probably not local reordering. Not started: R&R, ejection chains, ILS, focus, full-pipeline (SA + polish at equal time) tests.
