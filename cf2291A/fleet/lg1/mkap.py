"""mkap.py INSTPATH... -> guides/<name>_APw.g : window/precedence-compatible max-assignment on V (input only)."""
import sys, os, numpy as np, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from ab import an_load_any
from static import hungarian_max
for path in sys.argv[1:]:
    I = an_load_any(path); n = I['n']; nm = os.path.basename(path)[:-4]
    # den: Q + 85*(n-1) as a rough G (avoids needing a run)
    V = I['S'] / (I['Q'].sum() + 85.0 * (n - 1)) - 0.002 * I['R']
    succ = collections.defaultdict(list)
    for a, b in I['edges']: succ[a].append(b)
    reach = np.zeros((n, n), bool)
    for s0 in range(n):
        st = [s0]; seen = set()
        while st:
            x = st.pop()
            for y in succ[x]:
                if y not in seen: seen.add(y); st.append(y)
        reach[s0, list(seen)] = True
    lo, hi = I['lo'], I['hi']
    comp = (lo[:, None] <= hi[None, :] - 1) & (lo[None, :] <= hi[:, None] + 1)
    Vw = V.copy(); Vw[reach.T] = -1.0; Vw[~comp] = -1.0; np.fill_diagonal(Vw, -1.0)
    asg, _, _ = hungarian_max(Vw)
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'guides', nm + '_APw.g'), 'w') as f:
        for i in range(n): f.write('%d %d 1\n' % (i, asg[i]))
    print(nm, 'ok')
