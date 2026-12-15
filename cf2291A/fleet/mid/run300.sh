#!/bin/bash
H=/home/user/htmuon/cf2291A
F="$H/proxy/inst/p03_s1.txt $H/proxy/inst/p04_s1.txt $H/proxy/inst/p08_s1.txt $H/proxy/inst/p16_s1.txt $H/proxy/inst/p17_s1.txt $H/proxy/inst/p21_s1.txt $H/fleet/mid/pinst/p03q_s1.txt $H/fleet/mid/pinst/p16q_s1.txt $H/proxy/inst/p03_s2.txt $H/proxy/inst/p04_s2.txt $H/proxy/inst/p17_s2.txt $H/proxy/inst/p21_s2.txt"
CORES=1,2,3 P=3 SEED=1 TL=300 $H/benchp.sh $H/sol_g4 $H/fleet/mid/runs/g4_t300_k1 $F
