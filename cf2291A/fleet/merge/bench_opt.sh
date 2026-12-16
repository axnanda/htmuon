#!/bin/bash
# bench_opt.sh PATCHED_SRC [ENV_ON] [ENV_OFF] : opt's patch on sol_final under q4 (TL 4.75 from the build, CPU-only clock bench builds).
# Arms: base/dup = patched (ENV_ON), X/Y = sol_final (or the patched binary with ENV_OFF when given); anv3.py then reads on-off = opt - final.
# Jobs: v2.1, the union test's 200 jobs (4 instances x 25 families x seeds 221/222); v3, all 200 files, seed 241.
cd "$(dirname "$0")"; H=$(pwd); S=$(readlink -f $1); ON=${2:-X=1}; OFF=${3:-}
sed 's/static double wallSlack=3.75;/static double wallSlack=100.0;/' $S > build/optbf.cpp && grep -q 'wallSlack=100.0;' build/optbf.cpp && g++ -O2 -std=c++20 -o bin/optbf build/optbf.cpp || { echo BUILD FAIL; exit 1; }
if [ -n "$OFF" ]; then OB=$H/bin/optbf; else OB=$H/bin/finbf; OFF=X=1; fi
printf "base|$ON|$H/bin/optbf\ndup|$ON|$H/bin/optbf\nfin|$OFF|$OB\nfindup|$OFF|$OB\n" > runs/arms_opt.txt
cp runs/jobs_union.txt runs/jobs_opt21.txt
V=$(readlink -f ../../proxy3/inst); ls $V | sed "s|^|$V/|; s|$| 241|" > runs/jobs_opt3.txt
./q4.sh runs/OPT21 runs/jobs_opt21.txt runs/arms_opt.txt
./q4.sh runs/OPT3 runs/jobs_opt3.txt runs/arms_opt.txt
echo OPTDONE
