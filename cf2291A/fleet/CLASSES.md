# Family specialists (round 3, started 17 Dec 13:00 UTC)

Read first: `PROBLEM.md`, the last status block of `FLEET.md`, `fleet/ROUND2_FINAL.md`, then this file.

## Why this round exists
- Judge best 909.646 (seed table, display only). Single run of the current file `sol_final_r2.cpp`: about 909. Leaders: 915.
  We need about +0.6 % everywhere, or about +1 % on the 17 large tests (N >= 350).
- Every all-family idea is closed (six alternative engines, six review lenses; see FLEET.md). They were all judged on the
  AVERAGE of 17 families. Nobody has ever owned one family and asked "what is wrong or special HERE?".
- Evidence that this pays:
  - Family 13: the temperature scale `base` assumed S and R independent; on that family it was about 6x too large. Nobody saw
    it for days. The fix is worth +0.15 % on the family (item B of ROUND2_FINAL).
  - The LK engine was neutral overall but leaned positive only on the sparse families 10 and 23 (+0.16 +- 0.09, +0.10 +- 0.09).
  - The time curve is very uneven. Judge, 0.2 s -> 4.6 s search: test 13 +8.8 %, 10 +8.1 %, 23 +6.8 %, 6 +5.3 %, 3 +4.3 %,
    15 +3.1 %, all others <= 2 %. Stand-in p03 still gains +0.86 % from 4.75 s to 300 s (S +0.28, risk +0.67, cost -0.09).
  - Solver facts: about 20M heat-bath iterations in 4.75 s at N=500 but only about 1.9 % of them move anything
    (about 370k accepted moves per run, about 750 per agent). The final order is the best of roughly 40-50 effectively
    independent thermal states (record = mean + 2 sd of quenched snapshots, sd 0.06-0.37 %).

## Your job
You own ONE class of judge tests (named in your prompt). Find anything that makes `sol_final_r2.cpp` better on that class at
TL 4.75 s, behind a detector that fires only on your class.

Step 0 (at most 30 min): headroom map. Run `sol_final_r2` on your stand-ins with env `TL=4.75`, `TL=60`, `TL=300`
(CPU clock build: replace `wallSlack=3.75` by `wallSlack=100`). Report the gain per instance and which term moved
(pairing S, risk E, cost). If 300 s gives less than +0.2 % on your class, say so at the first checkpoint: the class is nearly
converged and only a calibration error could pay.

Step 1: look for class-specific wins, in this order of cost:
 a. Calibration. Every scale the solver derives from input statistics (`base` = value spread, T0/T1, the acceptance-controller
    targets and clamps, the glue/persistence bonus, quench fraction, move mix, the family gates looseF / ldF / sparseS / tl6 ...)
    was tuned on other families or on the average. Check each against THIS class's statistics. A one-knob sweep on your
    stand-ins costs 10 minutes.
 b. Structure. Use what is special in your class (leads below). A class-specific kernel, move, initial order, decomposition or
    exact sub-solver is welcome if it wins on your class; it does not need to help anywhere else.
 c. Closed ideas may be re-opened FOR YOUR CLASS ONLY if you have a class-specific reason (state it). "Closed" verdicts were
    all-family averages.
 Think from first principles about your class before reading the solver in depth; the solver is 63 KB of dense code and it is
 easy to inherit its blind spots.

Step 2: detector + safety. The gate must be computed from the input in a few ms, fire on your class and leave every other
family byte-identical at fixed `MAXIT` (env `MAXIT=300000 SEED=37`; compare outputs on all stand-ins). Output must always be
valid (an invalid output scores 0).

## Measurement rules
- Harness: `git fetch origin claude/fleet-ref && git checkout origin/claude/fleet-ref -- cf2291A/fleet/ref`, then copy
  `cf2291A/sol_final_r2.cpp` over `cf2291A/fleet/ref/base/sol_final.cpp` so the baseline is r2. Read `fleet/ref/README.md`.
  4 arms at once, one per core, CPU clock, TL 4.75 s, paired gain = 100 ln(cand/base). Nothing else may run while it measures.
- The harness runs all 17 families; for your class filter the instance list (or write a small runner with the same protocol,
  as round 2 did) and use MANY seeds: your 4-8 stand-ins x >= 6 seeds.
- Do not overfit four files: generate at least 8 fresh instances per family with the pv3 generator
  (`git ls-tree -r origin/claude/fleet-pv3 | grep -i gen`; `gen6.py` + `specs_v3.txt` reproduce `p06_s1` byte for byte) and
  confirm every claimed win on them.
- Win line: >= +0.15 % on your class at >= 3 se on fresh instances, 0 invalid. Report smaller resolved gains too (>= 3 se).
  Stand-ins over-respond 1.3-3x on constrained families: say which numbers you expect to transfer.
