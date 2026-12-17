#!/bin/bash
# ident.sh BIN_A BIN_B FILES... : run both at MAXIT=300000 SEED=37, report identical / different / invalid
W=/tmp/claude-0/s/223411086695/scratchpad/c06
A=$1; B=$2; shift 2
mkdir -p $W/ident
same=0; diff=0; bad=0; list=""
for f in "$@"; do
  b=$(basename $f .txt)
  MAXIT=300000 SEED=37 $A < $f > $W/ident/A_$b.out 2>/dev/null
  MAXIT=300000 SEED=37 $B < $f > $W/ident/B_$b.out 2>/dev/null
  if cmp -s $W/ident/A_$b.out $W/ident/B_$b.out; then same=$((same+1)); else diff=$((diff+1)); list="$list $b"; fi
  v=$($W/bin/scorer $f $W/ident/B_$b.out | grep -c "valid: yes")
  [ "$v" = "1" ] || { bad=$((bad+1)); echo "INVALID $b"; }
done
echo "identical $same, different $diff, invalid(B) $bad"
[ -n "$list" ] && echo "different:$list"
