#!/bin/bash
# runstats4.sh FILES... : SP4 debug line per file (full search TL unless TL set; no burn), 4 in parallel
for f in "$@"; do echo "$f"; done | xargs -P ${P:-4} -I{} sh -c 'r=$(NOBURN=1 ${DBG:-./sp4dbg} < {} 2>&1 >/dev/null | grep SP4); echo "$(basename {} .txt) $r"' | sort
