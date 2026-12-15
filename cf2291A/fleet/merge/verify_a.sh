#!/bin/bash
# verify_a.sh [MAXIT] [SEED]: fixed-MAXIT equality of the merge against the single-feature builds (all on the spd base).
# class -> reference: mid proxies -> ref_mid, test-13 stand-ins -> ref_px13, N<200 -> ref_rev, everything else -> ref_spd.
# Also: compacted sol_merge == sol_merge_full, and each spd-based reference vs its g4-based original (sol_F).
cd "$(dirname "$0")"; C=../..; MX=${1:-300000}; SD=${2:-3}
MID="$C/proxy/inst/p03_s1.txt $C/proxy/inst/p04_s2.txt $C/proxy/inst/p08_s1.txt $C/proxy/inst/p16_s3.txt $C/proxy/inst/p17_s1.txt $C/proxy/inst/p21_s2.txt $C/fleet/mid/pinst/p03q_s1.txt $C/fleet/mid/pinst/p16q_s2.txt"
P13="inst13/A_s1.txt inst13/A_s2.txt inst13/R_s1.txt inst13/R_s2.txt"
REV="$C/proxy/inst/p07_s1.txt $C/proxy/inst/p20_s1.txt $C/proxy/inst/p24_s1.txt $C/proxy/inst/p07_s2.txt $C/proxy/inst/p24_s2.txt $(ls $C/insts/s[0-6]_n{60,140}.txt) $(ls $C/inst2/t7_n50.txt $C/inst2/t8_n50.txt $C/inst2/t9_n20_1.txt $C/inst2/t9_n100_1.txt) $(ls $C/inst3/c1[012]_n80_1.txt) $C/s1.txt $C/s2.txt"
LOO="$(for t in 02 06 10 13 14 15 23; do echo $C/proxy/inst/p${t}_s1.txt; done) $C/proxy/inst/p06_s2.txt $C/proxy/inst/p15_s2.txt"
NONE="$(for t in 01 05 09 11 12 18 19 22 25; do echo $C/proxy/inst/p${t}_s1.txt; done) $(ls $C/inst/*_n500.txt | head -6) $C/inst2/t9_n500_1.txt $C/inst3/c12_n400_1.txt"
chk(){ # cls ref files...
  local cls=$1 ref=$2; shift 2; local n=0 bad=0 badc=0
  for f in "$@"; do
    a=$(MAXIT=$MX SEED=$SD bin/sol_merge_full < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/$ref < $f | md5sum); c=$(MAXIT=$MX SEED=$SD bin/sol_merge < $f | md5sum)
    n=$((n+1)); [ "$a" != "$b" ] && { bad=$((bad+1)); echo "  DIFF merge vs $ref: $f"; }; [ "$a" != "$c" ] && { badc=$((badc+1)); echo "  DIFF compact vs full: $f"; }
  done
  echo "$cls: $n files, merge_full vs $ref differ $bad, compact vs full differ $badc"
}
port(){ # spd-based ref vs g4-based original
  local ref=$1 orig=$2; shift 2; local n=0 bad=0
  for f in "$@"; do a=$(MAXIT=$MX SEED=$SD bin/$ref < $f | md5sum); b=$(MAXIT=$MX SEED=$SD bin/$orig < $f | md5sum); n=$((n+1)); [ "$a" != "$b" ] && bad=$((bad+1)); done
  echo "  port check $ref vs $orig: $n files, differ $bad"
}
chk mid ref_mid_full $MID & chk px13 ref_px13_full $P13 & chk rev ref_rev_full $REV & chk loo ref_loo_full $LOO & wait
chk none ref_spd_full $NONE
port ref_mid_full sol_mid $MID & port ref_px13_full sol_px13 $P13 & port ref_rev_full sol_rev $REV & port ref_loo_full sol_loo $LOO & wait
port ref_spd_full sol_g4 $NONE
