#!/bin/bash
# usage: mkv21.sh OUTDIR "tests" "seeds"   (proxy v2.1 = pxb specs_v21.txt; generator gen5.py from fleet/ceil/pv2)
D=$(cd "$(dirname "$0")" && pwd); out=$1; tests=$2; seeds=$3; mkdir -p $out
for t in $tests; do args=$(grep -E "^$t " $D/specs_v21.txt | cut -d' ' -f2-)
  for s in $seeds; do python3 $D/../ceil/pv2/gen5.py $out/v${t}_s$s.txt $args seed=$s > /dev/null & done; done; wait
