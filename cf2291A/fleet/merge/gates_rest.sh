#!/bin/bash
# gates_rest.sh : the CPU/RSS, MinGW-alignment and BADSTART-stress steps of gates.sh (rerun after an interrupted gates.sh)
cd "$(dirname "$0")"; C=$(readlink -f ../..)
for f in $C/fleet/mid/pinst/p03q_s1.txt $C/proxy/inst/p06_s1.txt $C/proxy/inst/p13_s1.txt $C/proxy/inst/p25_s1.txt inst13/A_s1.txt; do
  /usr/bin/env bash -c "bin/sol_merge < $f > /dev/null & pid=\$!; peak=0; while kill -0 \$pid 2>/dev/null; do r=\$(grep VmRSS /proc/\$pid/status 2>/dev/null | awk '{print \$2}'); [ -n \"\$r\" ] && [ \$r -gt \$peak ] && peak=\$r; sleep 0.1; done; echo -n \"$(basename $f) peakRSS_kB \$peak \""
  ( time bin/sol_merge < $f > /dev/null ) 2>&1 | grep -E "user|sys" | tr '\n' ' '; echo
done
./chkw.sh $C/sol_merge.cpp | tail -1
# xfer: phase 0 forced (BADSTART=1, readable build only) must still give valid orders; compared with the g4-based sol_xfer on the same instances
( ../mid/stressb.sh bin/sol_merge_full 80 500 0.3 BADSTART=1 & ../mid/stressb.sh bin/sol_xfer 80 500 0.3 BADSTART=1 & ../mid/stressb.sh bin/sol_merge_full 200 130 0.15 BADSTART=1 & ../mid/stressb.sh bin/sol_xfer 200 130 0.15 BADSTART=1 & wait ) 2>&1 | grep stress
