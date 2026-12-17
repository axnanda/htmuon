#!/usr/bin/env python3
"""S8: the controller reads the process CPU clock on every 4th tick (every 1024 steps) instead of every tick.
Base: tnow=now() every 256 steps; now() = max(CPU time, wall - 3.75 s) and the CPU-time read is a system call
(~1,100 cycles here, ~0.7 % of the run; GetProcessTimes on the judge, whose CPU clock only has 15.6 ms resolution).
Now: on the other 3 ticks tnow = last now() + wall time elapsed since (steady clock, vDSO, ~55 cycles). Wall time
elapsed >= CPU time elapsed, so the estimate never runs behind the CPU clock (the run can only end marginally earlier;
the error is reset every 1024 steps, i.e. under 0.2 ms). With MAXIT set, el comes from the step count and tnow does not
enter the trajectory, so fixed-MAXIT output is byte-identical; in time mode the schedule changes by < 0.2 ms."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
s = rep(s, 'double tnow=now();',
        'double tnow;if((clkK++&3)==0){tnow=now();clkC=tnow;clkW=wallNow();}else tnow=clkC+(wallNow()-clkW);')
s = rep(s, 'll iters=0,acc=0;', 'll iters=0,acc=0;unsigned clkK=0;double clkC=0,clkW=0;')
save(s)
