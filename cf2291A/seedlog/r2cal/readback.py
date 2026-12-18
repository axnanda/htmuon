#!/usr/bin/env python3
"""readback.py FINAL_K [paste=FILE] [ref=FILE] : judge readback of a final file (state round FINAL_K, ALLDET=0).

Each row of a final replays a banked run: (seed, variant, mul) on its origin base, selected by the row's mode
(vr // 100: r2 finals 1 = v5; r3 finals 1 = v5, 2 = r2, 0 = r3; r5 finals 0 = r5, 1 = v5, 2 = r2, 3 = r3). Per test this prints the banked run, the readback and a verdict:
  EXACT        readback score equals the banked score (to 3 decimals when the banked reading has only 3), or an earlier final's
               reading of the same run (e.g. a completed replay of a guard-truncated original): the wide key hit
               and the det replay reproduced on the judge
  KEY MISS?    different score at a guard-level time (>= 4.70 s) while the banked run took < 4.60 s: the file most likely ran
               the time-based solver (no table hit)
  DIFFERENT    different score at a det-like time: the key hit but the replay did not reproduce (or the banked run was
               itself guard-truncated, see the T flag)
The T flag marks a banked run read at >= 4.70 s (possibly guard-truncated: round 1 has guard-level readings of 4718/4734 ms).
paste=FILE reads the judge paste directly ('#i: OK [t ms, m MB]: points p ...'); otherwise the log's round FINAL_K is used.
ref=FILE (optional) is the paste of a plain time-based base upload (e.g. sol_final_r3.cpp): shown next to each row as one draw
of what the unknown path would score on that test.
"""
import sys, os, re, json
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed as M
SL = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
V5TAG, R2TAG, R3TAG, R5TAG = '988a83e53c17', 'ae104cf59ddc', 'a76b786dc107', 'e4d469611bd2'
TT = 4.70


def parse_paste(path):
    out = {}
    for l in open(path):
        m = re.match(r'\s*#(\d+):\s*OK\s*\[(\d+)\s*ms,\s*(\d+)\s*MB\]:\s*points\s*([0-9.]+)', l)
        if m: out[int(m.group(1))] = (float(m.group(4)), int(m.group(2)) / 1000.0, int(m.group(3)))
    return out


def origin(base, vr):
    mode, var = vr // 100, vr % 100
    if base == R2TAG: return (V5TAG if mode >= 1 else R2TAG), var
    if base == R3TAG: return {0: R3TAG, 1: V5TAG, 2: R2TAG, 3: R3TAG}[mode], var
    if base == R5TAG: return {0: R5TAG, 1: V5TAG, 2: R2TAG, 3: R3TAG}[mode], var
    return base, var


def same(a, b):
    """judge scores: early rounds were pasted with 3 decimals"""
    sa, sb = repr(a), repr(b)
    d = min(len(sa.split('.')[1]) if '.' in sa else 0, len(sb.split('.')[1]) if '.' in sb else 0)
    return abs(a - b) <= (0.5 * 10 ** -d + 1e-12 if d <= 3 else 1e-9 * max(1.0, abs(a)))


def main():
    K = int(sys.argv[1]); kv = dict(x.split('=', 1) for x in sys.argv[2:])
    st = json.load(open(os.path.join(SL, 'seedstate.json'))); log = M.readlog(os.path.join(SL, 'seedlog.tsv'))
    rd = [r for r in st['rounds'] if r['k'] == K][0]; base = rd['base']
    rb = parse_paste(kv['paste']) if 'paste' in kv else {i: (log[(K, i)][0], log[(K, i)][1] / 1000.0, log[(K, i)][2]) for i in range(1, 26) if (K, i) in log}
    ref = parse_paste(kv['ref']) if 'ref' in kv else {}
    Kn = M.knowledge(dict(rounds=[r for r in st['rounds'] if r['k'] < K]), log)
    key2test = {(T['b1'], T['b2']): i for i, T in Kn.items()}
    n = dict(EXACT=0, MISS=0, DIFF=0, NA=0); rows = []
    print('test  row(seed/vr/mul)       origin  banked: round score time      readback: score time     verdict%s' % ('      ref (time-based)' if ref else ''))
    for r in rd['rows']:
        i = key2test.get((r[0], r[1])); ob, var = origin(base, r[3])
        runs = [x for x in Kn[i]['res'] if x['base'] == ob and x['seed'] == r[2] and x['var'] == var and abs(x['mul'] - r[4]) < 1e-6 * max(1.0, r[4])] if i else []
        bk = runs[0] if runs else None
        flag = 'T' if bk and bk['t'] >= TT else ' '
        if i not in rb or bk is None: v = 'n/a'; n['NA'] += 1
        else:
            s, t, _ = rb[i]
            prior = [log[(F_['k'], i)][0] for F_ in st['rounds'] if F_.get('final') and F_['k'] < K and (F_['k'], i) in log
                     and any(rr[0] == r[0] and rr[1] == r[1] and rr[2] == r[2] and origin(F_['base'], rr[3]) == (ob, var) and abs(rr[4] - r[4]) < 1e-6 for rr in F_['rows'])]
            if same(s, bk['score']): v = 'EXACT'; n['EXACT'] += 1
            elif any(same(s, x) for x in prior): v = 'EXACT (= an earlier final)'; n['EXACT'] += 1
            elif t >= TT and bk['t'] < 4.60: v = 'KEY MISS?'; n['MISS'] += 1
            else: v = 'DIFFERENT (%+.4f)' % (s - bk['score']); n['DIFF'] += 1
        name = {V5TAG: 'v5', R2TAG: 'r2', R3TAG: 'r3', R5TAG: 'r5'}.get(ob, ob[:6])
        print('%3d   %3d/%3d/%-9s  %-4s    r%-2s %10.4f %5.2f%s     %s     %-20s%s' % (
            i or 0, r[2], r[3], ('%.6g' % r[4]), name, bk['k'] if bk else '-', bk['score'] if bk else 0, bk['t'] if bk else 0, flag,
            ('%10.4f %5.2f' % (rb[i][0], rb[i][1])) if i in rb else '        -      ', v,
            ('  %10.4f %5.2f (%+.3f vs banked)' % (ref[i][0], ref[i][1], ref[i][0] - bk['score'])) if (ref and i in ref and bk) else ''))
        rows.append(dict(test=i, verdict=v, banked=bk['score'] if bk else None, banked_t=bk['t'] if bk else None, k=bk['k'] if bk else None,
                         readback=rb.get(i, (None,))[0], ref=ref.get(i, (None,))[0]))
    print('exact %d, key miss? %d, different %d, n/a %d' % (n['EXACT'], n['MISS'], n['DIFF'], n['NA']))
    if 'json' in kv: json.dump(rows, open(kv['json'], 'w'), indent=1)


if __name__ == '__main__':
    main()
