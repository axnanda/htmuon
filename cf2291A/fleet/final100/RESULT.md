# fleet/final100 — robustness audit of sol_merge.cpp (claude/fleet-mid c6215e3) for the 100-test final

**Bottom line.**
- **Time and validity are safe** on everything I could construct: 367 instances plus 114 tight-budget siblings, at
  4.6 s, 2.2 s and 1.0 s of CPU, gave 0 invalid outputs and CPU 4.602–4.604 s per run.
- **The only issue is a gate that is too narrow:** the mid gate's `mr<=4.&&(ff>=.375||sb<.87)`.
  - It creates a cliff: a test-3/16 sibling with Smith/B ≥ 0.87 loses +0.28%.
  - It also keeps a gain away from six families. On tests 5, 9, 12, 18, 22 and 25 the mid schedule is +0.11% … +0.22%.
- **One-line patch** (`midgate.patch`, gate → `midF=n>=150&&ff>=.12&&ff<.6&&nwm>=.03&&nwm<=.25&&mr>=.5;`): verified
  **+0.106% ± 0.017 (6.3 se), 38/48 instances** on those families. It is byte-identical elsewhere and passes all gates.
  Worth ≈ +0.18 judge points on the preliminary set, ≈ +0.7 on the final, and it removes the cliff.

## 1. Time safety

- **Early exits are starvation, not a code path.** The candidate can stop before TL only through:
  - the clock `now() = max(cpu, wall − 1 s)`, which stops a starved process at 5.6 s wall;
  - a restart branch for N < 200 when no feasible start exists.

  For N ≥ 200 there is one run, ended by time only. Tests 2 (N=400) and 23 (N=500) at 3,250 / 2,390 ms are therefore
  the wall cap under CPU starvation, the same pattern as the 2.2–3.4 s judge runs noted in FLEET.md.
- **Measured cost of starvation** (fleet/gap, 8 large proxies × 2 seeds): 2.2 s CPU −0.32% ± 0.12; 3.4 s −0.13% ± 0.07.
  Keep the 5.6 s cap; fleet/rev §6 has the analysis and a probe design for the unknown wall limit.
- **Worst-case CPU** (`cpurun.py`, wait4 user+sys, 4 parallel on 4 cores): 367 runs, CPU **4.602–4.604 s**, wall at most
  4.855 s, 0 invalid, 0 non-zero exits. The pool:
  - 100 v2 proxies, 50 old proxies, main 56 / small 49 / tight 16 / pinned 24;
  - 72 adversarial instances (`gen_adv.py`, N=500 unless tiny): M = 5000 dense (± narrow windows ±2, span 10); single
    chain and 10 chains; everything pinned; half pinned with an exact budget; Smith-exact and Smith+1 budgets, with
    windows ±5 and M=1000; near-Smith exact budgets with M = 5000; maximum values (O 50000, pin/pout 10000,
    L0 200000, about 1.3e14 cost) with exact and loose budgets; O = 0; S = 0 with Q = 0; all-tie S = 100 / R = 0;
    99% sparse S with Q = 0; B = 1e15; windows ±1 / ±0 everywhere; N = 2, 3, 4, 7 with exact and +1 budgets.
- 5 s is never approached.

## 2. Hard starts: tight-budget siblings (`inst_tight`, 114 instances)

- gen.cpp families 7/8/9: budget equals the exact minimum cost; family 9 adds dense precedence and narrow windows.
  N = 20/50/100/200/350/500 × 5 seeds.
- 12/25-family siblings (gen5, the v2 specs) at Smith/B = 0.995 / 0.999 / 1.0 × 3 seeds.
- Test-20 family at κ = 1.0 with 8 pinned, and test-7 family at κ = 1.0, × 3 seeds.

Result: **0 invalid at TL 4.6, 2.2 and 1.0 s.** Phase 0 always reaches feasibility, even in a 1 s, heavily starved run.

Not reproduced: sol_r1's chain + window + constrained-minimum-budget class, which needs the unknown constrained
minimum. No judge family has chain precedence with an exact budget. The bb1 insurance left out of the merge would cover
that class if space allows.

## 3. Gates: siblings just inside and outside each threshold

Concurrent pairs with the readable build (`MIDF` / `LAMG` forced), 8 instances × 3 seeds each, % log score, feature on
vs off:

