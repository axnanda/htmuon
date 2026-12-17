# Soft-constraint prototype build chain (all against the CPU-clock experiment build)
```
python3 ../tools/mkexp.py sol_final_r2_cpu.cpp exp_cpu.cpp      # env-knob build (identical to r2 with no env)
python3 mksoft.py   exp_cpu.cpp  soft_cpu4.cpp                    # soft raw windows, scalar soft scan (SOFT=1)
python3 mksoftp.py  soft_cpu4.cpp softp_cpu4.cpp                  # + optional soft precedence (SOFTP=1)
python3 mksoftavx.py soft_cpu4.cpp softavx_cpu.cpp                # AVX2 soft scan (SOFTAVX=1 default)
python3 mksoftmix.py softavx_cpu.cpp softmix_cpu.cpp              # full move mix while w=0 (SOFTMIX=1)
```
`sol_final_r2_cpu.cpp` = `sol_final_r2.cpp` with `wallSlack=3.75` -> `100`. Every stage is byte-identical to r2 at fixed MAXIT when
SOFT is unset. Env: SOFT SE0 SE1 SEH SE2 SW0 SW1 SOFTLOG SOFTP SPF SOFTAVX SOFTMIX (see the script docstrings).
