import os,math,sys
# usage: pair.py A_prefix B_prefix seeds...   (dirs runs/{prefix}_s{seed})
A,Bp=sys.argv[1],sys.argv[2];seeds=sys.argv[3:]
v=[]
for s in seeds:
    for f in os.listdir(f'runs/{A}_s{s}'):
        if f.endswith('.pts'):
            a=float(open(f'runs/{A}_s{s}/{f}').read());b=float(open(f'runs/{Bp}_s{s}/{f}').read());v.append(100*math.log(b/a))
m=sum(v)/len(v);sd=(sum((x-m)**2 for x in v)/(len(v)-1))**.5
print(f"{Bp} vs {A}: pairs {len(v)} mean% {m:+.3f} se {sd/len(v)**.5:.3f} wins {sum(x>0 for x in v)}/{len(v)}")
