# sol_final_ld: candidate final = sol_final (878a446) + tune's ld set (merge rule `tuneld`)

No gapsym, no gum (coordinator, 2026-12-17 02:58).

## Files

| file | size | what it is |
|---|---|---|
| `alt/sol_final_ld.cpp` | 61,950 B | the submission file (compact). Only `TL`, `SEED` and `MAXIT` are read from the environment. TL 4.75, `wallSlack` 3.75 (8.5 s wall guard). |
| `alt/sol_final_ld_full.cpp` | 70,507 B | the readable build with every test knob (`LD=0` switches the ld set off) |

Build command, from `cf2291A/fleet/merge`:
`python3 merge.py --feats rev,mid,loo,scanlite,xfer,sparselite,midgate,gap60,tunels6,tuneld --tl 4.75 --wallslack 3.75 --name sol_final`.
It writes `build/sol_final.cpp` and `build/sol_final_full.cpp`. Their md5 sums match the alt files:
`99293579cfe8210c999109d1451f8b38` and `d7e1cac88b541ee477ceb35f8b95bd46`.

## Identity: done (`verify_finld.sh 300000 37`, all 723 local files, fixed MAXIT)

- With `LD=0`, the readable build equals sol_final 878a446 (`bin/sol_final_full`) on 723/723 files.
- Compact equals readable on 723/723.
- It equals tune's `v5knob2.cpp` (claude/fleet-tune) run with the `port5ld.json` env on all 239 files where ld fires.
- As is, it differs from 878a446 only on files where ld fires: 231 of the 239 (the 8 others are tiny-budget files whose
  output does not move).

## Gates: not run here

The auto-mode permission check in this session refused the run twice. Exact command:

```
cd cf2291A/fleet/merge && ./gates_finld.sh > runs/gates_finld.out 2>&1
```

`gates_finld.sh` compiles `bin/finld` (compact) and `bin/finld_full` (readable) from the alt files if they are missing. It then
runs `SRC=alt/sol_final_ld.cpp BF=finld_full BC=finld GT=fld_ ./gates_v.sh`, which covers:
- size;
- tight / pinned / small via `benchp.sh`, plain and with forced gates `MIDF=1 LAMG=1 DCTH=10 SPARSE=1 GQD=0.5`;
- the samples s1 + s2;
- stress (`fleet/mid/stressb.sh`, plain and forced);
- peak RSS and user/sys CPU on 5 files;
- `chkw.sh` (MinGW g++ 13 compile and aligned-ymm stack check);
- `BADSTART=1` stress against `bin/sol_xfer`;
- the contention gate: 2 copies pinned to core 0 on `fleet/mid/pinst/p03q_s1.txt`, each needing user CPU ≥ 4.2 s and a
  valid order.

ld needs n ≥ 200 and the standard stress stops at n = 130, so `gates_finld.sh` adds:
- plain stress with n up to 500 (120 instances each, compact and readable);
- a second contention case on an ld-class n = 500 file (`proxy3/inst/p06_s1.txt`).

Inputs that are git-ignored and must exist locally:
- `inst/ insts/ inst2/ inst3/` (benchp sets);
- `fleet/mid/pinst/p03q_s1.txt`;
- `proxy/inst/p06_s1 p13_s1 p25_s1`;
- `fleet/merge/inst13/A_s1.txt`;
- `proxy3/inst/` (`OUT=proxy3/inst SPECS=fleet/merge/pv3/specs_v3.txt fleet/merge/pv3/mk_v3.sh`);
- `bin/sol_xfer`: from `src/sol_xfer.cpp`, which `merge.py` fetches from 44b9496.

Any n = 500 file can stand in for a missing RSS/CPU or ld contention file.

Reference (sol_final 878a446, same gates):
- tight / pinned / small 348.82 / 743.79 / 1662.50, 0 invalid;
- samples 14.2551175793;
- CPU 4.72-4.75 s user;
- RSS ≤ 15.9 MB;
- contention 4.21 / 4.22 s.

## Measured gain (q4, TL 4.75, CPU-only clock; RESULT.md "tune's loose-dense set")

| set | ld − off |
|---|---|
| pooled, 208 jobs | +0.058 ± 0.008 % (7.1 se) |
| without 06/19 | +0.045 ± 0.009 |
| v3 | +0.054 ± 0.009 |
| v2.1 | +0.066 ± 0.016 |
| 13 | +0.025 ± 0.009 |
