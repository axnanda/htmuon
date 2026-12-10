# Structure of a solution relative to the Smith order: displacement, jumps, inversions, per-term values.
import sys, numpy as np
from inst import *
I = read_instance(sys.argv[1]); perm = read_perm(sys.argv[2]); n = I.n
G, E, cost, F, pts = evaluate(I, perm)
sm = smith_order(I); rank = np.zeros(n, dtype=int); rank[sm] = np.arange(n)
_, _, csm, _, _ = evaluate(I, sm)
r = rank[perm]                      # rank sequence along the solution
disp = np.abs(r - np.arange(n))
jump = np.abs(np.diff(r))
inv = 0
# inversions count (O(n^2) fine)
for k in range(n):
    inv += int((r[:k] > r[k]).sum())
vlin = I.S / (I.Qsum + G) - 0.002 * I.R
print(f"n={n} pts={pts:.4f} F={F:.5f} G={G:.1f} (avgS {G/(n-1):.2f}) E={E:.2f} (avgR {E/(n-1):.3f}) cost/B={cost/I.B:.5f} smith/B={csm/I.B:.5f} excess/B={(cost-csm)/I.B:.5f}")
print(f"   lnQG={np.log(I.Qsum+G):.5f} riskterm={0.002*E:.5f}  disp mean={disp.mean():.1f} med={np.median(disp):.0f} p90={np.percentile(disp,90):.0f} max={disp.max()}  jump mean={jump.mean():.1f} med={np.median(jump):.0f} p90={np.percentile(jump,90):.0f} max={jump.max()}  inv={inv} ({inv/(n*(n-1)/2)*100:.1f}%)")
w = (I.hi - I.lo + 1)
print(f"   windows: median width={np.median(w):.0f} min={w.min()} frac<=5: {(w<=5).mean():.2f}  M={I.m}  B={I.B:.3e}")
