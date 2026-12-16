#!/bin/bash
# verify_fin2.sh CAND [MAXIT] [SEED] : identity checks for the stacked final candidates at a fixed MAXIT on every local file.
# CAND=ldgum: (a) ldgum compact == readable; (b) ldgum == gum where ld=0 (non-ld files), (c) gum compact == readable.
# CAND=ldsymgum: also (d) GSYM=1 (gate forced open) == ldgum; compact == readable; differs from ldgum only where gap60 is gated off.
cd "$(dirname "$0")"; C=$(readlink -f ../..); CAND=$1; MX=${2:-300000}; SD=${3:-37}; export MX SD CAND
ALLF="$(ls $C/proxy/inst/*.txt $C/proxy2/inst/*.txt $C/proxy21/inst/*.txt $C/proxy3/inst/*.txt $C/fleet/mid/pinst/p03q_s[1-4].txt $C/fleet/mid/pinst/p16q_s[1-4].txt $C/inst2/*.txt $C/inst3/*.txt $C/insts/*.txt $C/inst/*.txt inst13/*.txt inst13c/*.txt instclc/*.txt $C/s1.txt $C/s2.txt 2>/dev/null)"
one(){ f=$1; r(){ MAXIT=$MX SEED=$SD "$@" < $f | md5sum | cut -c1-12; }
  g=$(VERB=1 MAXIT=1000 bin/ld_full < $f 2>&1 >/dev/null | grep -o "ld=[01]" | head -1)
  if [ $CAND = ldgum ]; then a=$(r bin/ldgum); b=$(r bin/ldgum_full); c=$(r bin/gum); d=$(r bin/gum_full)
    echo "$([ $a = $b ] && echo csame || echo CDIFF) $([ $c = $d ] && echo gsame || echo GDIFF) $([ $a = $c ] && echo gumeq || echo gumne) $g $f"
  else a=$(r bin/ldsymgum); b=$(r bin/ldsymgum_full); e=$(GSYM=1 r bin/ldsymgum_full); c=$(r bin/ldgum)
    s=$(VERB=1 MAXIT=1000 bin/ldsymgum_full < $f 2>&1 >/dev/null | grep -o "gap60ok=[01]" | head -1)
    echo "$([ $a = $b ] && echo csame || echo CDIFF) $([ $e = $c ] && echo symoff_eq || echo SYMOFF_NE) $([ $a = $c ] && echo ldgumeq || echo ldgumne) $g $s $f"; fi; }
export -f one
printf "%s\n" $ALLF | xargs -P 4 -I{} bash -c 'one {}' > runs/vfin2_$CAND.log
L=runs/vfin2_$CAND.log; echo "$CAND: $(wc -l < $L) files"
if [ $CAND = ldgum ]; then echo "compact vs readable differ $(grep -c CDIFF $L); gum compact vs readable differ $(grep -c GDIFF $L); ldgum differs from gum on $(grep -c gumne $L) files: $(grep gumne $L | grep -c 'ld=1') with ld=1, $(grep gumne $L | grep -vc 'ld=1') other"
else echo "compact vs readable differ $(grep -c CDIFF $L); GSYM=1 vs ldgum differ $(grep -c SYMOFF_NE $L); differs from ldgum on $(grep -c ldgumne $L) files: $(grep ldgumne $L | grep -c 'gap60ok=0') with the gate closed, $(grep ldgumne $L | grep -vc 'gap60ok=0') other"; fi
