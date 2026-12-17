import sys,glob,os,numpy as np
Q=float(sys.argv[2]) if len(sys.argv)>2 else 22680
pat=sys.argv[1]
for f in sorted(glob.glob(pat)):
    tr=[l.split() for l in open(f) if l.startswith('TR')]
    if not tr: continue
    el=np.array([float(r[1]) for r in tr]); F=np.array([np.log(Q+float(r[4]))-float(r[6])-0.002*float(r[5]) for r in tr])
    best=float(tr[-1][10]); F0=F[0]
    def mean_in(a,b): m=(el>=a)&(el<b); return F[m].mean()
    print(f'{os.path.basename(f):28s} F0 {F0:.5f}  Fcur mean el[.02,.1) {mean_in(.02,.1):.5f} [.1,.3) {mean_in(.1,.3):.5f} [.3,.6) {mean_in(.3,.6):.5f} [.6,1) {mean_in(.6,1.01):.5f}  best {best:.5f}')
