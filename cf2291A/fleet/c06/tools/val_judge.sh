#!/bin/bash
# val_judge.sh BIN FILES...: run the judge build (wall+CPU clock) at the default TL, report validity and user CPU
W=/tmp/claude-0/s/223411086695/scratchpad/c06
for f in "$@"; do b=$(basename $f .txt)
  s=$(date +%s.%N); /usr/bin/env SEED=1 bash -c "TIMEFORMAT='%U %R'; time $1 < $f > $W/ident/J_$b.out" 2> $W/ident/J_$b.time
  v=$($W/bin/scorer $f $W/ident/J_$b.out | grep -E "valid|points" | tr '\n' ' ')
  echo "$b $(cat $W/ident/J_$b.time | tail -1) $v"
done
