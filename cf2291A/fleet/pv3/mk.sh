#!/bin/bash
# proxy v2 (fleet/pv2): writes $OUT/pNN_s<seed>.txt (default cf2291A/proxy2/inst) for the 25 judge tests.
# env: SEEDS (default "1 2 3 4"), TESTS (default all, e.g. "03 16"), SPECS (default specs.txt next to this script), P (parallel, 4)
D=$(dirname "$(readlink -f "$0")"); OUT=${OUT:-$D/../../proxy2/inst}; mkdir -p "$OUT"; SPECS=${SPECS:-$D/specs.txt}
for s in ${SEEDS:-1 2 3 4}; do
  grep -v '^#' "$SPECS" | while read t args; do
    [ -n "$TESTS" ] && ! echo " $TESTS " | grep -q " $t " && continue
    if [ "${args%% *}" = gen13 ]; then echo "python3 $D/gen13.py $OUT/p${t}_s$s.txt ${args#gen13} seed=$s"
    else echo "python3 $D/gen5.py $OUT/p${t}_s$s.txt $args seed=$s"; fi
  done
done | xargs -P ${P:-4} -I{} sh -c '{} > /dev/null'
ls "$OUT" | wc -l
