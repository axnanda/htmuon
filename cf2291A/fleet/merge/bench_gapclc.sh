#!/bin/bash
# bench_gapclc.sh : gap60 off vs on (v7 readable build) at TL=5.0 on loo's clustered test-6 stand-ins (gen6.py, specs_v21 test 06 +
# R=band:0.02:0.98 and clc=4:0.6 or clc=2:0.7 rank=1), 4 instances each x 8 seeds
cd "$(dirname "$0")"; export TL=5.0
./pair.sh runs/GC_gap60 "151 152 153 154 155 156 157 158" bin/g7_off bin/g7_on $(ls instclc/c4_s[1-4].txt instclc/c2_s[1-4].txt)
echo GCDONE
