#!/usr/bin/env python3
"""minify.py IN.cpp OUT.cpp : size-only rewrite (no semantic change) to get under the 60,000-byte limit.
- whole-word aliases for frequent keywords / intrinsics via #define (outside string literals),
- `sizeof(int)*(n+2)` -> SZ,
- joins lines except preprocessor lines and macro continuations (a space is kept where two identifier characters meet).
Check: build both and compare outputs at a fixed MAXIT (identity)."""
import re, sys
src = open(sys.argv[1]).read()
reps = [('double', 'DB'), ('continue', 'CT'), ('const', 'CS'), ('static', 'SC'), ('float', 'FL'), ('unsigned', 'UN'),
        ('return', 'RT'), ('_mm256_set1_ps', 'S1'), ('_mm256_sub_ps', 'SB'), ('_mm256_loadu_ps', 'LU'),
        ('_mm256_loadu_si256', 'LI'), ('_mm256_mul_ps', 'ML'), ('_mm256_i32gather_ps', 'GA'), ('_mm256_movemask_ps', 'MM'),
        ('_mm256_add_ps', 'AD'), ('memcpy', 'MC'), ('precOut', 'PRO'), ('overNow', 'OVN')]
toks = set(re.findall(r'[A-Za-z_][A-Za-z_0-9]*', src))
for a, b in reps:
    assert b not in toks, ('alias collides', b)
toks_sz = 'SZ' in toks
assert not toks_sz
lines = src.split('\n')
out = []
head_done = False
defs = ''.join('#define %s %s\n' % (b, a) for a, b in reps) + '#define SZ sizeof(int)*(n+2)\n'
strre = re.compile(r'"(?:\\.|[^"\\])*"')
for ln in lines:
    if ln.startswith('#'):
        out.append(('P', ln))
        if ln.startswith('using namespace std'):
            pass
        continue
    # replace outside strings
    parts = strre.split(ln); strs = strre.findall(ln); res = ''
    for i, ptxt in enumerate(parts):
        ptxt = ptxt.replace('sizeof(int)*(n+2)', 'SZ')
        for a, b in reps:
            ptxt = re.sub(r'\b%s\b' % re.escape(a), b, ptxt)
        res += ptxt
        if i < len(strs): res += strs[i]
    out.append(('C', res))
# insert defines after 'using namespace std;' line (a C line)
final = []
inserted = False
buf = ''
def flush():
    global buf
    if buf: final.append(buf); buf = ''
in_macro = False
for kind, ln in out:
    if in_macro:
        flush(); final.append(ln); in_macro = ln.endswith('\\'); continue
    if kind == 'P':
        flush(); final.append(ln); in_macro = ln.endswith('\\'); continue
    if not inserted and ln.startswith('using namespace std'):
        flush(); final.append(ln); final.append(defs.rstrip('\n')); inserted = True; continue
    if buf and ln and (re.match(r'[A-Za-z0-9_]', ln[0]) and re.match(r'[A-Za-z0-9_]', buf[-1])):
        buf += ' ' + ln
    else:
        buf += ln
    # a line following a macro continuation must stay separate: handled because continuation lines flush
flush()
assert inserted
txt = '\n'.join(final) + '\n'
# the line right after a backslash-continued line is the macro's last body line: keep it separate (it was flushed)
open(sys.argv[2], 'w').write(txt)
print(len(src), '->', len(txt))
