#!/bin/bash
# tc.sh INST TL SEED BIN -> row
W=/tmp/claude-0/s/223411086695/scratchpad/c06
i=$1; tl=$2; sd=$3; bn=$4; b=$(basename $i .txt)
o=$W/tc/${bn}_${b}_${tl}_${sd}.out
env TL=$tl SEED=$sd $W/bin/$bn < $i > $o
r=$($W/bin/scorer $i $o | grep points | awk '{print $2}')
echo "$bn $b $tl $sd $r"
