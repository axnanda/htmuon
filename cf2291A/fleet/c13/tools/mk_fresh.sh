#!/bin/bash
# fresh c13 instances: spec line 13 of specs_v3 with cSR latent for Pearson corr 0.97 / 0.8 / 0.5
W=/tmp/claude-0/s/426902832024/scratchpad
for s in 11 12 13 14 15 16 17 18; do
  for c in "97:0.97" "80:0.8135" "50:0.5176"; do
    k=${c%%:*}; v=${c##*:}
    echo "python3 -I $W/pv3/gen6.py $W/fresh/c13r${k}_s$s.txt 500 526 0.80 0.613 0.675 cSR=$v qmean=47.5 seed=$s"
  done
done | xargs -P 2 -I{} sh -c 'nice -n 19 {}'