- Deliverable: a patch against `cf2291A/sol_final_r2.cpp` (patch script or full file) with its byte cost. The file is
  63,392 of 64,000 bytes; another worker is minifying it to free several KB. Keep a patch under about 2.5 KB if you can and
  say what the larger version would buy. Write `cf2291A/fleet/<key>/RESULT.md` with all numbers, including nulls.
- Push to your own branch `claude/fleet-<key>` early and often. Never push to another branch. No pull requests.
- Report to the coordinator session with `send_message` at 60, 120 and 180 minutes and when you finish: three to ten lines,
  numbers with se, what you will try next. A clean negative with numbers is useful; an unverified positive is not.

## Classes and leads (leads are starting points, not instructions)
Judge facts per test: N, M, share of agents with a full window, Smith-min-cost/B, notes (`probes/decoded.json`, HANDOFF.md).

- **c10 SPARSE: tests 10, 23** (N 500, M about N, 80 % full windows, smith/B 0.61-0.63, Q = 0 for every agent, 80 % of S
  entries are exactly 0). Points are proportional to G itself. We end 12 % below the assignment bound with the largest cost
  excess of any family (4.3 %). Leads: (1) is `base` right for a zero-inflated S (the spread estimator is max(MAD, 0.75 sd))?
  (2) zero-S arcs on the path are defects: count them over the run; moves happen next to defects; activity-weighted selection
  with exact detailed balance; (3) only about 4 % of arcs are good, so a single insertion needs three good new arcs out of
  N^2 choices, while segment insertion (or-3opt) has N^3/2 choices: about 250x more zero-barrier moves; a heat-bath over
  segment moves or a candidate-list kernel on non-zero arcs; (4) the solver already has `sparseS` gates: read what they do.
- **c03 WIN: tests 3, 16 (large) and 7, 20 (small, must stay optimal)** (25 % full windows, 3-12 % pinned, M about N,
  smith/B 0.83-0.94). Insertion reach is short (median 12-15 positions) because other agents sit on their window walls and
  cannot shift. The 300 s gain is mostly the risk term. Leads: moves that do not shift anyone (swap, 3-cycles, position
  re-assignment by Hungarian used as a SAMPLER, not as a polish); compartments made by pinned agents and window layout;
  calibration.
- **c15 LOOSE: tests 2, 14, 15 (large) and 1, 11, 24** (iid uniform S and R, 80 % full windows, M about N, smith/B 0.58-0.68).
  The largest block of points. On p15 corr(O, pin) = 0.98, so cost is nearly irrelevant, and: with no constraints the solver
  is within 0.045 % of the assignment bound in 5 s; precedence alone costs 2.8 %, windows alone 2.9 %, both 4.3 %. So about N
  precedence edges and 20 % windowed agents cause ALL the loss. Is that the true optimum or a search failure? Run the
  precedence-only and windows-only variants for 300-1800 s. Leads: precedence chains move like polymers (each member must
  move separately): group moves; start from the unconstrained optimum (assignment + patching, milliseconds) and repair;
  constraint homotopy (the solver has one for looseF: read it); p02 has a real cost trade-off, p15 does not.
- **c06 SYM: tests 6, 19** (symmetric two-community S, corr(S_ij, S_ji) about 0.63, low-S power law, mean S 28). Leads:
  community detection (top eigenvector of S + S^T) and community-aware initial order and moves; with symmetric S a segment
  reversal changes only risk and cost; the judge ledger shows test 6 at 38.385 with the old v1/v3 builds and 38.17-38.27
  since: bisect which feature loses it on the p06 stand-ins and say which variant deserves one judge draw.
- **c13 COPULA: test 13** (S_ij and R_ij strongly positively correlated; score 25.4, the lowest; steepest time curve). The
  pairing value S/den - 0.002 R nearly cancels, so cost dominates. Item B fixed `base`; nothing else was recalibrated after it.
  Leads: full recalibration on top of B; near-Smith orders with small corrections: bounded-displacement DP
  (Balas-Simonetti, k <= 10-12) may be near-exact here; how much is left at 300 s?
- **c09 Q25: tests 9, 22 (S in a 22-78 band), 5, 18 (M = 5N), 8, 21 (M = 3N, mean R 0.105)** (25 % full windows,
  smith/B 0.78-0.96). Leads: per-sub-family calibration (narrow S band; low R makes S the only pairing term); precedence-dense
  moves; headroom first.
- **c12 TIGHT: tests 4, 17 (50 % full windows, smith/B 0.94-0.95), 12, 25 (M = 11N, smith/B 0.976-0.988)**. The budget is
  nearly binding, so orders stay near the Smith order and time helps little (0.03-0.4 %). Leads: this is where an exact or
  near-exact method could exist: bounded-displacement DP, beam with dominance, DP polish on wide windows. Earlier measurement
  on p12: about 26 undecided agents per layer (too wide for exact): verify on 4, 17, 25. If headroom is below 0.2 %, report it
  and stop early.
