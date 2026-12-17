import random, itertools, math, sys
random.seed(int(sys.argv[1])); N=int(sys.argv[2])
L0=random.randint(1,200000)
Q=[round(random.uniform(0,100),3) for _ in range(N)]
O=[random.randint(0,50000) for _ in range(N)]; P=[random.randint(1,10000) for _ in range(N)]; Po=[random.randint(1,10000) for _ in range(N)]
S=[[0 if i==j else round(random.uniform(0,100),3) for j in range(N)] for i in range(N)]
R=[[0 if i==j else round(random.uniform(0,1),3) for j in range(N)] for i in range(N)]
def cost(pm):
    T=L0; c=0
    for z in pm: c+=P[z]*T+Po[z]*O[z]; T+=O[z]
    return c
smith=sorted(range(N),key=lambda i:O[i]/P[i]); B=int(cost(smith)/0.8)
with open(sys.argv[3],'w') as f:
    f.write(f"{N} {L0} {B}\n")
    for i in range(N): f.write(f"{Q[i]:.3f} {O[i]} {P[i]} {Po[i]}\n")
    for i in range(N): f.write(" ".join(f"{S[i][j]:.3f}" for j in range(N))+"\n")
    for i in range(N): f.write(" ".join(f"{R[i][j]:.3f}" for j in range(N))+"\n")
    f.write("0\n")
    for i in range(N): f.write(f"1 {N}\n")
Qs=sum(Q)
Fs=[]
for pm in itertools.permutations(range(N)):
    c=cost(pm)
    if c>B: continue
    g=sum(S[pm[k]][pm[k+1]] for k in range(N-1)); e=sum(R[pm[k]][pm[k+1]] for k in range(N-1))
    Fs.append(math.log(Qs+g)-c/B-0.002*e)
for T in [float(t) for t in sys.argv[4:]]:
    mx=max(Fs); w=[math.exp((f-mx)/T) for f in Fs]; Z=sum(w)
    print("T=%g exact <F>=%.9f  max=%.9f  n=%d"%(T,sum(f*x for f,x in zip(Fs,w))/Z,mx,len(Fs)))
