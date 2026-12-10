#!/bin/bash
# midn: extra mid-size instances (N = 75..250) + the list of all instances with 40 <= N <= 250.
#   instm/  41 new instances: families 0-6 x N in {75,100,150,175,250} (ids 900..934), families 7-12 x N=150 (ids 940..945)
#   midn/list.txt  all mid-N instance paths (relative to cf2291A/): 67 from the standard sets + 41 new = 108
cd "$(dirname "$(readlink -f "$0")")/.."
[ -x ./gen ] || g++ -O2 -std=c++17 -o gen gen.cpp
mkdir -p instm
id=900; for fam in 0 1 2 3 4 5 6; do for n in 75 100 150 175 250; do ./gen $id $n $fam > instm/m${fam}_n${n}.txt; id=$((id+1)); done; done
id=940; for fam in 7 8 9 10 11 12; do ./gen $id 150 $fam > instm/m${fam}_n150.txt; id=$((id+1)); done
: > midn/list.txt
for f in inst/*.txt insts/*.txt inst2/*.txt inst3/*.txt instm/*.txt; do
  n=$(head -c 20 $f | awk '{print $1; exit}')
  if [ "$n" -ge 40 ] && [ "$n" -le 250 ]; then echo "$f" >> midn/list.txt; fi
done
echo "mid-N instances: $(wc -l < midn/list.txt)"
