#!/bin/bash
# dumps.sh TL DIR files... : baseline TDUMP per file (seed 999), 4 runs at a time pinned to cores 0-3
TL=$1; D=$2; shift 2; mkdir -p $D; BIN=${BIN:-/tmp/claude-0/s/985769807510/scratchpad/mix}
i=0; for f in "$@"; do b=$(basename $f .txt); c=$((i%4));
  [ -s $D/$b.td ] || ( SEED=999 TL=$TL TDUMP=$D/$b.td taskset -c $c $BIN < $f > /dev/null 2>&1 ) &
  i=$((i+1)); [ $((i%4)) -eq 0 ] && wait; done; wait; ls $D | wc -l
