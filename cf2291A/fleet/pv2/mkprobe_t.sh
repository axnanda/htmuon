#!/bin/bash
# build the judge's 0.2 s probe solver (probes/probe5.cpp) with its time limit taken from env PTL and its CPU burn removed,
# and run it on all proxy v2 instances:   fleet/pv2/mkprobe_t.sh 0.15 0.2 0.3 0.4 0.6   -> fleet/pv2/runs/pr<T>_s{1,2}
H="$(cd "$(dirname "$0")/../.." && pwd)"; B=${TMPDIR:-/tmp}/probe_t; cd "$H"
sed -e 's/^TL=0\.2;}$/TL=getenv("PTL")?atof(getenv("PTL")):0.2;}/' -e 's/while(cpuNow()<tg)/while(false\&\&cpuNow()<tg)/' probes/probe5.cpp > $B.cpp
g++ -O2 -std=c++20 -o $B $B.cpp || exit 1
for T in "$@"; do for s in 1 2; do O=fleet/pv2/runs/pr${T}_s$s; mkdir -p $O
  ls proxy2/inst/*.txt | taskset -c 0,1,2,3 xargs -P 4 -I{} bash -c 'b=$(basename {} .txt); PTL='$T' SEED='$s' '$B' < {} > '$O'/$b.out 2>/dev/null; ./scorer {} '$O'/$b.out | tail -1 | sed "s/points: //" > '$O'/$b.pts'
  echo "probe PTL=$T seed=$s total $(cat $O/*.pts | awk '{s+=$1; if($1==0)z++} END{print s, "zero:", z+0}')"
done; done
