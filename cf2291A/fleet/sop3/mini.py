#!/usr/bin/env python3
# mini.py IN OUT : token-level minifier. Renames user identifiers (skipping string/char literals, keywords, library names,
# preprocessor lines), adds keyword macros. Output must compile identically.
import re, sys, itertools, collections
s=open(sys.argv[1]).read()
KW=set('''alignas alignof and asm auto bool break case catch char char16_t char32_t class const constexpr const_cast continue decltype default
delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long mutable namespace new noexcept
not nullptr operator or private protected public register reinterpret_cast return short signed sizeof static static_assert static_cast struct
switch template this thread_local throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while
std main'''.split())
LIB=set('''memcpy memmove memset fprintf stderr printf fread fwrite stdin stdout malloc realloc free getenv atof atoi atoll log log1p exp pow fabs sqrt
min max swap sort stable_sort partial_sort rotate reverse fill copy vector bitset pair string to_string push_back size clear begin end count any data
chrono steady_clock now duration time_since_epoch timespec clock_gettime CLOCK_PROCESS_CPUTIME_ID tv_sec tv_nsec INFINITY greater first second
fmod lround ll ull uint64_t int64_t size_t GetCurrentProcess GetProcessTimes __declspec dllimport __stdcall
__builtin_cpu_init __builtin_cpu_supports __builtin_ctz __builtin_clz __builtin_prefetch __attribute__ target always_inline avx2
pop_back back empty insert erase resize assign tuple get make_pair abs floor ceil round exit'''.split())
# collect literals/preproc spans to skip
spans=[]
for m in re.finditer(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'|^#.*$',s,re.M): spans.append((m.start(),m.end()))
def inspan(i):
    for a,b in spans:
        if a<=i<b: return True
    return False
toks=[(m.start(),m.group()) for m in re.finditer(r'\b[A-Za-z_][A-Za-z0-9_]*\b',s)]
toks=[(i,t) for i,t in toks if not inspan(i)]
# identifiers defined in preprocessor lines (macros) must not be renamed
pre=set()
for m in re.finditer(r'^#.*$',s,re.M): pre|=set(re.findall(r'\b[A-Za-z_][A-Za-z0-9_]*\b',m.group()))
cnt=collections.Counter(t for i,t in toks)
used=set(cnt)|pre|KW|LIB
def cands():
    al='abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'
    for L in (1,2,3):
        for p in itertools.product(al,repeat=L):
            yield ''.join(p)
gen=(c for c in cands() if c not in used and not c[0].isdigit())
ren={}
for t,k in sorted(cnt.items(),key=lambda x:-(len(x[0])*x[1])):
    if t in KW or t in LIB or t in pre or t.startswith('_') or t.startswith('__'): continue
    if len(t)<=2: continue
    nm=next(gen)
    if len(nm)>=len(t): continue
    ren[t]=nm
out=[];last=0
for i,t in toks:
    if t in ren:
        out.append(s[last:i]); out.append(ren[t]); last=i+len(t)
out.append(s[last:]); s2=''.join(out)
open(sys.argv[2],'w').write(s2)
print('renamed',len(ren),'bytes',len(s),'->',len(s2))
