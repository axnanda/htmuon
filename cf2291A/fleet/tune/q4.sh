#!/bin/bash
# q4.sh OUT JOBS ARMS : benchmark protocol (audit 2, item 6). One queue; every job (file, seed) runs ALL arms at the same time, one
# per core, with the arm-to-core assignment rotated per job; benches use a CPU-only clock (bench builds with wallSlack 100).
# ARMS: one line per arm "name|ENV=.. ENV=..|binary" (exactly 4 arms for the 4 cores). JOBS: lines "file seed".
H=/home/user/htmuon/cf2291A; OUT=$(readlink -f $1); JOBS=$(readlink -f $2); mapfile -t ARMS < $3; NA=${#ARMS[@]}
for a in "${ARMS[@]}"; do mkdir -p $OUT/${a%%|*}; done
k=0
while read f sd; do
  b=$(basename $f .txt)_$sd; i=0
  for a in "${ARMS[@]}"; do name=${a%%|*}; rest=${a#*|}; envs=${rest%%|*}; bin=${rest#*|}; core=$(( (i + k) % NA ))
    if [ ! -s $OUT/$name/$b.pts ]; then ( env -u TL $envs SEED=$sd taskset -c $core $bin < $f > $OUT/$name/$b.out 2>/dev/null ) & fi; i=$((i+1)); done
  wait
  for a in "${ARMS[@]}"; do name=${a%%|*}; [ -s $OUT/$name/$b.pts ] || $H/scorer $f $OUT/$name/$b.out | tail -1 | sed "s/points: //" > $OUT/$name/$b.pts; done
  k=$((k+1))
done < $JOBS
echo "q4 done $OUT"
