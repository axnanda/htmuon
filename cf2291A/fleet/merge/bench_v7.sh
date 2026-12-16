#!/bin/bash
# bench_v7.sh : tune's c6b sparse set vs v6's set (tune's port set without the bonus raise) at TL=5.0 on v2.1 p10/p23, and c6b vs v5
cd "$(dirname "$0")"; export TL=5.0; V=$(readlink -f ../../proxy21/inst)
F="$(ls $V/p10_s[1-8].txt $V/p23_s[1-8].txt)"
./pair.sh runs/V7_c6b_v6 "131 132 133 134 135 136 137 138" bin/v6 bin/v7c $F
./pair.sh runs/V7_c6b_v5 "141 142 143 144" bin/v5 bin/v7c $F
echo V7DONE
