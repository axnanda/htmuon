import subprocess, collections
KERN = ('filtInsR', 'filtInsL', 'scanSwR', 'scanSwL', 'sampleAvx', 'sampleHB')
R = [(1, 59, 'helpers'), (60, 137, 'K:kernels'), (138, 205, 'K:kernels'), (206, 245, 'P:precBounds'), (246, 256, 'K:sampleHB'),
     (257, 265, 'P:parse'), (266, 277, 'P:rebuildAll'), (278, 298, 'P:score/eval'), (299, 322, 'P:beam'), (323, 432, 'P:construct'),
     (433, 460, 'P:parse'), (461, 534, 'P:setup'), (535, 550, 'P:harvest(hI/hH)'), (551, 615, 'P:setup'), (616, 627, 'P:rebuildV'),
     (628, 643, 'P:setup'), (644, 668, 'P:pickCut'), (669, 702, 'P:setup'), (703, 777, 'P:controller'), (778, 788, 'P:loopTop(rng/type)'),
     (789, 797, 'P:skipIns.setup'), (798, 859, 'P:skipIns.scalar+glue'), (860, 862, 'P:skipIns.sample'), (863, 877, 'P:skipIns.apply'),
     (879, 894, 'P:fastIns.setup'), (895, 913, 'P:fastIns.reverse'), (914, 942, 'P:fastIns.scanglue'), (943, 945, 'P:fastIns.sample'),
     (946, 973, 'P:fastIns.apply'), (975, 1057, 'P:slowIns'), (1058, 1073, 'P:c3Fexch'), (1074, 1086, 'P:swapHB.setup'),
     (1087, 1088, 'P:swapHB.scanglue'), (1089, 1092, 'P:swapHB.precfilter'), (1093, 1104, 'P:swapHB.sample+eval'),
     (1105, 1133, 'P:swapHB.slow'), (1134, 1143, 'P:swapHB.apply'), (1144, 1146, "P:metro.thr"), (1145, 1194, 'P:metro.orOpt'),
     (1195, 1227, 'P:metro.blockSwap'), (1228, 1260, 'P:metro.cycle3'), (1261, 1288, 'P:metro.swap'), (1289, 1314, 'P:metro.reverse'),
     (1315, 1316, 'P:harvest.final'), (1317, 1317, 'P:beam'), (1318, 1322, 'P:output')]
def cat(ln):
    for a, b, c in R:
        if a <= ln <= b: return c
    return '?'

def categorize(binp, files, byline=None):
    cnt = collections.Counter()
    for fn in files:
        for l in open(fn):
            if l.startswith('#'): continue
            a, c = l.split(); cnt[int(a, 16)] += int(c)
    pcs = sorted(cnt)
    out = subprocess.run(['llvm-symbolizer', '--obj=' + binp, '--inlining', '--functions=short', '--output-style=LLVM'],
                         input='\n'.join(hex(p) for p in pcs) + '\n', capture_output=True, text=True).stdout
    blocks = out.split('\n\n'); res = []
    for bl in blocks[:len(pcs)]:
        ls = [x for x in bl.split('\n') if x]
        ch = []
        for i in range(0, len(ls) - 1, 2):
            loc = ls[i + 1]; parts = loc.rsplit(':', 2)
            ch.append((ls[i], parts[0] + ':' + parts[1] if len(parts) == 3 else loc))
        res.append(ch)
    bycat = collections.Counter()
    for p, ch in zip(pcs, res):
        c = cnt[p]
        if not ch: bycat['??'] += c; continue
        names = [f.split('(')[0] for f, _ in ch]
        kern = next((k for f in names for k in KERN if f.endswith(k)), None)
        def ln(loc):
            t = loc.split(' ')[0].rsplit(':', 1)[-1]
            return int(t) if t.isdigit() and not loc.startswith('/usr/') and '.cpp' in loc else 0
        oln = ln(ch[-1][1]); iln = next((ln(l) for _, l in ch if ln(l)), 0)
        if kern: k = 'K:' + kern
        elif oln == 0: k = 'lib:' + names[0][:30]
        else: k = cat(oln)
        if oln == 1144: k = 'P:metro.thr(logtab load)'
        bycat[k] += c
        if byline is not None: byline[(k, oln, iln)] += c
    return bycat
