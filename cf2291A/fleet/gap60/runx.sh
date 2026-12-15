#!/bin/bash
# runx.sh OUTDIR INST SEED [VAR=VAL ...]  : gx2 at MAXIT = 4.6 s-equivalent iterations of INST (iters46.txt) x ITM (default 1)
# guide placeholders in values: @L = r/l60/INST_1.out, @S = r/s46/INST_1.out, @L2 = r/l60/INST_2.out, @S2 = r/s46/INST_2.out, @T = r/l300/INST_1.out
H=/home/user/htmuon/cf2291A; D=$H/fleet/gap60
OUT=$1; I=$2; SD=$3; shift 3; mkdir -p $D/$OUT
b=${I}_$SD; [ -s $D/$OUT/$b.pts ] && exit 0
mkdir $D/$OUT/.lock_$b 2>/dev/null || exit 0
it=$(awk -v k=$I '$1==k{print $2}' $D/iters46.txt)
envs=(); itm=1
for kv in "$@"; do v=${kv#*=}; k=${kv%%=*}
  v=${v//@L2/$D/r/l60/${I}_2.out}; v=${v//@S2/$D/r/s46/${I}_2.out}; v=${v//@L/$D/r/l60/${I}_1.out}; v=${v//@S/$D/r/s46/${I}_1.out}; v=${v//@T/$D/r/l300/${I}_1.out}; v=${v//@M/$D/r/cons/${I}_1.out}; v=${v//@CD/$D/r/cons/${I}}
  v=${v//@N2P/$(( $(head -1 $H/proxy2/inst/$I.txt | awk '{print $1}') / 2 + 1 ))}; v=${v//@N2/$(( $(head -1 $H/proxy2/inst/$I.txt | awk '{print $1}') / 2 ))}; v=${v//@N/$(head -1 $H/proxy2/inst/$I.txt | awk '{print $1}')}
  [ "$k" = ITM ] && { itm=$v; continue; }
  envs+=("$k=$v"); done
mi=$(python3 -c "print(int($it*$itm))")
env "${envs[@]}" SEED=$SD MAXIT=$mi TL=1000 $D/${BINX:-gx3} < $H/proxy2/inst/$I.txt > $D/$OUT/$b.out 2>/dev/null
$H/scorer $H/proxy2/inst/$I.txt $D/$OUT/$b.out | tail -1 | sed "s/points: //" > $D/$OUT/$b.pts
