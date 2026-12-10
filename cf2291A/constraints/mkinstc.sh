#!/bin/bash
# Constraint red-team instance set: instc/  (families 20-39, N in {60,200,500}, 2 seeds each = 120 instances). Deterministic.
# run from anywhere; needs ../gen built (./mkinst.sh).   Name: c<fam>_n<N>_<k>.txt
cd "$(dirname "$(readlink -f "$0")")/.."
mkdir -p instc
id=2000; for fam in $(seq 20 39); do for n in 60 200 500; do for k in 1 2; do ./gen $id $n $fam > instc/c${fam}_n${n}_$k.txt; id=$((id+1)); done; done; done
echo "instc: $(ls instc | wc -l) instances"
