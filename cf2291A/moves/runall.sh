#!/bin/bash
# usage: moves/runall.sh BIN TAG "SEEDS" [sets...]   (env knobs pass through)
# runs benchp.sh for each seed and set; results in $RES/TAG_s<seed>_<set>; prints totals
H="$(dirname "$(readlink -f "$0")")/.."
RES=${RES:-/tmp/claude-0/s/576235791052/scratchpad/res}
BIN="$1"; TAG="$2"; SEEDS="$3"; shift 3
SETS="${@:-main small tight pinned}"
for s in $SEEDS; do for set in $SETS; do
  SEED=$s "$H/benchp.sh" "$BIN" "$RES/${TAG}_s${s}_${set}" $set | tail -1
done; done
