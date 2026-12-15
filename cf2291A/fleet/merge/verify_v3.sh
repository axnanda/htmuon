#!/bin/bash
# verify_v3.sh [MAXIT] [SEED] : fixed-MAXIT checks for v3 (= v2 + sparse + gls), per file, using the GATES line of the readable
# build (runs/gates_class.txt) to pick the reference: the build with only the pieces that act on that file.
#   n < 200, or n >= 200 with neither sparse nor gls: v3 == v2 (bonus pieces inert)
#   sparse (loose p10/p23): v3 == spd2+loo+scan+sparse      mid+gls: v3 == spd2+mid+loo+gls      gls only: v3 == spd2+loo+gls
# plus compact == readable everywhere, and port checks: spd2+sparse == sol_sparse == g4-based sparselite on sparse files,
# spd2+loo+gls == sol_gls on the gls-only and loose files.
cd "$(dirname "$0")"; MX=${1:-1000000}; SD=${2:-11}; export MX SD
one(){ f=$1; n=$2; mid=$3; sp=$4; gl=$5
  if [ $n -lt 200 ] || { [ $sp = 0 ] && [ $gl = 0 ]; }; then ref=sol_merge_full; cls=v2same
  elif [ $sp = 1 ]; then ref=ref_lss_full; cls=sparse
  elif [ $mid = 1 ]; then ref=ref_mlg_full; cls=mid+gls
  else ref=ref_lg_full; cls=gls; fi
  a=$(MAXIT=$MX SEED=$SD bin/all8_full < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/$ref < $f | md5sum); c=$(MAXIT=$MX SEED=$SD bin/all8 < $f | md5sum)
  r="$cls $( [ "$a" = "$b" ] && echo same || echo DIFF ) $( [ "$a" = "$c" ] && echo csame || echo CDIFF )"
  if [ $cls = sparse ]; then x=$(MAXIT=$MX SEED=$SD bin/ref_sparse_full < $f | md5sum); y=$(MAXIT=$MX SEED=$SD bin/sol_sparse < $f | md5sum); z=$(MAXIT=$MX SEED=$SD bin/sol_sparselite < $f | md5sum)
    r="$r port_sparse:$( [ "$x" = "$y" ] && echo same || echo DIFF ) lite:$( [ "$y" = "$z" ] && echo same || echo DIFF )"; fi
  if [ $cls = gls ] || [ $cls = v2same -a $n -ge 350 ]; then x=$(MAXIT=$MX SEED=$SD bin/ref_lg_full < $f | md5sum); y=$(MAXIT=$MX SEED=$SD bin/sol_gls < $f | md5sum)
    r="$r port_gls:$( [ "$x" = "$y" ] && echo same || echo DIFF )"; fi
  echo "$r $f"; }
export -f one
sed 's/GATES n=//;s/mid=//;s/loo=//;s/scan=//;s/sparse=//;s/gls=//;s/dcb=//' runs/gates_class.txt | awk '{print $1,$2,$3,$6,$7}' | xargs -P 4 -L1 bash -c 'one $0 $1 $2 $3 $4' > runs/vv3.log
echo "files: $(wc -l < runs/vv3.log)"; for c in v2same sparse mid+gls gls; do echo "$c: $(grep -c "^$c " runs/vv3.log) files, v3 vs reference differ $(grep "^$c " runs/vv3.log | grep -c ' DIFF '), compact vs full differ $(grep "^$c " runs/vv3.log | grep -c CDIFF)"; done
echo "port spd2+sparse vs sol_sparse: $(grep -c port_sparse runs/vv3.log) files, differ $(grep -c 'port_sparse:DIFF' runs/vv3.log); sparselite vs sol_sparse differ $(grep -c 'lite:DIFF' runs/vv3.log)"
echo "port spd2+loo+gls vs sol_gls: $(grep -c port_gls runs/vv3.log) files, differ $(grep -c 'port_gls:DIFF' runs/vv3.log)"
