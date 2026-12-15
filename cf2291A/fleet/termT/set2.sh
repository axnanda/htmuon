#!/bin/bash
cd /home/user/htmuon/cf2291A/fleet/termT; . ./classes.sh
VS="-v merge:sol_merge_base -v E15:sol_termT:TC0=1.5,TCALL=1 -v E15LT8:sol_termT:TC0=1.5,TCL=0.8,TL3=0.8,TCALL=1 -v E15LT12:sol_termT:TC0=1.5,TCL=1.25,TL3=0.8,TCALL=1"
python3 pair.py --cores 0,1,2,3 -s 61,62,63 -o runs_s2 $VS $MID > s2_MID.txt 2>&1
python3 pair.py --cores 0,1,2,3 -s 61,62,63,64 -o runs_s2 $VS $L2 > s2_L2.txt 2>&1
python3 pair.py --cores 0,1,2,3 -s 61,62,63,64 -o runs_s2 $VS $L1 > s2_L1.txt 2>&1
python3 pair.py --cores 0,1,2,3 -s 61,62,63,64,65,66,67,68 -o runs_s2 $VS $SP > s2_SP.txt 2>&1
