#!/bin/bash
# bench.sh OUTDIR "SEEDS" "FILES" VARIANT1 VARIANT2 ...
#   VARIANT = name=BIN:ENV1=v1,ENV2=v2   (BIN relative to cf2291A/, ENV list may be empty)
# Runs every (seed, file, variant) once; jobs of the same (seed, file) are adjacent in the queue so paired runs
# execute concurrently.  P (default 4) processes, all on cores 0-3 (one solver per core).
# Result: OUTDIR/<variant>/s<seed>/<file>.pts (points) and .out
H=/home/user/htmuon/cf2291A
OUT=$1; SEEDS=$2; FILES=$3; shift 3
mkdir -p $OUT
JOBS=$OUT/jobs.$$.txt; : > $JOBS
for s in $SEEDS; do for f in $FILES; do for v in "$@"; do
  name=${v%%=*}; rest=${v#*=}; bin=${rest%%:*}; envs=${rest#*:}; [ "$envs" = "$rest" ] && envs=""
  mkdir -p $OUT/$name/s$s
  [ -s $OUT/$name/s$s/$f.pts ] && continue
  [ -z "$envs" ] && envs="LAMDUMMY=0"   # never leave a trailing blank: xargs -L would join the next line
  echo "$name $bin $s $f ${envs//,/ }" >> $JOBS
done; done; done
run1() {
  H=/home/user/htmuon/cf2291A; OUT=$1; name=$2; bin=$3; s=$4; f=$5; shift 5
  env SEED=$s "$@" $H/$bin < $H/proxy/inst/$f.txt > $OUT/$name/s$s/$f.out 2>/dev/null
  $H/scorer $H/proxy/inst/$f.txt $OUT/$name/s$s/$f.out | tail -1 | sed "s/points: //" > $OUT/$name/s$s/$f.pts
}
export -f run1
cat $JOBS | taskset -c 0-3 xargs -P ${P:-4} -L 1 bash -c 'run1 '"$OUT"' "$@"' _
rm -f $JOBS
