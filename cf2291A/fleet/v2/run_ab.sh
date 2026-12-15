#!/bin/bash
# run_ab.sh : interleaved A/B on v2 (loose+mid, 56 files) for the decisive comparisons. Run seeds 11 12.
H=/home/user/htmuon/cf2291A; S=/tmp/claude-0/s/887862325672/scratchpad/v2; BIN=$S/bin
V=""; for t in 01 02 06 10 11 14 15 19 23 03 04 08 17 21; do for s in 1 2 3 4; do V="$V $S/inst/p${t}_s$s.txt"; done; done
cd $H/fleet/v2
ENVB="PX=60 PPART=20 PSHIFT=10 T0=0.3 T1=0.016 DYNR=64 K=8 LMAX=20" ./abi.sh scr $BIN/sol_g4 $BIN/scr_core "11" $V
./abi.sh s8 $BIN/sol_g4 $BIN/sol_s8 "11 12" $V
./abi.sh spd $BIN/sol_g4 $BIN/sol_spd "11 12" $V
./abi.sh mid $BIN/sol_g4 $BIN/sol_mid "11 12" $V
./abi.sh loo $BIN/sol_g4 $BIN/sol_loo "11 12" $V
./abi.sh scan $BIN/sol_g4 $BIN/sol_scan "11 12" $V
