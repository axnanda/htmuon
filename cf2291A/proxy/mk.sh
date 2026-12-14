#!/bin/bash
# builds proxy/inst/p<test>_s<seed>.txt : 25 judge-like instances per seed (params from probes, kappa fitted)
cd "$(dirname "$0")"; mkdir -p inst
for s in ${SEEDS:-1 2}; do
python3 gen3.py inst/p01_s$s.txt 319 312 0.80 0.578 0.627 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p02_s$s.txt 400 429 0.80 0.676 0.714 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p03_s$s.txt 500 469 0.25 0.848 0.911 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p04_s$s.txt 358 410 0.50 0.953 0.953 S=unif R=unif Q0=0 seed=$s &
wait
python3 gen3.py inst/p05_s$s.txt 450 2245 0.25 0.961 0.997 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p06_s$s.txt 500 488 0.80 0.672 0.849 S=lowS R=unif Q0=0 seed=$s &
python3 gen3.py inst/p07_s$s.txt 127 156 0.25 0.891 0.963 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p08_s$s.txt 319 976 0.25 0.824 0.842 S=unif R=low Q0=0 seed=$s &
wait
python3 gen3.py inst/p09_s$s.txt 400 410 0.25 0.906 1.000 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p10_s$s.txt 500 546 0.80 0.613 0.701 S=sparse R=unif Q0=1 seed=$s &
python3 gen3.py inst/p11_s$s.txt 254 312 0.80 0.598 0.645 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p12_s$s.txt 450 4941 0.50 0.976 1.000 S=unif R=unif Q0=0 seed=$s &
wait
python3 gen3.py inst/p13_s$s.txt 500 526 0.80 0.613 1.000 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p14_s$s.txt 383 370 0.80 0.609 0.643 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p15_s$s.txt 479 508 0.80 0.656 0.707 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p16_s$s.txt 200 234 0.25 0.836 0.850 S=unif R=unif Q0=0 seed=$s &
wait
python3 gen3.py inst/p17_s$s.txt 419 449 0.50 0.941 0.941 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p18_s$s.txt 500 2519 0.25 0.953 0.987 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p19_s$s.txt 319 292 0.80 0.648 0.766 S=lowS R=unif Q0=0 seed=$s &
python3 gen3.py inst/p20_s$s.txt 63 78 0.25 0.938 1.000 S=unif R=unif Q0=0 seed=$s &
wait
python3 gen3.py inst/p21_s$s.txt 358 1112 0.25 0.785 0.797 S=unif R=low Q0=0 seed=$s &
python3 gen3.py inst/p22_s$s.txt 440 449 0.25 0.891 1.000 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p23_s$s.txt 500 508 0.80 0.629 0.719 S=sparse R=unif Q0=1 seed=$s &
python3 gen3.py inst/p24_s$s.txt 127 175 0.80 0.578 0.660 S=unif R=unif Q0=0 seed=$s &
wait
python3 gen3.py inst/p25_s$s.txt 479 4960 0.50 0.988 1.000 S=unif R=unif Q0=0 seed=$s &
wait
done
