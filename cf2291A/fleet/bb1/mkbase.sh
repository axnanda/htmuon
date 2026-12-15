#!/bin/bash
# mkbase.sh NAME gen_bb-args... : generate base instance fam/base/NAME.txt and estimate its min feasible cost
# (10 s phase-0 runs, seeds 1 2) -> fam/base/NAME.mc  ("mincost smithcost")
D=/home/user/htmuon/cf2291A/fleet/bb1; mkdir -p $D/fam/base
name=$1; shift
python3 $D/gen_bb.py $D/fam/base/$name.txt "$@" > $D/fam/base/$name.gen
$D/mincost.sh $D/fam/base/$name.txt ${MCTL:-10} 1 2 > $D/fam/base/$name.mc
echo "$name $(cat $D/fam/base/$name.gen | cut -d' ' -f2-) mc: $(cat $D/fam/base/$name.mc)"
