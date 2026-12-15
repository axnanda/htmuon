#!/bin/bash
SP=/tmp/claude-0/s/688924808105/scratchpad; export T=06
B6="N=500 M=488 full=0.8 rho=0.672 kappa=0.721 Sm=pow:100:2.5 Rm=band:0.02:0.98"
i=0
for v in "geoS=0" "geoS=-0.4 geox=smith geow=0.1" "geoS=-0.8 geox=smith geow=0.1" "geoS=-1.5 geox=smith geow=0.1" "geoS=-0.8 geox=smith geow=0.03" "geoS=-0.8 geox=hidden geow=0.1"; do
  i=$((i+1)); $SP/v3/sweep.sh t6b_v$i $B6 $v
done
echo BATCH6B_DONE
