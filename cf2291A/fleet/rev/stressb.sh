#!/bin/bash
BIN=${BIN:-./sol}; SD=${SD:-stress}; mkdir -p $SD
# many tiny/medium random instances, short time limit; report any invalid output
bad=0; tot=0
for id in $(seq 1 $1); do
  fam=$((id % 13)); n=$(( (id * 7919) % $2 + 1 ))
  ./gen $((id+5000)) $n $fam > $SD/i.txt
  TL=$3 $BIN < $SD/i.txt > $SD/o.txt 2>/dev/null
  res=$(./scorer $SD/i.txt $SD/o.txt | head -1)
  tot=$((tot+1))
  if [ "$res" != "valid: yes" ]; then bad=$((bad+1)); cp $SD/i.txt $SD/bad_$id.txt; echo "BAD id=$id fam=$fam n=$n"; fi
done
echo "stress done: $bad bad of $tot"
