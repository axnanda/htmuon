#!/bin/bash
# idcheck.sh BIN TAG : run BIN at MAXIT=300000 SEED=37 and MAXIT=3000000 SEED=5 on all stand-ins (68),
# samples s1/s2 and the 60 small instances; outputs go to $W/out/TAG/; compares to $W/out/ref/ (made by TAG=ref).
W=${W:-/tmp/claude-0/s/811858534194/scratchpad}
BIN=$1; TAG=$2; P=${P:-4}
mkdir -p $W/out/$TAG
ls $W/inst/*.txt $W/small/*.txt | while read f; do
  b=$(basename $f .txt)
  echo "300000 37 $f $W/out/$TAG/${b}_a.out"
  echo "3000000 5 $f $W/out/$TAG/${b}_b.out"
done | xargs -P $P -L 1 bash -c 'MAXIT=$0 SEED=$1 '"$BIN"' < $2 > $3 2>/dev/null'
if [ "$TAG" != ref ]; then
  nd=0; nt=0
  for o in $W/out/ref/*.out; do b=$(basename $o); nt=$((nt+1)); if ! cmp -s $o $W/out/$TAG/$b; then nd=$((nd+1)); echo "DIFF $b"; fi; done
  echo "identity: $((nt-nd))/$nt identical"
fi
