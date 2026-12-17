"""Shared helper for step patches: exact-anchor replacement with occurrence count checks."""
import sys
def load():
    return open(sys.argv[1]).read()
def save(src):
    open(sys.argv[2], 'w').write(src)
def rep(src, old, new, count=1):
    n = src.count(old)
    if n != count:
        sys.exit(f'{sys.argv[0]}: anchor found {n} times, expected {count}: {old[:80]!r}')
    return src.replace(old, new)
