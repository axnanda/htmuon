"""Runs train.py, or with --test evaluate.py, for a list of arms and seeds, a few processes at a time.

Runs start in the order of SPEC.md 10.3: all seeds of the cheap arms, then the Priority-1 latent arms seed
by seed, then the Priority-2 arms in table order. A run whose result file exists is skipped, so the sweep
can be stopped and started again at any point. Options it does not know are passed on to train.py; a
changed configuration needs its own --out directory, because an existing result is never recomputed.

    python sweep.py --out results/main --arms direct cot_hard loop_node
    python sweep.py --out results/main --arms stepjepa --seeds 0
    python sweep.py --out results/main                      # everything that is still missing
    python sweep.py --out results/main --test               # test evaluation of the finished runs
"""
import argparse
import os
import signal
import subprocess
import sys
import time

from model import ARMS

CHEAP = ('direct', 'cot_hard', 'loop_node')
LATENT = ('stepjepa', 'lat_dec')
PRIORITY_2 = ('direct_x2', 'stepjepa_nodec', 'stepjepa_nosig', 'lat_ans')


def run_order(arms, seeds):
    order = ([(arm, seed) for arm in CHEAP for seed in seeds]
             + [(arm, seed) for seed in seeds for arm in LATENT]
             + [(arm, seed) for arm in PRIORITY_2 for seed in seeds])
    return [(arm, seed) for arm, seed in order if arm in arms]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--out', default='results/main')
    parser.add_argument('--arms', nargs='+', default=ARMS, choices=ARMS)
    parser.add_argument('--seeds', nargs='+', type=int, default=[0, 1, 2])
    parser.add_argument('--jobs', type=int, default=2)
    parser.add_argument('--test', action='store_true', help='run evaluate.py on the test sets instead of training')
    args, passed_on = parser.parse_known_args()

    here = os.path.dirname(os.path.abspath(__file__))
    script, suffix = ('evaluate.py', '_test.json') if args.test else ('train.py', '.json')
    env = {**os.environ, 'OMP_NUM_THREADS': '1', 'MKL_NUM_THREADS': '1'}
    os.makedirs(args.out, exist_ok=True)
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))       # so that the finally clause stops the children

    running = []
    try:
        for arm, seed in run_order(args.arms, args.seeds):
            stem = os.path.join(args.out, f'{arm}_s{seed}')
            if os.path.exists(stem + suffix) or (args.test and not os.path.exists(stem + '.pt')):
                continue
            while len(running) >= args.jobs:
                time.sleep(2)
                running = [p for p in running if p.poll() is None]
            command = [sys.executable, os.path.join(here, script), '--arm', arm, '--seed', str(seed),
                       '--out', args.out, *passed_on]
            with open(stem + ('_test.log' if args.test else '.log'), 'a') as log:
                running.append(subprocess.Popen(command, stdout=log, stderr=subprocess.STDOUT, env=env))
            print(f'started {script} {arm} seed {seed}', flush=True)
        for p in running:
            p.wait()
    finally:
        for p in running:
            if p.poll() is None:
                p.terminate()


if __name__ == '__main__':
    main()
