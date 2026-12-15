#!/bin/bash
# run.sh TAG "ENV" SEEDS [old] : sol_gls(ENV) vs sol_loo, concurrent pairs, v2 (or old proxies) loose + mid sets
TAG=$1; ENVS="$2"; SEEDS="$3"; D=/home/user/htmuon/cf2291A/proxy2/inst; [ "$4" = old ] && D=/home/user/htmuon/cf2291A/proxy/inst
L=$(for t in 02 06 10 14 15 23 01 11 19; do for s in ${IS:-1 2}; do echo $D/p${t}_s$s.txt; done; done)
M=$(for t in 03 04 05 08 09 12 17 18 21 22; do for s in ${IS:-1 2}; do echo $D/p${t}_s$s.txt; done; done)
./pair.sh r/${TAG}_L "$SEEDS" "../../sol_loo|" "../../sol_gls|$ENVS" $L > /dev/null 2>&1; python3 summ.py r/${TAG}_L
./pair.sh r/${TAG}_M "$SEEDS" "../../sol_loo|" "../../sol_gls|$ENVS" $M > /dev/null 2>&1; python3 summ.py r/${TAG}_M
