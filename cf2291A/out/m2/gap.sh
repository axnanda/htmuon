#!/bin/bash
# usage: gap.sh BIN TAG ; runs 4.6s x3 seeds and TL=40 x3 seeds on the gap set
cd /home/user/htmuon/cf2291A
F="insts/s0_n20.txt insts/s3_n20.txt insts/s5_n20.txt insts/s1_n45.txt insts/s4_n45.txt insts/s6_n45.txt insts/s0_n60.txt insts/s2_n60.txt insts/s5_n60.txt insts/s1_n90.txt insts/s3_n90.txt insts/s6_n90.txt inst/f2_n120.txt insts/s0_n140.txt insts/s2_n140.txt insts/s4_n140.txt insts/s5_n140.txt inst/g0_n200.txt inst/g1_n200.txt inst/g3_n200.txt inst/g6_n200.txt"
for s in 1 2 3; do SEED=$s CORES=0,1 P=2 ./benchp.sh $1 out/m2/$2_s$s $F; done
if [ -n "$LONG" ]; then for s in 1 2 3; do TL=40 SEED=$s CORES=0,1 P=2 ./benchp.sh $1 out/m2/$2_L$s $F; done; fi
