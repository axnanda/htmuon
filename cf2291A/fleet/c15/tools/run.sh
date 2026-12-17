#!/bin/bash
# run.sh BIN TL SEED OUTDIR inst...   (runs P=4 in parallel, CPU clock build)
BIN=$1; TLV=$2; SD=$3; OD=$4; shift 4; mkdir -p $OD
for f in "$@"; do echo $f; done | xargs -P ${P:-4} -I{} sh -c 'b=$(basename {} .txt); TL='$TLV' SEED='$SD' '$BIN' < {} > '$OD'/$b.out 2>/dev/null'
