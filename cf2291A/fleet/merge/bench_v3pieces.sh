#!/bin/bash
# bench_v3pieces.sh : every gated piece of sol_final, off vs on, on pv3's refit stand-ins (proxy3/inst, 8 instances per family), under q4:
# each job runs 4 arms at once (rotated cores), base duplicated, CPU-only clock bench build of sol_final (TL 4.75 default). One queue per class.
cd "$(dirname "$0")"; H=$(pwd); B=$H/bin/finbf; V=$(readlink -f ../../proxy3/inst); C=runs/v3_class.txt
arms(){ printf "base|X=1|$B\ndup|X=1|$B\n%s|%s|$B\n%s|%s|$B\n" "$1" "$2" "$3" "$4" > runs/arms_v3_$5.txt; }
jobs(){ local sel=$1 sds=$2 out=$3; : > $out; for s in $sds; do for f in $(eval "$sel"); do echo "$V/$f $s" >> $out; done; done; }
arms mid0 MIDF=0 mid0b MIDF=0 mid;        jobs "grep 'mid=1' $C | grep 'oldmid=1' | awk '{print \$1}'" "231" runs/jobs_v3_mid.txt
arms midw0 MIDW=0 midw0b MIDW=0 wid;      jobs "grep 'mid=1' $C | grep 'oldmid=0' | awk '{print \$1}'" "231" runs/jobs_v3_wid.txt
arms loo0 LAMG=0 gap0 GAP60=0 loose;      jobs "grep 'loo=1' $C | awk '{print \$1}'" "231" runs/jobs_v3_loose.txt
arms scan0 SCANDEF=0 scan0b SCANDEF=0 scan; jobs "grep 'scan=1' $C | awk '{print \$1}'" "231" runs/jobs_v3_scan.txt
arms sp0 SPARSE=0 c6b0 TL6=0 sparse;      jobs "grep 'sparse=1' $C | awk '{print \$1}'" "231 232 233" runs/jobs_v3_sparse.txt
for q in mid wid loose scan sparse; do ./q4.sh runs/V3P_$q runs/jobs_v3_$q.txt runs/arms_v3_$q.txt; done
echo V3PDONE
