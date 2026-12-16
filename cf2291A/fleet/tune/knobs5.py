"""Knob table for tuning on sol_merge v5: the g4 table (knobs.py) plus v5's own constants.
GBS = sparse-class bonus * base (v5 0.45), LAM0 = loo cost-weight multiplier (1.5; level moves LAM0-1 multiplicatively),
LAMP = end of the loo high phase (0.4), THB = gap60 thermal-set bonus * base (0.2)."""
from knobs import KNOBS as K0, value as value0
KNOBS5 = K0 + [
 ('GBS',  'GBS',  0.45, 'mul', 1.2,  'bonus5'),
 ('LAM0', 'LAM0', 1.5,  'opm', 1.5,  'loo'),
 ('LAMP', 'LAMP', 0.4,  'add', 0.08, 'loo'),
 ('THB',  'THB',  0.2,  'mul', 1.4,  'gap60'),
]
NAMES5 = [k[0] for k in KNOBS5]
def value(k, x):
    if k[3] == 'opm': return 1 + (k[2] - 1) * k[4] ** x
    return value0(k, x)
def env_for5(xv):
    from knobs import env_for
    env = env_for({k: v for k, v in xv.items() if k in [kk[0] for kk in K0]})
    for k in KNOBS5[len(K0):]:
        x = xv.get(k[0], 0)
        if x: env[k[1]] = f'{value(k, x):.6g}'
    return env
