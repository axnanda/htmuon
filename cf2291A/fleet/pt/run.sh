#!/bin/bash
# run.sh NAME "ENV=.. ENV=.." [seeds] : run sol_pt on the 18 loose proxies, paired vs g4_px50 (same seeds, P=4)
cd /home/user/htmuon/cf2291A
name=$1; envs=$2; seeds=${3:-"1 2 3"}
L=$(for t in 01 02 06 10 11 14 15 19 23; do echo proxy/inst/p${t}_s1.txt proxy/inst/p${t}_s2.txt; done)
for s in $seeds; do env $envs SEED=$s CORES=0,1,2,3 P=4 ./benchp.sh ./${BIN:-sol_pt} fleet/pt/runs/${name}_s$s $L > /dev/null; done
python3 fleet/pt/cmp.py $name "$seeds" ${BASE:-g4_px50}
