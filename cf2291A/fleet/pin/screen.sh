#!/bin/bash
# screen.sh "name:ENV ..." ... : sequential paired A/B screens (A = sol_g4, B = sol_pin with ENV) on the pinned selection set
cd /home/user/htmuon/cf2291A
for cfg in "$@"; do n=${cfg%%:*}; e=${cfg#*:}
  fleet/pin/pair.sh fleet/pin/runs/ab_$n "${SEEDS:-1 2 3}" "./${ABIN:-sol_g4}|X=1" "./${BBIN:-sol_pin}|$e" ${FILES} 2>&1 | tail -2 | sed "s|/home/user/htmuon/cf2291A/fleet/pin/runs/||"
done
