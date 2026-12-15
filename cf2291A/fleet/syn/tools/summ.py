import sys,math,collections,re,subprocess,glob
sys.path.insert(0,'/tmp/claude-0/s/688924808105/scratchpad/val'); from judge_hist import SOL,D1,S7,G4
D=sys.argv[1]; t=int(sys.argv[2]); args=sys.argv[3]
P=collections.defaultdict(dict)
for l in open(D+'/res.csv'):
    b,s,v,p=l.strip().split(','); P[b][v]=float(p)
J={'sol':SOL,'d1':D1,'s7':S7}
row=f"{args[-38:]:38s} |"
for v in ['sol','d1','s7']:
    d=[100*math.log(P[b][v]/P[b]['g4']) for b in P]; m=sum(d)/len(d)
    row+=f" {v} {m:+5.2f} (J {100*math.log(J[v][t]/G4[t]):+5.2f}) |"
# g4 stats S/edge, R/edge
g=[P[b]['g4'] for b in P]
S=[];R=[]
for b in P:
    r=subprocess.run(['/home/user/htmuon/cf2291A/scorer',f'{D}/inst/{b}.txt',f'{D}/o/{b}_1_g4.out'],capture_output=True,text=True).stdout
    n=int(open(f'{D}/inst/{b}.txt').readline().split()[0])
    S.append(float(re.search(r'gain: ([0-9.]+)',r).group(1))/(n-1)); R.append(float(re.search(r'risk: ([0-9.]+)',r).group(1))/(n-1))
row+=f" g4 {sum(g)/len(g):.2f} (J {G4[t]:.2f}) S/e {sum(S)/len(S):.1f} R/e {sum(R)/len(R):.3f}"
print(row)
