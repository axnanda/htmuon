# Self-test of the harness (measured 17 Dec, this container, 4 cores)

Commit of the harness: see `git log` of this directory. Baseline = `base/sol_final.cpp` (sha1 9c4418ef), wallSlack 100.

## 1. Baseline against itself, `ref.sh base/sol_final.cpp` (default: 68 jobs, 0 invalid)
```
family     n  base pts  cand pts  gain% cand-base   gain% 2+2 arms    floor base2-base  floor cand2-cand 
---------------------------------------------------------------------------------------------------------
02         4    43.719    43.701  -0.002 ± 0.029    -0.041 ± 0.033    -0.037 ± 0.078    -0.116 ± 0.046   
03         4    34.608    34.678  -0.012 ± 0.165    +0.202 ± 0.112    -0.190 ± 0.116    +0.238 ± 0.073   
04         4    32.723    32.718  -0.143 ± 0.066    -0.016 ± 0.035    -0.056 ± 0.067    +0.198 ± 0.151   
05         4    30.033    30.033  -0.019 ± 0.027    +0.002 ± 0.053    -0.008 ± 0.069    +0.034 ± 0.164   
06         4    38.156    38.187  +0.116 ± 0.072    +0.080 ± 0.067    -0.070 ± 0.106    -0.142 ± 0.089   
09         4    29.291    29.305  +0.051 ± 0.032    +0.047 ± 0.065    -0.022 ± 0.122    -0.032 ± 0.082   
10         4    37.555    37.560  +0.027 ± 0.131    +0.013 ± 0.093    +0.116 ± 0.122    +0.090 ± 0.321   
12         4    27.480    27.480  +0.001 ± 0.031    -0.002 ± 0.016    -0.009 ± 0.043    -0.015 ± 0.033   
13         4    25.461    25.451  -0.036 ± 0.024    -0.039 ± 0.034    +0.024 ± 0.042    +0.019 ± 0.064   
14         4    46.857    46.859  +0.023 ± 0.090    +0.003 ± 0.080    -0.026 ± 0.126    -0.066 ± 0.078   
15         4    44.565    44.528  -0.073 ± 0.090    -0.084 ± 0.023    -0.049 ± 0.066    -0.070 ± 0.151   
17         4    33.177    33.177  +0.041 ± 0.221    +0.000 ± 0.063    +0.070 ± 0.187    -0.010 ± 0.174   
18         4    29.969    29.984  +0.023 ± 0.075    +0.048 ± 0.095    -0.084 ± 0.044    -0.033 ± 0.040   
21         4    41.066    41.079  +0.027 ± 0.042    +0.032 ± 0.019    -0.044 ± 0.066    -0.035 ± 0.035   
22         4    29.843    29.887  +0.101 ± 0.114    +0.146 ± 0.119    -0.093 ± 0.071    -0.003 ± 0.045   
23         4    36.673    36.632  -0.322 ± 0.138    -0.111 ± 0.071    -0.414 ± 0.144    +0.008 ± 0.148   
25         4    27.576    27.560  -0.127 ± 0.107    -0.059 ± 0.073    -0.095 ± 0.066    +0.040 ± 0.051   
---------------------------------------------------------------------------------------------------------
TOTAL     68    34.633    34.636  -0.019 ± 0.025    +0.013 ± 0.017    -0.058 ± 0.025    +0.006 ± 0.029   
total gain (cand vs base) = -0.019% = -0.8 se;  both-copies estimate +0.013 ± 0.017
jobs where cand > base: 31/68
invalid outputs (points = 0, crash, or killed at 9 s wall): base 0, cand 0, base2 0, cand2 0   OK
max user CPU s: base 4.75 cand 4.74 base2 4.75 cand2 4.74   max RSS MB: base 15.9 cand 15.9
no run above 4.9 s CPU
per-run data: /home/user/htmuon/cf2291A/fleet/ref/.cache/runs/1217_030249_9c4418ef_default/results.tsv
```

Gain 0 within noise: -0.019 ± 0.025 (both-copies estimate +0.013 ± 0.017). Duplicate floor: base2-base -0.058 ± 0.025
(2.3 se, with a sign that does not repeat in cand2-cand +0.006 ± 0.029; in the older run below base2-base is +0.012 ± 0.026), so treat
about ±0.05 as the floor of one default run. Per-job sd of the paired gain about 0.2 %.
Per-family se is 0.02-0.4 (n = 4), so only the TOTAL is meaningful; 23, 10, 3, 17 are the noisiest families.

