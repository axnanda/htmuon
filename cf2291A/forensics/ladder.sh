#!/bin/bash
# Solution ladders with the instrumented solver, deterministic (MAXIT = iterations of the baseline at 4.6 s on the reference
# machine, scaled to the rung's nominal time).  usage: ladder.sh "RUNGS" "SEEDS" [instances...]   (env P = parallel jobs)
# rungs are nominal seconds: 1 4.6 15 60 300 ...   Output: forensics/runs/<inst>/r<rung>_s<seed>.{ord,st,snap}
H="$(dirname "$(readlink -f "$0")")"; cd "$H"
RUNGS="$1"; SEEDS="$2"; shift 2
INSTS="$@"; [ -z "$INSTS" ] && INSTS=$(cut -d' ' -f1 iters46.txt)
for r in $RUNGS; do for s in $SEEDS; do for b in $INSTS; do
  it=$(grep "^$b " iters46.txt | cut -d' ' -f2); [ -z "$it" ] && { echo "no calibration for $b" >&2; continue; }
  mi=$(python3 -c "print(int($it*$r/4.6))")
  echo "$b $r $s $mi"
done; done; done | xargs -P ${P:-4} -L 1 bash -c '
  b=$0; r=$1; s=$2; mi=$3; d=runs/$b; mkdir -p $d; o=$d/r${r}_s$s
  [ -s $o.ord ] && exit 0
  inst=../inst/$b.txt; [ -f $inst ] || inst=$(ls ../inst*/$b.txt | head -1)
  SEED=$s MAXIT=$mi MSTAT=$o.st SNAP=$o.snap FXTIME=1 KBUCK=${KBUCK:-50} ./fsol < $inst > $o.tmp 2>/dev/null && mv $o.tmp $o.ord
  echo "$b r$r s$s $(../scorer $inst $o.ord | tail -1)"'
