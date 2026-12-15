import sys
exec(open('mk1.py').read().replace("open(sys.argv[1],'w').write(s)",""))
rep("int GX=param0(\"GX\",0);","int GX=param0(\"GX\",0),CH=param0(\"CH\",0),CHMAX=param0(\"CHMAX\",40),CHS=param0(\"CHS\",0);double AEP=param0(\"AEP\",1);")
rep("if(GX){an[u]=gn[u];ab[u]=b;}","if(GX||CH){an[u]=gn[u];ab[u]=b;}")
rep("double tgt=adA0*pow(adA1/adA0,el);","double tgt=adA0*pow(adA1/adA0,AEP==1?el:pow(el,AEP));")
a="pickCut(a,len);lsP[len>3]++;"
i=s.index(a)
s=s[:i]+"pickCut(a,len);int lsb=len>3;lsP[lsb]++;\nif(CH&&glueOn&&len>CHS&&(int)rnk(128)<CH){int e=a+len-1,lim=min(CHMAX,n-1);while(a>1&&an[p[a-1]]==p[a]&&e-a+1<lim)a--;while(e<n&&an[p[e]]==p[e+1]&&e-a+1<lim)e++;len=e-a+1;}"+s[i+len(a):]
a="acc++;lsA[len>3]++;"
i=s.index(a)
s=s[:i]+"acc++;lsA[lsb]++;"+s[i+len(a):]
open(sys.argv[1],'w').write(s)