| gate boundary | instances | feature on vs off | verdict |
|---|---|---|---|
| mid, Smith/B < 0.87, **inside**: 9/22-type at 0.86 | gen5 v2 09/22 specs | +0.051% ± 0.032 | not harmful |
| mid, **outside**: 3/16-type at 0.88 (gate off) | v2 03/16 specs | **+0.275% ± 0.067**, 8/8 | **cliff**: siblings of 3/16 crossing 0.87 lose this |
| mid at the real 9/22 parameters (gate off) | v2 09/22, 2 instance sets × 3 seeds | **+0.141% ± 0.021 (6.6 se)**, 8/8 | gate keeps a gain away |
| mid at real 5/18 (excluded by m/n ≤ 4; m/n ≈ 5) | v2 05/18 | **+0.222% ± 0.026 (8.7 se)**, 8/8 | gate keeps a gain away |
| mid at real 12/25 (m/n ≈ 11) | v2 12/25 | **+0.109% ± 0.025 (4.4 se)**, 8/8 | gate keeps a gain away |
| loo, Smith/B ≤ 0.75, **inside** (0.74) | v2 02/06 specs | +0.088% ± 0.079 | not harmful |
| loo, **outside** (0.76) | v2 02/06 specs | +0.090% ± 0.073 | no real cliff (small) |

Gates that cannot flip on siblings, because N is fixed per family: loo N ≥ 350, mid N ≥ 150, bonus/controller N ≥ 200,
rev N < 200, restarts by N.

Gates whose families sit far from the threshold:

| gate | threshold | where the families sit |
|---|---|---|
| full-window fraction | 0.12 / 0.6 | 0.25 / 0.5 / 0.8, binomial sd ≈ 0.02 |
| loo corr(S,R) | 0.15 | 0 or +0.3 (test 13) |
| sparse (in merge v2) | 50% zeros | 80% vs ≤ 1.2% |
| mid nwm | [0.03, 0.25] | ≈ 0.1 |

After the patch the 50%-full families (4, 12, 17, 25) all take mid, which removes the coin-flip `mixed` / scan decision
for them (`restricted*2 <= n` at exactly 50%).

## 4. The patch (`midgate.patch`, against sol_merge.cpp c6215e3; the same line exists in sol_merge_full.cpp)

```
- midF=n>=150&&ff>=.12&&ff<.6&&nwm>=.03&&nwm<=.25&&mr>=.5&&mr<=4.&&(ff>=.375||sb<.87);
+ midF=n>=150&&ff>=.12&&ff<.6&&nwm>=.03&&nwm<=.25&&mr>=.5;
```

| check | result |
|---|---|
| gate decisions changed | exactly tests 5, 9, 12, 18, 22, 25 (v1 s1–2 and v2 s1–4); nothing else |
| A/B patched vs original, fresh instances (v2 specs seeds 31–34, solver seeds 7–9) | **+0.111% ± 0.024 (4.7 se)**, 18/24 |
| A/B on the v2 proxies of those tests (solver seeds 7–8) | **+0.101% ± 0.025 (4.1 se)**, 20/24 |
| pooled | **+0.106% ± 0.017 (6.3 se)**, 38/48 |
| per family, fresh / v2 | 05 +0.13/+0.21, 09 +0.14/+0.04, 12 +0.04/+0.08, 18 +0.16/+0.15, 22 +0.14/+0.08, 25 +0.07/+0.05 |
| byte-identity, MAXIT 300k seed 5, 114 unaffected proxies (v1 + v2) | 114/114 identical |
| validity at TL 4.6 (adversarial 72 + tight 114 + main/small/tight/pinned) | 331 runs, 0 invalid, CPU ≤ 4.604 s |
| stress 600 × N ≤ 14 at 0.03 s, 200 × N ≤ 130 at 0.15 s | 0 bad / 0 bad |
| samples | 14.0714859355 + 0.1836316438 |
| MinGW 13 | compiles |
| size | 61,300 bytes |

Why the narrow gate existed: to keep 9/22 "exactly as before" because they were thought to bind the budget. fleet/pxb
showed they do not (C/B 0.91–0.93 of B on the judge), and the v2 stand-ins that reproduce the judge numbers gain from mid.

## Files

- `cpurun.py`: CPU, wall and validity runner.
- `gen_adv.py`: adversarial generator.
- `pv2/`: copies of fleet/pv2's gen5 / gen13 / mk.sh / specs.
- CSVs:
  - `cpu_merge.csv`, `tight_tl{46,22,10}.csv`, `val_p1.csv`: time and validity runs;
  - `gate_*.csv`: gate A/Bs;
  - `p1_fresh.csv`, `p1_v2.csv`: patch A/Bs.
- `midgate.patch`.
- Instances are not committed (deterministic generators).
