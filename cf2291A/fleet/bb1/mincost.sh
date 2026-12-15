#!/bin/bash
# mincost.sh INST TL SEEDS... : estimate the minimum feasible cost (windows+precedence) by running sol_g4's
# cost-only phase 0 against an unreachable budget (smith-1). Prints: best_cost smith_cost
H=/home/user/htmuon/cf2291A; D=$H/fleet/bb1
inst=$1; tl=$2; shift 2
read smithC B <<< $($D/an $inst - | sed -E 's/.*smithC=([0-9]+) B=([0-9]+)/\1 \2/')
tmp=$(mktemp -d /tmp/claude-0/s/837933268534/scratchpad/mc.XXXX)
python3 $D/setB.py $inst $tmp/i.txt $((smithC-1))
best=-1
for s in "$@"; do
  TL=$tl SEED=$s $H/sol_g4 < $tmp/i.txt > $tmp/o$s.txt 2>/dev/null
  read c v <<< $($D/an $inst $tmp/o$s.txt raw)
  [ "$v" = "1" ] || { echo "seed $s invalid structure" >&2; continue; }
  if [ $best -lt 0 ] || [ $c -lt $best ]; then best=$c; cp $tmp/o$s.txt ${inst%.txt}.minord; fi
done
rm -rf $tmp
echo $best $smithC
