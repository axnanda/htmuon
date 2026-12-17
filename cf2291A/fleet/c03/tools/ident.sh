#!/bin/bash
# ident.sh A B FILES... : run both at MAXIT=300000 SEED=37, report identical/different
A=$1; B=$2; shift 2; D=/tmp/claude-0/s/498143886067/scratchpad/ident_out; mkdir -p $D
same=0; diffl=""
for f in "$@"; do b=$(basename $f .txt)
  MAXIT=300000 SEED=37 $A < $f > $D/a_$b.out 2>/dev/null
  MAXIT=300000 SEED=37 $B < $f > $D/b_$b.out 2>/dev/null
  if cmp -s $D/a_$b.out $D/b_$b.out; then same=$((same+1)); else diffl="$diffl $b"; fi
done
echo "identical: $same   different:$diffl"
