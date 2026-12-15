#!/bin/bash
# stressb.sh BIN COUNT MAXN TL [envs...] : stress.sh with a given binary and env (e.g. MIDF=1); work dir in scratchpad
H=/home/user/htmuon/cf2291A; BIN=$(readlink -f $1); D=$(mktemp -d /tmp/claude-0/s/402134539828/scratchpad/stress.XXXX)
bad=0; tot=0
for id in $(seq 1 $2); do
  fam=$((id % 13)); n=$(( (id * 7919) % $3 + 1 ))
  $H/gen $((id+5000)) $n $fam > $D/i.txt
  env TL=$4 ${@:5} $BIN < $D/i.txt > $D/o.txt 2>/dev/null
  res=$($H/scorer $D/i.txt $D/o.txt | head -1)
  tot=$((tot+1))
  if [ "$res" != "valid: yes" ]; then bad=$((bad+1)); cp $D/i.txt $D/bad_$id.txt; echo "BAD id=$id fam=$fam n=$n"; fi
done
echo "stress $(basename $BIN) $2 $3 $4 ${@:5}: $bad bad of $tot"
