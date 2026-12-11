"""Schedules, the run order of the sweep, and end-to-end smoke runs of train.py and of the test evaluation."""
import json
import math
import os
import tempfile

import torch

import evaluate
import relchain as rc
import sweep
import train
from evaluate import METRICS
from model import ARMS, LATENT_ARMS

PRIORITY_1 = ARMS[:5]
SMALL = dict(batch=16, log_every=10, eval_every=75, dev_log_n=20, dev_n=40)


def config(arm, out, **overrides):
    return {**train.DEFAULTS, 'arm': arm, 'seed': 0, 'out': out, **SMALL, **overrides}


def test_spec_configuration():
    d = train.DEFAULTS
    assert (d['d'], d['layers'], d['heads'], d['mlp_ratio'], d['K'], d['M'], d['s_ro']) == (128, 4, 4, 4, 2, 2, 3)
    assert (d['batch'], d['steps'], d['lr'], d['weight_decay'], d['clip']) == (64, 3000, 1e-3, 0.01, 2.0)
    assert tuple(d['betas']) == (0.9, 0.999) and tuple(d['loop_rounds']) == (5, 8)
    assert (d['eval_every'], d['dev_log_n'], d['dev_n']) == (250, 100, 500)
    assert evaluate.STANDARD == {'t_max': 16, 'rounds': 14} and evaluate.EXTENDED == {'t_max': 24, 'rounds': 24}
    assert ARMS[:5] == ('direct', 'loop_node', 'cot_hard', 'lat_dec', 'stepjepa')


def test_schedules():
    cfg = train.DEFAULTS
    lr = [train.learning_rate(step, cfg) for step in range(cfg['steps'])]
    assert abs(lr[0] - 1e-3 / 150) < 1e-12              # 5% linear warmup: 150 steps
    assert abs(lr[149] - 1e-3) < 1e-12 and abs(lr[150] - 1e-3) < 1e-12 and max(lr) <= 1e-3
    assert all(a < b for a, b in zip(lr[:149], lr[1:150])) and all(a > b for a, b in zip(lr[150:], lr[151:]))
    middle = (150 + 3000) // 2
    assert abs(lr[middle] - 0.5e-3) < 1e-9 and 0 < lr[-1] < 1e-9        # cosine decay to 0
    lam = [train.jepa_weight(step, cfg) for step in range(cfg['steps'])]
    assert (lam[0], lam[375], lam[750], lam[-1]) == (0.0, 0.5, 1.0, 1.0)  # ramp over the first 25%
    assert abs(lam[150] - 0.2) < 1e-12


def test_sweep_order():
    """SPEC.md 10.3: all seeds of the cheap arms, then the Priority-1 latent arms seed by seed (stepjepa
    first), then Priority 2 in table order."""
    seeds = [0, 1, 2]
    order = sweep.run_order(ARMS, seeds)
    assert order[:9] == [(arm, seed) for arm in ('direct', 'cot_hard', 'loop_node') for seed in seeds]
    assert order[9:15] == [(arm, seed) for seed in seeds for arm in ('stepjepa', 'lat_dec')]
    assert order[15:] == [(arm, seed) for arm in ARMS[5:] for seed in seeds]
    assert sorted(order) == sorted((arm, seed) for arm in ARMS for seed in seeds)
    assert sweep.run_order(('lat_dec', 'direct'), [1, 0]) == [('direct', 1), ('direct', 0), ('lat_dec', 1), ('lat_dec', 0)]


def finite(value):
    if isinstance(value, dict):
        return all(finite(v) for v in value.values())
    if isinstance(value, list):
        return all(finite(v) for v in value)
    return value is None or isinstance(value, (str, bool)) or math.isfinite(value)


def stand_in_test_sets():
    """20 examples per test depth from a throwaway stream: the smoke test exercises the test evaluation
    without reading the real test sets."""
    return rc.fixed_sets(9, sum(rc.TEST_DEPTHS.values(), ()), 20)


def objective_at_full_weights(entry):
    """Sum of the logged unweighted terms: the objective with lambda_J = 1. The weighted total is no
    yardstick while lambda_J ramps up, because the ramp itself adds the JEPA term to it."""
    return sum(value for name, value in entry.items() if name not in ('step', 'lr', 'lam_j', 'loss'))


