#!/bin/bash
# Per-instance iteration counts of a solver binary at the default time limit -> "inst iters n" table (for ab.py --maxit).
# usage: mkiters.sh BIN > anneal/iters.tab     (must own the cores: P=4 timing run)
H="$(dirname "$(dirname "$(readlink -f "$0")")")"; BIN="$(readlink -f "$1")"
ls $H/inst/*.txt $H/insts/*.txt $H/inst2/*.txt $H/inst3/*.txt | xargs -P ${P:-4} -I{} bash -c 'b=$(basename {} .txt); it=$(VERB=1 "'"$BIN"'" < {} 2>&1 >/dev/null | grep -o "iters=[0-9]*" | tail -1 | cut -d= -f2); n=$(head -c 20 {} | cut -d" " -f1); echo "$b $it $n"' | sort
