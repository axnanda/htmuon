# pt — population methods on top of sol_g4 (parallel tempering, go-with-the-winners, replica-shared memory)

**Result: negative.** At equal CPU, every population variant either loses to sol_g4 on the loose proxies or ties it:
- parallel tempering: −0.23 … −0.63%;
- independent replicas with shared or consensus memory: −0.25 … −0.63%;
- go-with-the-winners: −0.07 … −0.31%;
- late "best of R continuations": ≈ 0.

Consensus memory averaged over replicas is *exactly* as good as one replica's memory (−0.349% vs −0.347% at R=2). Nothing helps on any
other proxy class either, so nothing is gated in.

`sol_pt.cpp` defaults to R=1, which is byte-identical to sol_g4 at fixed MAXIT. It is 62,220 bytes and compiles with MinGW 13.2. The
replica framework stays behind environment knobs for reproduction.

## What was built (`../../sol_pt.cpp`)
R annealer states are interleaved in one thread.
- **Per replica** (`RP`, about 30 KB): permutation, pos, slack arrays sl/sr, prefix sums PO/PP, edge arrays eS/eR, G/E/C.
- **Per replica controller** (`RC`): its own iteration and accept counters, adaptive-temperature state (Tad, adIt, adAcc), μ, invB and the
  wall Bw.
- **Shared**: V/VT (2 MB), labels, the persistence memory (cand/ema/gn/gw) and its bonus, the best order.
- **Switching**: every `SWB`=16 control blocks (4096 iterations), the active replica is saved and the next one loaded. The derived arrays
  (pl, eV, POd, PPd) are rebuilt on load. A drift-triggered V rebuild happens only for the cold replica.
- **Overhead**: summed over replicas, throughput equals g4's (13.0M iterations on p02_s1 for both). Switching costs about 1%.
- **Checks**: a verbose consistency check on every load (`PTCHK`) recomputes everything from the permutation. 0 failures in all three
  modes; final drift is 0 and layout mismatches are 0.

Modes and knobs:
- `PTMODE=1`: parallel tempering. Hot replica k runs at T_cold·λ^k (`PTLAM`). After each round, neighbours are swapped by the Metropolis
  criterion on the exact F. `SWC` multiplies the cold replica's time share.
- `PTMODE=2`: R independent replicas on the same schedule, each with its own adaptive controller.
- `PTMODE=3`: go-with-the-winners. Every `GWWR` rounds the best replica is copied over the worst.
- Memory sampling (`SHM`): 1 = presence averaged over all replicas, 2 = cold replica only, 0 = the active replica (as in g4).
- `PTSTART` / `PTEND`: when the population starts, and when it collapses to the best replica. Collapse happens no later than the final
  quench at 0.97.
- `GBM`: bonus weight relative to base.
- Gate: n ≥ 200 and adaptive mode (R is forced to 1 otherwise).

## Numbers
Setup:
- Paired against sol_g4 on the same seeds and cores, P=4 on 4 cores. The baseline is g4 at seeds 1–3, run under identical conditions
  (`../bb1/runs/g4_px50_s*`).
- Loose set: p01 p02 p06 p10 p11 p14 p15 p19 p23, each with instance seeds 1 and 2 (18 files). Run seeds 1–3 give n = 54.
- Noise floor: g4 re-run against g4 gives −0.017% ± 0.060 (n = 18).

