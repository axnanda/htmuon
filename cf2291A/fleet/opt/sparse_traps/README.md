# Sparse traps (family 10 of proxy v2.1 at small N): instances, stalled annealer orders, exact optima

Instances (gen5 = `bin/gen5.py` from claude/fleet-bb2 fleet/pv2, family-10 parameters with M scaled by N/500):
- `n20_i4.txt`: `gen5.py OUT 20 22 0.80 0.613 0.630 S=sparse:0.8:0:100 Q0=1 R=band:0.04:0.96 seed=1004`
- `n16_i6.txt`: `gen5.py OUT 16 17 0.80 0.613 0.630 S=sparse:0.8:0:100 Q0=1 R=band:0.04:0.96 seed=1006`

Orders (1-based, one line): `*.anneal_sK.txt` = sol_merge v3 (`../merge3_rec_tool.cpp`, which is v3 plus hooks) run with
`MAXIT=45000*N SEED=K ADAN=1 GSN=1 RUNS=1` (45000 sweeps/agent = the per-agent effort of an 8.8 s run at N=500, with the
N>=200 machinery forced on); `*.opt.txt` = exact optimum (`../dpx.cpp`, layered label DP, N <= 25; same result as
`../dpexact_ord.cpp`).

| instance | seed 1 | seed 2 | optimum |
|---|---|---|---|
| n20_i4 | 18.0696 (-5.49%) | 18.2996 (-4.29%) | 19.1195 |
| n16_i6 | 11.8619 (-2.18%) | 12.1257 (= opt) | 12.1257 |

Nonzero-S links (`a=S=b`, `.` = S 0):
```
n20_i4 stalled  5 . 3 . 8=40=9=98=12=89=15 . 18=59=1=20=19=98=16 . 7 . 6 . 11 . 13=92=20 . 14=31=17=62=4=68=10=55=2   G=710
n20_i4 optimum  3=94=2 . 8=40=9=98=12=89=15 . 5=35=18=59=1 . 7 . 6 . 19=98=16=42=13=92=20 . 11 . 14=31=17=62=4=68=10  G=806
n16_i6 stalled  2 . 15=80=12 . 14 . 6=21=9=97=1=33=11 . 16=67=7=45=8 . 4 . 13 . 10 . 5=2=3                           G=345
n16_i6 optimum  14=66=1=42=15=80=12 . 6=21=9=25=7=45=8 . 11 . 13=69=16=40=4 . 2 . 10 . 5=2=3                         G=389
```
The optimum re-links several chains at once at separated positions: in n20_i4, 2 leaves 10 (S 55) for 3 (S 94) at the
front, 5 joins 18 (S 35), the 1-19 link (S 20) is cut and 16-13 (S 42) made by moving 19 16 behind 7 6, and 11 moves.
In n16_i6, 1 leaves 9 (S 97) for 14 and 15 (66 + 42), 16 leaves 7 (67) for 13 and 4 (69 + 40), and 7 re-links to 9 (25).

Neighbourhood scan of the stalled orders (`../trapmoves.cpp`): no improving feasible move of ANY of these types:
insertion, swap, segment relocation (any length, plain or reversed), segment reversal, block exchange (1..4 x 1..4),
pair-with-pair, 3-agent rotation, two insertions, exact re-optimisation of any window of 6/8/10/12 consecutive positions
(iterated to a fixed point). The smallest window that escapes is 14 of 16 positions (n16_i6). For n20_i4 no window of
16 of 20 positions escapes. These are global re-linking traps, not something one missing local compound move fixes.
