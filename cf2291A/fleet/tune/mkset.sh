#!/bin/bash
# Builds the tuning sets for the 15 large loose + mid families (parameters copied from proxy/mk.sh).
#   fleet/tune/inst/pNN_s<seed>.txt   training seeds 11-16, held-out seeds 21-24 (git-ignored)
cd "$(dirname "$(readlink -f "$0")")"; mkdir -p inst
G=../../proxy/gen3.py
fam() { # fam ID args...
  local id=$1; shift
  for s in $SEEDS; do echo "python3 $G inst/p${id}_s$s.txt $* seed=$s"; done
}
{
SEEDS="${SEEDS:-11 12 13 14 15 16 21 22 23 24}"
fam 01 319 312 0.80 0.578 0.627 S=unif R=unif Q0=0
fam 02 400 429 0.80 0.676 0.714 S=unif R=unif Q0=0
fam 06 500 488 0.80 0.672 0.849 S=lowS R=unif Q0=0
fam 10 500 546 0.80 0.613 0.701 S=sparse R=unif Q0=1
fam 11 254 312 0.80 0.598 0.645 S=unif R=unif Q0=0
fam 14 383 370 0.80 0.609 0.643 S=unif R=unif Q0=0
fam 15 479 508 0.80 0.656 0.707 S=unif R=unif Q0=0
fam 19 319 292 0.80 0.648 0.766 S=lowS R=unif Q0=0
fam 23 500 508 0.80 0.629 0.719 S=sparse R=unif Q0=1
fam 03 500 469 0.25 0.848 0.911 S=unif R=unif Q0=0
fam 04 358 410 0.50 0.953 0.953 S=unif R=unif Q0=0
fam 16 200 234 0.25 0.836 0.850 S=unif R=unif Q0=0
fam 17 419 449 0.50 0.941 0.941 S=unif R=unif Q0=0
fam 08 319 976 0.25 0.824 0.842 S=unif R=low Q0=0
fam 21 358 1112 0.25 0.785 0.797 S=unif R=low Q0=0
} | xargs -P 4 -I{} bash -c '{}' > mkset.log
