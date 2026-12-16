# hr21 — headroom and DP feasibility on the revised stand-ins (proxy v2.1, tests 5 18 21 8 12 25 9 22; 2026-12-16)

Instances: proxy v2.1 (`fleet/pv2/specs_v21.txt`; 5/18/21/8 are pxb's sprobe-corrected models, with full-range S,
R=low on 8/21 and precedence span ≈ 0.2. 12/25/9/22 are unchanged from v2), instance seeds s1 and s2. Solver:
sol_merge v3 (claude/fleet-mid 9cdcb3e). 8.8 s local ≈ the judge's 4.6 s (speed factor 1.86, `../ub/RESULT.md` §5).
adv works on alternative consistent families. This directory is the DP/width side.

## Bottom line

1. **The headroom on these eight tests is small: ≈ 0.6 judge points in total, not ~4.6.** sol_merge at 8.8 s is
   0.05–0.54 % below the best-known order per instance. Best-known is the best of the 60 s, 300 s and DP runs, and on
   test 12 the proven optimum. In judge points × gap: 5 0.05, 18 0.07, 21 0.03, 8 0.04, 12 0.05, 25 0.06, 9 0.11,
   22 0.15, sum **0.57**. The largest gaps are on 9 and 22 (S band 22–78 + 2 pins, sparse precedence), not on the
   revised families.
2. **Test 12 is solved exactly. The optimum is 0.12–0.25 % above sol_merge at 8.8 s and 0.05–0.06 % above it at
   300 s.** UB = found, 163 s / 430 s with `bandb.cpp`; orders in `opt/`.
3. **Exact frontier DP fits only test 12, and needs minutes, not 5 s.** Width of the feasible-order lattice after
   tightening (precedence closure, ancestor/descendant counts, Hall prefix/suffix counting, window-forced order),
   measured by `width.cpp`:

| test | band max | max antichain of the forced-order poset | exact frontier count (placed-subset states) |
|---|---|---|---|
| 12 | 43–48 | 17 | **fits**: max layer 171k / 322k, total 8.1M / 16.5M masks (× ~15 last agents for the DP) |
| 25 | 57–59 | 20–24 | > 1M states per layer by position 25 / 61 |
| 5 | 59 | 25–27 | > 1M by position 11–17 |
| 8 | 45–50 | 23–29 | > 1M by position 20–22 |
| 18 | 65–66 | 29–31 | > 1M by position 11–18 |
| 21 | 54–60 | 28–34 | > 1M by position 11–13 |
| 9 | 101–116 | 83–89 | > 1M by position 5 (8M at position 5) |
| 22 | 114–122 | 91–100 | > 1M by position 5 |

   v2.1's span-0.2 precedence does narrow every window on 5/18 and all but 4–6 on 21/8, like 12/25. The
   lattice is still too wide, because the max antichain is 23–34 against 17 on test 12. An exact DP within 5 s needs a
   max antichain of about ≤ 15. On 9/22 about 70 agents keep full windows (sparse precedence), so the antichain is 85–100.
4. **Near-exact variants do not help.**
   - **Beam over frontier states** (`bandb.cpp BEAM=K`, deadline-feasibility filter, cost-to-go ranking) is 2.3–6.2 %
     *below* sol_merge at K = 1,000 (3–20 s) and 3.8 % below at K = 10,000 on test 5 (74 s). Each 10× in K buys about
     1.7 % (`beam.txt`).
   - **Exact restricted-displacement DP** (Balas–Simonetti BS(14): every order in which each agent moves < 14
     positions, exact) improves sol_merge's 4.6/8.8 s solutions by **0.011 % on average** (37 of 64 improved, max
     0.058 %) and its 300 s solutions by 0 (`bs14.txt`). The short-to-long-run gap is not local structure (as in
     `../basin/`).
5. **Reading.** On v2.1 these eight tests hold about 0.6 points of headroom for any method, and DP over frontier
   states is not a 5 s method on their lattices. If the leaders gain +2 % here, the judge's instances must differ from
   v2.1 in a way that narrows the lattice (much denser or more local precedence, antichain ≲ 15), or the leaders' gains
   lie on other tests. Supporting the second: g4's 300 s gains are larger on tests 3, 14, 15, 2, 17, 19, 10 and 23
   (`../ub/RESULT.md` §3).

## Headroom table (`hrtab.py` → `hrtab.txt`)

