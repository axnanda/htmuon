#!/bin/bash
# bench_t50.sh : re-decision at TL=5.0 (judge ~1.0-1.2x these containers) on proxy v2.1, on top of v5. One test build (t5) with every
# candidate behind its own switch; f5_off == v5. A/B: candidate off -> on, on the files where it acts.
cd "$(dirname "$0")"; export TL=5.0; V=$(readlink -f ../../proxy21/inst)
f(){ for t in "$@"; do ls $V/p${t}_s[1234].txt; done; }
./pair.sh runs/T50_spw  "121 122 123 124" bin/f5_off bin/f5_spw $(ls $V/p10_s[1-8].txt $V/p23_s[1-8].txt)
./pair.sh runs/T50_spb  "121 122 123 124" bin/f5_off bin/f5_spb $(ls $V/p10_s[1-8].txt $V/p23_s[1-8].txt)
./pair.sh runs/T50_spr  "121 122 123 124" bin/f5_off bin/f5_spr $(ls $V/p10_s[1-8].txt $V/p23_s[1-8].txt)
./pair.sh runs/T50_gls  "121 122" bin/f5_off bin/f5_gls $(f 03 04 05 08 09 12 16 17 18 21 22 25)
./pair.sh runs/T50_termt "121 122" bin/f5_off bin/f5_termt $(f 03 04 08 16 17 21)
./pair.sh runs/T50_gap60 "121 122" bin/f5_gap0 bin/f5_off $(f 02 06 10 14 15 23)
./pair.sh runs/T50_midw  "121 122" bin/f5_midw0 bin/f5_off $(f 05 09 12 18 22 25)
./pair.sh runs/T50_scan  "121" bin/f5_scan0 bin/f5_off $(f 01 02 06 10 11 13 14 15 19 23)
echo T50DONE
