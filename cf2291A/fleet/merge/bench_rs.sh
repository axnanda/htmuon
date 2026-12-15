#!/bin/bash
# bench_rs.sh : higher-power checks of the two doubtful pieces on both proxy sets (simultaneous pairs)
cd "$(dirname "$0")"; C=$(readlink -f ../..)
REVF="$(ls $C/proxy/inst/p07_s[12].txt $C/proxy/inst/p24_s[12].txt $C/proxy2/inst/p07_s[1234].txt $C/proxy2/inst/p24_s[1234].txt)"
SCANF="$(ls $C/proxy/inst/p01_s[12].txt $C/proxy/inst/p11_s[12].txt $C/proxy/inst/p19_s[12].txt $C/proxy2/inst/p01_s[1234].txt $C/proxy2/inst/p11_s[1234].txt $C/proxy2/inst/p19_s[1234].txt)"
./pair.sh runs/R1_rev "41 42 43 44 45 46 47 48" bin/ref_spd2 bin/ref_rev $REVF
./pair.sh runs/R2_scan "41 42 43 44 45 46" bin/ref_spd2 bin/ref_scan $SCANF
echo RSDONE
