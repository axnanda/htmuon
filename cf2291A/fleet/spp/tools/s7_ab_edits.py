
rep('const float*rowT=VT+lab[x]*ST,*row=V+lab[x]*ST;\nint nc=0;double cut=-cutK*T;\n{','const float*rowT=VT+(NEWV?pl[a]:lab[x])*ST,*row=V+(NEWV?pl[a]:lab[x])*ST;\nint nc=0;double cut=-cutK*T;\n{')
rep('const double K=(double)V[lab[p[a-1]]*ST+lab[p[a+1]]]-eV[a-1]-eV[a];','const double K=(double)V[(NEWV?pl[a-1]:lab[p[a-1]])*ST+(NEWV?pl[a+1]:lab[p[a+1]])]-eV[a-1]-eV[a];',2)
rep("""if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}""",
"""if constexpr(NEWV){if((int)(r>>16&127)<tourP){int a2=startAt(len);float e1=eV[a-1]+eV[a+len-1];{const float e2=eV[a2-1]+eV[a2+len-1];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);e1=bm?e2:e1;}
if(tourK>2){a2=startAt(len);const float e2=eV[a2-1]+eV[a2+len-1];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);}}}else{
if((int)(r>>16&127)<tourP){int a2=startAt(len);{const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(len);const int bm=-(int)(eV[a2-1]+eV[a2+len-1]<eV[a-1]+eV[a+len-1]);a=(a2&bm)|(a&~bm);}}}""")
rep('double baseV=(double)V[lab[prevN]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1];','double baseV=(double)V[(NEWV?pl[a-1]:lab[prevN])*ST+(NEWV?pl[a+len]:lab[nextN])]-eV[a-1]-eV[a+len-1];')
rep('for(int x=a;x<a+len-1;x++)iV+=(double)V[lab[p[x+1]]*ST+lab[p[x]]]-eV[x];','for(int x=a;x<a+len-1;x++)iV+=(double)V[(NEWV?pl[x+1]:lab[p[x+1]])*ST+(NEWV?pl[x]:lab[p[x]])]-eV[x];')
rep('double dF=iV+V[lab[prevN]*ST+lab[f2]]+V[lab[l2]*ST+lab[nextN]]-eV[a-1]-eV[a+len-1]-iCt;','double dF=iV+V[(NEWV?pl[a-1]:lab[prevN])*ST+(NEWV?pl[a+len-1]:lab[f2])]+V[(NEWV?pl[a]:lab[l2])*ST+(NEWV?pl[a+len]:lab[nextN])]-eV[a-1]-eV[a+len-1]-iCt;')
rep('const float*rowT=VT+lab[f2]*ST,*row=V+lab[l2]*ST;\ndouble bV=baseV+iV-iCt;','const float*rowT=VT+(NEWV?pl[ori?a+len-1:a]:lab[f2])*ST,*row=V+(NEWV?pl[ori?a:a+len-1]:lab[l2])*ST;\ndouble bV=baseV+iV-iCt;')
rep("""if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);{const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}""",
"""if constexpr(NEWV){if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);float e1=eV[a-1]+eV[a];{const float e2=eV[a2-1]+eV[a2];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);e1=bm?e2:e1;}
if(tourK>2){a2=startAt(1);const float e2=eV[a2-1]+eV[a2];const int bm=-(int)(e2<e1);a=(a2&bm)|(a&~bm);}}}else{
if(fast&&(int)(r>>16&127)<tourP){int a2=startAt(1);{const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}
if(tourK>2){a2=startAt(1);const int bm=-(int)(eV[a2-1]+eV[a2]<eV[a-1]+eV[a]);a=(a2&bm)|(a&~bm);}}}""")
rep('const float*vA=V+pl[a-1]*ST,*vB=VT+pl[a+1]*ST,*vC=VT+lab[x]*ST,*vD=V+lab[x]*ST;','const float*vA=V+pl[a-1]*ST,*vB=VT+pl[a+1]*ST,*vC=VT+(NEWV?pl[a]:lab[x])*ST,*vD=V+(NEWV?pl[a]:lab[x])*ST;')
rep('eV[e]=V[lab[p[e]]*ST+lab[p[e+1]]];}}','eV[e]=V[(NEWV?pl[e]:lab[p[e]])*ST+(NEWV?pl[e+1]:lab[p[e+1]])];}}')
rep('dF=(double)V[lab[p[a-1]]*ST+lab[p[b]]]+V[lab[p[b+L-1]]*ST+lab[p[a+L]]]+V[lab[p[b-1]]*ST+lab[A0]]+V[lab[A1]*ST+lab[p[b+L]]]-eA-eV[b-1]-eV[b+L-1]-ct;',
'dF=NEWV?(double)V[pl[a-1]*ST+pl[b]]+V[pl[b+L-1]*ST+pl[a+L]]+V[pl[b-1]*ST+pl[a]]+V[pl[a+L-1]*ST+pl[b+L]]-eA-eV[b-1]-eV[b+L-1]-ct:(double)V[lab[p[a-1]]*ST+lab[p[b]]]+V[lab[p[b+L-1]]*ST+lab[p[a+L]]]+V[lab[p[b-1]]*ST+lab[A0]]+V[lab[A1]*ST+lab[p[b+L]]]-eA-eV[b-1]-eV[b+L-1]-ct;')
