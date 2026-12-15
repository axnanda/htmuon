#!/bin/bash
cd /home/user/htmuon/cf2291A/fleet/termT; . ./classes.sh
VS="-v merge:sol_merge_base -v E15:sol_termT:TC0=1.5,TCALL=1 -v E25:sol_termT:TC0=2.5,TCALL=1 -v E15L:sol_termT:TC0=1.5,TP1=0.6,TP2=0.9,TCALL=1"
python3 pair.py --cores 0,1,2,3 -s 51,52,53,54 -o runs_s1 $VS $L1 > s1_L1.txt 2>&1
python3 pair.py --cores 0,1,2,3 -s 51,52,53,54,55,56,57,58 -o runs_s1 $VS $SP > s1_SP.txt 2>&1
python3 pair.py --cores 0,1,2,3 -s 51,52,53,54 -o runs_s1 $VS $L2 > s1_L2.txt 2>&1
python3 pair.py --cores 0,1,2,3 -s 51,52,53 -o runs_s1 $VS $MID > s1_MID.txt 2>&1
