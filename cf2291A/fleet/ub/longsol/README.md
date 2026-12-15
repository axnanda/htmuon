# sol_g4 outputs on proxy v2 instance s1 of every test (pNN_s1)

Instances: `cd cf2291A && SEEDS=1 fleet/pv2/mk.sh` → `proxy2/inst/pNN_s1.txt` (deterministic; generator `fleet/pv2/gen5.py`,
`gen13.py`, specs `fleet/pv2/specs.txt` at commit b96427d or later). Check: `cd proxy2/inst && md5sum -c ../../fleet/ub/longsol/inst_s1.md5`.

Files: `pNN_s1_<time>.ord` is sol_g4's stdout, renamed from `.out` because the repo ignores `*.out`. Score with
`cf2291A/scorer proxy2/inst/pNN_s1.txt FILE`.
- `_4.6s_seed1/2`, `_7.8s_seed1/2`: TL 4.6 / 7.8 s, SEED 1 / 2 (P=4 on 4 cores)
- `_18s`: TL 18.4 s, `_60s`: TL 60 s, `_300s`: TL 300 s (one run each, SEED 1)
- `_300s_seed2/3`: two more 300 s runs (SEED 2, 3) on tests 2, 3, 14, 15, 17, 19

Judge time: judge 4.6 s ≈ local 8.6 s (`fleet/ub/RESULT.md` §5), so 300 s local ≈ 160 judge-seconds.
