#!/bin/bash
# eqit.sh TAG "ENV" inst... : runs bin/soft with MAXIT and ENV for seeds 1-4, 4 parallel
cd /tmp/claude-0/s/487886871918/scratchpad/c15
TAG=$1; ENVS=$2; shift 2; mkdir -p out/eq_$TAG
for f in "$@"; do for s in 1 2 3 4; do echo "$f $s"; done; done | xargs -P 4 -L 1 sh -c 'b=$(basename $0 .txt); env '"$ENVS"' SEED=$1 '"${BIN:-bin/soft}"' < $0 > out/eq_'"$TAG"'/${b}_$1.out 2>/dev/null'
