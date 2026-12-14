import sys
def load(f):
    it=iter(open(f).read().split()); n=int(next(it));L0=int(next(it));B=int(next(it))
    O=[];PI=[]
    for i in range(n): next(it);O.append(int(next(it)));PI.append(int(next(it)));next(it)
    for i in range(2*n*n): next(it)
    m=int(next(it)); E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    return n,L0,B,O,PI,E
n,L0,B,O,PI,E=load(sys.argv[1]); p=[int(x)-1 for x in open(sys.argv[2]).read().split()]
def oc(p): # order-dependent cost
    s=0;c=0
    for a in p: c+=PI[a]*s; s+=O[a]
    return c
succ={a:b for a,b in E}; pred={b:a for a,b in E}
base=oc(p); opt=oc([int(x)-1 for x in open(sys.argv[1][:-4]+'.opt').read().split()])
print('cur-opt',base-opt,'rel to order-dep cost %.4f%%'%((base-opt)/opt*100))
def ok(q):
    ps={a:i for i,a in enumerate(q)}
    return all(ps[a]<ps[b] for a,b in E)
best=[]
for L in range(1,9):
    cnt=0;bd=0
    for i in range(n-L+1):
        seg=p[i:i+L]; rest=p[:i]+p[i+L:]
        for j in range(len(rest)+1):
            if j==i: continue
            q=rest[:j]+seg+rest[j:]
            if ok(q):
                d=oc(q)-base
                if d<0: cnt+=1; bd=min(bd,d)
    print('seglen',L,'improving moves',cnt,'best delta',bd)
