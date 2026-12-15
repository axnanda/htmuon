import sys
src,dst=sys.argv[1],sys.argv[2]
t=open(src).read().split(); n=int(t[0])
hdr=t[:3]; q=t[3:3+4*n]; o=3+4*n; S=t[o:o+n*n]; R=t[o+n*n:o+2*n*n]; o+=2*n*n
m=int(t[o]); o+=1; E=t[o:o+2*m]; o+=2*m; W=t[o:o+2*n]; assert o+2*n==len(t)
with open(dst,'w') as f:
    f.write(' '.join(hdr)+'\n')
    for i in range(n): f.write(' '.join(q[4*i:4*i+4])+'\n')
    for i in range(n): f.write(' '.join(S[i*n:(i+1)*n])+'\n')
    for i in range(n): f.write(' '.join(R[i*n:(i+1)*n])+'\n')
    f.write('0\n')
    for i in range(n): f.write(W[2*i]+' '+W[2*i+1]+'\n')
