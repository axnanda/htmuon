# pin — working notes (numbers go to RESULT.md)

Compartment crossings in sol_g4 (instrumented copy g4_cc.cpp, SEED 1, 4.6 s), counted per accepted move:
- p03q_s1 (N=500, 17 pins): skip insertion 898 of 90,974 moves cross a pin (1,831 agents); linear insertion 168 of 100,969
  (in-place reversal of a 3-segment centred on a pin); heat-bath swap 6,130 of 19,138 (32%); Metropolis swap 20, 3-cycle 3;
  block exchange and reversal 0.
- p16q_s1 (N=200, 8 pins): skip 3,406; linear insertion 830; swap 6,915 of 31,431; others < 30.
- p07q_s1 (N=127, 10 pins): skip 50,553; linear insertion 20,653; swap 40,702 of 128,260.
=> agents change compartment thousands of times per run; segments of length >= 2 never do (no insertion can cross a pin).

gskip (generalized skip insertion, L>=2): GSCHK full validation on p03q/p16q/p07q/p20q: 0 invalid moves, drift 0.

Freezing experiment (p03q, g4 4.6 s on an instance whose windows are cut to the compartment each agent occupies in a reference
solution; scored on the original instance):
- reference = g4 60 s solution: s1 33.55 / 33.52 (60 s itself 33.57), s2 33.59 / 33.62 (60 s 33.67)
- reference = another g4 4.6 s solution: s1 33.08 / 33.12, s2 33.37 / 33.29 (unrestricted 4.6 s: s1 33.05..33.22, s2 33.36..33.39)
=> the compartment assignment is the slow variable; within-compartment order is easy given the right assignment.
Solutions differ in compartment for 25-31% of agents (4.6 s vs 4.6 s and 4.6 s vs 60 s alike).
