# fleet/lam: the cooling schedule from first principles

(Round 2 — panel briefs 1 and 4, event rate at fixed temperature and vacancy floor — is in `RESULT2.md`.)

**Result: negative.** No schedule beats `sol_g4`'s acceptance-rate controller, and I found the reason. Equilibrium
measurements of the engine say the best schedule for a fixed budget is a constant-thermodynamic-speed schedule. On this
engine that schedule means "keep the structural relaxation time proportional to the elapsed time", and `sol_g4`'s
controller already does that. I implemented the theory schedule as an online controller (`sol_lam.cpp`, `SCH=1`). It
ties g4:

* bonus off, 90 pairs: **+0.000 ± 0.036 %**
* bonus on, 90 pairs: **+0.011 ± 0.029 %**
* bonus on, all 50 proxies, fresh seeds 11–13, 150 pairs: **−0.008 ± 0.022 %**

Lam–Delosme-type allocations are worse (−0.02 … −0.06 %), and the modified-Lam schedule is −0.68 %. The endgame is
flat. A zero-temperature full-scan greedy descent at the end adds nothing (+0.011 ± 0.033 %). Periodic zero-temperature
quenches looked like +0.054 ± 0.022 % on the selection seeds but came out at +0.018 ± 0.021 % on fresh seeds, so that is
not a gain either.

`sol_lam.cpp` is `sol_g4.cpp` plus environment knobs. Its default output is byte-identical to `sol_g4` at fixed `MAXIT`
(checked on six proxies). **Recommendation: keep `sol_g4`.** The ~1 % we still need cannot come from the schedule. It has
to come from shortening the relaxation time near T_g (moves, or landscape memory like the bonus). Details below.

All percentages are paired means of 100·ln(points_variant / points_g4) at the same run seed, ± the standard error over
pairs. Runs used the CPU-time limit of 4.6 s, four solver processes on four cores, and paired jobs ran at the same time.
"Target set" = the 15 loose and mid tests named in the brief (p01 02 06 10 11 14 15 19 23 03 04 16 17 08 21), both
instance seeds, 30 files.

## 1. Equilibrium statistics of the engine (`probe.cpp`, `anaprobe.py`, `data/probe_c1.txt`)

**Probe.** `probe.cpp` is `sol_g4` with the bonus, controller and quench switched off, run as a fixed-temperature
staircase. T/base steps from 0.8 down to 0.03 over 24 geometric levels, then back up (heating), with 20 M iterations per
level. Total run is about 2–3 min of CPU per instance. Per level the dump holds:

* F every 256 iterations;
* the number of accepted moves;
* 400 permutation snapshots.

**What `anaprobe.py` computes from the second half of each level:**

* mean F, var F, and C = var F / T²;
* acceptance ρ;
* the integrated autocorrelation time τ_F (Sokal window);
* the edge-overlap decay q(lag), i.e. the fraction of agents whose successor is unchanged after the lag;
* drift (mean of the second half minus mean of the first half);
* cooling/heating hysteresis.

A level counts as equilibrated if the drift and the hysteresis are both below sd F and the edge overlap has decayed below
0.45 within half a level. "T_g" below is the lowest equilibrated level, i.e. the freezing point for 20 M-iteration levels.

| inst | T_g / base | C peak (T/base, C) | τ_F at T_g (iterations) | dlnτ/dlnT at T_g | ρ at T_g | β (τ ∝ ρ^−β) |
|---|---|---|---|---|---|---|
| p02 | 0.125 | 0.221, 585 | 2.7e5 | −7.5 | 0.97 % | 1.61 |
| p03 | 0.192 | 0.192, 828 | 1.8e5 | −8.8 | 2.6 % | 2.03 |
| p06 | 0.166 | 0.255, 855 | 1.4e5 | −7.1 | 1.6 % | 1.41 |
| p10 | 0.255 | 0.340, 955 | 1.9e5 | −7.8 | 1.2 % | 1.46 |
| p15 | 0.125 | 0.166, 809 | 5.6e5 | −8.0 | 0.92 % | 1.74 |
| p17 | 0.144 | 0.221, 721 | 5.8e5 | −8.9 | 0.89 % | 1.79 |
| p01 | 0.144 | 0.166, 472 | 1.1e5 | −7.4 | 1.8 % | 1.74 |
| p08 | 0.144 | 0.192, 331 | 4.6e5 | −8.6 | 2.0 % | 2.45 |

**Observations:**

* **C(T) is broad, and it peaks at 1.0–1.8 T_g.** The peak sits just above the freezing point. The fluctuation estimate
  var F / T² and the thermodynamic estimate −d⟨F⟩/dT agree wherever the levels are equilibrated (p03 at T/base 0.19–0.30:
  fluctuation estimate 656–735, thermodynamic estimate 686–733). Below T_g the measured C collapses: only intra-basin fluctuations are left.
