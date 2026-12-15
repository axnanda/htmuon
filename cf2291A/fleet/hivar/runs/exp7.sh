#!/bin/bash
cd /home/user/htmuon/cf2291A
while pgrep -f "exp5.sh|exp6.sh" > /dev/null; do sleep 5; done
OUT=/home/user/htmuon/cf2291A/proxy2/inst SPECS=/home/user/htmuon/cf2291A/fleet/hivar/specs.txt SEEDS="9 10 11 12" TESTS="10 23" /home/user/htmuon/cf2291A/fleet/hivar/mk.sh
F="$(ls /home/user/htmuon/cf2291A/proxy2/inst/p{10,23}_s{9,10,11,12}.txt | tr '\n' ' ')"
python3 /home/user/htmuon/cf2291A/fleet/hivar/pairq.py /home/user/htmuon/cf2291A/fleet/hivar/runs/s3 "81 82 83 84 85 86 87 88 89 90 91 92 93" /home/user/htmuon/cf2291A/fleet/hivar/hv2 /home/user/htmuon/cf2291A/fleet/hivar/hv2 --envA GBK=0.45 --envB GBK=0.45,GE2=0.05,FU=0.06 $F
python3 /home/user/htmuon/cf2291A/fleet/hivar/pairq.py /home/user/htmuon/cf2291A/fleet/hivar/runs/gb45 "81 82 83 84 85 86" /home/user/htmuon/cf2291A/fleet/hivar/merge /home/user/htmuon/cf2291A/fleet/hivar/hv2 --envB GBK=0.45 $F
