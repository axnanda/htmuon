#!/bin/bash
# bench_t88.sh : every merge piece re-measured at TL=8.8 (the judge is ~1.9x faster than these containers: judge 4.6 s ~ local 8.8 s).
# Concurrent pairs on proxy v2. A = the v3 readable build with that piece switched off by its env knob, B = the same build as is,
# on the files where the piece acts. spd2: sol_g4 vs spd2 alone. Overall: sol_g4 vs v3.
cd "$(dirname "$0")"; export TL=8.8; V=$(readlink -f ../../proxy2/inst); I13=$(readlink -f inst13c)
f(){ for t in "$@"; do ls $V/p${t}_s[1234].txt; done; }
./pair.sh runs/T88_loo   "81 82" bin/k_loo0    bin/v3full $(f 02 06 10 14 15 23)
./pair.sh runs/T88_mid   "81 82" bin/k_mid0    bin/v3full $(f 03 04 08 16 17 21)
./pair.sh runs/T88_sparse "81 82 83 84" bin/k_sparse0 bin/v3full $(f 10 23)
./pair.sh runs/T88_scan  "81 82" bin/k_scan0   bin/v3full $(f 01 02 06 10 11 13 14 15 19 23) $(ls $I13/c13_s[1-8].txt)
./pair.sh runs/T88_spd2  "81" bin/sol_g4 bin/ref_spd2 $(f 01 02 03 04 05 06 07 08 09 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 | grep "_s[12].txt")
./pair.sh runs/T88_gls   "81 82" bin/k_gls0    bin/v3full $(f 03 04 05 08 09 12 16 17 18 21 22 25)
./pair.sh runs/T88_rev   "81 82" bin/k_rev0    bin/v3full $(f 07 20 24)
./pair.sh runs/T88_xfer  "81 82" bin/k_xfer0   bin/k_xfer1 $(f 04 09 17 22 | grep "_s[12].txt")
./pair.sh runs/T88_all   "81" bin/sol_g4 bin/v3 $(ls $V/*.txt)
echo T88DONE