| variant | knobs | mean Δ log-points | se | wins |
|---|---|---|---|---|
| independent replicas + consensus memory, R=2 | `PTR=2 PTMODE=2 SHM=1` | −0.349% | 0.059 | 10/54 |
| same, R=3 | `PTR=3` | −0.634% | 0.079 | 3/54 |
| **diagnostic**: R=2, memory from the cold replica only | `SHM=2` | −0.347% | 0.057 | 8/54 |
| R=2 consensus memory, bonus 0.45·base | `GBM=0.45` | −0.251% | 0.041 | 11/54 |
| PT R=4, λ=1.03 (66% of swaps accepted) | `PTMODE=1 PTLAM=1.03 SHM=2` | −0.568% | 0.085 | 5/54 |
| PT R=4, λ=1.06 (35% accepted) | `PTLAM=1.06` | −0.631% | 0.096 | 6/54 |
| PT R=3, λ=1.1, cold replica gets 2/3 of the CPU | `PTR=3 PTLAM=1.1 SWC=4` | −0.234% | 0.049 | 13/54 |
| GWW R=3, clone every 8 rounds, collapse 0.97 | `PTMODE=3 GWWR=8` | −0.305% | 0.052 | 11/54 |
| GWW R=3, collapse 0.5 | `PTEND=0.5` | −0.204% | 0.048 | 14/54 |
| GWW R=2, collapse 0.3 | `PTR=2 GWWR=4 PTEND=0.3` | −0.211% | 0.035 | 8/54 |
| GWW R=4, collapse 0.3 | `PTR=4 GWWR=4 PTEND=0.3` | −0.277% | 0.056 | 10/54 |
| GWW R=2 from 0.5 to 0.97 | `PTMODE=3 PTSTART=0.5` | −0.069% | 0.050 | 22/54 |
| late fork R=2 from 0.70, keep the best at 0.97 | `PTMODE=2 SHM=2 PTSTART=0.7` | −0.011% | 0.035 | 26/54 |
| late fork R=2 from 0.85, seeds 1–3 / fresh seeds 4–6 | `PTSTART=0.85` | +0.038% / −0.059% | 0.039 / 0.035 | 34 / 23 |
| late fork R=3 from 0.85, seeds 4–6 | `PTR=3 PTSTART=0.85` | −0.065% | 0.033 | 22/54 |
| late fork R=2 from 0.90, seeds 4–6 | `PTSTART=0.9` | −0.019% | 0.040 | 30/54 |

On all 50 proxies (1 seed), the 32 non-loose ones are neutral:
- `PT R=3 λ=1.1 SWC=4`: loose −0.37%, others +0.003% ± 0.037;
- `late fork from 0.90`: loose −0.07%, others −0.002% ± 0.027.

PT swap acceptance on p02 with R=4: 89% at λ=1.01, 66% at 1.03, 35% at 1.06, and 0% at 1.4. For N ≈ 400 the energy distributions of
neighbouring temperatures overlap only for a ladder that is fine enough that the replicas are almost the same chain.

## Why it fails (as far as measured)
- **The loss tracks the compute per chain.** R=2 costs about what halving the time costs (−0.35%), and R=3 about −0.6%. Swaps,
  cloning and consensus never pay that back.
- **Early and mid-run compute is worth more than late compute.** A population only up to el=0.3 still loses 0.21%, but forking at
  0.7–0.9 is neutral. The basin is decided early, and refinement has little to choose between at the end.
- **Consensus memory adds no information here** (SHM=1 ≡ SHM=2). The replicas share V and therefore the bonus, so once the bonus is on
  they are pulled toward the same edges, and averaging presence over correlated chains estimates the same thing as one chain. Keeping
  the replicas independent would need a separate V per replica (2 MB each) and no shared bonus. That is essentially the earlier
  two-run contraction (g1/g2), which was neutral with windows.

## What I would try next (not population)
- The time curve says the mid-run phase is where compute is most valuable. Speedups there (cheaper segment selection and apply, which
  the fleet found dominate run time) are a more direct route than extra chains.
- From bb1: tests 12/25 are converged on judge-faithful span-0.3 proxies, and 9/22 are not budget-bound. Re-fitting the proxies for
  9/22 (structured S plus a steeper cost) may show whether those tests hide search headroom at all.

## Files
- `run.sh NAME "ENV..." "seeds"`: run sol_pt on the loose set and compare paired against g4.
- `cmp.py`: paired statistics.
- Raw runs are in `runs/` (git-ignored).
