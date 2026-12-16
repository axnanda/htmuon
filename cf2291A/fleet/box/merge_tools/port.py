#!/usr/bin/env python3
"""port.py BASE_G4 FEATURE TARGET OUT
Port a feature written against sol_g4 (BASE_G4 -> FEATURE) onto another file TARGET that still contains the
touched g4 lines. Each changed region of the line diff becomes one string replacement: the old lines, extended
with unchanged context lines until the old text occurs exactly once in TARGET, are replaced by the new lines
(with the same context). Every replacement is asserted to match exactly once, so a failed port stops loudly."""
import sys, difflib
g4, ft, tg, out = sys.argv[1:5]
A = open(g4).read().split('\n'); Bf = open(ft).read().split('\n'); T = open(tg).read()
ops = [o for o in difflib.SequenceMatcher(None, A, Bf, autojunk=False).get_opcodes() if o[0] != 'equal']
reps = []
for tag, i1, i2, j1, j2 in ops:
    found = False
    for ctx in range(0, 6):
        # context on both sides, then before-only, then after-only (another feature may have changed one side)
        for cb, ca in ((ctx, ctx), (ctx, 0), (0, ctx)):
            lo, hi = max(0, i1 - cb), min(len(A), i2 + ca)
            if lo == i1 and hi == i2 and i1 == i2: continue      # pure insertion needs some context
            old = '\n'.join(A[lo:hi])
            if old and T.count(old) == 1: found = True; break
        if found: break
    if not found:
        sys.exit(f"cannot anchor hunk at g4 lines {i1+1}-{i2}: {A[i1:i2][:2]}")
    new = '\n'.join(A[lo:i1] + Bf[j1:j2] + A[i2:hi])
    reps.append((old, new, i1))
for old, new, i1 in reps:
    assert T.count(old) == 1, (i1, old[:120], T.count(old))
    T = T.replace(old, new)
open(out, 'w').write(T)
print(f"ported {len(reps)} hunks from {ft} onto {tg} -> {out}")
