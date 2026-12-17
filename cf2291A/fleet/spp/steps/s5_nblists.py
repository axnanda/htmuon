#!/usr/bin/env python3
"""S5: neighbour lists (8 best successors / predecessors per agent) by partial_sort instead of a full sort.
pair<float,int> with distinct .second values is a strict total order (no NaN: all keys are finite), so the first KN
elements of partial_sort equal the first KN of sort. One-off saving 9-22 ms at N=350-500 (more annealing time)."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
s = rep(s, 'sort(tmp.begin(),tmp.end());for(int k=0;k<KN;k++)nbS[i*KN+k]=k<(int)tmp.size()?tmp[k].second:-1;',
        'partial_sort(tmp.begin(),tmp.begin()+min((size_t)KN,tmp.size()),tmp.end());for(int k=0;k<KN;k++)nbS[i*KN+k]=k<(int)tmp.size()?tmp[k].second:-1;')
s = rep(s, 'sort(tmp.begin(),tmp.end());for(int k=0;k<KN;k++)nbP[i*KN+k]=k<(int)tmp.size()?tmp[k].second:-1;',
        'partial_sort(tmp.begin(),tmp.begin()+min((size_t)KN,tmp.size()),tmp.end());for(int k=0;k<KN;k++)nbP[i*KN+k]=k<(int)tmp.size()?tmp[k].second:-1;')
save(s)
