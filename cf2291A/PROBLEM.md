# Codeforces 2291A — Multi-Agent Collaboration Routing (statement, transcribed)

Time limit per test: **5 seconds**. Memory limit: **256 MB**. Optimization problem: any valid order is accepted, score depends on quality.

## Problem

There are `N` agents (1-indexed). Agent `i` has capability `Q_i` (real, 0..100), output length `O_i` (int, 0..50000),
input-token price `pin_i` (int, 1..10000), output-token price `pout_i` (int, 1..10000).

An execution order is a permutation `π = (π_1..π_N)`; `pos(i)` is the position of agent `i`.

For each ordered pair of distinct agents `(i, j)`: `S[i][j]` (0..100) is the collaboration gain and `R[i][j]` (0..1) the
error-propagation risk **when `j` is executed immediately after `i`**. Only consecutive agents contribute. Both matrices are
directed (not symmetric). `S[i][i] = R[i][i] = 0`.

Evaluation of an order:

* Token propagation: the request has `L0` tokens. The agent at position `k` receives the request plus the outputs of all earlier
  agents: `T_k = L0 + sum_{h<k} O[π_h]`.
* Token cost: `Cost_k = pin[π_k] * T_k + pout[π_k] * O[π_k]`, `Cost = sum_k Cost_k`.
* Precedence constraints: each given `u -> v` requires `pos(u) < pos(v)`.
* Position intervals: each agent has `[l_i, r_i]` and needs `l_i <= pos(i) <= r_i`.
* Budget: `Cost <= B`.

Every agent appears exactly once. Violating permutation / precedence / interval / budget = invalid = 0 points for that test.

## Input

```
N L0 B                      (1<=N<=500, 1<=L0<=200000, 1<=B<=1e15)
N lines: Q_i O_i pin_i pout_i
N lines: matrix S (N reals per line)
N lines: matrix R (N reals per line)
M                           (0<=M<=5000)
M lines: u v                (u must run before v; DAG; edges distinct)
N lines: l_i r_i            (1<=l_i<=r_i<=N)
```

Reals: 1-3 digits, optional '.', then 1-3 digits. No sign, no exponent. Tokens are separated by arbitrary ASCII whitespace
(spaces, tabs, newlines) — do not rely on line breaks. At max size the matrices have 500000 reals: use buffered input.
It is guaranteed that at least one order satisfies precedence + intervals + budget.

## Output

Exactly `N` integers `π_1..π_N` separated by whitespace. Nothing else.

## Scoring (per test)

```
Q    = sum_i Q_i                               (constant)
G    = sum_{k=1..N-1} S[π_k][π_{k+1}]
E    = sum_{k=1..N-1} R[π_k][π_{k+1}]
Cost = sum_k ( pin[π_k]*T_k + pout[π_k]*O[π_k] )
U    = Q + 100*(N-1)
Points = 100 * (Q+G)/U * exp(-Cost/B) * exp(-0.002*E)        (if U == 0 the quality factor is 1)
```

So log(Points) = const + ln(Q+G) − Cost/B − 0.002·E. Points are in [0,100] per test, computed directly (not normalised against
anybody else). Cost == B gives a factor e^-1, not zero. Cost > B gives 0.

Statement remarks worth keeping in mind:

* "The cumulative risk E grows with the route length; on the largest tests, the risk factor can be as small as
  e^(−0.002·499) ≈ e^−1, so risk can be comparable to collaboration gain and token cost."
* "The final tests include controlled families in which each of these three order-dependent terms matters."
* Each test judged independently; invalid / TLE / RE / MLE on a test = 0 for that test only.
* **Total score = sum of per-test points.** Preliminary testset: **25 tests**. Final testset: **100 tests**; every preliminary
  test has exactly four final siblings with the same agent count `N` and generator family but fresh seeds.
* "Only the last submission with a positive score (> 0 points) is used for system testing; all other submissions are ignored."

## Samples

Sample 1 input:
```
4 10 150
20.0 4 1 2
18.0 2 3 1
25.0 6 2 1
15.0 1 1 1
0 3 15 2
8 0 7 1
4 5 0 12
1 1 1 0
0 0.08 0.04 0.10
0.03 0 0.06 0.09
0.07 0.05 0 0.02
0.10 0.10 0.10 0
2
1 3
3 4
1 3
1 2
2 3
4 4
```
Sample 1 output `2 1 3 4` → Cost 113/150, G=35, E=0.09, points ≈ 14.07149.

Sample 2 input:
```
3 1 302
1 100 1 1
0 0 100 1
0 0 100 1
0 0 0
0 0 0
0 0 0
0 0 0
0 0 0
0 0 0
0
1 3
1 3
1 3
```
Sample 2 output `2 3 1` → cost 301 <= 302 (budget is 1 above the minimum possible cost: tight budgets exist), ≈ 0.18363 points.

## Leaderboard snapshot (preliminary, 25 tests, ~2h10m into a multi-day contest, 3022 accepted participants)

```
1  914.013    2  913.420    3  913.013    4  912.576    5  912.455
6  912.434    7  912.243    8  912.149    9  912.056   10  911.999
...          20  911.280
```
Top ≈ 36.56 points/test on average. Spread between rank 1 and rank 20 is 0.3 %. Our own score on the judge is **not yet known**
(no submission has been reported back). The judge (Codeforces) is not reachable from the agents' containers.