## 2. Older solver against the baseline, `CAND_ENV="TL=4.75" ref.sh cf2291A/sol_merge.cpp` (sol_merge.cpp: TL default 4.6, wallSlack 1.0 on a CPU-bound box)
```
family     n  base pts  cand pts  gain% cand-base   gain% 2+2 arms    floor base2-base  floor cand2-cand 
---------------------------------------------------------------------------------------------------------
02         4    43.614    43.659  +0.140 ± 0.156    +0.102 ± 0.037    -0.035 ± 0.050    -0.112 ± 0.207   
03         4    34.643    34.666  +0.002 ± 0.123    +0.066 ± 0.045    -0.160 ± 0.117    -0.033 ± 0.116   
04         4    32.703    32.720  +0.190 ± 0.038    +0.052 ± 0.055    +0.081 ± 0.073    -0.194 ± 0.101   
05         4    30.042    29.979  -0.215 ± 0.106    -0.210 ± 0.084    -0.114 ± 0.082    -0.105 ± 0.118   
06         4    38.153    38.151  +0.126 ± 0.082    -0.006 ± 0.086    +0.189 ± 0.099    -0.075 ± 0.096   
09         4    29.298    29.286  -0.044 ± 0.080    -0.044 ± 0.073    +0.046 ± 0.097    +0.046 ± 0.036   
10         4    37.526    37.281  -0.616 ± 0.270    -0.656 ± 0.162    +0.037 ± 0.272    -0.042 ± 0.216   
12         4    27.485    27.469  -0.080 ± 0.019    -0.059 ± 0.024    -0.003 ± 0.024    +0.039 ± 0.031   
13         4    25.463    25.466  +0.038 ± 0.074    +0.015 ± 0.027    -0.004 ± 0.069    -0.051 ± 0.038   
14         4    46.893    46.889  +0.029 ± 0.019    -0.008 ± 0.038    +0.011 ± 0.068    -0.063 ± 0.017   
15         4    44.537    44.461  -0.082 ± 0.133    -0.171 ± 0.070    +0.126 ± 0.187    -0.051 ± 0.074   
17         4    33.184    33.156  -0.016 ± 0.124    -0.085 ± 0.058    +0.063 ± 0.127    -0.074 ± 0.102   
18         4    29.990    29.937  -0.119 ± 0.071    -0.177 ± 0.078    +0.174 ± 0.078    +0.058 ± 0.169   
21         4    41.076    41.073  +0.013 ± 0.022    -0.008 ± 0.034    -0.037 ± 0.041    -0.078 ± 0.014   
22         4    29.871    29.858  -0.081 ± 0.089    -0.046 ± 0.034    -0.092 ± 0.098    -0.022 ± 0.085   
23         4    36.668    36.294  -0.930 ± 0.427    -1.024 ± 0.333    -0.113 ± 0.074    -0.300 ± 0.214   
25         4    27.564    27.547  +0.013 ± 0.119    -0.063 ± 0.056    +0.031 ± 0.078    -0.121 ± 0.095   
---------------------------------------------------------------------------------------------------------
TOTAL     68    34.630    34.582  -0.096 ± 0.046    -0.137 ± 0.040    +0.012 ± 0.026    -0.069 ± 0.027   
total gain (cand vs base) = -0.096% = -2.1 se;  both-copies estimate -0.137 ± 0.040
jobs where cand > base: 30/68
invalid outputs (points = 0, crash, or killed at 9 s wall): base 0, cand 0, base2 0, cand2 0   OK
max user CPU s: base 4.75 cand 4.75 base2 4.75 cand2 4.74   max RSS MB: base 15.9 cand 15.6
no run above 4.9 s CPU
per-run data: /home/user/htmuon/cf2291A/fleet/ref/.cache/runs/1217_030850_88b03951_default/results.tsv
```

The harness sees what the audit saw: the older solver is behind (-0.096 ± 0.046, both-copies -0.137 ± 0.040), almost all of it on the
sparse tests 23 (-0.93) and 10 (-0.62), which is the family v7's scan/sparse changes were built for (Audit 2: sparse +0.50).

## 3. `ref.sh base/sol_final.cpp small` (60 instances: 20 small, 16 tight, 24 pinned)
```
invalid outputs (points = 0, crash, or killed at 9 s wall): base 0, cand 0, base2 0, cand2 0   OK
max user CPU s: base 4.74 cand 4.73 base2 4.73 cand2 4.74   max RSS MB: base 15.5 cand 15.6
no run above 4.9 s CPU
per-run data: /home/user/htmuon/cf2291A/fleet/ref/.cache/runs/1217_031453_9c4418ef_small/results.tsv
```

Total gain +0.000 ± 0.012 (small instances are solved to optimality or identical).
Note: that run printed a spurious load warning (load average from the previous run); the check now samples /proc/stat for 1 s.
