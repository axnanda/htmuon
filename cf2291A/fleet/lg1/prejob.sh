#!/bin/bash
# prejob.sh INST SEED TPRE GF [TAGSUFFIX] : pre-pass r3cpu TL=TPRE (seed 100+SEED) -> target order X;
# main r3guide TL=4.75-TPRE with focus GF toward X's edges. Output runs/guide/<inst>_pre<TPRE>f<GF>_S<seed>.out
cd /home/user/htmuon/cf2291A/fleet/lg1
i=$1; s=$2; tp=$3; gf=$4
x=runs/pre/${i}_P${tp}_S${s}
env TL=$tp SEED=$((100+s)) ./bin/r3cpu < inst/$i.txt > $x.out
python3 - "$x.out" "$x.g" <<'PY'
import sys
p=[int(t)-1 for t in open(sys.argv[1]).read().split()]
open(sys.argv[2],'w').write(''.join('%d %d 1\n'%(a,b) for a,b in zip(p[:-1],p[1:])))
PY
tm=$(python3 -c "print(round(4.75-$tp,4))")
o=runs/guide/${i}_pre${tp}f${gf}_S${s}
env TL=$tm SEED=$s GUIDE=$x.g GF=$gf ./bin/r3guide < inst/$i.txt > $o.tmp && mv $o.tmp $o.out
