import sys, numpy as np
f=open(sys.argv[1]); n,L0,B=[int(x) for x in f.readline().split()]
A=np.array([f.readline().split() for _ in range(n)],float); O=A[:,1]; P=A[:,2]
key=O/P; sm=np.argsort(key,kind='stable')
for m in (25,50,100,150,200):
    ex=0.0
    for b0 in range(0,n,m):
        idx=sm[b0:b0+m]; Ob=O[idx]; Pb=P[idx]
        D=np.abs(np.outer(Ob,Pb)-np.outer(Pb,Ob))   # |O_i pin_j - O_j pin_i|
        ex+=D.sum()/2/2                             # pairs counted twice, half of them inverted (random internal order)
    print(f"band m={m}: expected excess cost of random order inside bands = {ex/B:.4f} B")
