#!/bin/bash
# ident.sh BIN_A BIN_B files... -> prints "same/DIFF file"
A=$1; B=$2; shift 2
for f in "$@"; do echo $f; done | xargs -P 4 -I{} sh -c 'a=$(MAXIT=300000 SEED=37 '$A' < {} | md5sum | cut -c1-12); b=$(MAXIT=300000 SEED=37 '$B' < {} | md5sum | cut -c1-12); if [ "$a" = "$b" ]; then echo "same {}"; else echo "DIFF {}"; fi'
