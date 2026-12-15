#!/bin/bash
# compare long-run results DIR against mean of 3 seeds of g4 at 4.6 s
cd /home/user/htmuon/cf2291A
for f in $1/*.pts; do b=$(basename $f .pts); [ "$b" = base_mc ] && continue; v=$(cat $f); [ -z "$v" ] && continue; a=$(cat fleet/bb1/runs/g4_fam_s1/$b.pts); c=$(cat fleet/bb1/runs/g4_fam_s2/$b.pts); d=$(cat fleet/bb1/runs/g4_fam_s3/$b.pts); python3 -c "import math;m=($a+$c+$d)/3;print('%-10s long=%.4f  4.6s(mean3)=%.4f  gain=%+.2f%%'%('$b',$v,m,100*math.log($v/m)))"; done
