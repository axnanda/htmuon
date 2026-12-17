#!/usr/bin/env python3
"""S2: branchless pickCut tries (constrained-route variant).
Base: each try tests the cut's legality with a short-circuit '||'/'&&' chain and 'continue's on failure (data-dependent,
badly predicted branch), then reads V and keeps the strict maximum.
Now: the same boolean is computed with non-short-circuit '&'/'|' (all reads stay inside the padded arrays: sl[n+1],
sr[0] exist; their values are masked by the same guards), V is read for every try, and the update happens only when
ok && z>h. h itself is only ever used in 'z>h' comparisons, so updating it only on a strict increase gives the same
decisions as _mm_max_sd. Same selected (a,len), same RNG consumption."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
old = '''if(!((y<=n&&sl[y]>=l&&sr[x]&&sr[y-1])||(x>1&&sr[x-1]>=l&&sl[x]&&sl[y-1])))continue;
const double z=val(x,y);
const int bm=-(int)(z>h);h=_mm_cvtsd_f64(_mm_max_sd(_mm_set_sd(h),_mm_set_sd(z)));a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);'''
new = '''const int ok=((y<=n)&(sl[y]>=l)&(sr[x]!=0)&(sr[y-1]!=0))|((x>1)&(sr[x-1]>=l)&(sl[x]!=0)&(sl[y-1]!=0));
const double z=val(x,y);
const int bm=-(int)(ok&(z>h));h=bm?z:h;a=(x&bm)|(a&~bm);len=(l&bm)|(len&~bm);'''
s = rep(s, old, new)
save(s)
