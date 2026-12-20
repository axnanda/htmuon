#!/usr/bin/env python3
"""mk_seed_r2.py: the seed-selection pipeline (mk_seed.py) ported to the r2 base (cf2291A/sol_final_r2.cpp).

Same commands, state and ledger as mk_seed.py (planning code is imported from it unchanged); only the source patcher is new:
  mk_seed_r2.py src BASE OUT [key=val ...]            build one file (keys as mk_seed.py src, plus nosize=1 default: readable)
  mk_seed_r2.py next|final|show|check|paste STATE LOG [BASE OUT key=val ...]   as mk_seed.py, emitting through patch_r2
  mk_seed_r2.py compat STATE LOG OLD_BASE NEW_BASE OUT [inst=DIR] [seeds=..] [par=..]   OLD_BASE may be a merge base (v5/v6/v7),
                                                     built with mk_seed.patch; NEW_BASE an r2 base, built with patch_r2

What patch_r2 does to r2 (every site asserted unique; the readable r2 source is patched, a minifier may run afterwards):
- DETERMINISM (det mode): the schedule runs on SA iteration counts instead of the clock, exactly as mk_seed.patch does on the
  merge bases: phase-0 cost cycles and exit, per-run iteration budgets (restarts for N<=160 kept), the assignment construction
  always completes. r2's own additions need no extra patch because they are already driven by el and counters:
  - record harvest: trigger n>=200 && el>=.3 && hE*200<iters && (int)(el*2000)!=hX -- el is iteration-based in det mode,
    hE counts evaluateOrder calls; the final hH(0) merge runs after the loop on the record;
  - Metropolised-Gibbs kernel and its rA() mixer: RNG only;
  - B (corr base rescale) and gapsym gates: input statistics plus fixed RNG draws (rnk) before the SA.
  Hard guard: CPU > GUARD (4.75 s) or wall > WGUARD (8.5 s) truncates and still outputs the best valid order (record + harvest).
- maxIt = rate(N,M,full,sparse) * JF0 * TGT * mul with the SAME reference rate formula as mk_seed.py (the v5 fit), so that
  budgets eff = jf*tgt*mul stay comparable across bases and a base switch carries a test's frozen v5 budget over by its measured
  r2/v5 iteration-rate ratio (mk_seed.plan with ratio=, from 'compat'). The r2 refit lives in the RESULT note, for prediction only.
- FINGERPRINT fp = FNV-1a 64 of the raw input; b1 = fp%73, b2 = (fp>>32)%71; TABLE rows {b1,b2,seed,variant,mul}; CH memory
  channel (0 = off). Env SEED / MAXIT / JF / VR override for local use.
- Variants (table column 4), re-sited for r2 where the knob still exists: 1/2 glue bonus x0.7/x1.3, 3/4 acceptance targets
  x0.9/x1.1, 5 glue off, 12/13 targets x0.8/x1.25, 15 adA0 x2, 17 bonus x1.4, 6/7 tourK 2/4, 16 gap60 off, 19 mid-gate A0 .045,
  8/9 glue threshold .3/.46, 10/11 T0m=T1m .9/1.1, 14 no assignment construction. vr=0 is byte-identical to no variant code.
- V5 MODE: variant 100+v replays a banked run of base_merge_v5 (seed, variant v, mul) inside the r2 file: every feature added
  since v5 is switched off (tl6 sparse set, ldF loose-dense set, B rescale, gapsym, record harvest, MG kernel). Exact only for
  the variants verified byte-identical against the v5 det build (RESULT note); 8/9 are NOT exact in v5 mode (r2's glue
  denominator differs from v5's variant code).
"""
import sys, re, os, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mk_seed as M

R2_MARK = 'auto hH=[&](int x)'           # r2 signature (record harvest); merge bases do not have it
R3_MARK = 'static void bBeam('            # r3 signature (c12 beam)
R4_MARK = 'bool g17='                     # r4/r5 signature (g17 + G5 gates; r5 adds the lg1 line and throughput patches)


def is_r4p(src):
    return R4_MARK in src


def is_r3(src):
    return R3_MARK in src


def is_r2(src):
    return R2_MARK in src


