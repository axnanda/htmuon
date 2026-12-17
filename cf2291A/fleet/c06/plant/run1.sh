#!/bin/bash
# run1.sh KIND INST SEED TAG ; KIND = soft (soft2 SOFT=1 SE=0.4 MAXIT=17M) | h95 (base TL=95) | h475 (base TL=4.75)
W=/tmp/claude-0/s/223411086695/scratchpad/c06
kind=$1; f=$2; sd=$3; tag=$4; o=$W/zb/out/${kind}_${tag}_${sd}.out
s=$(date +%s.%N)
case $kind in
  soft) SOFT=1 SE=0.4 MAXIT=17000000 SEED=$sd $W/bin/soft2 < $f > $o 2>/dev/null ;;
  h95)  TL=95 SEED=$sd $W/bin/base < $f > $o ;;
  h475) TL=4.75 SEED=$sd $W/bin/base < $f > $o ;;
esac
e=$(echo "$(date +%s.%N) - $s" | bc)
p=$($W/bin/scorer $f $o | grep points | awk '{print $2}')
echo "$kind $tag $sd $p $e"
