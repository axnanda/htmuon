#!/bin/bash
# bench_v3b.sh : 4 more solver seeds for sparse on p10/p23 (old + v2), v2 (A) vs v3 (B)
cd "$(dirname "$0")"
./pair.sh runs/V3_sparse "75 76 77 78" bin/sol_merge bin/all8 $(cat runs/sparse_files.txt)
echo V3BDONE