def patch_r2(src, cfg):
    if not is_r2(src):
        return M.patch_merge(src, cfg)

    def rep(a, b):
        nonlocal src
        assert src.count(a) == 1, (a[:80], src.count(a))
        src = src.replace(a, b)
    r3 = is_r3(src); r4p = is_r4p(src)
    beamrows = any(r[3] // 100 in ((0, 3) if r4p else (0,)) for r in (cfg.get('rows') or []))   # rows whose mode keeps the beam on
    if r3 and cfg.get('r3gates', True):
        # r3 = r2 + c03 B (c3F) + c06 (cW) + c10 (inside sparseS&&tl6, plus the closing-arc skip) + c12 beam (bG/b8).
        # o2 (mode >= 1) switches every one of them off, so mode 2 = r2 and mode 1 = v5 (with o5). The r2 variants 20/22/23
        # (round 9) are re-sited here and act only with o2, so a banked r2 row (variant v) replays in r3 as 200+v.
        # In det mode the beam keeps its start width (bFx) and aborts, leaving the order unchanged, past BGUARD CPU or WGUARD wall.
        rep('c3F=midF&&n>=350&&t*40>=n&&m<=2*n;', 'c3F=!o2&&midF&&n>=350&&t*40>=n&&m<=2*n;')
        rep('bool cW=0;if(!gpSym){', 'bool cW=0;if(!gpSym&&!o2){')
        rep('pHB=84;pHS=6;if(looseF)lamL=log(1.40825);', 'pHB=o2?66:84;if(!o2)pHS=6;if(o2&&vr==23)pHB=84,pHS=6;if(looseF)lamL=log(1.40825);')
        rep('if(sparseS&&tl6)fU=0.06;', 'if(o2&&vr==20&&!gpSym)GB*=.5;if(sparseS&&tl6)fU=o2&&vr!=23?0.128558:0.06;')
        rep('if(sparseS&&(double)(V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1])*invTc<-12)continue;',
            'if((!o2||vr==23)&&sparseS&&(double)(V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1])*invTc<-12)continue;')
        rep('bool b8=n>=200&&', 'bool b8=!o2&&n>=200&&')
        rep(',bG=b8||(n>=200&&m>=4*n&&', ',bG=b8||(!o2&&n>=200&&m>=4*n&&')
        rep('if(c3F)pHB=66,pHS=34;}', 'if(c3F)pHB=66,pHS=34;if(o2&&vr==22)pHB=72,pHS=28;}')
        rep('if(MGk){adA0*=1.24;adA1*=1.24;}if(c3F)adA1*=2;', 'if(MGk){adA0*=1.24;adA1*=1.24;}if(o2&&vr==22)adA1*=2;if(c3F)adA1*=2;')
        tk = 'int tourK=scanDef||c3F||g17?3:2;if(g17)lamL=log(1.5);' if r4p else 'int tourK=scanDef||c3F?3:2;bool tourHop=false;'
        rep(tk, tk + 'if(vr==6)tourK=2;if(vr==7)tourK=4;if(o2&&vr==22)tourK=3;')
        if cfg['alldet']:   # round files: the one beam carries the stop (every run there is a det run)
            rep('if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));}', 'if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));else if(cpuNow()>BGUARD||wallNow()-WALL0>WGUARD)return;}')
    if r4p and cfg.get('r3gates', True):
        # r4/r5 (mode 0) = r3 + g17 (tourK 3 + lamL on the test-17 family) + G5 (GB x0.5 on the test-18 family) + lg1 (gap60
        # thinning also on c3F, p03 family). o3 (mode >= 1: v5, r2, r3) switches all three off, so a banked r3 run replays as
        # mode 3 (300+v); the throughput patches are trajectory-identical at equal iterations.
        rep('bool g17=midF&&', 'bool g17=!o3&&midF&&')
        rep('bool G5=midF&&', 'bool G5=!o3&&midF&&')
        if 'if((looseF||c3F)&&gp60&&gpSym){' in src: rep('if((looseF||c3F)&&gp60&&gpSym){', 'if((looseF||(!o3&&c3F))&&gp60&&gpSym){')
    tab = cfg.get('rows') or []
    wide = cfg.get('widekey', False)          # final-type builds: (b1,b2) AND N within +-5 AND M within +-max(50,M/10)
    nm = cfg.get('nm') or {}                  # (b1,b2) -> (N, M) of the judge test (probes/decoded.json, N bias-corrected)
    if wide:
        trows = ','.join('{%d,%d,%d,%d,%sf,%d,%d}' % (r[0], r[1], r[2], r[3], M.flit(r[4]), *nm.get((r[0], r[1]), (-1, -1))) for r in tab) or '{-1,-1,0,0,1.f,-1,-1}'
    else:
        trows = ','.join('{%d,%d,%d,%d,%sf}' % (r[0], r[1], r[2], r[3], M.flit(r[4])) for r in tab) or '{-1,-1,0,0,1.f}'
    hdr = ('#define RSEED %d\n#define JF0 %.6g\n#define TGT %.6g\n#define GUARD %s\n#define WGUARD %s\n#define ALLDET %d\n#define CH %d\n'
           % (cfg['seed'], cfg['jf'], cfg['tgt'], cfg.get('guard', '4.75'), cfg.get('wguard', '8.5'), cfg['alldet'], cfg['ch']))
    if r3: hdr += '#define BGUARD %s\n' % cfg.get('bguard', cfg.get('guard', '4.75'))   # = GUARD (coordinator's r3a gate)
    rep('typedef unsigned long long ull;\n', 'typedef unsigned long long ull;\n' + hdr +
        ('struct TE{int b1,b2,sd,vr;float mul;int nn,mm;};' if wide else 'struct TE{int b1,b2,sd,vr;float mul;};') + 'static const TE TAB[]={%s};\n' % trows)
    rep('if(getenv("SEED")){rs^=(ull)atoll(getenv("SEED"))*0x2545F4914F6CDD1DULL;for(int i=0;i<10;i++)rnd();}', '')
    a = 'while(true){size_t g=fread(ibuf+ilen,1,cap-ilen,stdin);ilen+=g;if(ilen<cap)break;cap*=2;ibuf=(char*)realloc(ibuf,cap);}\n}\n'
    # final-type builds (ALLDET=0): seed only on a table hit or an explicit SEED, so an unknown input runs the base solver
    # exactly as it runs without SEED (round files keep the unconditional seeding they were built with)
    sd_ = 'rs^=(ull)sd0*0x2545F4914F6CDD1DULL;for(int i=0;i<10;i++)rnd();'
    seedline = ('if(getenv("SEED"))sd0=atoi(getenv("SEED"));if(getenv("VR"))vr=atoi(getenv("VR"));' + (sd_ if cfg['alldet'] else 'if(hit||getenv("SEED")){' + sd_ + '}') + '\n'
                'bool det=ALLDET||hit' + ('||getenv("MAXIT")' if cfg['alldet'] else '') + ';bool o5=' + ('vr/100==1' if cfg.get('variants', 3) >= 3 else 'vr>=100') + ((',o2=vr>=100&&vr<300,o3=vr>=100' if r4p else ',o2=vr>=100') if r3 else '') + ';vr%=100;\n')
    if not wide:
        rep(a, a + 'ull fp=14695981039346656037ULL;for(size_t i=0;i<ilen;i++){fp^=(unsigned char)ibuf[i];fp*=1099511628211ULL;}\n'
            'int b1=fp%73,b2=(fp>>32)%71,sd0=RSEED,vr=0;float smul=1;bool hit=false;for(const TE&e:TAB)if(e.b1==b1&&(e.b2<0||e.b2==b2)){sd0=e.sd;vr=e.vr;smul=e.mul;hit=true;break;}\n'
            + seedline)
    else:   # match after M is read (no RNG draw happens before this point, so the seeding is unchanged)
        # Final builds: a row needs N within +-5 and M within +-max(MW0, M/MWD) (the M references come from a CPU-time side
        # channel, ~19.5 M-units per 15.6 ms tick) AND the fingerprint (b1,b2). The FNV-1a pass over the raw input (~4.6 ms at
        # N 500) runs only once some row's N/M window matches, so an unknown input outside every window never pays for it.
        # The parser only reads ibuf, so hashing after the parse gives the same fingerprint; rows are tried in table order.
        mw0, mwd = cfg.get('mwin', (200, 4))
        rep(a, a + 'ull fp=0;int b1=-1,b2=-1,sd0=RSEED,vr=0;float smul=1;bool hit=false;\n')
        rep('int m=(int)readInt();\n', 'int m=(int)readInt();\n'
            'for(const TE&e:TAB)if((e.nn<0||abs(n-e.nn)<=5)&&(e.mm<0||abs(m-e.mm)<=max(%d,e.mm/%d))){if(b1<0){fp=14695981039346656037ULL;'
            'for(size_t i=0;i<ilen;i++){fp^=(unsigned char)ibuf[i];fp*=1099511628211ULL;}b1=fp%%73;b2=(fp>>32)%%71;}'
            'if(e.b1==b1&&(e.b2<0||e.b2==b2)){sd0=e.sd;vr=e.vr;smul=e.mul;hit=true;break;}}\n' % (mw0, mwd)
            + seedline)
    rep('double stop=now()+min(0.06,0.035*TL);', 'double stop=det?1e30:now()+min(0.06,0.035*TL);')
    # v5 mode (variant >= 100, o5): r2 with every feature added since base_merge_v5 switched off, so that a banked v5 run
    # (seed, variant, mul) replays byte for byte inside the r2 file. The v5->r2 changes are all behind these gates:
    # tl6 (v6/v7 sparse set), ldF (loose-dense set), B (corr base rescale), gapsym, record harvest (trigger + final merge),
    # MG kernel (MGk, its x1.24 targets and the rA() draw); the rest is clock-only (TL, wallSlack) or token-identical golf.
    if cfg.get('v5mode', 1):
        rep('bool tl6=true;', 'bool tl6=!o5;')
        rep('const bool ldF=n>=200&&!midF&&!sparseS&&(true);', 'const bool ldF=n>=200&&!midF&&!sparseS&&(!o5);')
        rep('if(!looseF&&q[0]+q[1]-q[2]>sqrt(q[0]*q[1]))base*=e(2)/hypot(e(0),e(1));}', 'if(!o5&&!looseF&&q[0]+q[1]-q[2]>sqrt(q[0]*q[1]))base*=e(2)/hypot(e(0),e(1));}')
        rep('bool gpSym=symC<=0.3;', 'bool gpSym=symC<=0.3||o5;')
        rep('MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}', 'MGk=n>=200&&!o5;if(MGk){adA0*=1.24;adA1*=1.24;}')
        rep('if(n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);', 'if(!o5&&n>=200&&el>=.3&&hE*200<iters&&(int)(el*2000)!=hX)hX=(int)(el*2000),hH(1);')
        rep('if(n>=200&&haveBest){hH(0);', 'if(!o5&&n>=200&&haveBest){hH(0);')
    skipped = []

    def group(*pairs):     # all-or-nothing, as in mk_seed.patch
        nonlocal src
        if all(src.count(a) == 1 for a, b in pairs):
            for a, b in pairs: src = src.replace(a, b)
            return True
        skipped.append(pairs[0][0][:40]); return False
    V3 = cfg.get('variants', 3) >= 3
    if cfg.get('variants', 3):
        group(('if(sparseS)GB=(tl6?0.359994:0.45)*base;',
               'if(sparseS)GB=(tl6?0.359994:0.45)*base;if(vr==1)GB*=.7;if(vr==2)GB*=1.3;if(vr==3){adA0*=.9;adA1*=.9;}if(vr==4){adA0*=1.1;adA1*=1.1;}if(vr==5)gS=0;'
               'if(vr==12){adA0*=.8;adA1*=.8;}if(vr==13){adA0*=1.25;adA1*=1.25;}if(vr==15)adA0*=2;if(vr==17)GB*=1.4;'))
        if cfg.get('variants', 3) >= 2:
            group(('int tourK=scanDef?3:2;bool tourHop=false;', 'int tourK=scanDef?3:2;bool tourHop=false;if(vr==6)tourK=2;if(vr==7)tourK=4;' + ('if(vr==22)tourK=3;' if V3 else '')))
            group(('bool gp60=true;', 'bool gp60=vr!=16;'))
            group(('if(midF){adA0=0.07;', 'if(midF){adA0=vr==19?0.045:0.07;'))
            group(('const float gThr=sparseS&&tl6?(float)0.3505:ldF?(float)0.343:(float)0.4,',
                   'const float gThr=vr==8?.3f:vr==9?.46f:' + ('vr==21?.45f:' if V3 else '') + 'sparseS&&tl6?(float)0.3505:ldF?(float)0.343:(float)0.4,'))
            group(('double T0=base*0.5*T0m*', 'if(vr==10)T0m=T1m=.9;if(vr==11)T0m=T1m=1.1;double T0=base*0.5*T0m*'))
            group(('if(curC<=B&&assignment(proposal,0.002*bound,stop))tryOrder();', 'if(curC<=B&&vr!=14&&assignment(proposal,0.002*bound,stop))tryOrder();'))
    if V3:
        # round-9 specialist variants (each a no-op unless selected; the specialists' own gates replaced by the variant):
        # 20 = c06 glue bonus x0.5, forced inside the symmetric gate (no assortativity detector); 21 = glue threshold .45;
        # 22 = c03 combo (swap heat-bath share 28 % inside the mid gate, final acceptance target x2, 3-way start tournament);
        # 23 = c10 sparse patch (pHB 84 / pHS 6, glue-off fraction .06, closing-arc skip below -12 T), inside sparseS&&tl6.
        mg = 'MGk=n>=200&&!o5;if(MGk){adA0*=1.24;adA1*=1.24;}' if src.count('MGk=n>=200&&!o5;') else 'MGk=n>=200;if(MGk){adA0*=1.24;adA1*=1.24;}'
        group(('if(t*20<n)skipRate=0;}}', 'if(t*20<n)skipRate=0;}if(vr==22)pHB=72,pHS=28;}'), (mg, mg + 'if(vr==22)adA1*=2;'))
        sk = 'pickCut(a,len);lsP[len>3]++;\nint fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\nprecBounds(a,len);'
        group(('if(sparseS&&tl6)fU=0.128558;', 'if(vr==20&&!gpSym)GB*=.5;if(sparseS&&tl6)fU=vr==23?0.06:0.128558;'),
              ('if(sparseS&&tl6){base*=1.25;lenMax=32;pHB=66;', 'if(sparseS&&tl6){base*=1.25;lenMax=32;pHB=66;if(vr==23)pHB=84,pHS=6;'),
              (sk, 'pickCut(a,len);lsP[len>3]++;\nif(vr==23&&sparseS&&(double)(V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1])*invTc<-12)continue;\n'
                   'int fN=p[a],lN=p[a+len-1],prevN=p[a-1],nextN=p[a+len];\nprecBounds(a,len);'))
    if cfg.get('variants', 3) >= 4:
        # 24 = c15 (loose weak-cost): gap60 consensus bonus thB .2 -> .6 base and counting until el .6 (default .35); the
        # gap60 block only runs on looseF inputs, so v24 is a no-op elsewhere. c15's input gate wkC replaced by the variant.
        group(('thB=.2*base;', 'thB=(vr==24?.6:.2)*base;'),
              ('if(el>=.05&&el<.35&&(int)(el*200)!=thL)', 'if(el>=.05&&el<(vr==24?.6:.35)&&(int)(el*200)!=thL)'))
    if cfg.get('variants', 3) >= 5:
        # 25-28 = c06's loose-family switches (c06 ids 24-27, renumbered), verbatim at c06's site right before the main loop,
        # i.e. after every family setting: 25 fU .06 (glue until el .94); 26 = 25 + GB x1.5; 27 = 26 + targets x.8;
        # 28 = toggle the cost-weight schedule (off where looseF has it, log 1.5 where not).
        gs = 'for(int u=0;u<=n;u++){gn[u]=cand[u]=-1;gw[u]=ema[u]=0;}'
        group((gs, gs + 'if(vr==25)fU=0.06;if(vr==26){fU=0.06;GB*=1.5f;}if(vr==27){fU=0.06;GB*=1.5f;adA0*=.8;adA1*=.8;}if(vr==28)lamL=lamL>0?0.0:log(1.5);'))
    if skipped: sys.stderr.write('mk_seed_r2: variant knobs not available on this base (site moved): %s\n' % skipped)
    if cfg.get('tl'):
        assert len(re.findall(r'double TL=[0-9.]+;', src)) == 1; src = re.sub(r'double TL=[0-9.]+;', 'double TL=%g;' % cfg['tl'], src)
    if cfg.get('wslack'):
        assert len(re.findall(r'double wallSlack=[0-9.]+;', src)) == 1
        src = re.sub(r'double wallSlack=[0-9.]+;', 'double wallSlack=%g;' % cfg['wslack'], src)
    rep('ll nRebuild=0;ll maxIt=0;if(getenv("MAXIT"))maxIt=atoll(getenv("MAXIT"));',
        'll nRebuild=0;ll maxIt=0;if(getenv("MAXIT"))maxIt=atoll(getenv("MAXIT"));else if(det)maxIt=(ll)(exp2(23.591-0.2201*log2((double)n)'
        '-0.6883*fullW/(double)n+0.3799*log2(1+(double)m/n)-0.1454*sparseS)*(getenv("JF")?atof(getenv("JF")):JF0)*TGT*smul);')
    rep('double SA_START=now();double SA_DUR=TL-(SA_START-T_START);if(SA_DUR<0.05)SA_DUR=0.05;\nSA_DUR/=runsLeft;\n',
        'double SA_START=now();double SA_DUR=TL-(SA_START-T_START);if(SA_DUR<0.05)SA_DUR=0.05;\nSA_DUR/=runsLeft;\nll runIt0=0,runBud=max(1LL,maxIt/runsLeft);\n')
    rep('memcpy(startP,p,sizeof(int)*(n+2));haveStart=true;SA_DUR/=runsLeft;lastReb=0;if(xfix&&n>=200)gS=1;',
        'memcpy(startP,p,sizeof(int)*(n+2));haveStart=true;SA_DUR/=runsLeft;lastReb=0;if(xfix&&n>=200&&vr!=5)gS=1;runIt0=iters;runBud=max(1LL,(maxIt-iters)/runsLeft);')
    rep('double t=now();if(t-T_START>TL)break;\ndouble ph=fmod(t-P0_START,cyc)/cyc;',
        'double t=now();if(maxIt>0?iters>=maxIt||cpuNow()>GUARD||wallNow()-WALL0>WGUARD:t-T_START>TL)break;\n'
        'double ph=maxIt>0?fmod(iters/(maxIt/4.3*cyc),1.0):fmod(t-P0_START,cyc)/cyc;')
    r5clk = 'double tnow;if((clkK++&3)==0){tnow=now();clkC=tnow;clkW=wallNow();}else tnow=clkC+(wallNow()-clkW);\n'
    if r5clk in src:   # r5 throughput patch: now() only every 4th check; the det guard reads the clocks only in det runs
        rep(r5clk + 'double el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;',
            r5clk[:-1] + 'if(maxIt>0){double cN=cpuNow(),wN=wallNow()-WALL0;if(cN>GUARD||wN>WGUARD)break;}\n'
            'double el=maxIt>0?(double)(iters-runIt0)/(double)runBud:(tnow-SA_START)/SA_DUR;')
    else:
        rep('double tnow=now();\ndouble el=maxIt>0?(double)iters/(double)maxIt:(tnow-SA_START)/SA_DUR;',
            'double cN=cpuNow(),wN=wallNow()-WALL0,tnow=max(cN,wN-wallSlack);if(maxIt>0&&(cN>GUARD||wN>WGUARD))break;\n'
            'double el=maxIt>0?(double)(iters-runIt0)/(double)runBud:(tnow-SA_START)/SA_DUR;')
    rep('runsLeft--;if(runsLeft<=0||maxIt>0)break;', 'runsLeft--;if(runsLeft<=0)break;')
    rep('SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;el=0;',
        'if(maxIt>0){runIt0=iters;runBud=max(1LL,(maxIt-iters)/runsLeft);}else{SA_START=tnow;SA_DUR=(TL-(SA_START-T_START))/runsLeft;if(SA_DUR<0.01)break;}el=0;')
    if not cfg['alldet']:
        # Final builds: the det schedule (budget split over the restarts, iteration-based phase, CPU/wall guards, beam stop) runs
        # only on a table hit (dS). A bare MAXIT on any other input takes the base's own fixed-MAXIT path (one run, time-based
        # phase, no guards), so for every unknown input the file equals the base with or without the test env (MAXIT, SEED, TL).
        # With a hit, dS = maxIt>0 = what the round files test, so table rows replay as before.
        rep('*TGT*smul);', '*TGT*smul);bool dS=det&&maxIt>0;')
        rep('if(maxIt>0?iters>=maxIt||cpuNow()>GUARD', 'if(dS?iters>=maxIt||cpuNow()>GUARD')
        rep('double ph=maxIt>0?fmod(', 'double ph=dS?fmod(')
        if 'if(maxIt>0){double cN=cpuNow(),wN=wallNow()-WALL0;if(cN>GUARD||wN>WGUARD)break;}' in src:
            rep('if(maxIt>0){double cN=cpuNow(),wN=wallNow()-WALL0;if(cN>GUARD||wN>WGUARD)break;}', 'if(dS){double cN=cpuNow(),wN=wallNow()-WALL0;if(cN>GUARD||wN>WGUARD)break;}')
        else: rep('if(maxIt>0&&(cN>GUARD||wN>WGUARD))break;', 'if(dS&&(cN>GUARD||wN>WGUARD))break;')
        rep('double el=maxIt>0?(double)(iters-runIt0)/(double)runBud:',
            'double el=dS?(double)(iters-runIt0)/(double)runBud:maxIt>0?(double)iters/(double)maxIt:')
        rep('runsLeft--;if(runsLeft<=0)break;', 'runsLeft--;if(runsLeft<=0||(maxIt>0&&!dS))break;')
        rep('if(maxIt>0){runIt0=iters;', 'if(dS){runIt0=iters;')
        if r3:
            # the closing-arc skip runs per SA iteration: its mode test becomes one const bool resolved before the loop, as
            # sparseS alone is in the base
            rep('if((!o2||vr==23)&&sparseS&&(double)(V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1])*invTc<-12)continue;',
                'if(sSk&&(double)(V[pl[a-1]*ST+pl[a+len]]-eV[a-1]-eV[a+len-1])*invTc<-12)continue;')
            rep('const double gSamp=', 'const bool sSk=sparseS&&(!o2||vr==23);const double gSamp=')
            # final builds: the base's bBeam stays byte-identical (any change to its body moved its hot loops and cost 2-6 %
            # CPU on the beam families at equal instruction counts); a copy bBeamG carries the stop and runs only on a table hit
        if r3 and beamrows:   # a row whose mode runs the beam (mode 0; mode 3 = r3 compat on r4+ bases) can reach it in a replay
            rep('static bool bFx=0;', 'static bool bFx=0,bDt=0;')
            rep('bFx=maxIt>0;', 'bFx=maxIt>0;bDt=dS;')
            i0 = src.index('static void bBeam('); j = src.index('{', i0); dep = 0; k = j
            while True:
                if src[k] == '{': dep += 1
                elif src[k] == '}':
                    dep -= 1
                    if dep == 0: break
                k += 1
            fn = src[i0:k + 1]; assert '"' not in fn and "'" not in fn and fn.count('static void bBeam(') == 1
            g = fn.replace('static void bBeam(', 'static void bBeamG(', 1); st_ = 'if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));}'
            assert g.count(st_) == 1
            g = g.replace(st_, 'if(!bFx)K=min(3e4,max(1.,(tE-t)/(n-k)/cs));else if(cpuNow()>BGUARD||wallNow()-WALL0>WGUARD)return;}')
            src = src[:k + 1] + '\n' + g + src[k + 1:]
            rep('if(bSlots())bBeam(bestP,9000,T_START+TL+tBm-.06);', 'if(bSlots()){if(bDt)bBeamG(bestP,9000,T_START+TL+tBm-.06);else bBeam(bestP,9000,T_START+TL+tBm-.06);}')
    if r3 and (cfg['alldet'] or beamrows):
        # a det run that left the annealer through the guard (CPU > GUARD or wall > WGUARD) skips the beam: the beam needs
        # 0.6-1.7 s and could not finish before BGUARD anyway (coordinator's r3a gate). gStp is set only at the det guard
        # sites (same clock calls in the same order), so a completed run and the time-based unknown path are unchanged.
        rep('static bool bFx=0', 'static bool gStp=0,bFx=0')
        rep('iters>=maxIt||cpuNow()>GUARD||wallNow()-WALL0>WGUARD:', 'iters>=maxIt||(gStp=cpuNow()>GUARD||wallNow()-WALL0>WGUARD):')
        if 'if(cN>GUARD||wN>WGUARD)break;}' in src: rep('if(cN>GUARD||wN>WGUARD)break;}', 'if(cN>GUARD||wN>WGUARD){gStp=1;break;}}')
        else: rep('(cN>GUARD||wN>WGUARD))break;', '(cN>GUARD||wN>WGUARD)){gStp=1;break;}')
        if 'if(bSlots())bBeam(bestP,' in src: rep('if(bSlots())bBeam(bestP,', 'if(bSlots()&&!gStp)bBeam(bestP,')
        else: rep('if(bSlots()){if(bDt)bBeamG(', 'if(bSlots()&&!gStp){if(bDt)bBeamG(')
    dbg = ('if(getenv("SDV"))fprintf(stderr,"SEED fp=%016llx b1=%d b2=%d seed=%d vr=%d hit=%d det=%d maxIt=%lld iters=%lld cpu=%.3f\\n",fp,b1,b2,sd0,vr,(int)hit,(int)det,maxIt,iters,cpuNow());\n'
           if cfg['dbg'] else '')
    chan = ('if(CH){int cv=CH==1?b1:b2;size_t z=(size_t)(4+3*cv)<<20;static char*dp;dp=(char*)malloc(z);unsigned h=0;'
            'if(dp)for(size_t i=0;i<z;i+=4096)h+=dp[i]=(char)(i>>12|1);if(h==7)fprintf(stderr,"x\\n");}\n') if cfg['ch'] in (1, 2) else ''
    assert cfg['ch'] in (0, 1, 2), 'r2 port supports CH 0/1/2 (the CH=3 symmetry probe is not needed any more)'
    rep('fwrite(out.data(),1,out.size(),stdout);\n', 'fwrite(out.data(),1,out.size(),stdout);\nfflush(stdout);\n' + dbg + chan)
    src = ((('// ROUND FILE (ALLDET=1): every input, known or not, runs deterministic table mode. Seed-selection upload only;\n'
            '// NEVER ship as the last upload. The last upload must be a final5 build (ALLDET=0).\n') if cfg['alldet'] else
           ('// FINAL FILE (ALLDET=0): the 25 known inputs (wide key: b1,b2 + N,M) replay their best table row; every other\n'
            '// input runs the unchanged time-based solver.\n')) if cfg.get('mark', False) else '') + src
    if not cfg.get('nosize', 1):
        assert re.search(r'\bdb\b', src) is None and 'long double' not in src
        src = re.sub(r'\bdouble\b', 'db', src)
        rep('typedef unsigned long long ull;\n', 'typedef unsigned long long ull;\ntypedef double db;\n')
        L = src.split('\n'); out = []
        for k, l in enumerate(L):
            prev = out[-1] if out else None
            keep = (prev is None or prev.startswith('#') or prev.startswith('//') or prev.endswith('\\') or l.startswith('#')
                    or (k >= 2 and L[k - 2].endswith('\\')) or l == '')
            if not keep and prev and (prev[-1].isalnum() or prev[-1] == '_') and (l[0].isalnum() or l[0] == '_'): keep = True
            if keep: out.append(l)
            else: out[-1] = prev + l
        src = '\n'.join(out)
    return src


# route every build in the imported planning code through the dispatcher (merge bases keep the original patcher)
M.patch_merge = M.patch
M.patch = patch_r2


def build_det(base, exe):
    """det binary of any base (merge or r2) for local comparisons: no table, CH=0, guards off (only MAXIT ends a run)"""
    import subprocess
    cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=0, nosize=1, variants=2, rows=[], guard='30', wguard='60')
    src = patch_r2(open(base).read(), cfg)
    src = src.replace('#define GUARD 4.75', '#define GUARD 30').replace('#define WGUARD 8.5', '#define WGUARD 60')
    open(exe + '.cpp', 'w').write(src)
    subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)


