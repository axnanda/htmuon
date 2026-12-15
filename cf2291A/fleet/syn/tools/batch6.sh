#!/bin/bash
SP=/tmp/claude-0/s/688924808105/scratchpad; export T=06
B6="N=500 M=488 full=0.8 rho=0.672 kappa=0.721 Sm=pow:91.8:2.22 Rm=band:0.02:0.98"
i=0
for v in "aR=0.5" "cE=0.3" "cE=-0.3" "Rdec=2" "dec=2 Rdec=2" "Rm=unif" "O=logu pin=logu" "span=0.05" "wfrac=0.03" "wfrac=0.3" "aS=0.3 aR=0.3 cA=0.5" "Qmax=10" "kappa=0.65" "kappa=0.80"; do
  i=$((i+1)); $SP/v3/sweep.sh t6_v$i $B6 $v
done
echo BATCH6_DONE
