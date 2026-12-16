#!/bin/bash
# bench_v5scan.sh : scan on/off at TL=8.8 on the v2.1 files where scan acts without loo (01 11 19 at N<350, and 13)
cd "$(dirname "$0")"; export TL=8.8; V=$(readlink -f ../../proxy21/inst)
./pair.sh runs/V5_scan "94 95" bin/q_scan0 bin/v5full $(for t in 01 11 19 13; do ls $V/p${t}_s[1234].txt; done)
echo V5SCANDONE
