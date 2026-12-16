#!/bin/bash
# after core4.sh: tighter unconstrained bound at N=319 (finer time grid, more dual iterations, best-known incl. the 300 s run)
cd "$(dirname "$0")"; R=runs/f01
until grep -q "^done" $R/runs.txt 2>/dev/null; do sleep 20; done
b=$(awk '$1=="none"{if($4>b){b=$4; f=$2"_"$3}} END{print f}' $R/runs.txt | sed 's/TL//'); cp $R/none_$b.out $R/none.bk2
NBLK=8 DEFL=0.5 PAT=100 TH0=0.5 bin/lagt3 $R/none.txt $R/none.bk2 32000 1500 2> $R/none_tight.lag3 | sed "s/^/none_tight /" >> $R/bounds.txt
echo tightdone >> $R/bounds.txt
