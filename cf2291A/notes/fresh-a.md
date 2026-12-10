# fresh-a — independent clean-room solver (log)

**Status at fleet spin-down (2026-12-10): stopped early. No solver code exists (`cf2291A/fresh-a/` was never created); nothing is merge-ready.** Read so far: PROBLEM.md, BRIEF §1/§2/§5, the fresh-a charter, gen.cpp, local_scorer.cpp, the helper scripts. Still unread: sol.cpp, BRIEF §3–§4, other agents' notes.

- Only measurement: baseline `./sol` as a black box, this container (4 cores, P=4, default TL and seed, ONE run): `./benchp.sh ./sol <dir> all` → main 1954.315 · big 965.493 · small 1661.855 · tight 348.577 · pinned 742.450 · all 4707.198, 0 invalid. Consistent with the brief's reference numbers.
- Everything below is design reasoning only — NOT implemented, NOT measured:
  - Cost: order-dependent part X = Σ_{h before k} O_h·pin_k; Cost = Cmin + Σ over pairs inverted w.r.t. Smith order of |O_i·pin_j − O_j·pin_i|. All partial sums are integers < 2^53, so double arithmetic on them is exact.
  - Swapping adjacent segments [p+1..q] and [q+1..r] (the general non-reversing 3-exchange; covers insert / or-opt) has an O(1) delta: ΔX = O(seg2)·pin(seg1) − O(seg1)·pin(seg2) from prefix sums.
  - Exact two-track interleave DP: split the current order into two subsequences (or runs of blocks) A, B and find the optimal merge in O(|A|·|B|) states; the cost term (prefix O depends only on (i,j)), windows (position = i+j) and precedence are all exact. With sparse A it is a jointly optimal order-preserving re-insertion of k agents in O(kN).
  - Windowed re-annealing: regions far apart interact only through which agents they contain, so re-annealing windows of ~30–80 positions with accept-if-better should give best-of-k per region rather than best-of-k per whole run; the idea rests on the brief's ±0.1–0.3 point seed noise at N=500.
  - Feasible start: tighten windows through precedence, then earliest-deadline-first over unit jobs (exact for windows + precedence), then cost-only descent if over budget.
