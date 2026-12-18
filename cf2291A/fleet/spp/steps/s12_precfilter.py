#!/usr/bin/env python3
"""S12: precedence tests of the swap move's candidate filter and of the skip insertion done on the 16-bit position
mirrors sPP/pPP (positions of the first kSl successors/predecessors of every agent, kept current by setPos for
precBounds; empty slots hold +16384 / -16384), with one vector compare instead of a loop over pred[y]/succ[y] with
pos[] lookups. Agents with more than KSL neighbours (anyOvf) also check the overflow ones with the base loop.
Same booleans: 'some predecessor at pos >= a' <=> some pPP lane > a-1, 'some successor at pos <= a' <=> some sPP lane
< a+1 (sentinels never match), likewise with h in the skip insertion."""
import sys, os; sys.path.insert(0, os.path.dirname(__file__)); from common import *
s = load()
helpers = r'''
AVX2FN static bool anyPredGt(int y,int lim){
bool r;if(kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(_mm_load_si128((const __m128i*)(pPP+y*8)),_mm_set1_epi16((short)lim)))!=0;
else r=_mm256_movemask_epi8(_mm256_cmpgt_epi16(_mm256_load_si256((const __m256i*)(pPP+y*KSL)),_mm256_set1_epi16((short)lim)))!=0;
if(!r&&anyOvf)for(size_t k=KSL;k<pred[y].size();k++)if(pos[pred[y][k]]>lim){r=true;break;}
return r;}
AVX2FN static bool anySuccLt(int y,int lim){
bool r;if(kSl==8)r=_mm_movemask_epi8(_mm_cmpgt_epi16(_mm_set1_epi16((short)lim),_mm_load_si128((const __m128i*)(sPP+y*8))))!=0;
else r=_mm256_movemask_epi8(_mm256_cmpgt_epi16(_mm256_set1_epi16((short)lim),_mm256_load_si256((const __m256i*)(sPP+y*KSL))))!=0;
if(!r&&anyOvf)for(size_t k=KSL;k<succ[y].size();k++)if(pos[succ[y][k]]<lim){r=true;break;}
return r;}
'''
s = rep(s, 'static inline void precBounds(int a,int len){', helpers + 'static inline void precBounds(int a,int len){')
# swap move candidate filter
s = rep(s, '''for(int c=0;c<nR;c++){int y=p[cq[c]];bool ok=true;for(int s:pred[y])if(pos[s]>=a){ok=false;break;}if(ok){cq[w]=cq[c];cF[w]=cF[c];w++;}}
for(int c=nR;c<nc;c++){int y=p[cq[c]];bool ok=true;for(int s:succ[y])if(pos[s]<=a){ok=false;break;}if(ok){cq[w]=cq[c];cF[w]=cF[c];w++;}}''',
'''for(int c=0;c<nR;c++){int y=p[cq[c]];if(!anyPredGt(y,a-1)){cq[w]=cq[c];cF[w]=cF[c];w++;}}
for(int c=nR;c<nc;c++){int y=p[cq[c]];if(!anySuccLt(y,a+1)){cq[w]=cq[c];cF[w]=cF[c];w++;}}''')
# skip insertion legality
s = rep(s, 'if(can&&nsk){for(int s:pred[m])if(pos[s]>h){can=false;break;}}', 'if(can&&nsk)can=!anyPredGt(m,h);')
s = rep(s, 'if(can&&nsk){for(int s:succ[m])if(pos[s]<h){can=false;break;}}', 'if(can&&nsk)can=!anySuccLt(m,h);')
save(s)
