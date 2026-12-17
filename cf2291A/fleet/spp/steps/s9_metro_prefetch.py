#!/usr/bin/env python3
"""S9: prefetch the W entries a Metropolis proposal (block exchange / or-opt, swap, reversal) will read, as soon as its
positions are known and before the legality loops. Prefetches do not change any value. +0.20 +- 0.05 % (loop) on the
families that use these moves."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
s = rep(s, '''int la=j-i,lb=k-j;
{bool ok=true;for(int x=i;x<j;x++)if(sr[x]<lb){ok=false;break;}if(!ok)continue;''', '''int la=j-i,lb=k-j;
__builtin_prefetch(W+p[i-1]*ST+p[j]);__builtin_prefetch(W+p[k-1]*ST+p[i]);__builtin_prefetch(W+p[j-1]*ST+p[k]);
{bool ok=true;for(int x=i;x<j;x++)if(sr[x]<lb){ok=false;break;}if(!ok)continue;''')
s = rep(s, '''if(sr[a]<d||sl[b]<d)continue;''', '''__builtin_prefetch(W+p[a-1]*ST+y);__builtin_prefetch(W+y*ST+p[a+1]);__builtin_prefetch(W+p[b-1]*ST+x);__builtin_prefetch(W+x*ST+p[b+1]);
if(sr[a]<d||sl[b]<d)continue;''')
s = rep(s, '''int i=1+rnk(n-L+1),k=i+L;
bool ok=true;''', '''int i=1+rnk(n-L+1),k=i+L;
for(int x=i;x<k-1;x++)__builtin_prefetch(W+p[x+1]*ST+p[x]);__builtin_prefetch(W+p[i-1]*ST+p[k-1]);__builtin_prefetch(W+p[i]*ST+p[k]);
bool ok=true;''')
save(s)
