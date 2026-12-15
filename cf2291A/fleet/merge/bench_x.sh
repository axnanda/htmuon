#!/bin/bash
# bench_x.sh [NEW] : xfer's effect inside the merge when phase 0 is forced (BADSTART=1 on both sides; A = XFIX=0, i.e. g4 behaviour).
# Tests as in fleet/xfer: v2 04 09 17 22 enter phase 0 under BADSTART, 05 12 18 25 stay feasible (controls).
cd "$(dirname "$0")"; C=$(readlink -f ../..); NEW=${1:-all7x}; H=$(pwd)
printf '#!/bin/sh\nBADSTART=1 XFIX=0 exec %s/bin/%s_full "$@"\n' $H $NEW > bin/xb_off; printf '#!/bin/sh\nBADSTART=1 exec %s/bin/%s_full "$@"\n' $H $NEW > bin/xb_on; chmod +x bin/xb_off bin/xb_on
./pair.sh runs/X1_badstart "61 62" bin/xb_off bin/xb_on $(ls $C/proxy2/inst/p{04,05,09,12,17,18,22,25}_s[1234].txt)
echo XDONE
