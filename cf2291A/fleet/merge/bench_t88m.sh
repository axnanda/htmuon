#!/bin/bash
# bench_t88m.sh : mid's components at TL=8.8 on the v2 mid files. A = v3 with one component reverted (test build v3mk with knobs),
# B = v3 as is (m_base, output-identical to v3 at fixed MAXIT). Positive = the component helps at 8.8.
cd "$(dirname "$0")"; export TL=8.8; V=$(readlink -f ../../proxy2/inst)
F="$(for t in 03 04 08 16 17 21; do ls $V/p${t}_s[1234].txt; done)"
./pair.sh runs/T88m_a03  "85 86" bin/m_a03  bin/m_base $F
./pair.sh runs/T88m_fu13 "85 86" bin/m_fu13 bin/m_base $F
./pair.sh runs/T88m_mvs  "85 86" bin/m_mvs  bin/m_base $F
./pair.sh runs/T88m_a05  "85 86" bin/m_a05  bin/m_base $F
echo T88MDONE
