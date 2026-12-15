# idea — structure of the uniform loose family (partial, in progress)

## Findings so far (constrained and constraint-free copies of p02/p14/p15, g4 4.6 s vs 300 s)
- (a) 4.6 s -> 300 s gains are mostly fine pairing (gain/risk edges), with a small cost part:
  p02 +0.36% (lnQG +0.0028, risk -0.0014, cost +0.0021), p14 +0.49% (risk +0.0049),
  p15 +0.95% (lnQG +0.0084, cost +0.0028). Excess cost over the Smith minimum is only 0.03 B. Successor quality
  barely moves (chosen successor = median 5th best by value in both; top-5 for ~55%).
- g4's edges sit at the assignment bound restricted to a Smith-rank window of ~60-100 (free p02: g4 edges 10.910 in
  log units; AP(window 60) 10.901, AP(100) 10.921, unrestricted AP 10.955). Its pairing is near-optimal for the locality
  it uses, and the cost of that locality is small.
- (b) Rigid Smith-rank bands are dominated. A random order inside bands of 50 / 100 / 150 costs 0.010 / 0.040 / 0.078 B,
  while in-band edges are capped below g4's. An assignment construction with cost-aware edge penalties + patching gets
  much better edges (+4.4% in log terms) but scrambles the global order (Cost/B 1.1-1.5, over budget).
- Assignment duals with a locality window predict the chosen successors far better than raw values (top-1 by reduced
  cost for 46-52% of edges vs 14-18% by raw value), but the 300 s improvement is not aligned with them.
- Constraint-free copies score +2.5..2.9% over the constrained ones at 4.6 s, and their 300 s gain is similar or smaller
  (+0.09..+0.56%). So windows/precedence are mostly an inherent loss, not a search bottleneck.
- A power-law fit of g4's time curve (HANDOFF: 18.4 s +0.44%, 60 s +0.72%) extrapolates to about +1.7% at infinite
  time. A +1.2% lead on these tests would mean roughly our 100 s quality in 5 s.
- (c) Exchange rate: flooring Q+G at a forecast of the final G (decaying to exact) is null/negative
  (GF=0.85: -0.10 +/- 0.16, -0.03 +/- 0.11).
- Cost-weight schedule (sol_idea.cpp, env CW0, CWE: cost term scaled by CW0 at the start, linearly to 1 at el=CWE):
  - CW0 < 1 (relax cost early) hurts: -0.22 / -0.46%.
  - CW0 = 1.5, CWE = 0.9: +0.126 +/- 0.039 on 16 loose/mid proxy types (s1, seeds 1-3) and +0.121 +/- 0.051 on fresh
    s2 instances (seeds 4-6). The gain is concentrated on sparse-S, Q=0 (p10/p23: +0.4..+0.8%); uniform types are ~0.
  - Confirmation in progress.
Tools: ana.cpp (solution structure vs Smith), asg.cpp / apmap.cpp (assignment constructions, reduced-cost ranks),
band.py, pair.py (paired benchmark that runs the variants of one (file, seed) at the same time on separate cores).
