#!/usr/bin/env python3
"""mkexp.py SRC DST : experiment build = SRC + env overrides (no env set -> identical behaviour)."""
import sys
s = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global s
    assert s.count(old) == cnt, (old, s.count(old))
    s = s.replace(old, new)
# helper
rep('static double now(){', 'static double EV(const char*k,double d){const char*s=getenv(k);return s?atof(s):d;}\nstatic double now(){')
# looseF n threshold + lambda schedule
rep('bool looseF=n>=350&&', 'bool looseF=n>=(int)EV("LN",350)&&')
rep('double lamL=looseF?log(1.5):0.0,lamP=0.4,lamE=0.8;', 'double lamL=looseF?log(EV("LAM0",1.5)):0.0,lamP=EV("LAMP",0.4),lamE=EV("LAME",0.8);')
# base multiplier (after all base edits, before T0)
rep('double t0Big=0.6;', 'double t0Big=EV("T0B",0.6);base*=EV("BASEM",1.0);T0m=EV("T0M",1.0);T1m=EV("T1M",1.0);')
# controller targets / clamps (after ldF + MG edits)
rep('MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}', 'MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}adA0*=EV("A0M",1.0);adA1*=EV("A1M",1.0);adHi*=EV("HIM",1.0);adHi1*=EV("HI1M",1.0);adLo*=EV("LOM",1.0);adLo1*=EV("LO1M",1.0);adG*=EV("AGM",1.0);qF=EV("QF",qF);qM=EV("QM",qM);')
# bonuses
rep('GB=.3*base;thB=.2*base;bool gp60=true;', 'GB=EV("GBM",.3)*base;thB=EV("THB",.2)*base;bool gp60=EV("GP60",1)>0;')
# segment length cap
rep('if(lenSel>n-1)lenSel=1;', 'if(lenSel>n-1)lenSel=1;')
open(sys.argv[2], 'w').write(s)
print('ok', len(s))
# --- R-weight multiplier in the dynamics (record/scoreOf stays exact)
s = open(sys.argv[2]).read()
n0 = s.count('-0.002*dE)')
s = s.replace('-0.002*dE)', '-RW*dE)')
assert s.count('float iv=(float)invV,rm=0.002f;') == 1
s = s.replace('float iv=(float)invV,rm=0.002f;', 'float iv=(float)invV,rm=(float)RW;')
s = s.replace('static double now(){', 'static double RW=0.002;\nstatic double now(){', 1)
s = s.replace('double TL=4.75;', 'RW=0.002*EV("RWM",1.0);double TL=4.75;', 1)
open(sys.argv[2], 'w').write(s)
print('RW replaced', n0)
s = open(sys.argv[2]).read()
old = 'int runsLeft=n<=40?8:n<=70?5:n<=110?3:n<=160?2:1;'
assert s.count(old) == 1
s = s.replace(old, old + 'if(getenv("RUNS"))runsLeft=(int)EV("RUNS",1);')
old = 'const double cutK=sparseS&&tl6?8.19491:ldF?10.5923:14.0;'
assert s.count(old) == 1
s = s.replace(old, 'const double cutK=EV("CUTK",sparseS&&tl6?8.19491:ldF?10.5923:14.0);')
open(sys.argv[2], 'w').write(s)
print('RUNS/CUTK ok')