* **The relaxation time is very steep near T_g.** τ ∝ T^−7…−9, about 3× per 13 % drop in T. In acceptance terms,
  τ ∝ ρ^−β with β = 1.4–2.5, mean 1.8. At high T the autocorrelation time is about one sweep (450–750 iterations at
  T/base = 0.8).
* **Freezing happens at ρ ≈ 0.9–2.6 % on every instance**, although T_g/base varies two-fold (0.125–0.255). This is why
  an acceptance-rate thermometer transfers across instances and T/base does not.
* **Time at high T is nearly worthless.** The whole 2–3 min cooling staircase ends at a best F about equal to g4's 4.6 s
  result with the bonus: +0.0002 … +0.003 on six instances, −0.0026 and −0.0027 on p03 and p17. It is clearly better than g4
  without the bonus (+0.002 … +0.023).
* **The iteration rate depends strongly on T.** It is 0.5–0.9 M it/s at T/base ≥ 0.5 and 3–6 M it/s near T_g. The time
  allocation below is therefore computed in CPU seconds.

## 2. Schedules from theory (`theory.py`, `data/theory_c1.txt`)

### The two rules

**Constant thermodynamic speed** (Salamon / Nulton / Andresen). This rule minimises entropy production for a fixed
duration. With relaxation time ε and C = var F / T² it gives dT/dt = −v·T / (ε·√C).

* The CPU time per unit ln T is w = ε·√C / rate.
* Equivalently, the mean energy should move by a fixed fraction v of σ_F per relaxation time.

**Lam–Delosme.** The rule is Δs = λ·G(ρ) / (σ·C) per move, with s = 1/T and G(ρ) = 4ρ(1−ρ)² / (2−ρ)². This gives
w = C^1.5 / (G(ρ)·rate). Lam implicitly assumes ε ∝ 1/G ≈ 1/ρ; the measured value is ε ∝ ρ^−1.75.

**Both rules expressed as acceptance-rate targets.** If ε ∝ ρ^−β and C, rate and dlnρ/dlnT are roughly constant,
integrating dt = w·d ln T gives a closed-form target:

```
ρ*(el) = ( ρ0^−β + (ρ1^−β − ρ0^−β) · el )^(−1/β)
```

* β ≈ 1.7 is constant thermodynamic speed (cts).
* β = 1 is the Lam allocation.
* β → 0 is a geometric target, which is what g4 uses (3 % → 0.4 %).

The exact cts curves computed from the fitted per-instance profiles collapse onto ρ ≈ ρ_end·el^−0.58, that is β ≈ 1.7.
When ε grows steeply, constant speed also means **ε(t) ∝ t: the relaxation time grows linearly with elapsed time.**

### Where the time goes, as fractions of the run in bands of T/T_g (`data/g4alloc.txt`)

| schedule | > 2 T_g | 2–1.5 | 1.5–1.2 | 1.2–1.0 | < T_g |
|---|---|---|---|---|---|
| cts, end at T_g (8 instances) | 0.00–0.05 | 0.06–0.11 | 0.21–0.26 | **0.58–0.70** | 0 |
| cts, end at 0.87 T_g | 0.00–0.02 | 0.02–0.05 | 0.07–0.11 | 0.23–0.27 | **0.54–0.65** |
| Lam, end at T_g | 0.00–0.24 | 0.18–0.26 | 0.25–0.34 | 0.28–0.40 | 0 |
| g4, bonus off (actual trace) | 0.00–0.01 | 0.00–0.01 | 0.00–0.21 | 0.05–0.39 | 0.41–0.94 |
| g4, bonus on (actual trace) | 0.00–0.01 | 0.01–0.05 | 0.03–0.73 | 0.08–0.70 | 0.12–0.47 |

**Where the time should be spent.** cts says to come down quickly, through and just past the specific-heat peak, and
then spend most of the budget in a narrow band 1.0–1.2 T_g, creeping down slowly toward where the system can no longer
follow.

**Where g4 spends it.** g4 does the same, with an even faster first descent: it reaches about 1.0–1.4 T_g by el ≈ 0.05.
With the bonus on, the controller holds T at about 1.0–1.6 T_g until 0.87, depending on the instance (T/base is nearly
flat: 0.15–0.20 on p02, 0.18–0.21 on p03).
The bonus holds the settled edges cold, so the controller heats the rest to keep the acceptance on target.

**Lam–Delosme** puts 25–45 % of the budget above 1.5 T_g. The staircase data say that time is wasted.

