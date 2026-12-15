#!/bin/bash
# scan.sh BIN TAG "ENV" files... : run BIN with ENV on files (4 parallel), print mean % log-diff vs g4_sd1 reference + per file
H=/home/user/htmuon/cf2291A; S=/tmp/claude-0/s/887862325672/scratchpad/scr; BIN=$1; TAG=$2; ENVS=$3; shift 3
OD=$S/$TAG; mkdir -p $OD
printf "%s\n" "$@" | xargs -P ${P:-4} -I{} bash -c "b=\$(basename {} .txt); env $ENVS $BIN < {} > $OD/\$b.out 2>/dev/null; $H/scorer {} $OD/\$b.out | tail -1 | sed 's/points: //' > $OD/\$b.pts"
python3 - "$OD" "${REF:-$S/g4_sd1}" "$@" <<'PY'
import sys,math,os
od,ref=sys.argv[1],sys.argv[2]; fs=[os.path.basename(f)[:-4] for f in sys.argv[3:]]
d=[];line=[]
for b in fs:
    a=float(open(f'{ref}/{b}.pts').read()); x=float(open(f'{od}/{b}.pts').read())
    v=100*math.log(x/a) if x>0 else -999; d.append(v); line.append(f'{b[1:3]}{b[-1]}:{v:+.2f}')
m=sum(d)/len(d); print(f'{os.path.basename(od):30s} mean {m:+.3f}%  '+' '.join(line))
PY
