#!/bin/bash
# runstats.sh FILES... -> name + SP3 debug line (TL=0.2, no burn), 4 in parallel
for f in "$@"; do echo "$f"; done | xargs -P 4 -I{} sh -c 'r=$(TL=0.2 NOBURN=1 ${DBG:-./sp3dbg} < {} 2>&1 >/dev/null | grep SP3); echo "$(basename {} .txt) $r"' | sort
