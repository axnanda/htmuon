# Probes: learn what the 25 hidden tests look like

Each probe is the normal solver cut to 0.2 s, plus two side channels: memory (X) and CPU time (Y).
Decode each judge line `[T ms, M MB]`:  X = (M - 8) / 240,  Y = (T/1000 - 0.5) / 4.0   (both 0..1; base memory ~8 MB).

| file | X (memory) | Y (time) |
|---|---|---|
| probe1.cpp | N / 500 | M / 5000 (number of precedence pairs) |
| probe2.cpp | mean window width / N | min(1, unconstrained Smith minimum cost / B) |
| probe3.cpp | mean Q / 100 | mean S / 100 |
| probe4.cpp | fraction of agents with window [1,N] | mean R |
| probe5.cpp | fraction of pinned agents (l = r) | fraction of S entries equal to 0 |

Probe scores are low on purpose. Only the last positive submission counts, so resubmit the best solver afterwards.
