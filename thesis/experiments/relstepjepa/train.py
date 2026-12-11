"""Trains one arm on one seed and evaluates it on the dev set (SPEC.md sections 5 to 7 and 10).

    python train.py --arm stepjepa --seed 0 --out results/main

Writes <out>/<arm>_s<seed>.json (config, parameter count, wall-clock, loss and dev histories, final dev
metrics) and the final checkpoint <out>/<arm>_s<seed>.pt. Training reads the train and dev streams only;
the test sets are read by evaluate.py. An existing result file is not recomputed.
"""
import argparse
import json
import math
import os
import time

import numpy as np
import torch

import relchain
from evaluate import STANDARD, evaluate, is_collapsed, trained_gate
from model import ARMS, LATENT_ARMS, RelModel
from objectives import LATENT_TERMS, compute_loss

LOOP_STREAM = 3     # seed stream of loop_node's number of rounds per batch

MODEL_KEYS = ('d', 'layers', 'heads', 'mlp_ratio', 'K', 'M')
DEFAULTS = dict(
    d=128, layers=4, heads=4, mlp_ratio=4, K=2, M=2, s_ro=3,
    batch=64, steps=3000, lr=1e-3, betas=(0.9, 0.999), weight_decay=0.01, clip=2.0,
    warmup_frac=0.05, ramp_frac=0.25, sigreg_times_n=False, loop_rounds=(5, 8),
    eval_every=250, log_every=50,
    dev_log_n=100,      # dev examples per depth in the periodic log
    dev_n=500,          # dev examples per depth in the final evaluation (500 is the whole dev set)
)


def learning_rate(step, cfg):
    """Linear warmup, then cosine decay to 0. step is the number of optimizer steps already taken."""
    warmup = round(cfg['warmup_frac'] * cfg['steps'])
    if step < warmup:
        return cfg['lr'] * (step + 1) / warmup
    return cfg['lr'] * 0.5 * (1 + math.cos(math.pi * (step - warmup) / (cfg['steps'] - warmup)))


def jepa_weight(step, cfg):
    """lambda_J: a linear ramp from 0 to 1 over the first ramp_frac of training."""
    return min(1.0, step / (cfg['ramp_frac'] * cfg['steps']))


def dev_summary(metrics):
    """One log line: primary accuracy by depth and, for latent arms, the latent health."""
    text = 'acc by depth ' + ' '.join(f'{k}:{100 * m["acc"]:.0f}' for k, m in metrics['depth'].items())
    health = metrics['health'] or {}
    for name in ('gold_dec', 'probe'):
        if name in health:
            text += f' | {name} ' + ' '.join(f'{field}:{100 * a:.0f}' for field, a in health[name].items())
    if health:
        text += ' | rank ' + ' '.join(f'{kind} {health[f"rank_{kind}"]:.1f}' for kind in ('gold', 'pred') if f'rank_{kind}' in health)
    return text


