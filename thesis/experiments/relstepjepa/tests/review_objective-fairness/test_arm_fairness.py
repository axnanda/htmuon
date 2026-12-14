"""Review checks of the arm definitions and of the training budget at the level of a whole run of train.py
(SPEC.md sections 5, 6 and 10): what an arm flag changes, and what every arm must share.

    OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 python3 tests/review_objective-fairness/run.py
"""
import tempfile

import numpy as np
import torch

import relchain as rc
import train
from evaluate import infer
from model import ARMS, RelModel
from objectives import lat_ans_loss, predictor_passes, step_index

TINY = dict(batch=8, log_every=1, eval_every=1000, dev_log_n=4, dev_n=4)
DECODER = ('e_canv', 'field_heads.')


def config(arm, out, steps, seed=0, **overrides):
    return {**train.DEFAULTS, **TINY, 'arm': arm, 'seed': seed, 'steps': steps, 'out': f'{out}/{arm}_{steps}', **overrides}


def checkpoint(cfg):
    return torch.load(f"{cfg['out']}/{cfg['arm']}_s{cfg['seed']}.pt")['model']


def initial_state(arm, seed):
    torch.manual_seed(seed)
    return RelModel(arm).state_dict()


# ---- one-factor ablations ----

def test_ablations_start_from_the_parameters_of_stepjepa():
    """Not only the shared modules: every parameter an ablation has starts at the value it has in stepjepa,
    and the only parameters an ablation lacks are those of the decoder it does not train."""
    for seed in (0, 1):
        full = initial_state('stepjepa', seed)
        for arm in ('lat_dec', 'stepjepa_nosig', 'stepjepa_nodec', 'lat_ans'):
            state = initial_state(arm, seed)
            assert all(torch.equal(value, full[name]) for name, value in state.items()), arm
            missing = set(full) - set(state)
            has_decoder = arm in ('lat_dec', 'stepjepa_nosig')
            assert (not missing) if has_decoder else (missing and all(name.startswith(DECODER) for name in missing)), arm


def test_lat_dec_is_stepjepa_with_the_jepa_weight_at_zero():
    """A whole lat_dec run equals a stepjepa run in which lambda_J is held at 0: the same logged value of
    every other term at every step and the same final parameters. Data, SIGReg directions, schedule,
    rollouts and optimizer are therefore shared; the JEPA term is the one difference between the arms."""
    steps = 5
    ramp = train.jepa_weight
    with tempfile.TemporaryDirectory() as out:
        train.jepa_weight = lambda step, cfg: 0.0
        try:
            zero = train.run(config('stepjepa', out, steps))
        finally:
            train.jepa_weight = ramp
        control = train.run(config('lat_dec', out, steps))
        ramped = train.run(config('stepjepa', f'{out}/ramped', steps))
        states = [checkpoint(r['config']) for r in (zero, control, ramped)]

    for a, b in zip(zero['history']['train'], control['history']['train']):
        assert 'jepa' in a and 'jepa' not in b
        assert all(a[name] == b[name] for name in b if name != 'lam_j'), (a, b)
    assert states[0].keys() == states[1].keys()
    assert all(torch.equal(states[0][name], states[1][name]) for name in states[0])

    # With the ramp the two arms agree in the first step only, where lambda_J is still 0.
    first, second = ramped['history']['train'][:2]
    assert first['lam_j'] == 0.0 and first['loss'] == control['history']['train'][0]['loss']
    assert second['lam_j'] > 0 and second['loss'] != control['history']['train'][1]['loss']
    assert any(not torch.equal(states[2][name], states[1][name]) for name in states[1])


def test_the_jepa_weight_reaches_the_loss_as_scheduled():
    """loss = lambda_J * jepa + the sum of the other terms at every step of a run, with the ramp of the spec."""
    steps = 8
    with tempfile.TemporaryDirectory() as out:
        history = train.run(config('stepjepa', out, steps))['history']['train']
    assert [entry['lam_j'] for entry in history] == [min(1.0, step / (0.25 * steps)) for step in range(steps)]
    for entry in history:
        others = sum(entry[name] for name in ('sigreg', 'rec', 'pdec', 'done', 'ans'))
        assert abs(entry['loss'] - (entry['lam_j'] * entry['jepa'] + others)) < 1e-4 * entry['loss']


# ---- the same budget in every arm ----

def test_every_arm_trains_under_the_same_budget():
    """Optimizer, learning-rate schedule, gradient clip, batch size and number of updates are those of
    SPEC.md section 5 and identical in all nine arms; the optimizer holds every parameter of the model."""
    steps = 4
    seen = {}
    adamw, clip, sample_train = torch.optim.AdamW, torch.nn.utils.clip_grad_norm_, rc.sample_train

    def spy_adamw(params, **kwargs):
        params = list(params)
        opt = adamw(params, **kwargs)
        step = opt.step
        seen[arm].update(kwargs=kwargs, n_params=sum(p.numel() for p in params), groups=len(opt.param_groups))

        def spy_step():
            seen[arm]['lrs'].append(opt.param_groups[0]['lr'])
            return step()

        opt.step = spy_step
        return opt

    def spy_clip(params, max_norm):
        params = list(params)
        seen[arm]['clips'].append((max_norm, sum(p.numel() for p in params)))
        return clip(params, max_norm)

    def spy_sample(rng, batch_size):
        seen[arm]['batches'].append(batch_size)
        return sample_train(rng, batch_size)

    torch.optim.AdamW, torch.nn.utils.clip_grad_norm_, rc.sample_train = spy_adamw, spy_clip, spy_sample
    try:
        with tempfile.TemporaryDirectory() as out:
            for arm in ARMS:
                seen[arm] = dict(lrs=[], clips=[], batches=[])
                seen[arm]['params'] = train.run(config(arm, out, steps))['params']
    finally:
        torch.optim.AdamW, torch.nn.utils.clip_grad_norm_, rc.sample_train = adamw, clip, sample_train

    schedule = [train.learning_rate(step, {**train.DEFAULTS, 'steps': steps}) for step in range(steps)]
    assert len(set(schedule)) > 1
    for arm, s in seen.items():
        assert s['kwargs'] == dict(lr=1e-3, betas=(0.9, 0.999), weight_decay=0.01), arm
        assert s['groups'] == 1 and s['n_params'] == s['params'], arm        # every parameter, one group
        assert s['lrs'] == schedule and len(s['lrs']) == steps, arm
        assert s['clips'] == [(2.0, s['params'])] * steps, arm
        assert s['batches'] == [TINY['batch']] * steps, arm


