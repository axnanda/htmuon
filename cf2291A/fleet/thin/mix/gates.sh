#!/bin/bash
# gates.sh SRC.cpp TAG : validity gates for a compact submission build (run with all 4 cores free)
C=/home/user/htmuon/cf2291A; S=/tmp/claude-0/s/985769807510/scratchpad/gates/$2; mkdir -p $S
echo "== $2: size $(wc -c < $1) bytes (limit 64000)"
g++ -O2 -std=gnu++20 -o $S/bin $1 || { echo "BUILD FAIL"; exit 1; }
x86_64-w64-mingw32-g++ -O2 -std=gnu++20 -o $S/bin.exe $1 2>&1 | head -3; [ -s $S/bin.exe ] && echo "mingw g++ 13: OK ($(file -b $S/bin.exe | cut -c1-30))" || echo "mingw: FAIL"
for set in tight pinned small; do P=4 SEED=1 $C/benchp.sh $S/bin $S/run_$set $set | tail -1; done
a=$($S/bin < $C/s1.txt > $S/s1.out; $C/scorer $C/s1.txt $S/s1.out | tail -1 | sed 's/points: //'); b=$($S/bin < $C/s2.txt > $S/s2.out; $C/scorer $C/s2.txt $S/s2.out | tail -1 | sed 's/points: //')
echo "samples: $a + $b = $(echo "$a + $b" | bc -l) (want 14.2551175793)"
TIMEFORMAT='%U %S'
for f in $C/proxy21/inst/p06_s21.txt $C/proxy21/inst/p13_s21.txt $C/proxy21/inst/p03_s21.txt $C/proxy21/inst/p10_s21.txt; do
  ( taskset -c 0 $S/bin < $f > $S/t.out & pid=$!; pk=0; while kill -0 $pid 2>/dev/null; do r=$(awk '/VmHWM/{print $2}' /proc/$pid/status 2>/dev/null); [ -n "$r" ] && [ $r -gt $pk ] && pk=$r; sleep 0.2; done; echo $pk > $S/pk ) 
  { time taskset -c 1 $S/bin < $f > $S/t2.out; } 2> $S/t.err
  echo "$(basename $f) user+sys $(awk '{printf "%.2f s", $1+$2}' $S/t.err) peakRSS $(( $(cat $S/pk)/1024 )) MB pts $($C/scorer $f $S/t2.out | tail -1 | sed 's/points: //')"; done
