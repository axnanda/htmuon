#!/usr/bin/env python3
"""compact.py IN OUT : behaviour-preserving size reduction of a solver source.
Removes: comments, env-var tuning knobs (except TL, SEED, MAXIT, which the benchmarks use), VERB diagnostics,
indentation. Default behaviour is unchanged: check with equal outputs at fixed MAXIT (merge/verify scripts)."""
import sys, re
s = open(sys.argv[1]).read()
KEEP = ('TL', 'SEED', 'MAXIT')
# 1. comments (no '//' or '/*' occurs inside string literals in these sources; asserted)
for lit in re.findall(r'"(?:[^"\\\n]|\\.)*"', s): assert '//' not in lit and '/*' not in lit, lit
s = re.sub(r'/\*.*?\*/', '', s, flags=re.S)
s = re.sub(r'//[^\n]*', '', s)
# 2. env knobs
def knob(m): return m.group(0) if m.group(1) in KEEP else ''
s = re.sub(r'if\(getenv\("([A-Z0-9_]+)"\)\)(?!\{)[^;{}]*;', knob, s)                       # if(getenv("K"))x=...;
s = re.sub(r'getenv\("([A-Z0-9_]+)"\)\?ato[fil]+\(getenv\("\1"\)\):', lambda m: m.group(0) if m.group(1) in KEEP else '', s)  # getenv?ato(..):def
s = re.sub(r'getenv\("([A-Z0-9_]+)"\)\?ato[fil]+\(getenv\("\1"\)\)!=0:', lambda m: m.group(0) if m.group(1) in KEEP else '', s)  # getenv?ato(..)!=0:def
s = re.sub(r'if\(!getenv\("[A-Z0-9_]+"\)\)', '', s)                                       # if(!getenv("K"))stmt -> stmt
s = re.sub(r'!getenv\("[A-Z0-9_]+"\)&&', '', s)
s = re.sub(r'&&!getenv\("[A-Z0-9_]+"\)', '', s)
s = re.sub(r'param\("[A-Z0-9_]+",', '(', s)                                                 # param("K",v) -> (v)
s = re.sub(r'auto param=\[\]\(const char\*key,double val\)\{return getenv\(key\)\?atof\(getenv\(key\)\):val;\};', '', s)
# 3. verbose diagnostics: drop the flag and every statement guarded by it
s = s.replace('bool verbose=getenv("VERB")!=nullptr;', '')
def drop_guarded(s, key):
    out = []; i = 0
    while True:
        j = s.find(key, i)
        if j < 0: out.append(s[i:]); break
        out.append(s[i:j]); k = j + 2                       # at '(' of the if
        d = 0
        while True:                                         # end of condition
            c = s[k]; d += c == '('; d -= c == ')'; k += 1
            if d == 0: break
        if s[k] == '{':
            d = 0
            while True:
                c = s[k]; d += c == '{'; d -= c == '}'; k += 1
                if d == 0: break
        else:
            d = 0
            while True:
                c = s[k]; d += c in '({'; d -= c in ')}'; k += 1
                if c == ';' and d == 0: break
        if s[k:k + 4] == 'else': raise SystemExit('verbose if with else at %d' % j)
        i = k
    return ''.join(out)
s = drop_guarded(s, 'if(verbose')
# 3b. test switches written as blocks: if(getenv("K")){...} (K not kept) -> dropped with the whole block
for k in sorted(set(re.findall(r'if\(getenv\("([A-Z0-9_]+)"\)\)\{', s)) - set(KEEP)):
    s = drop_guarded(s, 'if(getenv("%s")){' % k)
# 4. whitespace: indentation, trailing blanks, empty lines (newlines kept: preprocessor lines and \ continuations stay intact)
s = '\n'.join(l.strip() for l in s.split('\n'))
s = re.sub(r'\n{2,}', '\n', s)
bad = [m.group(1) for m in re.finditer(r'getenv\("([A-Z0-9_]+)"\)', s) if m.group(1) not in KEEP]
assert not bad, bad
assert 'verbose' not in s, s[s.find('verbose') - 80:s.find('verbose') + 80]
open(sys.argv[2], 'w').write(s)
print(f"{sys.argv[1]}: {len(open(sys.argv[1]).read())} -> {len(s)} bytes")
