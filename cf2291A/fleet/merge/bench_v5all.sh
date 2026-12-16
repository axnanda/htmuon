#!/bin/bash
# bench_v5all.sh : v5 against sol_g4 at TL=8.8 on all of proxy v2.1 (100 files, one seed)
cd "$(dirname "$0")"; export TL=8.8
./pair.sh runs/V5_all "93" bin/sol_g4 bin/v5 $(ls ../../proxy21/inst/*.txt)
echo V5ALLDONE
