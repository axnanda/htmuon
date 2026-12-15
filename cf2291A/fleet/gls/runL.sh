#!/bin/bash
# runL.sh TAG "ENV" SEEDS : sol_gls(ENV) vs sol_loo on v2 loose (9 tests x inst seeds 1,2)
D=/home/user/htmuon/cf2291A/proxy2/inst
L=$(for t in 02 06 10 14 15 23 01 11 19; do for s in ${IS:-1 2}; do echo $D/p${t}_s$s.txt; done; done)
./pair.sh r/${1}_L "$3" "../../sol_loo|" "../../sol_gls|$2" $L > /dev/null 2>&1; python3 summ.py r/${1}_L
