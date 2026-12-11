"""Review diagnostic, not a unit test: does a trained latent arm use the lookahead of the row cache?

The cached values of a row at layer l hold an l-hop lookahead along fk (test_leaks_dependencies.py), so
at step 1 the start row exposes whether a stop row lies 1, 2 or 3 hops ahead, and the content of those
rows. Every training query has depth <= 4, so a model can read the whole halting target of a training
query at step 1 and count down, instead of looking stop(r_t) up at every hop. Three measurements:

1. Closed-loop halting step by true depth. A counting model is exact up to depth 4 and halts at step 4 on
   every deeper walk.
2. Transplant. A is a depth-4 database, B the same database with stop(r_2) set to 1, which makes the walk
   from r_0 stop at depth 2. Step 1 runs on one of them and step 2 on the other. A model that looks the
   stop flag up follows the rows of step 2; a model that counts follows the database its latent came from.
3. How far the step-1 latent moves when val or stop of r_1, ..., r_5 of a depth-6 walk is changed. A latent
   that holds the state of r_1 and nothing else moves for r_1 only.

    OMP_NUM_THREADS=1 python3 tests/review_model-leaks/probe_lookahead_use.py <checkpoint.pt> [n_rows n_sig]

Data come from a private seed stream (77): not the train, dev or test stream.
"""
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[2]))

import numpy as np
import torch

import relchain as rc
from evaluate import first_true
from model import LATENT_ARMS, RelModel

STREAM = 77


def load(path):
    checkpoint = torch.load(path)
    cfg = checkpoint['config']
    assert cfg['arm'] in LATENT_ARMS
    model = RelModel(cfg['arm'], **{name: cfg[name] for name in ('d', 'layers', 'heads', 'mlp_ratio', 'K', 'M')})
    model.load_state_dict(checkpoint['model'])
    return model, cfg


def steps(model, rows, z, n):
    """n closed-loop predictor steps from the latents z on the database rows: (latents, halting logits)."""
    cache, db = model.encode_rows(*rows), torch.arange(len(z))
    latents, logits = [], []
    for _ in range(n):
        z, logit = model.predict(cache, db, z)
        latents.append(z)
        logits.append(logit)
    return torch.stack(latents, 1), torch.stack(logits, 1)


def halting_steps(model, size):
    print('1. closed-loop halting step by true depth (T_max 16)')
    for k in (1, 2, 3, 4, 5, 6, 8, 12):
        if k >= size.get('n_rows', rc.N_ROWS):
            continue
        b = rc.sample(np.random.default_rng([STREAM, k]), np.full(500, k), **size)
        halt = first_true(steps(model, (b.sig, b.val, b.stop, b.fk), model.encode_steps(b.states[:, 0]), 16)[1] > 0)
        counts = torch.bincount(halt, minlength=17)[1:]
        print(f'   k = {k:2d}: exact {100 * (halt == k).double().mean():5.1f}%   halts at step 1..8: {counts[:8].tolist()}, later: {int(counts[8:].sum())}')


def transplant(model, size):
    a = rc.sample(np.random.default_rng([STREAM, 100]), np.full(1000, 4), **size)
    stop_b = a.stop.clone()
    stop_b[torch.arange(len(a)), a.chain[:, 2]] = 1
    rows = {'A': (a.sig, a.val, a.stop, a.fk), 'B': (a.sig, a.val, stop_b, a.fk)}
    z0 = model.encode_steps(a.states[:, 0])
    first = {name: steps(model, rows[name], z0, 1)[0][:, 0] for name in 'AB'}
    first['gold E(s_1)'] = model.encode_steps(a.states[:, 1])
    print('2. step 2 says "done" (% of 1,000 depth-4 databases); in A stop(r_2) = 0, in B stop(r_2) = 1')
    for source, z1 in first.items():
        said = [100 * (steps(model, rows[name], z1, 1)[1][:, 0] > 0).double().mean().item() for name in 'AB']
        print(f'   step-1 latent from {source:12s} step 2 on rows A: {said[0]:5.1f}   on rows B: {said[1]:5.1f}')
    print('   lookup: 0 on A and 100 on B in every line.  count: 0 / 0 for a latent from A, 100 / 100 for one from B.')


def latent_sensitivity(model, size):
    k = 6
    if k >= size.get('n_rows', rc.N_ROWS):
        return
    a = rc.sample(np.random.default_rng([STREAM, 200]), np.full(1000, k), **size)
    i = torch.arange(len(a))
    z0 = model.encode_steps(a.states[:, 0])
    z1 = steps(model, (a.sig, a.val, a.stop, a.fk), z0, 1)[0]
    g = torch.Generator().manual_seed(0)
    print('3. mean squared change of the step-1 latent of a depth-6 walk (two unrelated latents differ by about 2)')
    for t in range(1, k):
        row = a.chain[:, t]
        val, stop = a.val.clone(), a.stop.clone()
        val[i, row] = (val[i, row] + torch.randint(1, rc.N_VAL, (len(a),), generator=g)) % rc.N_VAL
        stop[i, row] = 1 - stop[i, row]
        moved = [((steps(model, rows, z0, 1)[0] - z1) ** 2).mean().item()
                 for rows in ((a.sig, val, a.stop, a.fk), (a.sig, a.val, stop, a.fk))]
        print(f'   r_{t}: another val {moved[0]:.4f}   stop flipped {moved[1]:.4f}')


@torch.no_grad()
def main():
    torch.set_num_threads(1)
    model, cfg = load(sys.argv[1])
    size = dict(n_rows=int(sys.argv[2]), n_sig=int(sys.argv[3])) if len(sys.argv) > 2 else {}
    print(f"{cfg['arm']} seed {cfg['seed']}, {cfg['steps']} steps")
    halting_steps(model, size)
    transplant(model, size)
    latent_sensitivity(model, size)


if __name__ == '__main__':
    main()
