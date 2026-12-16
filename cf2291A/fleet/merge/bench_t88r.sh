#!/bin/bash
# bench_t88r.sh : rev's parts at TL=8.8 on the v2 N<200 files (p07, p20, p24). A = v3 with a part off, B = v3.
cd "$(dirname "$0")"; export TL=8.8; V=$(readlink -f ../../proxy2/inst)
F="$(for t in 07 20 24; do ls $V/p${t}_s[1234].txt; done)"
./pair.sh runs/T88r_both "83 84" bin/k_rev0 bin/v3full $F
./pair.sh runs/T88r_fq   "83 84" bin/k_fq0  bin/v3full $F
./pair.sh runs/T88r_pbx  "83 84" bin/k_pbx0 bin/v3full $F
echo T88RDONE
