#!/bin/bash
# pair.sh OUTDIR TL "tests" "seeds" BIN_A BIN_B [envA] [envB]
# runs A and B concurrently on separate pinned cores (A on core 2k, B on core 2k+1), two instances at a time
SP=/tmp/claude-0/s/846664233952/scratchpad; SC=/home/user/htmuon/cf2291A/scorer
OUT=$1; TLV=$2; TESTS=$3; SEEDS=$4; A=$5; B=$6; EA=$7; EB=$8
mkdir -p $OUT
jobs=()
for s in $SEEDS; do for t in $TESTS; do jobs+=("$t:$s"); done; done
run_one() { # core_pair_index job
  local c=$1 j=$2; local t=${j%%:*} s=${j##*:}; local f=$SP/inst/p${t}_s${s}.txt
  ( env TL=$TLV $EA taskset -c $((2*c)) $A < $f > $OUT/A_p${t}_s${s}.out 2>$OUT/A_p${t}_s${s}.err ) &
  ( env TL=$TLV $EB taskset -c $((2*c+1)) $B < $f > $OUT/B_p${t}_s${s}.out 2>$OUT/B_p${t}_s${s}.err ) &
  wait
  a=$($SC $f $OUT/A_p${t}_s${s}.out | tail -1 | sed 's/points: //'); b=$($SC $f $OUT/B_p${t}_s${s}.out | tail -1 | sed 's/points: //')
  echo "p$t s$s $a $b" >> $OUT/res.txt
}
rm -f $OUT/res.txt
i=0
for j in "${jobs[@]}"; do
  run_one $((i%2)) $j &
  i=$((i+1)); if [ $((i%2)) -eq 0 ]; then wait; fi
done
wait
sort $OUT/res.txt | awk '{a+=$3; b+=$4; d=log($4/$3); sd+=d; sd2+=d*d; n++; printf "%s %s A=%.4f B=%.4f  B/A=%+.3f%%\n",$1,$2,$3,$4,100*($4/$3-1)} END {m=sd/n; se=sqrt((sd2/n-m*m)/(n>1?n-1:1)); printf "TOTAL n=%d A=%.3f B=%.3f  mean log diff=%+.3f%% se=%.3f%%\n",n,a,b,100*m,100*se}'
