#!/bin/bash
# N=80 fam 01: bound (lagt3) on the stripped instance and on the original (annealer best of 2 at k=45000 as reference)
D=/tmp/claude-0/s/780846748192/scratchpad/midn
for s in 1 2; do g=$D/f01_n80_s${s}_none.txt; echo "N80 s$s none $(bin/lagt3 $g $g.out 20000 1500 2>$g.lag3 | awk '{print $9, $10, $11, $12}')"; done
for s in 1 2; do f=$D/f01_n80_s$s.txt; best=0
  for rs in 1 2; do MAXIT=$((80*45000)) SEED=$rs ADAN=1 GSN=1 RUNS=1 bin/sol_merge3_rec < $f > $f.o$rs 2>/dev/null; p=$(../../scorer $f $f.o$rs | awk '/^points/{print $2}')
    if awk -v a=$p -v b=$best 'BEGIN{exit !(a>b)}'; then best=$p; cp $f.o$rs $f.out; fi; echo "N80 s$s orig rs$rs $p"; done
  echo "N80 s$s orig $(bin/lagt3 $f $f.out 20000 1500 2>$f.lag3 | awk '{print $9, $10, $11, $12}')"
  g=$D/f01_n80_s${s}_win.txt; python3 strip.py $f $g win; cp $f.out $g.out0; best=0
  for rs in 1 2; do MAXIT=$((80*45000)) SEED=$rs ADAN=1 GSN=1 RUNS=1 bin/sol_merge3_rec < $g > $g.o$rs 2>/dev/null; p=$(../../scorer $g $g.o$rs | awk '/^points/{print $2}')
    if awk -v a=$p -v b=$best 'BEGIN{exit !(a>b)}'; then best=$p; cp $g.o$rs $g.out; fi; echo "N80 s$s nowin rs$rs $p"; done
  echo "N80 s$s nowin $(bin/lagt3 $g $g.out 20000 1500 2>$g.lag3 | awk '{print $9, $10, $11, $12}')"; done
