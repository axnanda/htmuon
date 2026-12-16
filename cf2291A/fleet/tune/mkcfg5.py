#!/usr/bin/env python3
"""center (knobs5 levels, per class) -> pair.py config for v5knob2: mkcfg5.py CENTER.json OUT.json"""
import sys, json, os
from knobs5 import env_for5
H = os.path.dirname(os.path.abspath(__file__))
c = json.load(open(sys.argv[1]))
json.dump({'bin': H + '/v5knob2', 'envc': {k: env_for5(v) for k, v in c.items()}}, open(sys.argv[2], 'w'), indent=1)
print(json.load(open(sys.argv[2])))
