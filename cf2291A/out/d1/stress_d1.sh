#!/bin/bash
# stress_d1.sh BIN COUNT MAXN TL : same as stress.sh but for a given binary, scratch files outside the repo
BIN=$1; S=/tmp/claude-0/s/018152782287/scratchpad; cd /home/user/htmuon/cf2291A; bad=0; tot=0
for id in $(seq 1 $2); do fam=$((id % 13)); n=$(( (id * 7919) % $3 + 1 )); ./gen $((id+5000)) $n $fam > $S/si$$.txt
 TL=$4 taskset -c ${CORE:-2} $BIN < $S/si$$.txt > $S/so$$.txt 2>/dev/null; res=$(./scorer $S/si$$.txt $S/so$$.txt | head -1); tot=$((tot+1))
 [ "$res" != "valid: yes" ] && { bad=$((bad+1)); echo "BAD id=$id fam=$fam n=$n"; }; done; echo "stress done: $bad bad of $tot"
