#!/bin/bash
# pinned proxies (gen3p.py = gen3 + pin=, from branch claude/fleet-mid) for the judge tests with pinned agents:
# 3 (N=500, 3.3% pinned), 16 (N=200, 3.3%), 7 (N=127, 6.25%), 20 (N=63, 12.5%). usage: mkpin.sh SEEDS...
cd "$(dirname "$(readlink -f "$0")")"; mkdir -p inst
for s in "$@"; do
python3 gen3p.py inst/p03q_s$s.txt 500 469 0.25 0.848 0.911 S=unif R=unif Q0=0 seed=$s pin=0.033 &
python3 gen3p.py inst/p16q_s$s.txt 200 234 0.25 0.836 0.850 S=unif R=unif Q0=0 seed=$s pin=0.033 &
python3 gen3p.py inst/p07q_s$s.txt 127 156 0.25 0.891 0.963 S=unif R=unif Q0=0 seed=$s pin=0.0625 &
python3 gen3p.py inst/p20q_s$s.txt 63 78 0.25 0.938 1.000 S=unif R=unif Q0=0 seed=$s pin=0.125 &
wait
done
