import sys,random
o=open(sys.argv[1]).read().split(); rng=random.Random(int(sys.argv[3])); k=int(sys.argv[4])
for _ in range(k):
    i=rng.randrange(len(o)-1); o[i],o[i+1]=o[i+1],o[i]
open(sys.argv[2],'w').write(' '.join(o)+'\n')
