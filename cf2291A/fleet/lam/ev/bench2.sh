#!/bin/bash
# bench2.sh OUTDIR "SEEDS" "FILES" VARIANT1 VARIANT2 ...    (like ../bench.sh, instances from $INST, default proxy2/inst)
#   VARIANT = name=BIN:ENV1=v1,ENV2=v2  ; the string @OUT@ inside ENV values is replaced by OUTDIR (for TDUMP/TREPLAY dirs)
# Jobs of the same (seed, file) are adjacent, so with 4 variants all of them run at the same time on the 4 cores.
H=/home/user/htmuon/cf2291A; INST=${INST:-$H/proxy2/inst}
OUT=$(readlink -f $1); SEEDS=$2; FILES=$3; shift 3
mkdir -p $OUT
JOBS=$OUT/jobs.$$.txt; : > $JOBS
for s in $SEEDS; do for f in $FILES; do for v in "$@"; do
  name=${v%%=*}; rest=${v#*=}; bin=${rest%%:*}; envs=${rest#*:}; [ "$envs" = "$rest" ] && envs=""
  mkdir -p $OUT/$name/s$s
  [ -s $OUT/$name/s$s/$f.pts ] && continue
  [ -z "$envs" ] && envs="LAMDUMMY=0"
  envs=${envs//@OUT@/$OUT}
  for e in ${envs//,/ }; do case $e in TDUMP=*) mkdir -p ${e#TDUMP=};; esac; done
  echo "$name $bin $s $f ${envs//,/ }" >> $JOBS
done; done; done
run1() {
  H=/home/user/htmuon/cf2291A; OUT=$1; INST=$2; name=$3; bin=$4; s=$5; f=$6; shift 6
  env SEED=$s "$@" $H/$bin < $INST/$f.txt > $OUT/$name/s$s/$f.out 2>/dev/null
  $H/scorer $INST/$f.txt $OUT/$name/s$s/$f.out | tail -1 | sed "s/points: //" > $OUT/$name/s$s/$f.pts
}
export -f run1
cat $JOBS | taskset -c 0-3 xargs -P ${P:-4} -L 1 bash -c 'run1 '"$OUT"' '"$INST"' "$@"' _
rm -f $JOBS
