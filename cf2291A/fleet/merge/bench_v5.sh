#!/bin/bash
# bench_v5.sh : v5 candidates at TL=8.8 on proxy v2.1. A = v5 readable build with one candidate off by its knob, B = as is.
cd "$(dirname "$0")"; export TL=8.8; V=$(readlink -f ../../proxy21/inst)
f(){ for t in "$@"; do ls $V/p${t}_s[1234].txt; done; }
./pair.sh runs/V5_gap60  "91 92" bin/q_gap0   bin/v5cfull $(f 02 06 10 14 15 23)
./pair.sh runs/V5_midw   "91 92" bin/q_midw0  bin/v5cfull $(f 05 09 12 18 22 25)
./pair.sh runs/V5_termt  "91 92" bin/q_termt0 bin/v5cfull $(f 03 04 08 16 17 21)
echo V5DONE
