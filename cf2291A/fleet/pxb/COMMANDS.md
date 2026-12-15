# fleet/pxb — exact commands

All from `cf2291A/fleet/pxb/` after the fleet setup (`../../mkinst.sh`, `g++ -O2 -std=c++20 -o ../../sol_g4 ../../sol_g4.cpp`).
Needs python3 + numpy (+ scipy only for the `S=corr:` / `OP=corr:` options). Instances go to `$G`
(default: the session scratchpad; set `G=/some/dir` to choose). Nothing large is committed.

```bash
# stand-ins for hidden tests 9, 22, 12, 25, 20 (+ sibling 7), 4 seeds each, solver = $BIN (default ../../sol_g4), 4 procs
./batch.py standins.txt "1 2 3 4"
BIN=../../sol_s8 TL=0.2 ./batch.py standins.txt "1 2 3 4"     # the probe-like 0.2 s score
./batch.py standinsA.txt "1 2 3 4"                            # variant A for 12/25 (uniform R)

# single instance by hand, e.g. stand-in for test 9, seed 1
python3 gen4.py s09_s1.txt 400 410 0.25 0.906 0.93 S=band:22:78 seed=1
python3 gen4.py s22_s1.txt 440 449 0.25 0.8905 0.91 S=band:22:78 seed=1
python3 gen4.py s12_s1.txt 450 4941 0.5 0.976 0.98 span=0.26 R=band:0.03:0.97 seed=1
python3 gen4.py s25_s1.txt 479 4960 0.5 0.988 0.988 span=0.3 R=band:0.03:0.97 hnoise=0 seed=1
python3 gen4.py s20_s1.txt 63 78 0.25 0.9375 1.0 npin=8 seed=1
python3 gen4.py s07_s1.txt 127 156 0.25 0.891 0.963 npin=8 seed=1

# long runs (one process per instance, all in parallel; keep #instances <= cores)
./longrun.sh 300 1 OUTDIR $G/s09_s1.txt $G/s22_s1.txt $G/s12_s1.txt $G/s25_s1.txt

# decomposition: min cost under the constraints (S=R=0), max quality ignoring cost (B=1e15), constraints removed
python3 modinst.py $G/s12_s1.txt s12_costonly.txt costonly    # also: nocost | nowin | noprec | nocons
# edge overlap between outputs and displacement from the Smith order
python3 overlap.py INSTANCE OUT1 OUT2 ...
```

`gen4.py` knobs (see its docstring): `S=unif|band:LO:HI|beta:K|add:W|corr:C|lowS|sparse`, `R=unif|low|band:LO:HI|add:W|beta:K`,
`OP=unif|logu|corr:C`, `span`, `pmode=pairs|near|chain:L|layer:K`, `wfrac`, `wdist=u2|exp|pow:P`, `npin`, `hnoise`, `Q0`.
