#!/usr/bin/env python3
"""S1: Metropolis acceptance threshold without the eager logtab load.
Base: thr=T*logtab[thrI] (a 256 KB table, usually an L2/L3 miss) is loaded at the top of every Metropolis step and
compared with dF only at the end ('if(dF<thr)continue;').
Now: logtab[0] <= logtab[i] <= logtab[65535] and T>0, so T*logtab[0] <= thr <= T*logtab[65535] (double rounding is
monotone). dF<T*logtab[0] -> reject; dF>=T*logtab[65535] -> not rejected; otherwise compare with T*logtab[thrI] as
before. Same boolean for every dF (NaN included), so the trajectory is unchanged."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
s = rep(s, 'int i,j,k;const double thr=T*logtab[thrI];',
        'int i,j,k;const double thrLo=T*(double)logtab[0],thrHi=T*(double)logtab[65535];\n#define MREJ(d) ((d)<thrLo||((d)<thrHi&&(d)<T*(double)logtab[thrI]))')
s = rep(s, 'if(dF<thr)continue;', 'if(MREJ(dF))continue;', 4)
s = rep(s, 'bool rej=dF<thr;', 'bool rej=MREJ(dF);')
save(s)
