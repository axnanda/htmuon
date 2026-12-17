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
s = open(sys.argv[2]).read()
old = 'int skMin=7;bool useSkip=!scanDef;'
assert s.count(old) == 1
s = s.replace(old, 'int skMin=7;bool useSkip=!scanDef;if(getenv("USESKIP"))useSkip=EV("USESKIP",0)>0;')
old = 'if(tight*50>=n)skipRate=128;}'
assert s.count(old) == 1
s = s.replace(old, old + 'if(getenv("SKIPR"))skipRate=(int)EV("SKIPR",26);')
open(sys.argv[2], 'w').write(s)
print('USESKIP ok')
s = open(sys.argv[2]).read()
old = 'MGk=n>=200;if(MGk){'
assert s.count(old) == 1
s = s.replace(old, 'if(getenv("PHS"))pHS=(int)EV("PHS",12);if(getenv("PHB"))pHB=(int)EV("PHB",68);' + old)
open(sys.argv[2], 'w').write(s)
print('PHS ok')
s = open(sys.argv[2]).read()
old = 'const double invB0=1.0/(double)B;double invB=invB0,mu=1.0;'
assert s.count(old) == 1
ins = ('if(getenv("START")){FILE*fs=fopen(getenv("START"),"r");if(fs){static int sp[MAXN+2];sp[0]=n;sp[n+1]=n;bool okr=true;'
       'for(int k=1;k<=n;k++){int v;if(fscanf(fs,"%d",&v)!=1){okr=false;break;}sp[k]=v-1;}fclose(fs);double f;ll c;'
       'if(okr&&evaluateOrder(sp,f,c)&&c<=B){memcpy(p,sp,sizeof(int)*(n+2));rebuildAll();consider();fprintf(stderr,"START ok f=%.6f\\n",f);}else fprintf(stderr,"START rejected\\n");}}\n')
s = s.replace(old, ins + old)
open(sys.argv[2], 'w').write(s)
print('START ok')
s = open(sys.argv[2]).read()
for old, new in [('if(el>=.05&&el<.35&&(int)(el*200)!=thL)', 'if(el>=TH1&&el<TH2&&(int)(el*200)!=thL)'),
                 ('if(!thOn&&el>=.35&&el<.87&&thN)', 'if(!thOn&&el>=TH2&&el<TH3&&thN)'),
                 ('if(thOn&&el>=.87)', 'if(thOn&&el>=TH3)'),
                 ('c*20>=(unsigned)thN', 'c*THF>=(unsigned)thN')]:
    assert s.count(old) == 1, old
    s = s.replace(old, new)
s = s.replace('static double now(){', 'static double TH1=.05,TH2=.35,TH3=.87;static unsigned THF=20;\nstatic double now(){', 1)
s = s.replace('RW=0.002*EV("RWM",1.0);', 'RW=0.002*EV("RWM",1.0);TH1=EV("TH1",.05);TH2=EV("TH2",.35);TH3=EV("TH3",.87);THF=(unsigned)EV("THF",20);', 1)
open(sys.argv[2], 'w').write(s)
print('TH ok')
s = open(sys.argv[2]).read()
old = 'if(el>=TH1&&el<TH2&&(int)(el*200)!=thL)'
assert s.count(old) == 1
s = s.replace(old, 'if(el>=TH1&&el<THC&&(int)(el*200)!=thL)')
s = s.replace('static double TH1=.05,TH2=.35,TH3=.87;', 'static double TH1=.05,TH2=.35,TH3=.87,THC=.35;', 1)
s = s.replace('TH3=EV("TH3",.87);', 'TH3=EV("TH3",.87);THC=EV("THC",TH2);', 1)
open(sys.argv[2], 'w').write(s)
print('THC ok')
s = open(sys.argv[2]).read()
old = 'const bool ldF=n>=200&&!midF&&!sparseS&&(true);'
assert s.count(old) == 1
s = s.replace(old, 'const bool ldF=n>=(int)EV("LDN",200)&&!midF&&!sparseS&&(true);')
open(sys.argv[2], 'w').write(s)
print('LDN ok')
s = open(sys.argv[2]).read()
old = 'int tourK=scanDef?3:2;'
assert s.count(old) == 1
s = s.replace(old, 'int tourK=(int)EV("TOURK",scanDef?3:2);')
open(sys.argv[2], 'w').write(s)
print('TOURK ok')
s = open(sys.argv[2]).read()
a = 'if(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}'
b = 'if(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}'
assert s.count(a) == 1 and s.count(b) == 1
s = s.replace(a, a.replace('if(tourK>2){', 'for(int tt=2;tt<tourK;tt++){'))
s = s.replace(b, b.replace('if(tourK>2){', 'for(int tt=2;tt<tourK;tt++){'))
open(sys.argv[2], 'w').write(s)
print('TOURK loop ok')
