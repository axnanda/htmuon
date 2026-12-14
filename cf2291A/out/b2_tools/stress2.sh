#!/bin/bash
# $1 count $2 maxn $3 TL $4 bin
bad=0; tot=0; D=/tmp/claude-0/s/018152782287/scratchpad
for id in $(seq 1 $1); do
  fam=$((id % 13)); n=$(( (id * 7919) % $2 + 1 ))
  ./gen $((id+5000)) $n $fam > $D/si.txt
  TL=$3 taskset -c 2 $4 < $D/si.txt > $D/so.txt 2>/dev/null
  res=$(./scorer $D/si.txt $D/so.txt | head -1)
  tot=$((tot+1))
  if [ "$res" != "valid: yes" ]; then bad=$((bad+1)); cp $D/si.txt $D/bad_$id.txt; echo "BAD id=$id fam=$fam n=$n"; fi
done
echo "stress done: $bad bad of $tot"
