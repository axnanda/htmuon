#!/usr/bin/env python3
# rebuild.py : re-emit every r2/r3-era state round from seedstate.json (save=0) and compare with the committed readable files.
import sys, os, json, copy
sys.path.insert(0, '/home/user/htmuon/cf2291A/seedlog'); os.environ['PYTHONDONTWRITEBYTECODE'] = '1'
import mk_seed_r2 as R
C = '/home/user/htmuon/cf2291A'; O = '/tmp/claude-0/s/426902832024/scratchpad/rebuild'
st = json.load(open(C + '/seedlog/seedstate.json'))
base = {'ae104cf59ddc': C + '/sol_final_r2.cpp', 'a76b786dc107': C + '/sol_final_r3_readable.cpp', 'e4d469611bd2': C + '/sol_final_r5_readable.cpp'}
files = {8: 'sol_seed_r2a_readable.cpp', 9: 'sol_seed_r2b_readable.cpp', 10: 'sol_seed_best2_readable.cpp', 11: 'sol_seed_r2c_readable.cpp', 13: 'sol_seed_r3a_readable.cpp', 14: 'sol_seed_best3_readable.cpp', 15: 'sol_seed_r3b_readable.cpp', 16: 'sol_seed_best4_readable.cpp', 18: 'sol_seed_r5a_readable.cpp', 20: 'sol_seed_best5_readable.cpp', 21: 'sol_seed_best5a_readable.cpp', 22: 'sol_seed_best6_readable.cpp', 23: 'sol_seed_r5b_readable.cpp', 24: 'sol_seed_best7_readable.cpp', 25: 'sol_seed_r5c_readable.cpp', 26: 'sol_seed_m01_readable.cpp', 27: 'sol_seed_m02_readable.cpp', 28: 'sol_seed_m03_readable.cpp', 29: 'sol_seed_m04_readable.cpp', 30: 'sol_seed_m05_readable.cpp', 31: 'sol_seed_m06_readable.cpp', 32: 'sol_seed_m07_readable.cpp', 33: 'sol_seed_m08_readable.cpp', 34: 'sol_seed_m09_readable.cpp', 35: 'sol_seed_m10_readable.cpp', 36: 'sol_seed_m11_readable.cpp', 37: 'sol_seed_m12_readable.cpp'}
for rd in st['rounds']:
    if rd['k'] not in files: continue
    out = O + '/' + files[rd['k']]
    R.emit_readable(base[rd['base']], out, copy.deepcopy(rd), None, copy.deepcopy(st), save=False)
    print('round %d (%s): identical to committed %s: %s' % (rd['k'], 'final' if rd['alldet'] == 0 else 'round', files[rd['k']], open(out).read() == open(C + '/' + files[rd['k']]).read()))