**Structural check** (`data/turnover/`). The fraction u of agents whose successor changed per 1 % of the run, times el,
stays roughly constant for el ≥ 0.3 (u·el ≈ 0.10–0.17) for both g4's controller and the cts controller with the bonus
off. Both therefore already realise ε ∝ t, i.e. constant thermodynamic speed. With the bonus on, u falls faster (held
edges).

## 3. Online controller in `sol_lam.cpp` and the paired tests

**What `SCH=1` does.** It keeps g4's feedback loop: T is adjusted every window of iterations so that the measured
acceptance follows the target. The only change is that the target becomes the power-law curve above, with knobs `CB`
(β), `CR0` (ρ0) and `CR1` (ρ_end). The statistic is estimated online, so the T scale adapts per instance; the theory
enters through β (measured) and ρ_end (scanned).

**Rejected alternative.** Estimating ε and σ_F directly online would need windows of more than 10 ε ≈ 1–5 M iterations
near T_g, a third of the run. That is too noisy to steer with, while acceptance is measured precisely within about 3 k
iterations.

**Other schedule knobs:**

* `SCH=2` is the modified Lam target (0.44 plateau, scaled by `LAMS`).
* `BRHO` re-expresses the bonus start in thermodynamic terms. The bonus may switch on only once the controller target has
  fallen below BRHO. ρ ≈ 2.5 % is where the edge lifetime (t50 ≈ 1e5 iterations) exceeds the presence-sampling interval,
  which is exactly g4's el = 0.10.
* The bonus removal is kept as a time fraction (`BFU`). It is the length of the bare-landscape endgame, not a temperature.

**Bare engine (`BON=0`), against the g4 controller with the bonus off.** Target set, seeds 1–3 (90 pairs) or 1–2 (60):

| variant | mean ± se |
|---|---|
| cts, β 1.7, ρ_end 0.006 | **+0.000 ± 0.036 (90)** |
| cts, ρ_end 0.004 | −0.049 ± 0.047 |
| cts, ρ_end 0.009 | −0.225 ± 0.055 |
| Lam-like, β 1, ρ_end 0.006 | −0.055 ± 0.042 |

**Product engine (bonus on), against g4.** Target set:

| variant | mean ± se |
|---|---|
| cts, β 1.7, ρ_end 0.0075 | **+0.011 ± 0.029 (90 pairs)** |
| cts, ρ_end 0.006 / 0.009 / 0.004 | −0.166 ± 0.037 / −0.071 ± 0.038 / −0.301 ± 0.047 |
| β 1.3, ρ_end 0.006 | −0.045 ± 0.029 |
| Lam-like, β 1, ρ_end 0.006 | −0.018 ± 0.037 |
| cts ρ_end 0.009 + bonus start by ρ* ≤ 2.45 % | −0.121 ± 0.049 |
| Lam-like + bonus start by ρ* ≤ 2.45 % | −0.041 ± 0.031 |
| modified Lam (plateau 4.4 %) | **−0.680 ± 0.091** |
| g4 with the bonus off (value of the bonus) | −0.545 ± 0.049 (90) |

**Confirmation, all 50 proxies, fresh seeds 11–13 (150 pairs):** the cts controller (ρ_end 0.0075) is
**−0.008 ± 0.022** (test-clustered se 0.021), with 70 wins out of 150. Totals per seed for g4 against cts were
1856.58 / 1856.58, 1856.62 / 1856.49 and 1856.64 / 1856.37. zero_or_invalid = 0 in every run.

**Reading.** In the bare engine the theory schedule is g4. With the bonus, the optimum of the cts family (ρ_end 0.0075)
also equals g4, and any member that is colder in mid-run loses. The bonus wants the free part hotter than the
bare-engine optimum. Moving the bonus start to the thermodynamically equivalent point does not help.

## 4. Endgame (bonus on, target set, against g4)

| variant | mean ± se (pairs) |
|---|---|
| final quench at 0.1·T (default 0.2) | −0.041 ± 0.041 (60) |
| final quench at 0.4·T | −0.023 ± 0.035 (60) |
| no reset-to-best quench (`AQF=0`) | +0.002 ± 0.032 (90) |
| quench over the last 6 % (default 3 %) | −0.033 ± 0.041 (60) |
| zero-T systematic full scan, last 1 % (`GRD=0.01`) | +0.011 ± 0.033 (90) |
| zero-T systematic full scan replacing the quench, last 3 % | −0.042 ± 0.040 (60) |
| bonus removal at 0.92 / 0.82 (default 0.87) | +0.041 ± 0.032 (90) / −0.059 ± 0.043 (60) |

All of these are flat. This is what the staircase predicts: below T_g the whole remaining descent is worth about 3e-4 in
log score (0.03 %), and best-tracking plus the 3 % quench already collects it.