| test | inst | 4.6 s (2 seeds) | 8.8 s (2 seeds) | 60 s | 300 s | DP / polish best | best-known | gap 8.8 s → best | judge pts × gap |
|---|---|---|---|---|---|---|---|---|---|
| 5 | s1 | 29.932 / 29.904 | 29.908 / 29.906 | 29.913 | 29.964 | 29.964 | 29.964 | +0.19 % | 0.06 |
| 5 | s2 | 29.995 / 30.015 | 30.084 / 30.043 | 30.051 | 30.114 | 30.114 | 30.114 | +0.17 % | 0.05 |
| 18 | s1 | 30.120 / 30.151 | 30.113 / 30.227 | 30.214 | 30.234 | 30.234 | 30.234 | +0.21 % | 0.06 |
| 18 | s2 | 30.021 / 30.045 | 30.077 / 30.150 | 30.200 | 30.189 | 30.189 | 30.200 | +0.29 % | 0.09 |
| 21 | s1 | 41.290 / 41.327 | 41.321 / 41.301 | 41.335 | 41.344 | 41.344 | 41.344 | +0.08 % | 0.03 |
| 21 | s2 | 41.068 / 41.055 | 41.107 / 41.115 | 41.132 | 41.124 | 41.124 | 41.132 | +0.05 % | 0.02 |
| 8 | s1 | 39.382 / 39.371 | 39.370 / 39.408 | 39.410 | 39.443 | 39.411 | 39.443 | +0.14 % | 0.05 |
| 8 | s2 | 39.292 / 39.302 | 39.300 / 39.283 | 39.310 | 39.323 | 39.312 | 39.323 | +0.08 % | 0.03 |
| 12 | s1 | 27.018 / 27.047 | 27.065 / 27.006 | 27.082 | 27.091 | **27.103 (optimum)** | 27.103 | +0.25 % | 0.07 |
| 12 | s2 | 27.651 / 27.646 | 27.695 / 27.719 | 27.680 | 27.723 | **27.740 (optimum)** | 27.740 | +0.12 % | 0.03 |
| 25 | s1 | 27.625 / 27.549 | 27.630 / 27.611 | 27.619 | 27.683 | 27.631 | 27.683 | +0.23 % | 0.06 |
| 25 | s2 | 27.625 / 27.657 | 27.610 / 27.643 | 27.670 | 27.689 | 27.657 | 27.689 | +0.23 % | 0.06 |
| 9 | s1 | 29.402 / 29.520 | 29.533 / 29.482 | 29.593 | 29.629 | 29.533 | 29.629 | +0.41 % | 0.12 |
| 9 | s2 | 29.642 / 29.641 | 29.686 / 29.692 | 29.781 | 29.773 | 29.692 | 29.781 | +0.31 % | 0.09 |
| 22 | s1 | 29.682 / 29.794 | 29.741 / 29.835 | 29.933 | 29.911 | 29.839 | 29.933 | +0.49 % | 0.15 |
| 22 | s2 | 29.771 / 29.791 | 29.818 / 29.809 | 29.965 | 29.976 | 29.818 | 29.976 | +0.54 % | 0.16 |

96 sol_merge runs, all valid. "DP / polish best" is the best of the BS(14)-polished short-run orders and the beam/exact
DP orders. Judge points use the judge's g4 4.6 s score (3-run mean). Except on 12, best-known is a lower bound on the
optimum. Single 300 s runs are within noise of the 60 s ones (18 s2, 21 s2, 9 s2 and 22 s1 are lower at 300 s), so the
true headroom over 8.8 s is probably ≤ 1.5× these values.

## Files

`width.cpp` (lattice width: tightening, bands, Dilworth max antichain, exact frontier count with layer/time caps) →
`width.txt` · `bandb.cpp` (= `../bb2/band.cpp` + 128-bit masks, Hall tightening, `BEAM=K` with deadline filter and
cost-to-go, `OUT=`) · `long.sh` (sol_merge runs on 3 cores) · `hrtab.py` → `hrtab.txt` · `bs14.txt` (BS(14) polish of
every short-run order: time, seed, instance, before, after) · `beam.txt` · `opt/p12_s{1,2}_optimum.ord` (proven optima).
sol_merge binary: build `../../sol_merge.cpp` from claude/fleet-mid 9cdcb3e. Run outputs are in `runs/` (not committed).
