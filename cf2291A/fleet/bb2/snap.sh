#!/bin/bash
# snapshot experiment: g4dump writes annealer states at el=0.40..0.95; polish each with bs K; compare max with final
K=${K:-8}; SEED=${SEED:-1}
for f in "$@"; do b=$(basename $f .txt)
  DUMP=tmp/s_${b}_$SEED SEED=$SEED taskset -c ${CORE:-0} tmp/g4dump < $f > tmp/s_${b}_${SEED}_fin.out
  fin=$(../../scorer $f tmp/s_${b}_${SEED}_fin.out | tail -1 | awk '{print $2}')
  best=$fin; line=""
  for q in 08 09 10 11 12 13 14 15 16 17 18 19; do
    r=$(taskset -c ${CORE:-0} ./bs $f tmp/s_${b}_${SEED}_$q.out $K 3 2>/dev/null | awk '{print $2}')
    line="$line $q:$r"; best=$(python3 -c "print(max($best,${r:-0}))")
  done
  echo "$b fin=$fin best=$best gain=$(python3 -c "import math;print('%+.4f'%(100*math.log($best/$fin)))") |$line"
done
