#!/bin/bash
# bench_v3.sh : v2 (A) vs v3 (B) where v3's new pieces act: sparse on p10/p23 (old + v2), gls on the constrained n >= 200 files
cd "$(dirname "$0")"
./pair.sh runs/V3_sparse "71 72 73 74" bin/sol_merge bin/all8 $(cat runs/sparse_files.txt)
./pair.sh runs/V3_gls "71 72" bin/sol_merge bin/all8 $(cat runs/gls_files.txt)
echo V3DONE
