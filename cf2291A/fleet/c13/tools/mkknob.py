import sys
src=open(sys.argv[1]).read()
def rep(a,b):
    global src
    assert src.count(a)==1,(a,src.count(a))
    src=src.replace(a,b)
rep("int lenMax=30;\n","int lenMax=30;\nauto ek=[](const char*k,double d){const char*s=getenv(k);return s?atof(s):d;};\n")
rep("base*=e(2)/hypot(e(0),e(1));}","base*=e(2)/hypot(e(0),e(1));base*=ek(\"KB\",1);}")
rep("double T0=base*0.5*T0m*","T0m*=ek(\"KT0\",1);T1m*=ek(\"KT1\",1);\ndouble T0=base*0.5*T0m*")
rep("MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}","MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}\nadA0*=ek(\"KA0\",1);adA1*=ek(\"KA1\",1);adHi*=ek(\"KHI\",1);adHi1*=ek(\"KHI1\",1);adLo*=ek(\"KLO\",1);adLo1*=ek(\"KLO1\",1);qF=ek(\"KQF\",qF);qM=ek(\"KQM\",qM);adG*=ek(\"KG\",1);pHB=(int)ek(\"KPHB\",pHB);pHS=(int)ek(\"KPHS\",pHS);pCy=(int)ek(\"KPCY\",pCy);pSw=(int)ek(\"KPSW\",pSw);pRv=(int)ek(\"KPRV\",pRv);pLong=(int)ek(\"KPL\",pLong);lenMax=(int)ek(\"KLM\",lenMax);\n")
rep("GB=.3*base;thB=.2*base;","GB=.3*base*ek(\"KGB\",1);thB=.2*base;")
open(sys.argv[2],"w").write(src)
