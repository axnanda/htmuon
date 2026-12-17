#!/usr/bin/env python3
# strip.py IN OUT KEEP_ENV(comma list) : remove env knobs (keep listed), verbose statements, comments; bake ILS defaults
import re, sys
src=open(sys.argv[1]).read(); keep=set(sys.argv[3].split(',')) if len(sys.argv)>3 else set()
def stmt_end(s,i):
    # s[i:] starts a statement: either {...} or up to ';' at depth 0; returns index after it
    while s[i] in ' \t\n': i+=1
    if s[i]=='{':
        d=0
        for k in range(i,len(s)):
            if s[k]=='{': d+=1
            elif s[k]=='}':
                d-=1
                if d==0: return k+1
    d=0
    for k in range(i,len(s)):
        c=s[k]
        if c in '({[': d+=1
        elif c in ')}]': d-=1
        elif c==';' and d==0:
            # if/else chains: an 'else' right after continues the statement
            j=k+1
            while j<len(s) and s[j] in ' \t\n': j+=1
            if s.startswith('else',j): return stmt_end(s,j+4)
            return k+1
    raise Exception('no end')
def cond_end(s,i):
    # s[i]=='(' ; return index after matching ')'
    d=0
    for k in range(i,len(s)):
        if s[k]=='(': d+=1
        elif s[k]==')':
            d-=1
            if d==0: return k+1
def remove_if(s,pat):
    out=[];i=0
    while True:
        m=re.compile(pat).search(s,i)
        if not m: out.append(s[i:]); break
        st=m.start(); ce=cond_end(s,st+2); e=stmt_end(s,ce)
        out.append(s[i:st]); i=e
    return ''.join(out)
s=src
# ternaries getenv("K")?atoX(getenv("K"))[!=0]:V  -> V   (V up to ; , ) at depth 0)
def tern(s):
    out=[];i=0
    pat=re.compile(r'\(?getenv\("([A-Z0-9_]+)"\)\?ato[fil]l?\(getenv\("\1"\)\)(!=0)?:')
    while True:
        m=pat.search(s,i)
        if not m or m.group(1) in keep:
            if not m: out.append(s[i:]); break
            out.append(s[i:m.end()]); i=m.end(); continue
        st=m.start(); paren=s[st]=='('
        k=m.end(); d=0
        while True:
            c=s[k]
            if c in '([{': d+=1
            elif c in ')]}':
                if d==0: break
                d-=1
            elif c in ';,' and d==0: break
            k+=1
        val=s[m.end():k]
        if paren and s[k]==')': out.append(s[i:st]+'('+val+')'); i=k+1
        else: out.append(s[i:st]+val); i=k
    return ''.join(out)
s=tern(s)
# param("K",V) -> (V)
s=re.sub(r'param\("[A-Z0-9_]+",', '(', s)
# if(getenv("K")...)STMT  (not kept)
for k in sorted(set(re.findall(r'if\(getenv\("([A-Z0-9_]+)"\)',s))):
    if k in keep: continue
    s=remove_if(s, r'if\(getenv\("%s"\)'%k)
s=remove_if(s, r'if\(verbose\b')
s=remove_if(s, r'if\(verb\b')
s=remove_if(s, r'if\(verbose&&')
open(sys.argv[2],'w').write(s)
left=sorted(set(re.findall(r'getenv\("([A-Z0-9_]+)"\)',s)))
print('remaining getenv:',left, 'bytes', len(s))
