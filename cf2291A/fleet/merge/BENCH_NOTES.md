# benchmark log (simultaneous pairs, pair.sh; A and B on neighbouring cores, same file, same seed)
B1 old proxies (50 + 8 pinned mid), seeds 31-34, sol_g4 -> sol_merge: ALL +0.222 +/- 0.024 (166/232); mid +0.242 +/- 0.034; loo+scan +0.519 +/- 0.066;
   scan +0.054 +/- 0.042; rev -0.018 +/- 0.018; none (spd2 only) +0.044 +/- 0.027; 0 invalid
B2 proxy v2 (100), seeds 31-32, sol_g4 -> sol_merge: ALL +0.144 +/- 0.022 (125/200); mid +0.173 +/- 0.044; loo+scan +0.382 +/- 0.058;
   px13+scan +0.136 +/- 0.029 (7/8); scan +0.075 +/- 0.027; rev -0.000 +/- 0.024; none (spd2 only) -0.016 +/- 0.026; 0 invalid
B3 old proxies, seeds 31-32, spd2 -> sol_merge: ALL +0.137 +/- 0.026; mid +0.210 +/- 0.045; loo+scan +0.223 +/- 0.063; scan +0.063 +/- 0.056;
   rev +0.010 +/- 0.017; none +0.015 +/- 0.045 (identical decisions: timing noise only)
earlier (spd base, before spd2/scan), seeds 21-23, sol_g4 -> merge: ALL +0.148 +/- 0.028 (176 pairs); mid +0.201; loo +0.267; rev +0.010; none +0.047
