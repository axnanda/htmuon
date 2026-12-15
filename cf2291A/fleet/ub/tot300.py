import math,os
j={1:47.90,2:43.47,3:34.60,4:32.94,5:29.86,6:38.08,7:32.09,8:39.73,9:29.38,10:36.59,11:46.86,12:27.48,13:25.42,14:46.60,15:44.28,16:36.06,17:33.23,18:30.00,19:40.20,20:29.28,21:41.16,22:29.80,23:35.55,24:47.67,25:27.75}
h60={}
for l in open('../pv2/headroom.txt'):
    t=l.split()
    if t and t[0].isdigit(): h60[int(t[0])]=float(t[2])   # s1 instance value
rows=[];tot46=sum(j.values());tot300=0;tot60=0
print("test  300s-vs-4.6s %  60s(s1) %   judge  judge*ratio300")
for t in range(1,26):
    b=f"p{t:02d}_s1";f=f'runs/l300_s1/{b}.pts'
    if not os.path.exists(f):continue
    L=float(open(f).read());g=[float(open(f'../pv2/runs/fin2_g4_s{s}/{b}.pts').read()) for s in (1,2)];g=sum(g)/2
    r=L/g;tot300+=j[t]*r;tot60+=j[t]*math.exp(h60.get(t,0)/100)
    print(f"{t:4d}  {100*math.log(r):+7.2f}      {h60.get(t,0):+6.2f}   {j[t]:6.2f}  {j[t]*r:7.2f}")
print(f"judge total (sol_g4 4.6 s) {tot46:.2f};  g4@60 s scaled {tot60:.2f} (+{tot60-tot46:.2f});  g4@300 s scaled {tot300:.2f} (+{tot300-tot46:.2f})")
