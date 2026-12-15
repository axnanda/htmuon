#!/bin/bash
# regenerates fam/*.txt (deterministic generator; the min-cost estimate uses timed runs, so B can differ by ~1e-4)
cd "$(dirname "$(readlink -f "$0")")"
./mkbase.sh a450 450 450 0.80 0.95 0.97 seed=11 & ./mkbase.sh b400 400 410 0.25 0.906 1.0 seed=12 &
./mkbase.sh c450 450 4941 0.50 0.976 1.0 seed=13 & ./mkbase.sh e440 440 449 0.25 0.891 1.0 wfrac=0.03 seed=15 & wait
./mkbase.sh g500 500 500 0.25 0.95 1.0 wfrac=0.05 span=0.05 seed=17 & ./mkbase.sh j420 420 1260 0.25 0.95 1.0 span=0.06 seed=20 &
./mkbase.sh k479 479 4960 0.50 0.988 1.0 span=0.3 seed=21 & ./mkbase.sh i450 450 4941 0.50 0.976 1.0 span=0.15 seed=19 & wait
for x in a450:0.99 b400:0.97 b400:0.99 c450:0.97 c450:0.99 c450:0.998 e440:0.97 e440:0.99 g500:0.99 j420:0.99 k479:0.99 i450:0.99; do
  b=${x%%:*}; t=${x##*:}; ./calib.sh $b $t ${b}_t${t/0./}; done
