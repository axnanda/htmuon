#!/bin/bash
# gates.sh : validity gates for sol_merge (run when the cores are free)
cd "$(dirname "$0")"; C=$(readlink -f ../..)
echo "size: $(wc -c < ${SRC:-$C/sol_merge.cpp}) bytes (limit 64000)"
for set in tight pinned small; do P=4 SEED=1 $C/benchp.sh bin/${BC:-sol_merge} runs/${GT:-}gate_$set $set | tail -1; done
# forced gates on the readable build (knobs exist only there): mid, loose (loo), px13 off/on via DCB is default
for set in tight pinned small; do MIDF=1 LAMG=1 DCTH=10 SPARSE=1 GQD=0.5 P=4 SEED=2 $C/benchp.sh bin/${BF:-sol_merge_full} runs/${GT:-}gate_forced_$set $set | tail -1; done
a=$(bin/${BC:-sol_merge} < $C/s1.txt > runs/s1.out; $C/scorer $C/s1.txt runs/s1.out | tail -1 | sed 's/points: //'); b=$(bin/${BC:-sol_merge} < $C/s2.txt > runs/s2.out; $C/scorer $C/s2.txt runs/s2.out | tail -1 | sed 's/points: //')
echo "samples: $a + $b = $(echo "$a + $b" | bc -l)"
( ../mid/stressb.sh bin/${BC:-sol_merge} 600 14 0.03 & ../mid/stressb.sh bin/${BC:-sol_merge} 200 130 0.15 & ../mid/stressb.sh bin/${BF:-sol_merge_full} 600 14 0.03 MIDF=1 LAMG=1 DCTH=10 SPARSE=1 GQD=0.5 & ../mid/stressb.sh bin/${BF:-sol_merge_full} 200 130 0.15 MIDF=1 LAMG=1 DCTH=10 SPARSE=1 GQD=0.5 & wait ) 2>&1 | grep stress
for f in $C/fleet/mid/pinst/p03q_s1.txt $C/proxy/inst/p06_s1.txt $C/proxy/inst/p13_s1.txt $C/proxy/inst/p25_s1.txt inst13/A_s1.txt; do
  /usr/bin/env bash -c "bin/${BC:-sol_merge} < $f > /dev/null & pid=\$!; peak=0; while kill -0 \$pid 2>/dev/null; do r=\$(grep VmRSS /proc/\$pid/status 2>/dev/null | awk '{print \$2}'); [ -n \"\$r\" ] && [ \$r -gt \$peak ] && peak=\$r; sleep 0.1; done; echo -n \"$(basename $f) peakRSS_kB \$peak \""
  ( time bin/${BC:-sol_merge} < $f > /dev/null ) 2>&1 | grep -E "user|sys" | tr '\n' ' '; echo
done
./chkw.sh ${SRC:-$C/sol_merge.cpp} | tail -1
# xfer: phase 0 forced (BADSTART=1, readable build only) must still give valid orders; compared with the g4-based sol_xfer on the same instances
( ../mid/stressb.sh bin/${BF:-sol_merge_full} 80 500 0.3 BADSTART=1 & ../mid/stressb.sh bin/sol_xfer 80 500 0.3 BADSTART=1 & ../mid/stressb.sh bin/${BF:-sol_merge_full} 200 130 0.15 BADSTART=1 & ../mid/stressb.sh bin/sol_xfer 200 130 0.15 BADSTART=1 & wait ) 2>&1 | grep stress
# contention gate (audit 2, item 1; coordinator 04:30: >= 4.2 s with the judge-proven 8.5 s wall guard): 2 copies pinned to one core; each must reach user CPU >= CG_MIN s with a valid order.
# Only meaningful for final-form builds (TL 4.75, large wallSlack); with wallSlack 1.0 the wall guard stops them at about 2.8 s.
CG=${CG_MIN:-4.2}; f=$C/fleet/mid/pinst/p03q_s1.txt; for c in 1 2; do ( TIMEFORMAT='%U'; { time taskset -c 0 bin/${BC:-sol_merge} < $f > runs/cg_$c.out ; } 2> runs/cg_$c.time ) & done; wait
for c in 1 2; do u=$(tail -1 runs/cg_$c.time); v=$($C/scorer $f runs/cg_$c.out | head -1); echo "contention copy $c: user ${u}s $v $(echo "$u >= $CG" | bc -l | sed 's/1/PASS/;s/0/FAIL/') (min $CG)"; done
