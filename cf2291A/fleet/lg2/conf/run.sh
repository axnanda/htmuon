#!/bin/bash
# conf/run.sh INSTFILE seed arm : equal-CPU paired confirmation runs (r3ch4, TL 4.75 CPU clock); appends "name seed arm points"
cd /home/user/htmuon/cf2291A/fleet/lg2
f=$1; s=$2; arm=$3; nm=$(basename $f .txt)
case $arm in base) E="";; ple58) E="PLE1=0.58 PLE2=0.5";; ple65) E="PLE1=0.65 PLE2=0.5";; *) E="$arm";; esac
env $E TL=4.75 SEED=$s ./r3ch4 < $f > conf/${nm}_${s}_$arm.out 2>/dev/null
echo "$nm $s $arm $(./scorer $f conf/${nm}_${s}_$arm.out | grep points | awk '{print $2}')" >> conf/results.txt
