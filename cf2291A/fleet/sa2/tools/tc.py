import os,math
SP='/tmp/claude-0/s/688924808105/scratchpad'
loose={'01','02','06','10','11','14','15','19','23'}
def load(d):
    r={}
    for f in os.listdir(d):
        if f.endswith('.pts') and '_s1' in f: r[f]=float(open(f'{d}/{f}').read())
    return r
ref={**load(f'{SP}/g4_L_s1'),**load(f'{SP}/g4_M_s1')}
arms={('g4',4.6):ref,('sa',4.6):{**load(f'{SP}/sa_L_s1'),**load(f'{SP}/sa_M_s1')}}
for a in ['g4','sa']:
    for tl in [1,18,60]: arms[(a,tl)]=load(f'{SP}/tc_{a}_{tl}')
print("arm  TL    loose(9)   mid(6)   all(15)   [mean % log-score vs g4@4.6s, seed 1, s1 instances]")
for a in ['g4','sa']:
    for tl in [1,4.6,18,60]:
        d=arms[(a,tl)];L=[100*math.log(d[f]/ref[f]) for f in ref if f[1:3] in loose];M=[100*math.log(d[f]/ref[f]) for f in ref if f[1:3] not in loose]
        A=L+M
        print(f"{a:3s} {tl:5}  {sum(L)/len(L):+7.3f}  {sum(M)/len(M):+7.3f}  {sum(A)/len(A):+7.3f}")
