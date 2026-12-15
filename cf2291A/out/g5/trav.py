import sys,glob,re,collections
# trav.py TAGA TAGB fileglob
A,B,g=sys.argv[1:4]
def load(tag):
    d=collections.defaultdict(lambda:collections.defaultdict(list))
    for f in glob.glob(f'tr/{tag}_{g}_*.log'):
        for l in open(f):
            if l.startswith('el='):
                kv=dict(x.split('=') for x in l.split())
                for k,v in kv.items(): d[kv['el']][k].append(float(v))
            m=re.match(r'iters=(\d+).*best=([\d.]+)',l)
            if m: d['1.00']['best'].append(float(m.group(2)));d['1.00']['iters'].append(float(m.group(1)))
    return d
a,b=load(A),load(B)
mean=lambda l:sum(l)/len(l) if l else float('nan')
print('el    | T/base  acc   cur-best*1e3  G      E     slack  nz | same for B | dbest*1e3 dcur*1e3')
for el in sorted(a):
    def row(d):
        r=d[el]
        if 'cur' not in r: return 'final best %.5f iters %.2fM n=%d'%(mean(r['best']),mean(r['iters'])/1e6,len(r['best']))
        return '%.3f %.4f %6.2f %8.0f %6.2f %.4f %5.1f'%(mean(r['T/base']),mean(r['accRate']),1e3*(mean(r['cur'])-mean(r['best'])),mean(r['G']),mean(r['E']),mean(r['slack']),mean(r['nz']))
    extra='%+.2f'%(1e3*(mean(b[el]['best'])-mean(a[el]['best'])))
    if 'cur' in a[el]: extra+=' %+.2f'%(1e3*(mean(b[el]['cur'])-mean(a[el]['cur'])))
    print(el,'|',row(a),'|',row(b),'|',extra)