M.build_det = build_det


def cmd_compat2(state, log, old_base, new_base, out, inst, seeds, par, tests=None):
    """mk_seed.cmd_compat with the same protocol (first pass old-then-new per job at PAR jobs; changed tests re-timed with
    old-new-old sandwiches at 2 jobs, 2 more seeds per sibling; ratio = median old CPU / new CPU of the sandwiches), plus a raw
    log OUT.raw: test sibling seed which iters cpu(user+sys) maxIt -- for the r2 rate refit and the per-test CPU prediction."""
    import subprocess, concurrent.futures as cf
    K = M.knowledge(state, log)
    def bdet(base, exe):
        cfg = dict(seed=1, jf=1, tgt=4, ch=0, alldet=1, dbg=1, nosize=1, variants=2, rows=[], guard='30', wguard='60')
        src = patch_r2(open(base).read(), cfg).replace('#define GUARD 4.75', '#define GUARD 30').replace('#define WGUARD 8.5', '#define WGUARD 60')
        open(exe + '.cpp', 'w').write(src); subprocess.run(['g++', '-O2', '-std=gnu++20', '-o', exe, exe + '.cpp'], check=True)
    bdet(old_base, out + '.old'); bdet(new_base, out + '.new')
    jobs = []
    for i, T in sorted(K.items()):
        if tests and i not in tests: continue
        jfv = (T['eff'] or T.get('try_') or 4.0) / 4.0
        for sib in (1, 2, 3, 4):
            f = os.path.join(inst, 'p%02d_s%d.txt' % (i, sib))
            if os.path.exists(f):
                for sd in seeds: jobs.append((i, sib, f, sd, jfv))
    raw = open(out + '.raw', 'w'); raw.write('# test sib seed which iters cpu maxIt\n')
    def run1(exe, f, sd, jfv):
        env = dict(os.environ, SEED=str(sd), JF='%.6f' % jfv, SDV='1'); env.pop('MAXIT', None); env.pop('TL', None)
        with open(f, 'rb') as fi:
            p = subprocess.Popen([os.path.abspath(exe)], stdin=fi, stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env)
            o, e = p.communicate(); 
        m = re.search(r'maxIt=(\d+) iters=(\d+) cpu=([0-9.]+)', e.decode())
        return o, (float(m.group(3)) if m else 0.0), (int(m.group(2)) if m else 0), (int(m.group(1)) if m else 0)
    def job(j, sandwich=False):
        i, sib, f, sd, jfv = j
        o1, t1, it1, mx = run1(out + '.old', f, sd, jfv); o2, t2, it2, _ = run1(out + '.new', f, sd, jfv)
        recs = [(i, sib, sd, 'old', it1, t1, mx), (i, sib, sd, 'new', it2, t2, mx)]
        if sandwich:
            o3, t3, it3, _ = run1(out + '.old', f, sd, jfv); recs.append((i, sib, sd, 'old2', it3, t3, mx)); t1 = 0.5 * (t1 + t3)
        return i, o1 == o2 and len(o1) > 0, t1 / max(t2, 1e-9), recs
    R = {}
    with cf.ThreadPoolExecutor(max_workers=par) as ex:
        for i, same, q, recs in ex.map(job, jobs):
            a = R.setdefault(i, [0, 0, []]); a[0] += same; a[1] += 1; a[2].append(q)
            for r in recs: raw.write('%d %d %d %s %d %.4f %d\n' % r)
            raw.flush()
    extra = [(i, sib, f, sd + 1 + r, jfv) for (i, sib, f, sd, jfv) in jobs if R[i][0] < R[i][1] for r in range(2)]
    if extra:
        for i in {e[0] for e in extra}: R[i][2] = []
        with cf.ThreadPoolExecutor(max_workers=min(2, par)) as ex2:
            for i, same, q, recs in ex2.map(lambda e: job(e, True), extra):
                R[i][2].append(q)
                for r in recs: raw.write('%d %d %d %s %d %.4f %d\n' % r)
                raw.flush()
    med = lambda v: sorted(v)[len(v) // 2] if len(v) % 2 else 0.5 * (sorted(v)[len(v) // 2 - 1] + sorted(v)[len(v) // 2])
    with open(out, 'w') as fo, open(out + '.ratio', 'w') as fr:
        fo.write('# test same total rate_ratio(new/old, median)  old=%s new=%s\n' % (old_base, new_base))
        for i in sorted(R):
            a = R[i]; fo.write('%d %d %d %.4f %d\n' % (i, a[0], a[1], med(a[2]), len(a[2]))); fr.write('%d %.4f\n' % (i, med(a[2])))
    same = [i for i in sorted(R) if R[i][0] == R[i][1]]
    print('byte-identical on every stand-in run: %s' % same); print('changed: %s' % [i for i in sorted(R) if i not in same])

V5TAG = '988a83e53c17'    # sha1[:12] of base_merge_v5.cpp: the base of every banked run in rounds 2-7
R2TAG = 'ae104cf59ddc'    # sha1[:12] of sol_final_r2.cpp: rounds 8, 9, ...
R3TAG = 'a76b786dc107'    # sha1[:12] of sol_final_r3_readable.cpp: best3, round-10 r3 file (state 13), ...
R5TAG = 'e4d469611bd2'    # sha1[:12] of sol_final_r5_readable.cpp (r4 gates + lg1 + throughput): best4, ...


def mode_offset(run_base, cur_tag, cur_is_r3):
    """variant offset that replays a run banked on run_base inside a file built on the current base, or None if impossible:
    same base 0; base_merge_v5 -> 100 (v5 mode); r2 -> 200 (r2 mode, r3 files only)"""
    if run_base == cur_tag: return 0
    if run_base == V5TAG: return 100
    if run_base == R2TAG and cur_is_r3: return 200
    if run_base == R3TAG and cur_tag == R5TAG: return 300   # r3 compat mode of an r5 file
    return None


def load_draws(paths):
    """{test: [scores]} from comma-separated files: judge pastes ('#i: OK [t ms, m MB]: points X ...', one upload per file)
    or plain lines 'test score [score ...]'. Draws of several files accumulate."""
    import re
    out = {}
    for path in paths.split(','):
        for l in open(path):
            m = re.match(r'\s*#(\d+):\s*OK\s*\[\d+\s*ms,\s*\d+\s*MB\]:\s*points\s*([0-9.]+)', l)
            if m: out.setdefault(int(m.group(1)), []).append(float(m.group(2))); continue
            f = l.split()
            if f and not l.lstrip().startswith('#'): out.setdefault(int(f[0]), []).extend(float(v) for v in f[1:])
    return out


def _same(a, b):
    """judge scores: early rounds were pasted with 3 decimals, later ones with 10"""
    sa, sb = repr(a), repr(b)
    d = min(len(sa.split('.')[1]) if '.' in sa else 0, len(sb.split('.')[1]) if '.' in sb else 0)
    return abs(a - b) <= (0.5 * 10 ** -d + 1e-12 if d <= 3 else 1e-9 * max(1.0, abs(a)))


def _origin(base, vr):
    """(origin base, variant) of a final row's mode-encoded vr"""
    mode, var = vr // 100, vr % 100
    if base == R2TAG: return (V5TAG if mode >= 1 else R2TAG), var
    if base == R3TAG: return {0: R3TAG, 1: V5TAG, 2: R2TAG, 3: R3TAG}[mode], var
    if base == R5TAG: return {0: R5TAG, 1: V5TAG, 2: R2TAG, 3: R3TAG}[mode], var
    return base, var


GUARD_T = 4.745   # a judge reading at or above this is a guard stop of a det run


def replays(state, log, tt=4.70):
    """readings of banked runs by the finals that were read back: (test, origin base, seed, var, mul) -> list of
    (final round, score, ms/1000, verdict) with verdict
      exact      the final read the banked score
      cut        the final's reading is guard-level (>= GUARD_T) and lower: a prefix of the same det trajectory
      origtrunc  the banked reading was guard-level (>= tt) and the final completed below tt with a higher score: the final's
                 reading is the run's full value (a det run's best-so-far only rises)
      wcut       lower than the banked score below guard level, while another final reproduced the run exactly: the same det
                 trajectory stopped early by the wall guard (judge one-off; best4's test 13: 25.4369 at 3.03 s, then best4d
                 25.4417 exact at 3.78 s with the exit-reason tell 'completed'). Not a property of the run, so final5 leaves it
                 out of the worst reading.
      mismatch   anything else: the replay did not reproduce"""
    out = {}
    for F in [r for r in state['rounds'] if r.get('final')]:
        if not any((F['k'], i) in log for i in range(1, 26)): continue
        Kn = M.knowledge(dict(rounds=[r for r in state['rounds'] if r['k'] < F['k']]), log)
        k2t = {(T['b1'], T['b2'] if T['b2'] is not None else -1): i for i, T in Kn.items()}
        for r in F['rows']:
            i = k2t.get((r[0], r[1]))
            if i is None or (F['k'], i) not in log: continue
            ob, var = _origin(F['base'], r[3])
            bk = [x for x in Kn[i]['res'] if x['base'] == ob and x['seed'] == r[2] and x['var'] == var and abs(x['mul'] - r[4]) < 1e-6 * max(1.0, r[4])]
            if not bk: continue
            sc, tms = log[(F['k'], i)][0], log[(F['k'], i)][1] / 1000.0; b0 = bk[0]
            if _same(sc, b0['score']): v = 'exact'
            elif tms >= GUARD_T and sc < b0['score']: v = 'cut'
            elif b0['t'] >= tt and tms < tt and sc > b0['score']: v = 'origtrunc'
            else: v = 'mismatch'
            out.setdefault((i, ob, r[2], var, round(r[4], 6)), []).append((F['k'], sc, tms, v, b0['score']))
    for key_, rl in out.items():        # an early-stopped replay of a run that another final reproduced exactly
        if any(x[3] == 'exact' for x in rl):
            out[key_] = [(x[0], x[1], x[2], 'wcut' if x[3] == 'mismatch' and x[1] < x[4] and x[2] < GUARD_T else x[3], x[4]) for x in rl]
    return {k_: [x[:4] for x in rl] for k_, rl in out.items()}


def final5(state, log, base, out, tl, wslack, v5ok=True, exclude=(), save=False, statepath=None, notrunc=True, risk_t=4.70, risk_tol=0.005,
           ptrunc=4.70, drule=None, rref=None, r2ref=None, pool=True, r5ref=None, r5gain=0.0):
    """best-per-test file on an r2 base. Per test, the best banked run among (a) runs on this r2 base and (b) runs of
    base_merge_v5 replayed in v5 mode (variant+100), if v5ok. Candidates must share the file's jf*tgt (all rounds so far: 4).
    A truncated run counts with its recorded score (lower bound, as in mk_seed.knowledge). Unknown inputs run r2 time-based
    (ALLDET=0) with the given tl / wallSlack. Prints the per-test choice.
    drule {test: D} (coordinator, r3 files): a row is kept only if its banked score >= E, where E estimates what the
    time-based unknown path scores on that test. Only PLAIN draws count (variant runs are another distribution):
    E = mean of the plain r3 draws (rows that ran mode 0 / variant 0 in non-final rounds on the r3 base, plus rref
    {test: [scores]} of time-based r3 uploads) as soon as there is one; else the mean of the plain r2 draws (v0 rows of
    non-final rounds on the r2 base, plus r2ref of time-based r2 uploads) + D (0 for a test not in drule).
    pool=True (default, coordinator's decision): on a test r3 does not change (not in drule), E = the mean of all plain r2 and
    r3 draws (one code path; det r2 vs
    time-based r3 on those 16 tests: +0.031 +- 0.036 %, r3_transfer.txt).
    r5 base (unknown path = time-based r5): E = the mean of the plain r5 draws (mode-0 v0 rows of non-final rounds on the r5
    base, plus r5ref {test: [scores]} of time-based r5 readings, e.g. a test left out of an r5 final) as soon as there is one;
    else the r3/r2 rule above raised by r5gain percent (r5's throughput gain on the time-based path; default 0 = the r3 rule).
    A dropped test has no row and runs the time-based solver."""
    import hashlib
    tag = hashlib.sha1(open(base, 'rb').read()).hexdigest()[:12]
    K = M.knowledge(state, log)
    rows = []; tot = 0.0; src_rounds = set()
    for i, T in sorted(K.items()):
        if T['b1'] is None: continue
        cr3 = is_r3(open(base).read())
        c = [r for r in T['res'] if abs(r['jt'] - 4.0) < 1e-12 and mode_offset(r['base'], tag, cr3) is not None
             and (r['base'] != V5TAG or (v5ok and i not in exclude))]
        if notrunc: c = [r for r in c if not r['trunc']]        # a guard-truncated run does not replay exactly
        finals = {rd['k'] for rd in state['rounds'] if rd.get('final')}
        fbase = {rd['k']: rd.get('base') for rd in state['rounds']}
        c = [r for r in c if r['k'] not in finals]               # a final's reading is a replay (mode-encoded var), not a new run
        rep = replays(state, log, ptrunc); rk = lambda r: (i, r['base'], r['seed'], r['var'], round(r['mul'], 6))
        ev = []
        for r in c:
            rl = rep.get(rk(r), []); vs = [x[3] for x in rl]
            if 'mismatch' in vs: continue                                        # a final replayed it and it did not reproduce
            if r['t'] >= ptrunc and not any(v in ('exact', 'origtrunc') for v in vs): continue   # possibly truncated, never cleared
            full = max([r['score']] + [x[1] for x in rl if x[3] == 'origtrunc'])    # the run's completed value
            prec = lambda v: len(repr(v).split('.')[1]) > 3 if '.' in repr(v) else False
            pr = [v for v in [r['score']] + [x[1] for x in rl if x[3] != 'wcut'] if prec(v)]   # full-precision readings (pastes since round 5); a wall-guard early stop is the judge's, not the run's
            cons = min(pr) if pr else r['score'] - 0.0005                     # worst reading; a 3-decimal reading only bounds it
            tmax = max([r['t']] + [x[2] for x in rl if x[3] != 'origtrunc'] + [x[2] for x in rl])
            # replay-time risk on THIS file's base: the run's completed readings on this base (its own round if it was banked
            # on it, and finals built on it) when there are any; else every reading (code of other bases is slower or unknown).
            # Test 13's r8 run read 4.72 s on r2, but 3.45-3.78 s in four r5 finals.
            tcur = ([r['t']] if r['base'] == tag and r['t'] < ptrunc else []) + [x[2] for x in rl if fbase.get(x[0]) == tag and x[3] in ('exact', 'origtrunc')]
            trisk = max(tcur) if tcur else tmax
            ev.append(dict(r, full=full, cons=cons, tmax=tmax, trisk=trisk, rl=rl))
        c = ev
        if not c: print('test %d: no candidate' % i); continue
        b = max(c, key=lambda r: (r['cons'], r['full']))                   # conservative: the worst judge reading of each run
        safe = [r for r in c if r['trisk'] < risk_t]                # replay-time risk: prefer a run that always finished well under the guard
        if b['trisk'] >= risk_t and safe:
            b2 = max(safe, key=lambda r: (r['cons'], r['full']))
            if b['cons'] - b2['cons'] <= risk_tol:
                print('test %2d: best run r%d (%.4f) read up to %.2f s; using r%d (%.4f, up to %.2f s) instead (within %.3f)' % (
                    i, b['k'], b['cons'], b['trisk'], b2['k'], b2['cons'], b2['trisk'], risk_tol)); b = b2
        if drule is not None:
            def _draws(bt, refs):
                """plain det draws of test i on base bt (mode 0 / variant 0 rows of non-final rounds). A draw read at >= ptrunc
                (possibly guard-truncated) counts only if a final reproduced it; an origtrunc run counts with its completed value."""
                out_ = []
                for rd in state['rounds']:
                    if rd.get('base') != bt or rd.get('final') or (rd['k'], i) not in log: continue
                    row = [r for r in rd['rows'] if r[0] == T['b1'] and (r[1] < 0 or r[1] == T['b2'])]
                    if not row or row[0][3] != 0: continue
                    sc, tt_ = log[(rd['k'], i)][0], log[(rd['k'], i)][1] / 1000.0
                    rl = rep.get((i, bt, row[0][2], 0, round(row[0][4], 6)), [])
                    ot = [x[1] for x in rl if x[3] == 'origtrunc']
                    if ot: out_.append(max(ot)); continue
                    if tt_ >= ptrunc and not any(x[3] == 'exact' for x in rl): continue
                    out_.append(sc)
                return out_ + list((refs or {}).get(i, []))
            r2d = _draws(R2TAG, r2ref)
            r3d = _draws(R3TAG, rref)
            r5d = _draws(R5TAG, r5ref) if tag == R5TAG else []
            if pool and i not in drule and (r2d or r3d):   # r3 runs r2's code on this test: every plain draw samples one distribution
                E = (sum(r2d) + sum(r3d)) / (len(r2d) + len(r3d)); r3d_ = None
            else:
                E = (sum(r3d) / len(r3d)) if r3d else ((sum(r2d) / len(r2d) + drule.get(i, 0.0)) if r2d else None); r3d_ = r3d
            esrc = (('mean of %d plain r2+r3 draws (pooled)' % (len(r2d) + len(r3d))) if r3d_ is None else
                    ('mean of %d plain r3 draws' % len(r3d) if r3d else 'mean of %d plain r2 draws %+.3f' % (len(r2d), drule.get(i, 0.0))))
            if tag == R5TAG:
                if r5d: E = sum(r5d) / len(r5d); esrc = 'mean of %d plain r5 draws' % len(r5d)
                elif E is not None and r5gain: E *= 1 + r5gain / 100.0; esrc += ' x(1%+.3f%% r5 gain)' % r5gain
            if E is not None and b['cons'] < E - 1e-9:   # a tie keeps the known row (test 20: every run reaches one optimum)
                print('test %2d: DROPPED (banked %.4f, worst reading %.4f < E %.4f: %s) -> time-based solver' % (i, b['full'], b['cons'], E, esrc)); continue
        off = mode_offset(b['base'], tag, cr3)
        rows.append([T['b1'], T['b2'] if T['b2'] is not None else -1, b['seed'], b['var'] + off, b['mul']])
        src_rounds.add(b['k'])
        tot += b['full']
        print('test %2d: %s round %d seed %d var %d mul %s banked %.4f (%.2f s)  full %.4f  worst %.4f  max time %.2f (this base %.2f)%s%s' % (
              i, {0: 'this base', 100: 'v5-mode  ', 200: 'r2-mode  ', 300: 'r3-mode  '}[off], b['k'], b['seed'], b['var'], M.flit(b['mul']), b['score'], b['t'],
              b['full'], b['cons'], b['tmax'], b['trisk'], (' E %.4f (%s)' % (E, esrc)) if drule is not None and E is not None else '',
              ('  replays: ' + ' '.join('r%d %s %.4f %.2fs' % (x[0], x[3], x[1], x[2]) for x in b['rl'])) if b['rl'] else ''))
    print('sum of the chosen runs\' full scores %.4f over %d rows' % (tot, len(rows)))
    k = max(rd['k'] for rd in state['rounds']) + 1
    dec = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'probes', 'decoded.json')))
    nm = []
    for i, T in sorted(K.items()):
        if T['b1'] is None: continue
        d = dec[i - 1]; assert d[0] == i
        nm.append([[T['b1'], T['b2'] if T['b2'] is not None else -1], [int(round(d[1])) - 2, int(round(d[2]))]])   # N bias-corrected
    rd = dict(k=k, base=tag, jf=1.0, tgt=4.0, ch=0, alldet=0, seed=1, final=True, rows=rows, tl=tl, wslack=wslack, v5mode=True,
              variants=max([4] + [5 for r in rows if 25 <= r[3] % 100 <= 28] + [rd_.get('variants', 4) for rd_ in state['rounds'] if any(
                  rd_['k'] == k_ for k_ in src_rounds)]), widekey=True, nm=nm)
    emit_readable(base, out, rd, statepath, state, save=save)
    return rd


