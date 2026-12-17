#!/bin/bash
# qcurve.sh INST SNAP TAG : mean quenched points of 4 snapshots around el = 0.05 0.2 0.35 0.5 0.65 0.8 0.9 0.97
cd /home/user/htmuon/cf2291A/fleet/lg2
for el in 0.05 0.2 0.35 0.5 0.65 0.8 0.9 0.97; do
  L0=$(python3 -c "print(int($el*200)+1)")
  lines="$((L0-3)) $((L0-1)) $((L0+1)) $((L0+3))"
  ./tools/quench.sh $1 $2 $3 "$lines" | awk -v el=$el '{s+=$NF;n++} END{printf "%s el %.2f meanQ %.4f\n","'$3'",el,s/n}'
done
