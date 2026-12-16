#!/bin/bash
# bench_v6b.sh : confirmation on fresh v2.1 instances (p10/p23 s5-8) and fresh seeds: tune's set without the bonus raise ("rest")
# and the whole set, both against v5 (TLSB=0 TLSR=0), TL=8.8, 64 pairs each
cd "$(dirname "$0")"; export TL=8.8; V=$(readlink -f ../../proxy21/inst)
F="$(ls $V/p10_s[5678].txt $V/p23_s[5678].txt)"; SD="111 112 113 114 115 116 117 118"
./pair.sh runs/V6b_rest  "$SD" bin/w6_off bin/w6_rest  $F
./pair.sh runs/V6b_whole "$SD" bin/w6_off bin/w6_whole $F
echo V6BDONE