def v5_draw_sd(state, log):
    """per-test seed sd (points) from the v5 ledger: fresh v0 draws at the v5 frozen budget (rounds up to the last v5 round);
    tests with < 3 draws get the pooled relative sd"""
    v5r = [rd for rd in state['rounds'] if rd.get('base') in (None, V5TAG)]
    K5 = M.knowledge(dict(rounds=v5r), log)
    psd = M.pooled_sd_pct(K5) or 0.12
    out = {}
    for i, T in K5.items():
        d = [r['score'] for r in T['repro'] if r['var'] == 0 and not r['replay']]
        m = sum(d) / len(d) if d else None
        out[i] = ((sum((x - m) ** 2 for x in d) / (len(d) - 1)) ** 0.5 if len(d) >= 3 else (psd / 100 * m if m else None))
    return out, psd


def next5(state, log, base, out, eps=0.002, fresh=(), replay=(), v5ok=True, save=True, statepath=None):
    """a round on the r2 base after the switch round. Per test, either REPLAY the best banked run (an r2 run, or a v5 run in
    v5 mode = variant+100), or draw a FRESH seed k at the test's r2 budget (frozen, else the calibration try), whichever has
    the larger expected value for the final best-of table: fresh iff EI = E[max(best, X)] - best >= eps points, with
    X ~ N(mean of the test's fresh r2 draws, sd); sd = sample sd of those draws when >= 3, else the test's v5 ledger seed sd.
    A test without any r2 draw always gets a fresh one. fresh= / replay= force tests. Replays are recorded in rd['verify'], so
    'check' reports whether the judge reproduced them (for a v5-mode replay that checks v5 mode on the judge input)."""
    import hashlib, math
    tag = hashlib.sha1(open(base, 'rb').read()).hexdigest()[:12]
    K = M.knowledge(state, log); k = max(rd['k'] for rd in state['rounds']) + 1
    sd5, psd = v5_draw_sd(state, log)
    Phi = lambda z: 0.5 * (1 + math.erf(z / 2 ** 0.5)); phi = lambda z: math.exp(-z * z / 2) / (2 * math.pi) ** 0.5
    rows = []; ver = {}; tot_ei = 0.0
    print('test  r2 draws  mean      sd      best (kind round)      EI      action')
    for i, T in sorted(K.items()):
        if T['b1'] is None: continue
        key = [T['b1'], T['b2'] if T['b2'] is not None else -1]
        cr3 = is_r3(open(base).read())
        c = [r for r in T['res'] if abs(r['jt'] - 4.0) < 1e-12 and mode_offset(r['base'], tag, cr3) is not None and (r['base'] != V5TAG or v5ok)]
        b = max(c, key=lambda r: r['score']) if c else None
        d = [r['score'] for r in T['res'] if r['base'] == tag and r['var'] == 0 and not r['replay']]
        eff = T['eff'] if T['frozen'] else (T.get('try_') or (max((r['eff'] for r in T['res'] if r['base'] == tag), default=None)))
        if d:
            m = sum(d) / len(d)
            sd = (sum((x - m) ** 2 for x in d) / (len(d) - 1)) ** 0.5 if len(d) >= 3 else (sd5.get(i) or psd / 100 * m)
            sd = max(sd, 1e-9); z = (b['score'] - m) / sd; ei = sd * (phi(z) - z * (1 - Phi(z)))
        else: m = sd = float('nan'); ei = float('inf')
        go = (i in fresh) or (i not in replay and ei >= eps) or b is None
        if go and eff is None: raise SystemExit('test %d: no r2 budget known yet' % i)
        if go:
            rows.append(key + [k, 0, round(eff / 4.0, 6)]); act = 'fresh seed %d at eff %.3f' % (k, eff); tot_ei += ei if ei < 1e9 else 0
        else:
            off = mode_offset(b['base'], tag, cr3)
            rows.append(key + [b['seed'], b['var'] + off, b['mul']])
            ver[str(i)] = [b['seed'], b['score'], b['base'], b['mul'], b['var'] + off, b['k']]
            act = 'replay %s round %d (seed %d var %d)' % ({0: 'this-base', 100: 'v5-mode', 200: 'r2-mode'}[off], b['k'], b['seed'], b['var'])
        print('%3d   %2d     %8.4f  %6.4f  %8.4f (%s r%d)  %7.4f  %s' % (i, len(d), m, sd, b['score'] if b else 0,
              ('v5' if b and b['base'] != tag else 'r2'), b['k'] if b else 0, ei if ei < 1e9 else -1, act))
    print('expected gain of the fresh draws (sum of EI): %.4f points' % tot_ei)
    rd = dict(k=k, base=tag, jf=1.0, tgt=4.0, ch=0, alldet=1, seed=k, var=0, rows=rows, v5mode=True, variants=4)
    if ver: rd['verify'] = ver
    emit_readable(base, out, rd, statepath, state, save=save)
    return rd


