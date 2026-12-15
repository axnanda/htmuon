"""Knob table for the screening design: name -> (env var, default, kind, step, group).
kinds: mul  value = default * step**x          (int rounding if default is int and kind has 'i')
       add  value = default + step*x
       om   value = 1 - (1-default) * step**x   (decays)
       tour / trymid : special ladders (see env_for)
Levels x in {-2,-1,0,1,2} ("two levels each side").
"""
KNOBS = [
 # controller (acceptance-rate targets, gain, bounds, window, final quench, initial T)
 ('A0',     'A0',     0.03,  'mul', 1.5,  'ctrl'),   # target acceptance at start
 ('A1',     'A1',     0.004, 'mul', 1.5,  'ctrl'),   # target acceptance at end
 ('AG',     'AG',     0.1,   'mul', 1.6,  'ctrl'),   # controller gain
 ('ASTEP',  'ASTEP',  0.1,   'mul', 1.6,  'ctrl'),   # clip of one controller step
 ('AWINF',  'AWINF',  1.0,   'mul', 1.6,  'ctrl'),   # controller window x class default (3072 / 12288)
 ('AHI',    'AHI',    2.0,   'mul', 1.6,  'ctrl'),   # upper T bound factor at start
 ('AHI1',   'AHI1',   16.0,  'mul', 1.6,  'ctrl'),   # upper T bound factor at end
 ('ALO',    'ALO',    0.1,   'mul', 1.6,  'ctrl'),   # lower T bound factor at start
 ('ALO1',   'ALO1',   0.5,   'mul', 1.6,  'ctrl'),   # lower T bound factor at end
 ('AQF',    'AQF',    0.03,  'mul', 1.6,  'ctrl'),   # final quench fraction
 ('AQM',    'AQM',    0.2,   'mul', 1.6,  'ctrl'),   # quench temperature multiplier
 ('ADAT0',  'ADAT0',  1.0,   'mul', 1.6,  'ctrl'),   # initial T multiplier
 ('T1M',    'T1M',    1.0,   'mul', 1.6,  'ctrl'),   # end-T scale (moves the bounds' end points)
 ('BASEM',  'BASEM',  1.0,   'mul', 1.25, 'base'),   # base itself (initial T, bounds, bonus size)
 ('SDK',    'SDK',    0.75,  'mul', 1.25, 'base'),   # spread = max(MAD, SDK*std)
 ('GFLOOR', 'GFLOOR', 0.5,   'mul', 1.25, 'base'),   # floor of Q+G in base
 # budget multiplier / relaxed wall
 ('MUR',    'MUR',    0.002, 'mul', 1.6,  'budget'),
 ('ZLO',    'ZLO',    3.0,   'mul', 1.4,  'budget'),
 ('ZHI',    'ZHI',    10.0,  'mul', 1.4,  'budget'),
 ('WALL',   'WALL',   50.0,  'mul', 1.6,  'budget'),
 ('WALLCAP','WALLCAP',0.05,  'mul', 1.6,  'budget'),
 # misc
 ('CUT',    'CUT',    14.0,  'mul', 1.25, 'misc'),   # heat-bath candidate cutoff -CUT*T
 ('REBTH',  'REBTH',  0.02,  'mul', 1.6,  'misc'),   # rebuild threshold of the linearized matrix
 # segment length distribution
 ('LENMAX', 'LENMAX', 30,    'muli',1.3,  'seglen'),
 ('PLQ',    'PLQ',    128,   'muli',1.25, 'seglen'), # long-segment share /512 before adaptation
 ('RHOREF', 'RHOREF', 0.28,  'mul', 1.25, 'seglen'),
 ('RHOPOW', 'RHOPOW', 4.0,   'mul', 1.3,  'seglen'),
 ('PLMIN',  'PLMIN',  0.04,  'mul', 1.6,  'seglen'),
 ('LSDECAY','LSDECAY',0.8,   'om',  1.5,  'seglen'),
 # persistence bonus
 ('GSAMP',  'GSAMP',  200,   'muli',1.4,  'bonus'),  # presence samples per run
 ('GDEC',   'GDEC',   0.9,   'om',  1.4,  'bonus'),  # presence decay (increment = 1-GDEC)
 ('GREP',   'GREP',   0.15,  'mul', 1.3,  'bonus'),  # candidate replacement threshold
 ('GINIT',  'GINIT',  0.1,   'mul', 1.4,  'bonus'),  # presence of a new candidate
 ('GTHR',   'GTHR',   0.4,   'add', 0.06, 'bonus'),  # presence threshold
 ('GCAP',   'GCAP',   0.3,   'mul', 1.2,  'bonus'),  # bonus cap * base
 ('GSTART', 'GSTART', 0.10,  'add', 0.035,'bonus'),  # schedule start
 ('GREF',   'GREF',   0.05,  'mul', 1.4,  'bonus'),  # refresh step
 ('GEND',   'GEND',   0.13,  'mul', 1.25, 'bonus'),  # removal at 1-GEND
 # move mix
 ('PHB',    'PHB',    70,    'addi',5,    'mix'),    # heat-bath segment insertion share
 ('PHS',    'PHS',    12,    'addi',4,    'mix'),    # heat-bath swap share
 ('PNB',    'PNB',    25,    'addi',6,    'mix'),    # plain: neighbour-list moves
 ('PSW',    'PSW',    15,    'addi',5,    'mix'),    # plain: swaps
 ('PRV',    'PRV',    10,    'addi',4,    'mix'),    # plain: reversals
 ('PCY',    'PCY',    20,    'addi',6,    'mix'),    # plain: 3-cycles
 ('PLONG',  'PLONG',  15,    'addi',5,    'mix'),    # plain: long-distance share
 ('DS',     'DS',     12,    'muli',1.3,  'mix'),    # plain: short distance
 ('KN',     'KN',     8,     'muli',1.3,  'mix'),    # neighbour list size
 ('REVMAX', 'REVMAX', 8,     'muli',1.3,  'mix'),    # max reversed insertion length
 ('SKIPF',  'SKIPF',  1.0,   'mul', 1.4,  'mix'),    # skip-insertion share x class default (26/128)
 # tournament: -2 off, -1 half, 0 k=2 always, +1 k=3, +2 k=4
 ('TOUR',   None,     0,     'tour',None, 'tour'),
 # pickCut (default on only for the mixed/open classes)
 ('TRYF',   'TRYF',   1.0,   'mul', 1.4,  'cut'),
 ('TRYMAXF','TRYMAXF',1.0,   'mul', 1.4,  'cut'),
 ('TFREQF', 'TFREQF', 1.0,   'mul', 1.2,  'cut'),
 ('EDGEF',  'EDGEF',  1.0,   'mul', 1.25, 'cut'),
 ('TRYMID', None,     0,     'trymid',None,'cut'),   # x<=0: off; +1: 4 tries; +2: 9 tries on the constrained class
]
NAMES = [k[0] for k in KNOBS]

def value(k, x):
    name, var, d, kind, st, g = k
    if kind in ('mul', 'muli'):
        v = d * st ** x
        return int(round(v)) if kind == 'muli' else v
    if kind in ('add', 'addi'):
        v = d + st * x
        return int(round(v)) if kind == 'addi' else v
    if kind == 'om':
        return 1 - (1 - d) * st ** x
    raise ValueError(kind)

def env_for(xv):
    """xv: dict name->level (float ok for refinement). Returns env dict (only non-default knobs)."""
    env = {}
    for k in KNOBS:
        x = xv.get(k[0], 0)
        if x == 0: continue
        kind = k[3]
        if kind == 'tour':
            xi = int(round(x))
            if xi <= -2: env['TOURP'] = 0
            elif xi == -1: env['TOURP'] = 64
            elif xi >= 1: env['TOURK'] = 2 + xi
            continue
        if kind == 'trymid':
            xi = int(round(x))
            if xi >= 1: env['TRYMID'] = 4 if xi == 1 else 9
            continue
        v = value(k, x)
        env[k[1]] = (f'{v:.6g}' if isinstance(v, float) else str(v))
    return env
