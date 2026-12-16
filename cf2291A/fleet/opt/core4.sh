#!/bin/bash
# 4th core while after1h3.sh uses 3 cores: fam 01 N=319 (loose-uniform) 8.8 s runs + lagt3 bounds, N-scaling bracket, 300 s runs.
cd "$(dirname "$0")"; R=runs/f01; mkdir -p $R
[ "$1" = "nowait" ] || until [ "$(wc -l < long3600.csv)" -ge 4 ]; do sleep 15; done
I=inst/v21_01_s1.txt; cp $I $R/orig.txt; python3 strip.py $I $R/none.txt both; python3 strip.py $I $R/win.txt win
run() { SEED=$3 TL=$2 bin/sol_merge3 < $R/$1.txt > $R/$1_$2_s$3.out 2>/dev/null; p=$(../../scorer $R/$1.txt $R/$1_$2_s$3.out | awk '/^points/{print $2}'); echo "$1 TL$2 s$3 $p" >> $R/runs.txt; }
best() { awk -v v=$1 '$1==v{if($4>b){b=$4; f=$2"_"$3}} END{print f}' $R/runs.txt | sed 's/TL//'; }
bound() { b=$(best $1); cp $R/${1}_$b.out $R/$1.bk; NBLK=${NB:-8} DEFL=0.5 PAT=60 TH0=0.5 bin/lagt3 $R/$1.txt $R/$1.bk 16000 ${2:-500} 2> $R/$1.lag3 | sed "s/^/$1 /" >> $R/bounds.txt; }
for v in none orig win; do for s in 1 2; do run $v 8.8 $s; done; done
bound none
./scal.sh
for v in none orig; do run $v 300 1; done
bound orig
echo done >> $R/runs.txt
