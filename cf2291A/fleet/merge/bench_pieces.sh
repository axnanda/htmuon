#!/bin/bash
# bench_pieces.sh INSTDIR OUTTAG [SEEDS] : every gated piece of v7, off (env knob) vs on, at TL=5.0, concurrent pairs, on the files
# of INSTDIR where that piece acts (classified with the readable build's GATES/SYMS lines). For pv3's refit proxies.
#   mid (MIDF=0) on mid=1 files | mid-gate widening (MIDW=0) on mid=1 files that the old gate excludes | loo (LAMG=0) on loo=1
#   scan (SCANDEF=0) on scan=1 | sparse incl. c6b (SPARSE=0) and c6b alone (TL6=0) on sparse=1 | gap60 (GAP60=0) on loo=1
cd "$(dirname "$0")"; D=$(readlink -f $1); T=$2; SEEDS=${3:-"201 202"}; export TL=5.0; H=$(pwd)
mk(){ printf '#!/bin/sh\n%s exec %s/bin/v7full "$@"\n' "$2" $H > bin/p_$1; chmod +x bin/p_$1; }
mk on ""; mk mid0 "MIDF=0"; mk midw0 "MIDW=0"; mk loo0 "LAMG=0"; mk scan0 "SCANDEF=0"; mk sp0 "SPARSE=0"; mk c6b0 "TL6=0"; mk gap0 "GAP60=0"
C=runs/${T}_class.txt; : > $C
for f in $D/*.txt; do g=$(VERB=1 MAXIT=1000 bin/v7full < $f 2>&1 >/dev/null | grep -o 'GATES.*' | head -1); w=$(MIDW=0 VERB=1 MAXIT=1000 bin/v7full < $f 2>&1 >/dev/null | grep -o 'mid=[01]' | head -1); echo "$f $g oldgate_$w" >> $C; done
sel(){ grep -- "$1" $C | grep -- "${2:-}" | awk '{print $1}'; }
run(){ local name=$1 off=$2; shift 2; local F="$*"; [ -z "$F" ] && { echo "$name: no files"; return; }; ./pair.sh runs/${T}_$name "$SEEDS" bin/p_$off bin/p_on $F; }
run mid mid0 $(sel "mid=1")
run midw midw0 $(sel "mid=1" "oldgate_mid=0")
run loo loo0 $(sel "loo=1")
run scan scan0 $(sel "scan=1")
run sparse sp0 $(sel "sparse=1")
run c6b c6b0 $(sel "sparse=1")
run gap60 gap0 $(sel "loo=1")
echo PIECESDONE
