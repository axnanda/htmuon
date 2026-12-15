import os,sys,math
fam=sorted(f[:-4] for f in os.listdir('fleet/bb1/fam') if f.endswith('.txt'))
dirs=sys.argv[1:]
print('%-10s'%'inst'+''.join('%11s'%d[-10:] for d in dirs))
tot=[0]*len(dirs)
for b in fam:
    v=[float(open(f'fleet/bb1/runs/{d}/{b}.pts').read() or 0) for d in dirs]
    tot=[t+x for t,x in zip(tot,v)]
    print('%-10s'%b+''.join('%11.4f'%x for x in v))
print('%-10s'%'total'+''.join('%11.3f'%x for x in tot))
