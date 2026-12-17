# classify.py ISFILE: is each consecutive IS transition a single kernel move (segment insertion, with/without reversal; swap; in-place reversal)?
import sys
from collections import Counter
rows=[]
for l in open(sys.argv[1]):
    t=l.split();rows.append((float(t[2]),[int(x) for x in t[4:]]))
def single(A,B):
    n=len(A);i=0
    while i<n and A[i]==B[i]:i+=1
    if i==n:return 'same',0,0
    j=n-1
    while A[j]==B[j]:j-=1
    a=A[i:j+1];b=B[i:j+1];m=len(a)
    if b==a[::-1]:return 'rev-inplace',m,0
    if m>=2 and b[0]==a[-1] and b[-1]==a[0] and b[1:-1]==a[1:-1]:return 'swap',1,m-1
    for L in range(1,m):
        # block of length L moved from left end to right end (or reversed), or right end to left end
        if b==a[L:]+a[:L]:return 'ins',L,m-L
        if b==a[L:]+a[:L][::-1]:return 'ins-rev',L,m-L
        if b==a[m-L:]+a[:m-L]:return 'ins',L,m-L
        if b==a[m-L:][::-1]+a[:m-L]:return 'ins-rev',L,m-L
    return 'compound',m,0
c=Counter();lens=Counter();comp=[]
for k in range(1,len(rows)):
    kind,L,d=single(rows[k-1][1],rows[k][1])
    c[kind]+=1
    if kind in('ins','ins-rev'):lens[(kind,min(L,9))]+=1
    if kind=='compound':comp.append(L)
print("transition kinds:",dict(c))
print("single-move lengths (kind,len capped at 9):",sorted(lens.items()))
comp.sort();print("compound: span (positions) quartiles:",comp[len(comp)//4] if comp else '-',comp[len(comp)//2] if comp else '-',comp[3*len(comp)//4] if comp else '-')
