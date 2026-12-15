#!/bin/bash
# fresh proxies (seeds given) for the mid family + p09/p22 + pinned variants, into ../../proxy/inst and pinst
cd /home/user/htmuon/cf2291A/proxy
for s in $@; do
python3 gen3.py inst/p03_s$s.txt 500 469 0.25 0.848 0.911 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p04_s$s.txt 358 410 0.50 0.953 0.953 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p08_s$s.txt 319 976 0.25 0.824 0.842 S=unif R=low Q0=0 seed=$s &
python3 gen3.py inst/p16_s$s.txt 200 234 0.25 0.836 0.850 S=unif R=unif Q0=0 seed=$s &
wait
python3 gen3.py inst/p17_s$s.txt 419 449 0.50 0.941 0.941 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p21_s$s.txt 358 1112 0.25 0.785 0.797 S=unif R=low Q0=0 seed=$s &
python3 gen3.py inst/p09_s$s.txt 400 410 0.25 0.906 1.000 S=unif R=unif Q0=0 seed=$s &
python3 gen3.py inst/p22_s$s.txt 440 449 0.25 0.891 1.000 S=unif R=unif Q0=0 seed=$s &
wait
python3 ../fleet/mid/gen3p.py ../fleet/mid/pinst/p03q_s$s.txt 500 469 0.25 0.848 0.911 S=unif R=unif Q0=0 seed=$s pin=0.033 &
python3 ../fleet/mid/gen3p.py ../fleet/mid/pinst/p16q_s$s.txt 200 234 0.25 0.836 0.850 S=unif R=unif Q0=0 seed=$s pin=0.033 &
wait
done
