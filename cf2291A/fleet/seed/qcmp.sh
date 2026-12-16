#!/bin/bash
# qcmp.sh LIST OUTDIR TL SEED : LIST lines "name maxit"; det (sol_seed_r1, MAXIT) on cores 0,1 and time-based v3 (TL) on cores 2,3, concurrently
S=/tmp/claude-0/s/887862325672/scratchpad; L=$1; O=$2; T=$3; SD=$4; mkdir -p $O; SC=/home/user/htmuon/cf2291A/scorer
cat $L | xargs -P 2 -n 2 sh -c 'f='$S'/v21/inst/$0.txt; MAXIT=$1 SEED='$SD' taskset -c 0,1 '$S'/seed/sol_seed_r1 < $f > '$O'/$0.det 2>/dev/null; echo "$0 det $('$SC' $f '$O'/$0.det | grep points | cut -d" " -f2)"' > $O/det.txt &
cat $L | xargs -P 2 -n 2 sh -c 'f='$S'/v21/inst/$0.txt; TL='$T' SEED='$SD' taskset -c 2,3 '$S'/sp4/ref_v3 < $f > '$O'/$0.tim 2>/dev/null; echo "$0 tim $('$SC' $f '$O'/$0.tim | grep points | cut -d" " -f2)"' > $O/tim.txt
wait
join <(sort $O/det.txt | awk '{print $1,$3}') <(sort $O/tim.txt | awk '{print $1,$3}') | awk '{d=100*log($2/$3); s+=d; ss+=d*d; n++; printf "%s det %.3f tim %.3f d%%=%+.3f\n",$1,$2,$3,d} END{m=s/n; printf "N=%d mean det-tim = %+.3f%% se %.3f\n",n,m,sqrt((ss/n-m*m)/n)}'
