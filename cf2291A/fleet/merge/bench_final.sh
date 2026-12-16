#!/bin/bash
# bench_final.sh : (a) mid-gate widening off vs on for test 12 at TL=5.0 (v2.1 p12 s1-8 x 8 seeds);
# (b) final-form time constants (TL 4.75, wallSlack 3.0) vs v7 (TL 4.6, wallSlack 1.0), each with its built-in default TL, all 100 v2.1 files x 2 seeds
cd "$(dirname "$0")"; V=$(readlink -f ../../proxy21/inst)
TL=5.0 ./pair.sh runs/FN_midw12 "171 172 173 174 175 176 177 178" bin/m7_off bin/m7_on $(ls $V/p12_s[1-8].txt)
env -u TL ./pair.sh runs/FN_final "181 182" bin/v7 bin/v7final $(ls $V/p[0-2][0-9]_s[1234].txt)
echo FNDONE
