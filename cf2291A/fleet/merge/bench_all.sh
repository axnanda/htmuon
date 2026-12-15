#!/bin/bash
# bench_all.sh : simultaneous paired benchmarks for the final merge (see RESULT.md); outputs in runs/B*
cd "$(dirname "$0")"; C=$(readlink -f ../..)
OLD="$(ls $C/proxy/inst/p*_s[12].txt) $(ls $C/fleet/mid/pinst/p03q_s[1234].txt $C/fleet/mid/pinst/p16q_s[1234].txt)"
V2="$(ls $C/proxy2/inst/p*_s[1234].txt)"
LOOSE="$(for t in 02 06 10 13 14 15 23; do ls $C/proxy/inst/p${t}_s[12].txt; done) $(for t in 02 06 10 14 15 23; do ls $C/proxy2/inst/p${t}_s[1234].txt; done)"
./pair.sh runs/B1_old_g4_merge "31 32 33 34" bin/sol_g4 bin/sol_merge $OLD
./pair.sh runs/B2_v2_g4_merge "31 32" bin/sol_g4 bin/sol_merge $V2
./pair.sh runs/B3_old_spd2_merge "31 32" bin/ref_spd2 bin/sol_merge $OLD
./pair.sh runs/B4_v2_spd2_merge "31 32" bin/ref_spd2 bin/sol_merge $V2
./pair.sh runs/B5_loose_scan_merge "31 32" bin/ref_scan bin/sol_merge $LOOSE
echo ALLDONE
