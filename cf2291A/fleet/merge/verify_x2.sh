#!/bin/bash
# verify_x2.sh [MAXIT] [SEED] : step 2 of verify_x.sh with mkdet.py builds (phase 0 repeatable at fixed MAXIT; same patch in every build compared)
cd "$(dirname "$0")"; C=$(readlink -f ../..); MX=${1:-1000000}; SD=${2:-9}; P=$C/proxy/inst; V=$C/proxy2/inst; export MX SD
NONEF="$(ls $V/p{05,09,12,18,22,25}_s[1-4].txt $P/p09_s[1-4].txt $P/p22_s[1-4].txt)"; MIDF="$(ls $V/p04_s[1-4].txt $V/p17_s[1-4].txt $P/p04_s[1-2].txt $P/p17_s[1-2].txt)"
two(){ f=$1 ref=$2; a=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/det_all7x_full < $f | md5sum); a2=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/det_all7x_full < $f | md5sum); b=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/$ref < $f | md5sum)
  ph=$(BADSTART=1 VERB=1 MAXIT=$MX SEED=$SD bin/det_all7x_full < $f 2>&1 >/dev/null | grep -c "phase0 done")
  [ "$a" != "$a2" ] && echo "NONDET $f"; [ "$a" != "$b" ] && echo "DIFF new vs $ref: $f"; echo "file $f phase0=$ph"; }
port(){ f=$1; a=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/det_ref_xfer_full < $f | md5sum); b=$(BADSTART=1 MAXIT=$MX SEED=$SD bin/det_sol_xfer < $f | md5sum); [ "$a" != "$b" ] && echo "PORTDIFF $f"; echo "pfile $f"; }
export -f two port
{ printf "%s det_ref_xfer_full\n" $NONEF; printf "%s det_ref_midxfer_full\n" $MIDF; } | xargs -P 4 -L1 bash -c 'two $0 $1' > runs/vx2.log
printf "%s\n" $NONEF | xargs -P 4 -I{} bash -c 'port {}' >> runs/vx2.log
echo "2 (det). BADSTART: $(grep -c '^file' runs/vx2.log) files ($(grep -c 'phase0=1' runs/vx2.log) entered phase 0): repeat runs differ $(grep -c NONDET runs/vx2.log), new vs firing-piece reference differ $(grep -c '^DIFF' runs/vx2.log); port check spd2+xfer vs sol_xfer: $(grep -c '^pfile' runs/vx2.log) files, differ $(grep -c PORTDIFF runs/vx2.log)"
