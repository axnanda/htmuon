#!/bin/bash
# Regenerates the exact benchmark instance sets used so far (deterministic: same seeds).
#   inst/   56 "main" instances   (families 0-6, N = 30..500)
#   insts/  49 "small" instances  (families 0-6, N = 10..140)
#   inst2/  16 "tight budget" instances (families 7,8,9: budget == or ~== minimum possible cost)
#   inst3/  24 "pinned / narrow window" instances (families 10,11,12)
# Also builds gen, scorer, sol.
cd "$(dirname "$(readlink -f "$0")")"
g++ -O2 -std=c++17 -o gen gen.cpp && g++ -O2 -std=c++17 -o scorer local_scorer.cpp && g++ -O2 -std=c++17 -o sol sol.cpp || exit 1
mkdir -p inst insts inst2 inst3
id=0;   for fam in 0 1 2 3 4 5 6; do for n in 30 120 300 500; do ./gen $id $n $fam > inst/f${fam}_n${n}.txt; id=$((id+1)); done; done
id=100; for fam in 0 1 2 3 4 5 6; do for n in 60 200 400 500; do ./gen $id $n $fam > inst/g${fam}_n${n}.txt; id=$((id+1)); done; done
id=200; for fam in 7 8; do for n in 8 50 200 500; do ./gen $id $n $fam > inst2/t${fam}_n${n}.txt; id=$((id+1)); done; done
id=300; for n in 20 100 300 500; do for k in 1 2; do ./gen $id $n 9 > inst2/t9_n${n}_$k.txt; id=$((id+1)); done; done
id=500; for fam in 0 1 2 3 4 5 6; do for n in 10 20 30 45 60 90 140; do ./gen $id $n $fam > insts/s${fam}_n${n}.txt; id=$((id+1)); done; done
id=700; for fam in 10 11 12; do for n in 25 80 200 400; do for k in 1 2; do ./gen $id $n $fam > inst3/c${fam}_n${n}_$k.txt; id=$((id+1)); done; done; done
echo "instances: $(ls inst | wc -l) main, $(ls insts | wc -l) small, $(ls inst2 | wc -l) tight, $(ls inst3 | wc -l) pinned"
