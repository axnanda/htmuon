#!/usr/bin/env python3
# genjobs.py OUT.jsonl TL "iseeds" "solverseedbase" CONFIG... ; CONFIG = tag|KEY=VAL;KEY=VAL (B env; A = baseline)
# TREPLAY of the per-file baseline dump at the same TL goes to both arms unless the config has NOREPLAY=1 (then neither)
# or REPLAYB=1 (replay in B only: validation of the replay itself).
import sys, json
H = '/home/user/htmuon/cf2291A'; TD = '/tmp/claude-0/s/985769807510/scratchpad/td'
TESTS = ['01', '02', '06', '10', '11', '13', '14', '15', '19', '23', '03', '04', '08', '16', '17', '21']
out, tl, iseeds, sbase = sys.argv[1], float(sys.argv[2]), sys.argv[3].split(), int(sys.argv[4])
tdir = f"{TD}/{'88' if tl > 6 else '46'}"
with open(out, 'w') as f:
    for cfg in sys.argv[5:]:
        tag, _, kv = cfg.partition('|'); envB = dict(x.split('=', 1) for x in kv.split(';') if x)
        rep = envB.pop('NOREPLAY', '0') != '1'; repB = envB.pop('REPLAYB', '0') == '1'
        for s in iseeds:
            for t in TESTS:
                b = f'p{t}_s{s}'; envA = {}; eB = dict(envB)
                if rep and not repB: envA['TREPLAY'] = f'{tdir}/{b}.td'; eB['TREPLAY'] = f'{tdir}/{b}.td'
                if repB: eB['TREPLAY'] = f'{tdir}/{b}.td'
                f.write(json.dumps({'tag': tag, 'file': f'{H}/proxy21/inst/{b}.txt', 'seed': sbase + int(s), 'tl': tl, 'envA': envA, 'envB': eB}) + '\n')
