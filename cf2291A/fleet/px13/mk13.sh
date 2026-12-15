#!/bin/bash
# Builds the test-13 stand-in instances fleet/px13/inst/{A,R,N}_s{1,2,3}.txt (needs numpy). Deterministic.
#   A: agent-level ("additive") S and R: most variance is row+column effects that no order can exploit
#   R: same with the agent factor only on the predecessor (row-only)
#   N: narrow S ~ N(50,6), R ~ N(0.5,0.09) entries + short-span precedence (pairs at most 4 apart in the hidden order)
# All: N=500, M=526, 80% full windows (others +-U(0,0.1N) around a hidden order), Smith/B=0.613, corr(S,R)~0.3,
# Q ~ U(0,96) (judge mean Q 47.9), hidden order = Smith order with noise so that cost(hidden)=kappa*B.
cd "$(dirname "$0")"; mkdir -p inst
for s in ${SEEDS:-1 2 3}; do
python3 gen13.py inst/A_s$s.txt aS=0.996 aR=0.96 cA=0.3 cE=0.3 Qmax=96 kappa=0.70 seed=$s &
python3 gen13.py inst/R_s$s.txt aS=0.97 aR=0.93 cA=0.3 cE=0.3 rowonly=1 Qmax=96 kappa=0.68 seed=$s &
python3 gen13.py inst/N_s$s.txt Sm=norm Ssd=6 Rm=norm Rsd=0.09 cE=0.3 Qmax=96 spanAbs=4 kappa=0.66 seed=$s &
wait
done