**Periodic zero-T quench** (inherent-structure sampling, `PQN`/`PQM`/`PQK`). Ten quenches of 30 k iterations each between
el 0.3 and 0.85, from the current state with the bonus off, after which the state is restored:

* Selection (target set, seeds 1–5, 150 pairs): +0.054 ± 0.022. Almost all of it came from p06 and p10.
* Fresh seeds 11–13, all 50 proxies: **+0.018 ± 0.021**.
* Keeping the quenched state instead of restoring it: +0.047 ± 0.034 (90 pairs, selection only).

Not a gain. The diagnostic explains why: the quench lifts the current state by 1–6e-3, but the current state sits 2–4e-3
below best-so-far under the bonus, so a quench rarely sets a new best.

## 5. What failed, and what I would do next

**Everything I tried on the schedule is neutral or negative:**

* the theory schedules: cts at four end points and β = 1.3;
* the Lam allocation, and modified Lam;
* the bonus start re-expressed in ρ terms;
* the final temperature and quench length;
* the zero-T greedy full scan;
* periodic quenches.

The reason is structural. g4's controller already realises constant thermodynamic speed (ε ∝ t), and its endpoint is at
the optimum of that family.

**Where the remaining ~1 % has to come from.** The measured τ ∝ T^−8 near T_g means that 13× more time (g4 at 60 s is
+0.7 %) buys only a ~30 % lower freezing temperature. Gains have to come from lowering ε near T_g, not from distributing
the time differently. The bonus is the one mechanism that does this: it is worth +0.55 %, about the same as a 30×
longer slow anneal. Directions I would try:

1. **Thermodynamics of the bonus engine itself.** Its stationary C, τ and turnover at fixed T with memory on. Then a
   bonus strength that follows its own constant-speed rule, instead of the fixed cap 0.3·base.
2. **Moves whose acceptance does not collapse at T_g.** β ≈ 1.75 says relaxation is limited by rare collective
   rearrangements. Block moves that respect the backbone are the natural candidate.
3. **Parallel tempering between about 1.3 T_g and T_g.** τ differs by 10–20× there, but each replica gets only part of
   the budget. Not tried.

## Files and reproduction

| file | what |
|---|---|
| `../../sol_lam.cpp` (60,529 bytes) | g4 + knobs; default byte-identical to g4 at fixed `MAXIT` |
| `mkprobe.py` → `probe.cpp`, `trace.cpp` | probe build from `sol_g4.cpp` |
| `runprobe.sh`, `anaprobe.py`, `theory.py`, `g4alloc.py` | staircase runs, per-level statistics, theory schedules, allocation of traced runs |
| `bench.sh`, `cmp.py` | paired benchmark (jobs of the same file and seed run concurrently) and comparison (pair se, test-clustered se, groups) |
| `data/probe_c1.txt`, `data/theory_c1.*`, `data/g4alloc.txt` | statistics and theory output |
| `data/traces/`, `data/turnover/` | g4 and cts traces: T, ρ, F, best, turnover |
| `data/results.csv`, `data/cmp_all.txt` | every benchmark run (2,400 rows) and all comparisons |

**`sol_lam.cpp` knobs** (defaults reproduce g4):

* `SCH` (0 g4 / 1 power-law target / 2 modified Lam), `CB`, `CR0`, `CR1`, `LAMS`;
* `BON`, `BST`, `BFU`, `BGB`, `BRHO`;
* `GRD`, `PQN`, `PQA`, `PQB`, `PQM`, `PQK`;
* `TRACE=k` prints el, T/base, ρ, F, best, bonus flag, CPU time and turnover every 1/k of the run.

The theory controller is `SCH=1 CB=1.7 CR0=0.3 CR1=0.0075`.

**Gates for `sol_lam`** (defaults):

* samples 14.0714859355 + 0.1836316438 = 14.2551175793;
* compiles with x86_64-w64-mingw32-g++ 13 at `-O2 -std=c++20`;
* CPU 4.57–4.59 s user + 0.01–0.04 s sys;
* tight 348.815, pinned 743.745, small 1662.362, zero_or_invalid = 0 on all three, and on every proxy run above.

**Commands:**

```
python3 fleet/lam/mkprobe.py && g++ -O2 -std=c++20 -o fleet/lam/probe fleet/lam/probe.cpp
cd fleet/lam && PT0=0.8 PT1=0.03 PNL=24 PUP=1 PIT=20000000 ./runprobe.sh OUTDIR "p02_s1 p06_s1 ..." && python3 theory.py OUTDIR/*.bin
./bench.sh OUT "1 2 3" "$(cat tgt.txt)"   # tgt.txt = the 30 target files "g4=sol_lam:" "cts75=sol_lam:SCH=1,CB=1.7,CR0=0.3,CR1=0.0075" && python3 cmp.py OUT g4 cts75 --per
```
