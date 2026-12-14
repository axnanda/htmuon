#!/bin/bash
# $1 id ; env BIN TLS MAXN
cd /home/user/htmuon/cf2291A; id=$1; D=out/m1/stress
fam=$((id % 13)); n=$(( (id * 7919) % ${MAXN:-500} + 1 ))
./gen $((id+9000)) $n $fam > $D/i_$id.txt
TL=$TLS $BIN < $D/i_$id.txt > $D/o_$id.txt 2>/dev/null
res=$(./scorer $D/i_$id.txt $D/o_$id.txt | head -1)
if [ "$res" != "valid: yes" ]; then echo "BAD id=$id fam=$fam n=$n"; cp $D/i_$id.txt $D/bad_$id.txt; else echo ok; fi
rm -f $D/i_$id.txt $D/o_$id.txt
