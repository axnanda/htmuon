#!/usr/bin/env python3
# genconf.py OUT.jsonl TAGPREFIX BIN_B [TL] [solver seeds] : closed-loop confirmation, A = sol_merge v3 (compact), B = BIN_B,
# fresh instance seeds 21-24 (never used for screening or selection), 16 loose+mid v2.1 tests
import sys, json
H = '/home/user/htmuon/cf2291A'; S = '/tmp/claude-0/s/985769807510/scratchpad/deliv'
T = ['01','02','06','10','11','13','14','15','19','23','03','04','08','16','17','21']
out, tag, binB = sys.argv[1], sys.argv[2], sys.argv[3]
tl = float(sys.argv[4]) if len(sys.argv) > 4 else 7.0
seeds = [int(x) for x in (sys.argv[5] if len(sys.argv) > 5 else '501 502').split()]
with open(out, 'a') as f:
    for sd in seeds:
        for s in (21, 22, 23, 24):
            for t in T:
                f.write(json.dumps({'tag': tag, 'file': f'{H}/proxy21/inst/p{t}_s{s}.txt', 'seed': sd, 'tl': tl, 'envA': {}, 'envB': {},
                                    'binA': f'{S}/v3', 'binB': binB}) + '\n')
