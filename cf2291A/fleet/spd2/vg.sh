#!/bin/bash
# usage: vg.sh MAXIT BIN... ; prints Ir and branch mispredicts per binary on p02,p10,p03,p12 (seed 1), in parallel
M=$1; shift
FILES=${FILES:-"p02 p10 p03 p12"}
for b in "$@"; do
  for f in $FILES; do
    ( r=$(MAXIT=$M SEED=1 valgrind --tool=cachegrind --cache-sim=no --branch-sim=yes --cachegrind-out-file=/dev/null $b < ../../proxy/inst/${f}_s1.txt 2>&1 >/dev/null | awk '/I refs/{gsub(",","",$4);ir=$4} /Mispredicts/{gsub(",","",$3);bm=$3} END{print ir, bm}'); echo "$b $f $r" ) &
  done
  wait
done | sort | awk '{ir=$3/1e6; bm=$4/1e6; printf "%-12s %s Ir=%8.1fM Bcm=%6.2fM est=%7.1f\n",$1,$2,ir,bm,ir/3+15*bm}'