def run(cfg):
    arm, seed, steps = cfg['arm'], cfg['seed'], cfg['steps']
    stem = os.path.join(cfg['out'], f'{arm}_s{seed}')
    if os.path.exists(stem + '.json'):
        print(f'{stem}.json exists, not recomputed')
        return
    os.makedirs(cfg['out'], exist_ok=True)
    start = time.time()

    torch.manual_seed(seed)
    model = RelModel(arm, **{name: cfg[name] for name in MODEL_KEYS})
    opt = torch.optim.AdamW(model.parameters(), lr=cfg['lr'], betas=cfg['betas'], weight_decay=cfg['weight_decay'])
    data_rng = relchain.train_rng(seed)
    rounds_rng = np.random.default_rng([LOOP_STREAM, seed])
    directions = torch.Generator().manual_seed(seed)        # SIGReg projection directions
    dev = relchain.dev_sets()

    eval_steps = set(range(cfg['eval_every'], steps + 1, cfg['eval_every'])) | {steps}
    if 'jepa' in LATENT_TERMS.get(arm, ()):
        # the ramp check of SPEC.md 10.3 reads the dev log when lambda_J reaches 0.5 and 1.0
        ramp = cfg['ramp_frac'] * steps
        eval_steps |= {math.ceil(ramp / 2), math.ceil(ramp)}

    history = {'train': [], 'dev': []}
    window, train_seconds, steps_done, diverged_step = [], 0.0, 0, None
    for step in range(steps):
        tick = time.time()
        lr, lam_j = learning_rate(step, cfg), jepa_weight(step, cfg)
        for group in opt.param_groups:
            group['lr'] = lr
        batch = relchain.sample_train(data_rng, cfg['batch'])
        rounds = int(rounds_rng.integers(cfg['loop_rounds'][0], cfg['loop_rounds'][1] + 1)) if arm == 'loop_node' else None
        loss, terms = compute_loss(model, batch, lam_j=lam_j, generator=directions,
                                   max_depth=relchain.TRAIN_DEPTHS[-1], rounds=rounds,
                                   s_ro=cfg['s_ro'], sigreg_times_n=cfg['sigreg_times_n'])
        if not torch.isfinite(loss):
            diverged_step = step
            print(f'non-finite loss at step {step}: training stopped')
            break
        opt.zero_grad()
        loss.backward()
        torch.nn.utils.clip_grad_norm_(model.parameters(), cfg['clip'])
        opt.step()
        train_seconds += time.time() - tick

        done = steps_done = step + 1
        window.append({'loss': loss.item(), **{name: value.item() for name, value in terms.items()}})
        if done % cfg['log_every'] == 0 or done == steps:
            mean = {name: sum(w[name] for w in window) / len(window) for name in window[0]}
            history['train'].append({'step': done, 'lr': lr, 'lam_j': lam_j, **mean})
            window = []
            parts = ' '.join(f'{name} {value:.3f}' for name, value in mean.items() if name != 'loss')
            print(f'step {done:5d}  loss {mean["loss"]:.4f}  ({parts})  {train_seconds / done:.3f} s/step', flush=True)
        if done in eval_steps:
            subset = {k: data.take(slice(0, cfg['dev_log_n'])) for k, data in dev.items()}
            entry = {'step': done, 'lam_j': jepa_weight(done, cfg), **evaluate(model, subset, **STANDARD)}
            history['dev'].append(entry)
            print(f'  dev {done:5d}  {dev_summary(entry)}', flush=True)

    final = evaluate(model, {k: data.take(slice(0, cfg['dev_n'])) for k, data in dev.items()}, **STANDARD, probes=True)
    result = {
        'arm': arm, 'seed': seed, 'config': cfg,
        'params': sum(p.numel() for p in model.parameters()),
        'seconds': time.time() - start,
        'train_seconds': train_seconds,
        'steps_per_sec': steps_done / train_seconds if steps_done else None,
        'diverged_step': diverged_step,
        'history': history,
        'dev': final,
        'trained': trained_gate(final['depth']),
        'collapsed': is_collapsed(final['health']) if arm in LATENT_ARMS else None,
    }
    torch.save({'model': model.state_dict(), 'config': cfg}, stem + '.pt')
    with open(stem + '.json.tmp', 'w') as f:
        json.dump(result, f, indent=1)
    os.replace(stem + '.json.tmp', stem + '.json')
    print(f'  dev final  {dev_summary(final)}')
    print(f'{arm} seed {seed}: trained gate {result["trained"]}, collapsed {result["collapsed"]}, '
          f'{result["seconds"]:.0f} s', flush=True)
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--arm', required=True, choices=ARMS)
    parser.add_argument('--seed', type=int, default=0)
    parser.add_argument('--out', default='results/main')
    for name in ('steps', 'batch', 's_ro', 'eval_every', 'dev_log_n', 'dev_n'):
        parser.add_argument(f'--{name}', type=int, default=DEFAULTS[name])
    parser.add_argument('--ramp_frac', type=float, default=DEFAULTS['ramp_frac'])
    parser.add_argument('--sigreg_times_n', action='store_true')
    args = parser.parse_args()
    torch.set_num_threads(1)
    run({**DEFAULTS, **vars(args)})


if __name__ == '__main__':
    main()
