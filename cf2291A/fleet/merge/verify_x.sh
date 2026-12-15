#!/bin/bash
# verify_x.sh [MAXIT] [SEED] : checks for the xfer piece (run when the cores are free). NEW = merge with xfer, OLD = the same merge without it.
# 1. NEW == OLD at fixed MAXIT on every local file (xfer's two paths never fire there), and NEW compact == NEW readable.
# 2. phase 0 forced with BADSTART=1 (test switch, readable build only): NEW == the build with only the firing pieces
#    (none class: spd2+xfer; mid class: spd2+mid+xfer), and spd2+xfer == the g4-based sol_xfer (port check).
# 3. seam checker (mkdbg.py) on NEW with BADSTART=1.
cd "$(dirname "$0")"; C=$(readlink -f ../..); MX=${1:-1000000}; SD=${2:-9}; P=$C/proxy/inst; V=$C/proxy2/inst
NEW=${NEW:-all7x}; OLD=${OLD:-sol_merge}
ALLF="$(ls $P/*.txt $V/*.txt $C/fleet/mid/pinst/p03q_s[1-4].txt $C/fleet/mid/pinst/p16q_s[1-4].txt $C/inst2/*.txt $C/inst3/*.txt $C/insts/*.txt inst13/*.txt $C/s1.txt $C/s2.txt)"
export MX SD NEW OLD
one(){ f=$1; a=$(MAXIT=$MX SEED=$SD bin/${NEW}_full < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/${OLD}_full < $f | md5sum); c=$(MAXIT=$MX SEED=$SD bin/$NEW < $f | md5sum)
  [ "$a" != "$b" ] && echo "DIFF new vs old: $f"; [ "$a" != "$c" ] && echo "DIFF compact vs full: $f"; echo "file $f"; }
export -f one
printf "%s\n" $ALLF | xargs -P 4 -I{} bash -c 'one {}' > runs/vx_1.log
echo "1. $(grep -c '^file' runs/vx_1.log) files: new vs old differ $(grep -c 'DIFF new' runs/vx_1.log), compact vs full differ $(grep -c 'DIFF compact' runs/vx_1.log)"
NONEF="$(ls $V/p{05,09,12,18,22,25}_s[1-4].txt $P/p09_s[1-4].txt $P/p22_s[1-4].txt)"; MIDF="$(ls $V/p04_s[1-4].txt $V/p17_s[1-4].txt $P/p04_s[1-2].txt $P/p17_s[1-2].txt)"
two(){ f=$1 ref=$2; a=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/${NEW}_full < $f | md5sum); b=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/$ref < $f | md5sum)
  ph=$(BADSTART=1 VERB=1 MAXIT=$MX SEED=$SD bin/${NEW}_full < $f 2>&1 >/dev/null | grep -c "phase0 done")
  [ "$a" != "$b" ] && echo "DIFF new vs $ref: $f"; echo "file $f phase0=$ph"; }
port(){ f=$1; a=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/ref_xfer_full < $f | md5sum); b=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/sol_xfer < $f | md5sum); [ "$a" != "$b" ] && echo "PORTDIFF $f"; echo "pfile $f"; }
export -f two port
{ printf "%s ref_xfer_full\n" $NONEF; printf "%s ref_midxfer_full\n" $MIDF; } | xargs -P 4 -L1 bash -c 'two $0 $1' > runs/vx_2.log
printf "%s\n" $NONEF | xargs -P 4 -I{} bash -c 'port {}' >> runs/vx_2.log
echo "2. BADSTART: $(grep -c '^file' runs/vx_2.log) files ($(grep -c 'phase0=1' runs/vx_2.log) entered phase 0): differ $(grep -c '^DIFF' runs/vx_2.log); port check vs sol_xfer: $(grep -c '^pfile' runs/vx_2.log) files, differ $(grep -c PORTDIFF runs/vx_2.log)"
python3 mkdbg.py ../../$( [ $NEW = sol_merge ] && echo sol_merge_full.cpp || echo fleet/merge/build/${NEW}_full.cpp ) build/dbgx.cpp && g++ -O2 -std=c++20 -o bin/dbgx build/dbgx.cpp
printf "%s\n" $V/p{04,09,17,22}_s[12].txt | xargs -P 4 -I{} bash -c 'BADSTART=1 SEED=5 bin/dbgx < {} 2>&1 >/dev/null | grep SEAMCHECK' > runs/vx_3.log
echo "3. seam checker with BADSTART=1: $(wc -l < runs/vx_3.log) runs, $(awk '{split($3,a,"=");s+=a[2]}END{print s+0}' runs/vx_3.log) bad of $(awk '{split($2,a,"=");s+=a[2]}END{print s+0}' runs/vx_3.log) checks"
