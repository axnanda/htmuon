# Patch 12 (exact, size): one right kernel and one left kernel serve both the segment insertion and the skip stretches
# (they return the first break position); unused tables, dead soft-penalty branches and long comments removed.
import sys, re
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
for name in ['cmpA8','cmpD8','cmpA4','cmpD4']:
    m=re.search(r'alignas\(\d+\)static const int '+name+r'\[16\]\[\d\]=\{.*?\}\};\n', src, re.S); assert m, name
    src=src.replace(m.group(0),'')
m=re.search(r'static const int cnt4\[16\]=\{[^}]*\};\n', src); assert m; src=src.replace(m.group(0),'')
for a,b in [("if(hard){if(nC>Bw&&!overNow)dF=-1e300;}else if(nC>B||overNow)dF-=penOf(nC)-penCur;","if(nC>Bw&&!overNow)dF=-1e300;"),
("if(hard){if(nC>Bw&&!overNow)continue;}else if(nC>B||overNow)dF-=penOf(nC)-penCur;","if(nC>Bw&&!overNow)continue;"),
("if(hard){if(iCt>slackB&&!overNow)dF=-1e300;}else if(iCt>slackB||overNow)dF-=(iCt>slackB?PEN*(iCt-slackB)+1e-3:0.0)-penCur;","if(iCt>slackB&&!overNow)dF=-1e300;"),
("if(hard){if(ct+iCt>slackB&&!overNow)continue;}else if(ct+iCt>slackB||overNow)dF-=(ct+iCt>slackB?PEN*(ct+iCt-slackB)+1e-3:0.0)-penCur;","if(ct+iCt>slackB&&!overNow)continue;"),
("if(hard){if(nC>Bw&&curC<=Bw)continue;}else if(nC>B||curC>B)dF-=penOf(nC)-penOf(curC);","if(nC>Bw&&curC<=Bw)continue;"),
("bool rej=dF<thr;if(hard){if(nC>Bw&&curC<=Bw)rej=true;}else if(!rej&&(nC>B||curC>B)){dF-=penOf(nC)-penOf(curC);rej=dF<thr;}","bool rej=dF<thr;if(nC>Bw&&curC<=Bw)rej=true;")]:
    if src.count(a)==0: raise SystemExit('missing '+a[:40])
    src=src.replace(a,b)
# kernels: filtInsR returns break position, nc by reference; filtInsL with candidate offset
rep("AVX2FN static int filtInsR(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int nc){",
    "// float prefilter (keeps every lane the exact double test keeps), exact double test for survivors; returns the first break\nAVX2FN static int filtInsR(int q,int qmax,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr){\nint nc=ncr,qb=qmax+1;")
i=src.index("AVX2FN static int filtInsR("); j=src.index("AVX2FN static int filtInsL(")
body=src[i:j]
body=body.replace("if(brk)break;\n}\nreturn nc;\n}","if(brk){const int j0=__builtin_ctz(brk);if(q+j0<=qmax)qb=q+j0;break;}\n}\nncr=nc;return qb;\n}")
src=src[:i]+body+src[j:]
rep("AVX2FN static int filtInsL(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int nc){",
    "AVX2FN static int filtInsL(int q,int qmin,int len,const float*rowT,const float*row,double c0,double aP,double bO,double lim,double cut,int&ncr,int off){\nint nc=ncr,qb=qmin-1;")
