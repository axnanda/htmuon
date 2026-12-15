# Patch 11 (exact): branch-free long-segment length draw (RNG step computed unconditionally, committed by select).
import sys
src = open(sys.argv[1]).read()
def rep(old, new, cnt=1):
    global src
    c = src.count(old)
    if c != cnt: raise SystemExit(f'pattern count {c} != {cnt}: {old[:90]!r}')
    src = src.replace(old, new)
rep("int lenSel=1+(int)(r&3);if(lenSel==4)lenSel=1;if(lenMax>3&&(int)(r>>23&511)<pLq)lenSel=1+rnk(lenMax);",
    "int lenSel=1+(int)(r&3);if(lenSel==4)lenSel=1;\n{ull s2=rs;s2^=s2<<7;s2^=s2>>9;const bool tk=lenMax>3&&(int)(r>>23&511)<pLq;const ull msk=-(ull)tk;rs=(s2&msk)|(rs&~msk);const int l2=1+(int)(((s2&0xffffffffULL)*(unsigned)lenMax)>>32);const int lm=-(int)tk;lenSel=(l2&lm)|(lenSel&~lm);}\n")
open(sys.argv[2], 'w').write(src)
print('ok')