def test_loop_node_rounds_in_training_and_evaluation():
    """n ~ U{5..8} per batch from its own stream in training; 14 rounds in every dev evaluation."""
    steps = 12
    rounds = []
    loop_logits = RelModel.loop_logits

    def spy(self, sig, val, stop, fk, n):
        rounds.append((torch.is_grad_enabled(), n))
        return loop_logits(self, sig, val, stop, fk, n)

    RelModel.loop_logits = spy
    try:
        with tempfile.TemporaryDirectory() as out:
            train.run(config('loop_node', out, steps, seed=2))
    finally:
        RelModel.loop_logits = loop_logits
    training = [n for grad, n in rounds if grad]
    expected = np.random.default_rng([3, 2]).integers(5, 9, steps).tolist()
    assert training == expected and set(training) <= {5, 6, 7, 8} and len(set(training)) > 1
    assert {n for grad, n in rounds if not grad} == {14}


# ---- training rollout and inference ----

def predictions_during(model, call):
    """The (latents, halting logits) returned by every call of model.predict made while call() runs."""
    outputs, predict = [], model.predict

    def spy(rows, db, z_prev):
        outputs.append(predict(rows, db, z_prev))
        return outputs[-1]

    model.predict = spy
    try:
        call()
    finally:
        del model.predict                               # back to the method of the class
    return outputs


def test_training_rollout_is_the_inference_loop_on_its_self_fed_steps():
    """With S_ro = 3 the final rollout of training reaches step t <= 3 from z_0 by its own predictions
    alone, which is what inference does: latents and halting logits agree with the closed loop of
    evaluate.infer there, and differ from step 4 on, where training restarts from a gold latent.
    The rollout of lat_ans is the inference loop at every step."""
    k = 4
    b = rc.sample(np.random.default_rng(5), np.full(6, k))

    def closed_loop(model):
        calls = predictions_during(model, lambda: infer(model, b, t_max=k, rounds=None))
        latents, logits = zip(*calls[:k])               # the first k calls are the closed loop
        return torch.stack(latents, 1), torch.stack(logits, 1)

    with torch.no_grad():
        torch.manual_seed(0)
        model = RelModel('stepjepa').double()
        z_loop, done_loop = closed_loop(model)
        sb, st, tgt = step_index(b.depth)
        z = model.encode_steps(b.states[sb, st])
        _, (z_ro, done_ro) = predictor_passes(model, model.encode_rows(b.sig, b.val, b.stop, b.fk), z, sb, st, tgt, 3)
        z_ro, done_ro = z_ro.view(len(b), k, *z_ro.shape[1:]), done_ro.view(len(b), k)
        assert (z_ro[:, :3] - z_loop[:, :3]).abs().max() < 1e-9 and (done_ro[:, :3] - done_loop[:, :3]).abs().max() < 1e-9
        # an untrained predictor contracts, so the two differ by little at step 4, but in every example
        assert (z_ro[:, 3] - z_loop[:, 3]).abs().amax((1, 2)).min() > 1e-8

        torch.manual_seed(0)
        model = RelModel('lat_ans').double()
        z_loop, done_loop = closed_loop(model)
        rollout = predictions_during(model, lambda: lat_ans_loss(model, b))
        assert len(rollout) == k
        for t, (latent, logit) in enumerate(rollout):
            assert (latent - z_loop[:, t]).abs().max() < 1e-9 and (logit - done_loop[:, t]).abs().max() < 1e-9


# ---- SIGReg directions ----

def test_sigreg_directions_are_resampled_for_every_step_and_trajectory():
    """256 unit directions per SIGReg value, three values per step, no direction matrix used twice."""
    steps = 4
    drawn = []
    randn = torch.randn

    def spy(*shape, **kwargs):
        out = randn(*shape, **kwargs)
        if kwargs.get('generator') is not None and torch.is_grad_enabled():     # training, not the dev log
            drawn.append(out)
        return out

    torch.randn = spy
    try:
        with tempfile.TemporaryDirectory() as out:
            train.run(config('lat_dec', out, steps))
            first_run = list(drawn)
            train.run(config('stepjepa', out, steps))
    finally:
        torch.randn = randn
    assert len(first_run) == 3 * steps and all(u.shape == (256, 128) for u in drawn)
    assert all(not torch.equal(a, b) for i, a in enumerate(first_run) for b in first_run[:i])
    # the control arm projects on the same directions as stepjepa
    assert all(torch.equal(a, b) for a, b in zip(first_run, drawn[3 * steps:]))