i=src.index("AVX2FN static int filtInsL("); j=src.index("AVX2FN static int skipScanR(")
body=src[i:j]
assert body.count("if(dd>cut&&tt<=lim){cq[nc]=b+j;cF[nc]=dd;nc++;}}while(mk);")==1
body=body.replace("if(dd>cut&&tt<=lim){cq[nc]=b+j;cF[nc]=dd;nc++;}}while(mk);","if(dd>cut&&tt<=lim){cq[nc]=b+j+off;cF[nc]=dd;nc++;}}while(mk);")
body=body.replace("if(brk)break;\n}\nreturn nc;\n}","if(brk){const int j1=31-__builtin_clz(brk);if(b+j1>=qmin)qb=b+j1;break;}\n}\nncr=nc;return qb;\n}")
src=src[:i]+body+src[j:]
# drop skip kernels
i=src.index("// skip-insertion stretch kernels"); j=src.index("AVX2FN static int sampleAvx(")
src=src[:i]+src[j:]
# call sites
rep("nc=filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);","filtInsR(qstart,qmax,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);")
rep("nc=filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc);","filtInsL(qstart,qmin,len,rowT,row,bV+kk,aP,bO,overNow?1e300:slackB-iCt+kk,cut,nc,0);")
rep("const int qb=skipScanR(q,qmax,rowT,row,K+kk,px,ox,overNow?1e300:slackB+kk,cut,nc);","const int qb=filtInsR(q,qmax,1,rowT,row,K+kk,px,ox,overNow?1e300:slackB+kk,cut,nc);")
rep("const int qb=skipScanR(q,qmax,rowT,row,K+kk-jump,px,ox,overNow?1e300:slackB+kk-jump,cut,nc);","const int qb=filtInsR(q,qmax,1,rowT,row,K+kk-jump,px,ox,overNow?1e300:slackB+kk-jump,cut,nc);")
rep("const int qb=skipScanL(q,qmin,rowT,row,K+kk,px,ox,overNow?1e300:slackB+kk,cut,nc);","const int qb=filtInsL(q-1,qmin-1,1,rowT,row,K+kk,px,ox,overNow?1e300:slackB+kk,cut,nc,1)+1;")
rep("const int qb=skipScanL(q,qmin,rowT,row,K+kk-jump,px,ox,overNow?1e300:slackB+kk-jump,cut,nc);","const int qb=filtInsL(q-1,qmin-1,1,rowT,row,K+kk-jump,px,ox,overNow?1e300:slackB+kk-jump,cut,nc,1)+1;")
# comments: shorten
rep("// positions of the (Hasse) successors / predecessors of each agent, 16 int16 slots per agent; pads 16384 / -16384\n","// positions of each agent's Hasse successors/predecessors in int16 slots (pads 16384/-16384)\n")
rep("// swap heat-bath scans with a float prefilter that provably keeps every lane the double test keeps; survivors are\n// re-evaluated with exactly the double operations of the original kernel.\n","// swap scans: float prefilter, survivors re-evaluated with the original double operations\n")
rep("// segment [a,a+len): precOut = succMin, predMax, min sr, min sl, reversed min sr, reversed min sl,\n// no precedence relation inside the segment (1/0)\n","// segment [a,a+len): succMin,predMax,min sr,min sl,reversed min sr/sl,no internal precedence\n")
src=src.replace("#define SW_GATHER(b) \\\n    __m256i iy = _mm256_loadu_si256((const __m256i *)(pl + (b))), ip = _mm256_loadu_si256((const __m256i *)(pl + (b) - 1)), in = _mm256_loadu_si256((const __m256i *)(pl + (b) + 1)); \\\n    __m256 g = _mm256_add_ps(_mm256_add_ps(_mm256_i32gather_ps(rA, iy, 4), _mm256_i32gather_ps(rB, iy, 4)), _mm256_add_ps(_mm256_i32gather_ps(rC, ip, 4), _mm256_i32gather_ps(rD, in, 4))); \\\n    g = _mm256_sub_ps(g, _mm256_add_ps(_mm256_loadu_ps(eV + (b) - 1), _mm256_loadu_ps(eV + (b))));",
"#define SW_GATHER(b) \\\n__m256i iy=_mm256_loadu_si256((const __m256i*)(pl+(b))),ip=_mm256_loadu_si256((const __m256i*)(pl+(b)-1)),in=_mm256_loadu_si256((const __m256i*)(pl+(b)+1)); \\\n__m256 g=_mm256_add_ps(_mm256_add_ps(_mm256_i32gather_ps(rA,iy,4),_mm256_i32gather_ps(rB,iy,4)),_mm256_add_ps(_mm256_i32gather_ps(rC,ip,4),_mm256_i32gather_ps(rD,in,4))); \\\ng=_mm256_sub_ps(g,_mm256_add_ps(_mm256_loadu_ps(eV+(b)-1),_mm256_loadu_ps(eV+(b))));")
open(sys.argv[2], 'w').write(src)
print('ok', len(src))
