# Long-run gap round (round 5, started 17 Dec 22:20 UTC)

Read first: `PROBLEM.md`, all "Closed (do not redo)" lists in `FLEET.md`, then this file.

## The one fact this round is about
At 4.75 s our annealer (`sol_final_r3_readable.cpp`) is 0.6–1.4 % below what the SAME annealer reaches in one hour
(stand-ins p14 +0.59 %, p06 +1.02 %, p03 +1.36 %; p03 still gains +0.86 % from 4.75 s to 300 s). The leaders are
+0.6 % above us on the board. So solutions of leader quality exist and our search reaches them, only ~50–700x too
slowly. Known about the gap: it comes from coarse rearrangement (agents ending more than 20 positions from where the
short run leaves them); re-annealing any 50-position window of a short-run order with 7x effort returns the same
arrangement; final short-run orders are local optima of all adjacent-segment swaps; the time curve is +0.22 % per
doubling; parallel tempering, restarts, ruin-recreate, LK chains, segment ILS, O(1)-proposal SA, soft constraints,
coarse-order seeding, edge-consensus guides and per-instance knob tuning all lost or were neutral (FLEET.md).

Nobody has yet worked BACKWARDS from the long-run solutions. That is this round.

## Step 1 (everyone, first 40 minutes, then report): build the evidence
For your instances (your prompt names the families; use N >= 400 stand-ins and at least 3 instances each) produce:
several independent 4.75 s orders (different SEED), and at least two independent long orders (TL=600 or more; run them
in the background, one per core, from the first minute). CPU-clock build: replace `wallSlack=3.75` by `wallSlack=100`.
Then measure, do not guess:
- Decompose the score difference long vs short into pairing gain S, risk E and cost, and by position along the order.
- How do two independent LONG orders differ from each other, compared with long vs short? If long runs agree with each
  other on something the short runs miss, that something is predictable in principle. If they do not agree, the gain is
  a property of search depth, not of a hidden target.
- Which agents sit in different places, how far, and what distinguishes them in the INPUT (cost ratio O/pin, row/column
  statistics of S and R, window, precedence degree)? Is the displaced set predictable from the input alone or from the
  short order alone (e.g. local slack, marginal cost of its two edges)?
- Path relinking: walk from a short order toward a long one by the cheapest sequence of feasible insertions. Is the
  score monotone along the path, or is there a barrier? How many moves, of what length?

## Step 2: your angle (named in your prompt). Build the cheapest thing that captures part of the gap at 4.75 s.
A win is +0.15 % at >= 3 se on fresh instances of at least three large families at equal CPU time, 0 invalid. Report
smaller resolved effects with their se. A clean negative with the step-1 evidence is a useful result: say why the gap
cannot be reached by your route.

## Rules
- Harness and stand-ins: `git fetch origin claude/fleet-ref && git checkout origin/claude/fleet-ref -- cf2291A/fleet/ref`
  (read `fleet/ref/README.md`); fresh instances: `gen6.py` + `specs_v3.txt` on origin/claude/fleet-pv3. Use core
  = (i + k + k // nfiles) % 4 for arm rotation. Paired gain = 100 ln(cand/base), base = r3, TL 4.75, CPU clock.
- Judge build: single file, `g++ -O2 -std=c++20`, <= 4.76 s CPU, <= 256 MB, never an invalid output.
- Work under `cf2291A/fleet/<key>/`, write `RESULT.md` with every number including nulls, push to your own branch
  `claude/fleet-<key>` early and often, never to another branch. No pull requests. No model names in commits or code.
- Report to the coordinator session with `send_message` after 40 minutes (step-1 evidence, five to twelve lines),
  then every 60 minutes and when you finish. Stop only programs you started.
