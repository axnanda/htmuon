#!/bin/bash
# verify_fin3.sh [MAXIT] [SEED] : identity checks of the final stack sol_final + tuneld + gapsym + gum (ldsymgum) at a fixed MAXIT,
# every local file: (a) compact == readable; (b) readable with LD=0 GSYM=1 == opt's sol_final_gum.cpp (compact gum);
# (c) as is it differs from gum only where ld=1 or the symmetric-S gate closes on a loose file.
cd "$(dirname "$0")"; C=$(readlink -f ../..); MX=${1:-300000}; SD=${2:-37}; export MX SD
ALLF="$(ls $C/proxy/inst/*.txt $C/proxy2/inst/*.txt $C/proxy21/inst/*.txt $C/proxy3/inst/*.txt $C/fleet/mid/pinst/p03q_s[1-4].txt $C/fleet/mid/pinst/p16q_s[1-4].txt $C/inst2/*.txt $C/inst3/*.txt $C/insts/*.txt $C/inst/*.txt inst13/*.txt inst13c/*.txt instclc/*.txt $C/s1.txt $C/s2.txt 2>/dev/null)"
one(){ f=$1; r(){ MAXIT=$MX SEED=$SD "$@" < $f | md5sum | cut -c1-12; }
  a=$(r bin/ldsymgum); b=$(r bin/ldsymgum_full); c=$(LD=0 GSYM=1 r bin/ldsymgum_full); d=$(r bin/gum)
  g=$(VERB=1 MAXIT=1000 bin/ldsymgum_full < $f 2>&1 >/dev/null | grep -o "gap60ok=[01]\|loo=[01]\|ld=[01]" | tr '\n' ' ')
  echo "$([ $a = $b ] && echo csame || echo CDIFF) $([ $c = $d ] && echo offeq || echo OFFNE) $([ $a = $d ] && echo gumeq || echo gumne) $g$f"; }
export -f one
printf "%s\n" $ALLF | xargs -P 4 -I{} bash -c 'one {}' > runs/vfin3.log
L=runs/vfin3.log; echo "final stack: $(wc -l < $L) files; compact vs readable differ $(grep -c CDIFF $L); LD=0 GSYM=1 vs sol_final_gum differ $(grep -c OFFNE $L)"
echo "differs from sol_final_gum on $(grep -c gumne $L) files: $(grep gumne $L | grep -c 'ld=1') with ld=1, $(grep gumne $L | grep -v 'ld=1' | grep -c 'gap60ok=0 loo=1') symmetric loose without ld, $(grep gumne $L | grep -v 'ld=1' | grep -vc 'gap60ok=0 loo=1') other"
