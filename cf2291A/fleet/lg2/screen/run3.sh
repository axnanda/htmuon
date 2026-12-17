#!/bin/bash
# screen3/run.sh inst seed arm : equal CPU time (TL 4.75, CPU clock) screen of env-knob arms on r3ch3
cd /home/user/htmuon/cf2291A/fleet/lg2
i=$1; s=$2; arm=$3
case $arm in
 base) E="";; ple2) E="PLE1=0.2 PLE2=0.5";; ple3) E="PLE1=0.3 PLE2=0.5";; rep1) E="REP=1 REPA=0.3";; rep2) E="REP=2 REPA=0.3";; rep1a) E="REP=1 REPA=0.0";;
 ch5) E="CHP=50 CHA=0.3";; pf50_5) E="PFP=50 PFA=0.5";; pf100_6) E="PFP=100 PFA=0.6";; pf50_2) E="PFP=50 PFA=0.2";; ple65) E="PLE1=0.65 PLE2=0.5";; ple58) E="PLE1=0.58 PLE2=0.5";; *) E="$arm";;
esac
env $E TL=4.75 SEED=$s ./r3ch4 < inst/$i.txt > screen3/${i}_${s}_$arm.out 2>/dev/null
echo "$i $s $arm $(./scorer inst/$i.txt screen3/${i}_${s}_$arm.out | grep points | awk '{print $2}')" >> screen3/results.txt
