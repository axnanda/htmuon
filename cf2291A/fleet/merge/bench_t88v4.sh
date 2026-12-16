#!/bin/bash
# bench_t88v4.sh : final file (v4) against sol_g4 at TL=8.8 on proxy v2 (100 files) and the true test-13 model (gen4 S=corr:0.97, 8 files)
cd "$(dirname "$0")"; export TL=8.8
./pair.sh runs/T88_v4 "82" bin/sol_g4 bin/v4 $(ls ../../proxy2/inst/*.txt) $(ls inst13c/c13_s[1-8].txt)
echo T88V4DONE