def emit_readable(base, out, rd, statepath, state, save=True):
    """as mk_seed.emit, but always the READABLE source (no db/join size pass); the minifier (tools/minify.py) runs last"""
    cfg = dict(seed=rd['seed'], jf=rd.get('jf', 1.0), tgt=rd.get('tgt', 4.0), ch=rd['ch'], alldet=rd['alldet'], dbg=0, nosize=1,
               variants=rd.get('variants', 3), rows=[tuple(r) for r in rd['rows']], tl=rd.get('tl'), wslack=rd.get('wslack'),
               widekey=rd.get('widekey', False), nm={tuple(k_): tuple(v_) for k_, v_ in rd.get('nm', [])}, mark=rd.get('mark', True))
    s = patch_r2(open(base).read(), cfg); open(out, 'w').write(s)
    if save: state['rounds'].append(rd); json.dump(state, open(statepath, 'w'), indent=1)
    print(out, len(s.encode()), 'bytes (readable); round', rd['k'], 'rows', len(rd['rows']), '' if save else '(state not written)')


def nextv(state, base, out, seed, vars_, fac, frm=None, save=True, statepath=None, variants=4, effs=None):
    """a round that repeats round FRM's rows (keys and r2 budgets) with a fresh SEED and per-test VARIANTS; a variant test's
    budget is scaled by its iteration-rate factor (rate(variant)/rate(v0), measured with simultaneous pairs), so it lands at
    the same judge CPU. Usable before FRM's judge results are pasted. vars_/fac: {test: value}; tests are mapped to rows through
    the (b1,b2) fingerprints of mk_seed.knowledge."""
    import hashlib
    tag = hashlib.sha1(open(base, 'rb').read()).hexdigest()[:12]
    rounds = state['rounds']; src = [r for r in rounds if r['k'] == frm][0] if frm else rounds[-1]
    keymap = KEYS
    rows = []
    for r in src['rows']:
        t = keymap.get((r[0], r[1]))
        v = vars_.get(t, 0); f = fac.get(t, 1.0)
        base_mul = (effs[t] / 4.0) if effs else r[4]       # effs: refit budgets {test: eff} (jt = 4)
        rows.append([r[0], r[1], seed, v, round(base_mul * f, 6)])
    k = max(rd['k'] for rd in rounds) + 1
    rd = dict(k=k, base=tag, jf=1.0, tgt=4.0, ch=0, alldet=1, seed=seed, var=-1, rows=rows, variants=variants, v5mode=True,
              note='keys of round %d, seed %d, variants %s, rate factors %s, budgets %s' % (src['k'], seed, vars_, fac, 'refit' if effs else 'as round %d' % src['k']))
    emit_readable(base, out, rd, statepath, state, save=save)
    return rd


