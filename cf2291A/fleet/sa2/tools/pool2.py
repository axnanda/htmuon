import os,math,collections
SP='/tmp/claude-0/s/688924808105/scratchpad'
for st,name in [('L','loose'),('M','mid')]:
    per=collections.defaultdict(list)
    for seed in [1,2,3]:
        A=f'{SP}/g4_{st}_s{seed}';B=f'{SP}/sa_{st}_s{seed}'
        for f in os.listdir(A):
            if f.endswith('.pts'): per[f].append(100*math.log(float(open(f'{B}/{f}').read())/float(open(f'{A}/{f}').read())))
    v=[sum(x)/len(x) for x in per.values()]; m=sum(v)/len(v); sd=(sum((x-m)**2 for x in v)/(len(v)-1))**.5
    print(f"{name}: files={len(v)} runs={sum(len(x) for x in per.values())} mean {m:+.3f}% se(instance-level) {sd/len(v)**.5:.3f} min {min(v):+.2f} max {max(v):+.2f}")
    for f in sorted(per): print(f"   {f[:-4]}: {sum(per[f])/3:+.2f}  ({' '.join(f'{x:+.2f}' for x in per[f])})")
