# Fleet roster (topic → session id → branch)

> **Status: fleet spun down on 2026-12-10 ~22:10 UTC at the owner's request, about 12–18 minutes after launch.**
> All 19 sessions below are archived (do not message them). Each agent pushed a work-in-progress checkpoint to its
> branch with a status header in `cf2291A/notes/<topic>.md`. Nothing was merge-ready: `sol.cpp` on the baseline
> branch is still the only verified solver. The `anneal`, `midn` and `moves` branches contain modified, unverified
> copies of `sol.cpp` (extra knobs / instrumentation).

Coordinator: `session_0127FuAP3xhcD2bR3TyygkFU` (baseline branch `claude/ecstatic-knuth-o41fzi`)

| topic | session id | branch |
|---|---|---|
| integrate | session_0127FuAMUxJfY3Ket6GRHWjk | claude/cf2291a-integrate |
| audit | session_0127FuALop6DXagWRcc6PTfe | claude/cf2291a-audit |
| probe | session_0127FuANFBrHRSeJSUzZy7c4 | claude/cf2291a-probe |
| winport | session_0127FuAMKsr7yrqXyS99rhwX | claude/cf2291a-winport |
| forensics | session_0127FuAM2U6dzbXsJiBe2Dxg | claude/cf2291a-forensics |
| simd | session_0127FuALUspVmyx735ZZNZRj | claude/cf2291a-simd |
| bsdp | session_0127FuALCgjERdPFQ6C82Ux8 | claude/cf2291a-bsdp |
| lns | session_0127FuAKLTXiBWvbGXVcatQv | claude/cf2291a-lns |
| anneal | session_0127FuAMVtsFmagf7F87KMHY | claude/cf2291a-anneal |
| moves | session_0127FuALT7uNhs94EbpKZEgZ | claude/cf2291a-moves |
| constraints | session_0127FuANkAP4wqW8FuXiXvPC | claude/cf2291a-constraints |
| exact | session_0127FuANcZE8Xxw3EWcGfeVt | claude/cf2291a-exact |
| bounds | session_0127FuANoeEeKSGQN1SbLBtb | claude/cf2291a-bounds |
| families | session_0127FuALQLDjC2Db3RHSKb11 | claude/cf2291a-families |
| midn | session_0127FuAM4yAtweNdjBuUFXsH | claude/cf2291a-midn |
| tune | session_0127FuANWvAAJ9JhAzxWEV6n | claude/cf2291a-tune |
| fresh-a | session_0127FuAJpQmFmhoh9YEMduCU | claude/cf2291a-fresh-a |
| fresh-b | session_0127FuAKBDesWTX8HCtEFnDB | claude/cf2291a-fresh-b |
| fresh-c | session_0127FuAKr5VmUHtok9Xwmvtq | claude/cf2291a-fresh-c |

## Routing

* Verified, merge-ready gain → **integrate** (reproduces it, merges it, publishes candidate versions `v1, v2, …` on its
  branch) + a one-line cc to the coordinator.
* Confirmed correctness bug in the baseline or in a candidate → **integrate**, **audit** and the coordinator, immediately.
* Tools, questions, results that change someone's plan → that peer directly.
* Final report → coordinator, at most 15 lines; details belong in your `notes/<topic>.md`.

## Agents added after CHARTERS.md was first written

* **integrate** — merge master and regression gatekeeper; owns the candidate submission `cf2291A/sol.cpp` on its branch.
* **audit** — correctness and safety review of the solver with fuzzers and reproducers; reviews diffs before merges.
* **probe** — probe submissions that reveal facts about the hidden tests through the human's submissions (`cf2291A/probes/`).
* **winport** — Windows / MinGW-w64 portability, timer and stdin behaviour on the real judge platform, safe time limit.
* **forensics** — what do 60 s solutions have that 4.6 s solutions lack; turns findings into proposals for other agents.
* **fresh-c** — third clean-room solver: classic TSP local-search machinery (ILS, Or-opt, candidate lists, don't-look bits).