def test_smoke_runs_of_priority_1_arms():
    """150 steps of every Priority-1 arm: no NaNs, the loss goes down, the result files are complete."""
    with tempfile.TemporaryDirectory() as out:
        for arm in PRIORITY_1:
            result = train.run(config(arm, out, steps=150))
            stem = os.path.join(out, f'{arm}_s0')
            with open(stem + '.json') as f:
                saved = json.load(f)
            assert finite(saved) and saved['diverged_step'] is None
            assert saved['arm'] == arm and saved['seed'] == 0 and saved['config']['steps'] == 150
            assert saved['params'] == result['params'] > 100000 and saved['seconds'] > 0 and saved['steps_per_sec'] > 0

            losses = saved['history']['train']
            assert [entry['step'] for entry in losses] == list(range(10, 151, 10))
            first, last = objective_at_full_weights(losses[0]), objective_at_full_weights(losses[-1])
            assert last < first, (arm, first, last)
            if 'jepa' not in losses[0]:
                assert abs(first - losses[0]['loss']) < 1e-4            # no ramp: this is the loss itself
            else:
                after_ramp = [entry['loss'] for entry in losses if entry['step'] >= 50]
                assert losses[-1]['lam_j'] == 1.0 and after_ramp[-1] < after_ramp[0]

            dev_steps = [entry['step'] for entry in saved['history']['dev']]
            ramp_check = [19, 38] if arm == 'stepjepa' else []          # lambda_J reaches 0.5 and 1.0
            assert dev_steps == sorted(ramp_check + [75, 150])
            for entry in saved['history']['dev'] + [saved['dev']]:
                assert set(entry['depth']) == {str(k) for k in rc.DEV_DEPTHS}
                assert all(tuple(m) == METRICS for m in entry['depth'].values())
            assert saved['dev']['depth']['9']['n'] == 40 and saved['history']['dev'][0]['depth']['9']['n'] == 20
            assert isinstance(saved['trained'], bool)
            latent = arm in LATENT_ARMS
            assert (saved['dev']['health'] is not None) == latent and isinstance(saved['collapsed'], bool) == latent
            m = saved['dev']['depth']['7']
            assert (m['acc_oracle'] is None) == (arm == 'direct')
            assert (m['halt_exact'] is None) == (arm in ('direct', 'loop_node'))
            assert (m['hop_acc_gold'] is None) == (arm in ('direct', 'loop_node'))
            assert (m['hop_cos_gold'] is None) == (not latent) and (m['rank_pred'] is None) == (not latent)
            assert (m['acc_by_round'] is None) == (arm != 'loop_node')

            # an existing result is not recomputed
            modified = os.path.getmtime(stem + '.json')
            assert train.run(config(arm, out, steps=150)) is None and os.path.getmtime(stem + '.json') == modified

            # the test evaluation, on stand-in sets
            test_sets, rc.test_sets = rc.test_sets, stand_in_test_sets
            try:
                tested = evaluate.evaluate_on_test(arm, 0, out)
                assert evaluate.evaluate_on_test(arm, 0, out) is None           # read once per run
            finally:
                rc.test_sets = test_sets
            with open(stem + '_test.json') as f:
                saved = json.load(f)
            assert finite(saved) and saved['aggregate'] == tested['aggregate']
            assert set(saved['depth']) == {str(k) for k in (1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20)}
            assert set(saved['aggregate']) == {'in', 'near', 'far', 'ext'} and set(saved['health']) == set(saved['aggregate'])
            assert set(saved['rerooted']) == {'8', '10', '12', '16', '20'}
            assert all(set(by_j) == {'1', '2', '3', '4'} for by_j in saved['rerooted'].values())
            if arm == 'loop_node':                      # 14 rounds, 24 on the extended sets
                assert len(saved['depth']['12']['acc_by_round']) == 14 and len(saved['depth']['16']['acc_by_round']) == 24
            if arm in ('cot_hard', 'stepjepa'):
                assert len(saved['depth']['20']['hop_acc_loop']['acc']) == 20
                assert saved['depth']['12']['mean_steps'] <= 16 and saved['depth']['20']['mean_steps'] <= 24


def test_priority_2_arms_run():
    with tempfile.TemporaryDirectory() as out:
        for arm in ARMS[5:]:
            result = train.run(config(arm, out, steps=6, eval_every=6, dev_log_n=8, dev_n=8))
            assert finite(result['history']) and finite(result['dev'])
            if arm in ('stepjepa_nodec', 'lat_ans'):
                assert set(result['dev']['health']['probe']) == set(rc.FIELDS)
        # the optional reruns named in the spec are plain options
        for name, options in (('s_ro', dict(s_ro=2)), ('times_n', dict(sigreg_times_n=True)), ('ramp', dict(ramp_frac=0.5))):
            result = train.run(config('stepjepa', os.path.join(out, name), steps=4, eval_every=4, dev_log_n=8, dev_n=8, **options))
            assert finite(result['history'])


def test_runs_are_seeded_and_arms_share_the_training_stream():
    seen = {}
    sample_train = rc.sample_train

    def spy(rng, batch_size):
        batch = sample_train(rng, batch_size)
        seen[key].append(batch.sig.clone())
        return batch

    rc.sample_train = spy
    try:
        with tempfile.TemporaryDirectory() as out:
            histories = {}
            for key, arm, seed in (('a', 'stepjepa', 0), ('b', 'stepjepa', 0), ('c', 'loop_node', 0), ('d', 'stepjepa', 1)):
                seen[key] = []
                cfg = config(arm, os.path.join(out, key), steps=8, log_every=1, eval_every=8, dev_log_n=8, dev_n=8, seed=seed)
                histories[key] = train.run(cfg)['history']['train']
    finally:
        rc.sample_train = sample_train
    assert histories['a'] == histories['b']             # same seed, same run, SIGReg directions included
    assert histories['a'] != histories['d']
    same_stream = [torch.equal(x, y) for x, y in zip(seen['a'], seen['c'])]
    assert len(same_stream) == 8 and all(same_stream)   # every arm sees the same databases for a seed
    assert not torch.equal(seen['a'][0], seen['d'][0])
