# proxy v2 (fleet/pv2) — judge-faithful benchmark for the 25 preliminary tests

```
cd cf2291A && fleet/pv2/mk.sh          # writes proxy2/inst/pNN_s{1..4}.txt (100 files, ~10 s, numpy only)
SEEDS="5 6" fleet/pv2/mk.sh            # fresh instance seeds;  TESTS="03 16" restricts tests
python3 fleet/pv2/stat.py proxy2/inst RUNDIR...   # per test: sol output vs judge score / S/edge / R/edge buckets
```
Generators: `gen5.py` = pxb's `gen4.py` + `pin=FRAC`, `S=pow:C:K`, `S=sparse:Z:LO:HI` (no scipy); `gen13.py` = px13's
test-13 generator (family A). Per-test models in `specs.txt`. Judge facts in `judge.py` (scores, S/R buckets decoded from
sol_r3 memory, probe parameters); `implied.py` prints the C/B implied by the judge numbers.
Time calibration vs the judge's TL 1.0 s run: `timecal.py` (data `tjudge.py`, table `timecal.txt`); judge 4.6 s ≈ local
TL 8–9 s (sol_g4 on v2 at 7.8 s totals 906.32 vs judge 906.28). `tvar2.sh TAG "SPEC"` tests a spec variant at the
speed-corrected TLs; `mkprobe_t.sh` rebuilds the 0.2 s probe solver with TL from env.
Status: see RESULT.md (calibration in progress until RESULT.md says final).
