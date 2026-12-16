#!/bin/bash
# bench_t88m2.sh : mid as a whole again (MIDF=0 vs v3) at TL=8.8 with the component runs' seeds 85-86, for a like-for-like comparison
cd "$(dirname "$0")"; export TL=8.8; V=$(readlink -f ../../proxy2/inst)
./pair.sh runs/T88_mid2 "85 86" bin/k_mid0 bin/v3full $(for t in 03 04 08 16 17 21; do ls $V/p${t}_s[1234].txt; done)
echo T88M2DONE
