#!/bin/bash
# usage: dumprun.sh CORE INSTANCE TAG  -> runs sol_alpha with prior off (= sol_idea behaviour) and dumps prior/memory
c=$1; f=$2; t=$3; d=/home/user/htmuon/cf2291A/fleet/alpha/runs/dump
TL=4.6 SEED=1 APB=0 AMEM=0 ADUMP=$d/$t taskset -c $c /home/user/htmuon/cf2291A/sol_alpha < $f > $d/${t}_final.out 2>/dev/null
