"""v5 mid-gate knob table: knobs5 with the defaults v5 uses when midF is on (A0 0.07, PHB 82, PHS 18, GEND 0.06)."""
from knobs5 import KNOBS5, value
MIDDEF = {'A0': (0.07, 'mul', 1.5), 'PHB': (82, 'addi', 4), 'PHS': (18, 'addi', 3), 'GEND': (0.06, 'mul', 1.3)}
KNOBS5M = [(k[0], k[1], MIDDEF[k[0]][0], MIDDEF[k[0]][1], MIDDEF[k[0]][2], k[5]) if k[0] in MIDDEF else k for k in KNOBS5]
def env_for5m(xv):
    from knobs import env_for
    env = {}
    for k in KNOBS5M:
        x = xv.get(k[0], 0)
        if not x: continue
        if k[3] in ('tour', 'trymid'):
            env.update(env_for({k[0]: x})); continue
        v = value(k, x)
        env[k[1]] = f'{v:.6g}' if isinstance(v, float) else str(v)
    return env
