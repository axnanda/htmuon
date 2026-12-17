# Engine tournament (started 17 Dec)

Read first: PROBLEM.md, FLEET.md (bottom correction block), fleet/AUDIT2.md (top verdict + "Representation check").

## Why
- Judge best: 909.646 with a per-test seed table (worth 0 on the final 100 fresh tests). Single run of the current solver: about 908.2-908.8. Leaders: 915.
- The current solver (heat-bath insertion annealer, `origin/claude/fleet-mid:cf2291A/sol_final.cpp`, readable sources and merge.py under `cf2291A/fleet/merge/` on that branch) is PROVABLY OPTIMAL for N <= 60 and barely gains from 10x time at N = 120..300.
- The whole gap is at N = 350..502 (17 of the 25 judge tests: 2 3 4 5 6 9 10 12 13 14 15 17 18 21 22 23 25). There, 45 s gains +0.5% and 1 h gains +1.0..1.4% over 4.6 s. Leaders reach roughly our 1-5 minute quality in 5 s.
- Exhausted (do NOT redo): constant tuning, schedule shape, move mix, exact speed-ups (ceiling x1.25), restarts / multi-run / recombination of the SAME annealer inside the budget, window DP polish (width 12-16: +0.004%), long-range exchange moves, sliding position boxes, GLS, hidden-structure hunts.

## Task for an engine author
Build a DIFFERENT search engine for large instances, of the family named in your prompt. You may reuse parsing, preprocessing (transitive reduction, window tightening), exact evaluation and feasibility code from the current solver. Deliver a complete standalone C++20 solver (one file, <= 60,000 bytes, reads stdin, writes the permutation, valid on every input incl. N=1, tight budgets, pinned agents; AVX2 allowed via target attributes; MinGW G++ 13.2 must compile it; single thread; <= 256 MB; stops by 4.75 s CPU).

## Rules of measurement (non-negotiable)
- Judge CPU = our containers' CPU. Time limit for every comparison: TL 4.75 s CPU. Nothing measured at another budget counts.
- Referee harness: `cf2291A/fleet/ref/ref.sh CAND.cpp` on branch `claude/fleet-ref` (fetch it; it appears within ~30 min of the start). It runs candidate and baseline side by side on the large stand-in set with a duplicated baseline and prints gain % +/- se per family and in total. Only referee numbers are accepted. Until it exists, use `cf2291A/scorer` on your own instances but do not report those as results.
- Checkpoints: report at 60 and 120 minutes with the referee table. An engine more than 0.3% behind the baseline at 120 minutes is stopped.
- Win condition: >= +0.3% on the large set at >= 3 se, 0 invalid outputs. Partial credit matters: say plainly where your engine beats the baseline (which families, which N) even if the total loses.
- Push to your own branch `claude/fleet-<key>` early and often; never push to other branches. Report to the coordinator session with send_message (parent). No pull requests.
- Report honestly: a clean negative with numbers is useful; an unverified positive is not.