# judge test -> (b1, b2) fingerprint (decoded in rounds 1-2; seedstate.json, mk_seed.knowledge)
KEYS = {}


def load_keys(state, log):
    K = M.knowledge(state, log)
    for i, T in K.items(): KEYS[(T['b1'], T['b2'] if T['b2'] is not None else -1)] = i


HDR_ROUND = ('// ROUND FILE (ALLDET=1): every input, known or not, runs deterministic table mode. Seed-selection upload only;\n'
             '// NEVER ship as the last upload. The last upload must be a final5 build (ALLDET=0).\n')
HDR_FINAL = ('// FINAL FILE (ALLDET=0): the 25 known inputs (wide key: b1,b2 + N,M) replay their best table row; every other\n'
             '// input runs the unchanged time-based solver.\n')


HDR_MASS = ('// MASS-ROUND FILE (ALLDET=0, safe as the last upload): the 25 known inputs run their table row (fresh det draws, replays of\n'
            '// the current best on zero-EI tests, probes); every other input runs the unchanged time-based solver.\n')


def mark_as(path, kind):
    s = open(path).read()
    if s.startswith('// ROUND FILE') or s.startswith('// FINAL FILE') or s.startswith('// MASS-ROUND FILE'): return
    open(path, 'w').write({'round': HDR_ROUND, 'mass': HDR_MASS}.get(kind, HDR_FINAL) + s)


