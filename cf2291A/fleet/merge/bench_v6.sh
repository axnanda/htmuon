#!/bin/bash
# bench_v6.sh CAND_FULL_BIN : tune's loose-sparse set on top of v5 at TL=8.8 on proxy v2.1 p10/p23 (4 instances x 8 seeds = 64 pairs each).
# The candidate readable build must restore v5 with TLSB=0 TLSR=0. A/B: v5-equivalent -> whole; -> bonus level only; -> the rest only.
cd "$(dirname "$0")"; export TL=8.8; V=$(readlink -f ../../proxy21/inst); C=$(readlink -f $1); H=$(pwd)
w(){ printf '#!/bin/sh\n%s exec %s "$@"\n' "$2" $C > bin/w6_$1; chmod +x bin/w6_$1; }
w off "TLSB=0 TLSR=0"; w whole ""; w bonus "TLSR=0"; w rest "TLSB=0"
F="$(ls $V/p10_s[1234].txt $V/p23_s[1234].txt)"; SD="101 102 103 104 105 106 107 108"
./pair.sh runs/V6_whole "$SD" bin/w6_off bin/w6_whole $F
./pair.sh runs/V6_bonus "$SD" bin/w6_off bin/w6_bonus $F
./pair.sh runs/V6_rest  "$SD" bin/w6_off bin/w6_rest  $F
echo V6DONE
