#!/bin/bash
# verify_a.sh [MAXIT] [SEED]: fixed-MAXIT equality of the merge against the builds with only the firing pieces (same spd2 base),
# compacted vs readable merge, and each spd2-based reference vs the original g4-based feature file.
cd "$(dirname "$0")"; C=../..; MX=${1:-300000}; SD=${2:-3}; P=$C/proxy/inst; V=$C/proxy2/inst
MID="$P/p03_s1.txt $P/p04_s2.txt $P/p08_s1.txt $P/p16_s3.txt $P/p17_s1.txt $P/p21_s2.txt $C/fleet/mid/pinst/p03q_s1.txt $C/fleet/mid/pinst/p16q_s2.txt $V/p03_s1.txt $V/p04_s2.txt $V/p08_s3.txt $V/p16_s4.txt $V/p17_s1.txt $V/p21_s2.txt"
P13="inst13/A_s1.txt inst13/A_s2.txt inst13/R_s1.txt inst13/R_s2.txt $V/p13_s1.txt $V/p13_s2.txt"
LOOSC="$(for t in 02 06 10 13 14 15 23; do echo $P/p${t}_s1.txt; done) $P/p06_s2.txt $(for t in 02 06 10 14 15 23; do echo $V/p${t}_s1.txt; done)"
SCAN="$P/p01_s1.txt $P/p11_s1.txt $P/p19_s2.txt $V/p01_s1.txt $V/p11_s2.txt $V/p19_s1.txt"
REV="$P/p07_s1.txt $P/p20_s1.txt $P/p24_s1.txt $P/p24_s2.txt $V/p07_s1.txt $V/p20_s2.txt $V/p24_s1.txt $(ls $C/insts/s[0-6]_n140.txt) $(ls $C/inst2/t7_n50.txt $C/inst2/t9_n20_1.txt $C/inst2/t9_n100_1.txt) $(ls $C/inst3/c1[012]_n80_1.txt) $C/s1.txt $C/s2.txt"
NONE="$(for t in 05 09 12 18 22 25; do echo $P/p${t}_s1.txt; echo $V/p${t}_s2.txt; done) $(ls $C/inst/*_n500.txt | head -4) $C/inst2/t9_n500_1.txt $C/inst3/c12_n400_1.txt"
chk(){ local cls=$1 ref=$2; shift 2; local n=0 bad=0 badc=0
  for f in "$@"; do a=$(MAXIT=$MX SEED=$SD bin/sol_merge_full < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/$ref < $f | md5sum); c=$(MAXIT=$MX SEED=$SD bin/sol_merge < $f | md5sum)
    n=$((n+1)); [ "$a" != "$b" ] && { bad=$((bad+1)); echo "  DIFF merge vs $ref: $f"; }; [ "$a" != "$c" ] && { badc=$((badc+1)); echo "  DIFF compact vs full: $f"; }; done
  echo "$cls: $n files, merge_full vs $ref differ $bad, compact vs full differ $badc"; }
port(){ local ref=$1 orig=$2; shift 2; local n=0 bad=0
  for f in "$@"; do a=$(MAXIT=$MX SEED=$SD bin/$ref < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/$orig < $f | md5sum); n=$((n+1)); [ "$a" != "$b" ] && bad=$((bad+1)); done
  echo "  port check $ref vs $orig: $n files, differ $bad"; }
chk mid ref_mid_full $MID & chk px13+scan ref_px13scan_full $P13 & chk loo+scan ref_looscan_full $LOOSC & chk scan ref_scan_full $SCAN & wait
chk rev ref_rev_full $REV & chk none ref_spd2_full $NONE & wait
port ref_mid_full sol_mid $MID & port ref_scan_full sol_scan $SCAN & port ref_loo_full sol_loo $LOOSC & port ref_rev_full sol_rev $REV & wait
port ref_px13_full sol_px13 $P13 & port ref_spd2_full sol_g4 $NONE & port ref_spd2_full ref_spd_full $NONE & wait