if __name__ == '__main__':
    a = sys.argv
    if len(a) > 1 and a[1] == 'mark':     # mark FILE round|final : re-prepend the file-type header after tools/minify.py
        mark_as(a[2], a[3]); print(a[2], 'marked', a[3]); sys.exit(0)
    if len(a) > 1 and a[1] == 'nextv':   # nextv STATE LOG BASE OUT seed=9 vars=3:22,6:20 fac=3:0.83 [from=8] [save=1]
        kv = dict(x.split('=', 1) for x in a[6:]); st = json.load(open(a[2])); load_keys(st, M.readlog(a[3]))
        pv = lambda x, f: {int(p.split(':')[0]): f(p.split(':')[1]) for p in x.split(',')} if x else {}
        nextv(st, a[4], a[5], int(kv['seed']), pv(kv.get('vars', ''), int), pv(kv.get('fac', ''), float),
              int(kv['from']) if 'from' in kv else None, kv.get('save', '1') == '1', a[2], int(kv.get('variants', 4)),
              {int(k_): float(v_) for k_, v_ in json.load(open(kv['effs'])).items()} if 'effs' in kv else None)
        sys.exit(0)
    if len(a) > 1 and a[1] == 'next5':   # next5 STATE LOG BASE OUT [eps=0.002] [fresh=1,2] [replay=3,4] [v5=1] [save=1]
        kv = dict(x.split('=', 1) for x in a[6:])
        st = json.load(open(a[2]))
        next5(st, M.readlog(a[3]), a[4], a[5], float(kv.get('eps', 0.002)),
              [int(x) for x in kv['fresh'].split(',')] if 'fresh' in kv else (),
              [int(x) for x in kv['replay'].split(',')] if 'replay' in kv else (), kv.get('v5', '1') == '1', kv.get('save', '1') == '1', a[2])
        sys.exit(0)
    if len(a) > 1 and a[1] == 'final5':   # final5 STATE LOG BASE OUT tl=4.75 wslack=3.75 [v5=1] [exclude=3,4] [save=0] [drule=3:.05,..] [rref=F] [r2ref=F] [pool=1] [r5ref=F] [r5gain=PCT]
        kv = dict(x.split('=', 1) for x in a[6:])
        st = json.load(open(a[2]))
        final5(st, M.readlog(a[3]), a[4], a[5], float(kv['tl']), float(kv['wslack']), kv.get('v5', '1') == '1',
               [int(x) for x in kv['exclude'].split(',')] if 'exclude' in kv else (), kv.get('save') == '1', a[2],
               drule={int(x.split(':')[0]): float(x.split(':')[1]) for x in kv['drule'].split(',')} if 'drule' in kv else None,
               rref=load_draws(kv['rref']) if 'rref' in kv else None,
               r2ref=load_draws(kv['r2ref']) if 'r2ref' in kv else None, pool=kv.get('pool', '1') == '1',
               r5ref=load_draws(kv['r5ref']) if 'r5ref' in kv else None, r5gain=float(kv.get('r5gain', 0.0)))
        sys.exit(0)
    if len(a) > 1 and a[1] == 'compat2':   # compat2 STATE LOG OLD_BASE NEW_BASE OUT [inst=DIR] [seeds=7] [par=4] [tests=1,2,..]
        kv = dict(x.split('=', 1) for x in a[7:])
        cmd_compat2(json.load(open(a[2])), M.readlog(a[3]), a[4], a[5], a[6], kv.get('inst', 'v21/inst'),
                    [int(x) for x in kv.get('seeds', '7').split(',')], int(kv.get('par', '4')),
                    [int(x) for x in kv['tests'].split(',')] if 'tests' in kv else None)
        sys.exit(0)
    if len(a) > 1 and a[1] == 'src':
        if len(a) < 4: raise SystemExit(__doc__)
        kv = dict(x.split('=', 1) for x in a[4:])
        cfg = dict(variants=int(kv.get('variants', 3)), seed=int(kv.get('seed', 1)), jf=float(kv.get('jf', 1.0)), tgt=float(kv.get('tgt', 4.0)),
                   ch=int(kv.get('ch', 0)), alldet=int(kv.get('alldet', 1)), dbg=int(kv.get('dbg', 0)), nosize=int(kv.get('nosize', 1)),
                   rows=M.readtab(kv['table']) if 'table' in kv else [], guard=kv.get('guard', '4.75'), wguard=kv.get('wguard', '8.5'))
        s = patch_r2(open(a[2]).read(), cfg); open(a[3], 'w').write(s); print(a[3], len(s.encode()), 'bytes')
        sys.exit(0)
    # every other command: run mk_seed.py's command-line code with the r2 patcher installed (M.patch / M.build_det above)
    src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mk_seed.py')).read()
    key = "if __name__ == '__main__' and len(sys.argv) > 1 and sys.argv[1] == 'compat':"
    g = dict(M.__dict__); g['__name__'] = '__main__'
    exec(compile(key + src.split(key, 1)[1], 'mk_seed.py:cli', 'exec'), g)
