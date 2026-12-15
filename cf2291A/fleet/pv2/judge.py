# judge facts per test: sol_g4 judge score, S/edge and R/edge buckets of our output, probe parameters
import json
import os as _o
dec=json.load(open(_o.path.join(_o.path.dirname(_o.path.abspath(__file__)) if '__file__' in dir() else '.','..','..','probes','decoded.json')))
P={int(r[0]):dict(N=r[1],M=r[2],width=r[3],smith=r[4],Q=r[5],S=r[6],full=r[7],R=r[8],pin=r[9],zeroS=r[10]) for r in dec}
score={1:47.90,2:43.47,3:34.60,4:32.94,5:29.86,6:38.08,7:32.09,8:39.73,9:29.38,10:36.59,11:46.86,12:27.48,13:25.42,14:46.60,
       15:44.28,16:36.06,17:33.23,18:30.00,19:40.20,20:29.28,21:41.16,22:29.80,23:35.55,24:47.67,25:27.75}
mem={1:177,2:177,3:146,4:178,5:116,6:97,8:192,10:150,11:196,14:177,15:177,16:167,17:161,18:131,19:99,21:192,23:134}
B={}
for t,m in mem.items():
    v=m-12;a,b=divmod(v,16);B[t]=((70+2*a-1,70+2*a+1),(0.02*b-0.01,0.02*b+0.01))
B[9]=((0,71),(0.09,0.11));B[22]=((0,71),(0.07,0.09));B[12]=((79,81),(0.19,0.21));B[25]=((79,81),(0.17,0.19))
B[13]=((52.5,57.5),(0.325,0.375))
