"""Inference procedures and metrics (SPEC.md sections 5 to 7) against per-example sequential loops on
the naive reference."""
import os
import tempfile

import numpy as np
import torch
import torch.nn.functional as F

import evaluate as evaluation
import reference
import relchain as rc
from evaluate import (METRICS, depth_metrics, evaluate, first_true, infer, is_collapsed, participation_ratio,
                      pooled_accuracy, probe_accuracy, trained_gate)
from model import RelModel

T_MAX = 6


def make(arm, seed=0):
    torch.manual_seed(seed)
    return RelModel(arm).double()


def fixed_depth(k, n=10, seed=0):
    return rc.sample(np.random.default_rng(seed), np.full(n, k))


def argmax_state(logits):
    return torch.stack([lg.argmax(-1) for lg in logits], -1)


def test_first_true():
    mask = torch.tensor([[0, 0, 1, 1], [1, 0, 0, 0], [0, 0, 0, 0], [0, 0, 0, 1]], dtype=torch.bool)
    assert first_true(mask).tolist() == [3, 1, 4, 4]


def test_participation_ratio():
    g = torch.Generator().manual_seed(0)
    assert abs(participation_ratio(torch.randn(50000, 16, generator=g)) - 16) < 0.2
    assert abs(participation_ratio(torch.randn(1000, 1, generator=g) * torch.randn(1, 16, generator=g)) - 1) < 1e-6
    two = torch.randn(50000, 2, generator=g) @ torch.linalg.qr(torch.randn(16, 16, generator=g))[0][:2]
    assert abs(participation_ratio(two + 5) - 2) < 0.05          # mean-centred


def spread_halting(model, b):
    """An untrained halting head fires always or never; shift its bias to the median logit so that the
    halting steps differ between examples."""
    with torch.no_grad():
        rows = model.encode_rows(b.sig, b.val, b.stop, b.fk)
        z, logits = model.encode_steps(b.states[:, 0]), []
        for _ in range(T_MAX):
            z, logit = model.predict(rows, torch.arange(len(b)), z)
            logits.append(logit)
        model.halt.bias -= torch.stack(logits).median()


def test_latent_inference_matches_sequential_loop():
    k = 3
    b = fixed_depth(k)
    model = make('stepjepa')
    spread_halting(model, b)
    with torch.no_grad():
        raw = infer(model, b, T_MAX, rounds=None)
        for i in range(len(b)):
            gold = [reference.encode_step(model, b, i, b.states[i, t])[0] for t in range(k + 1)]
            # adaptive sequential inference: roll out until p_done > 0.5 or T_max
            z, rollout, halt = gold[0], [], None
            for t in range(1, T_MAX + 1):
                z, logit, _ = reference.predict(model, b, i, z)
                rollout.append(z)
                if halt is None and (torch.sigmoid(logit) > 0.5 or t == T_MAX):
                    halt = t
            assert raw['halt'][i] == halt
            assert raw['pred'][i] == reference.readout(model, b, i, rollout[halt - 1]).argmax()
            assert raw['pred_oracle'][i] == reference.readout(model, b, i, rollout[k - 1]).argmax()
            for t in range(1, k + 1):
                one_step = reference.predict(model, b, i, gold[t - 1])[0]       # one step from gold
                assert torch.equal(raw['hop_gold'][i, t - 1], argmax_state(reference.decode(model, b, i, one_step)) == b.states[i, t])
                assert torch.equal(raw['hop_loop'][i, t - 1], argmax_state(reference.decode(model, b, i, rollout[t - 1])) == b.states[i, t])
                assert abs(raw['cos_gold'][i, t - 1] - F.cosine_similarity(one_step.flatten(), gold[t].flatten(), dim=0)) < 1e-9
                assert abs(raw['cos_loop'][i, t - 1] - F.cosine_similarity(rollout[t - 1].flatten(), gold[t].flatten(), dim=0)) < 1e-9
                assert (raw['z_loop'][i, t - 1] - rollout[t - 1]).abs().max() < 1e-9
            for t in range(k + 1):
                assert (raw['z_gold'][i, t] - gold[t]).abs().max() < 1e-9
                assert torch.equal(raw['gold_dec'][i, t], argmax_state(reference.decode(model, b, i, gold[t])) == b.states[i, t])
        assert 1 < len(raw['halt'].unique()) and raw['halt'].min() < T_MAX        # halting steps really differ
        assert raw['z_loop'].shape == (len(b), k, 2, 128)

        # lat_ans has no gold latents and no decoder: only the closed loop is reported
        model = make('lat_ans')
        assert set(infer(model, b, T_MAX, rounds=None)) == {'pred', 'pred_oracle', 'halt', 'z_loop'}
        assert 'gold_dec' not in infer(make('stepjepa_nodec'), b, T_MAX, rounds=None)


def test_cot_inference_matches_sequential_loop():
    k = 3
    b = fixed_depth(k, seed=1)
    model = make('cot_hard')
    with torch.no_grad():
        # make the untrained stop head fire on about half of the steps
        rows = model.encode_rows(b.sig, b.val, b.stop, b.fk)
        stop_logits = model.cot_step(rows, torch.arange(len(b)), b.states[:, 0])[3]
        model.field_heads[3].bias[1] -= (stop_logits[:, 1] - stop_logits[:, 0]).median()

        raw = infer(model, b, T_MAX, rounds=None)
        for i in range(len(b)):
            state, rollout, halt = b.states[i, 0], [], None
            for t in range(1, T_MAX + 1):
                state = argmax_state(reference.cot_step(model, b, i, state))      # the argmax state is fed back
                rollout.append(state)
                if halt is None and (state[3] == 1 or t == T_MAX):
                    halt = t
            assert raw['halt'][i] == halt
            assert raw['pred'][i] == rollout[halt - 1][2] and raw['pred_oracle'][i] == rollout[k - 1][2]
            for t in range(1, k + 1):
                from_gold = argmax_state(reference.cot_step(model, b, i, b.states[i, t - 1]))
                assert torch.equal(raw['hop_gold'][i, t - 1], from_gold == b.states[i, t])
                assert torch.equal(raw['hop_loop'][i, t - 1], rollout[t - 1] == b.states[i, t])
        assert 1 < len(raw['halt'].unique())


def test_row_arm_inference_matches_reference():
    k = 3
    b = fixed_depth(k, seed=2)
    with torch.no_grad():
        model = make('direct')
        raw = infer(model, b, T_MAX, rounds=None)
        assert set(raw) == {'pred'}
        assert all(raw['pred'][i] == reference.row_logits(model, b, i)[b.start[i]].argmax() for i in range(len(b)))

        model = make('loop_node')
        rounds = 9
        raw = infer(model, b, T_MAX, rounds)
        for i in range(len(b)):
            at_start = reference.loop_logits(model, b, i, rounds)[:, b.start[i]].argmax(-1)
            assert torch.equal(raw['by_round'][i], at_start)
            assert raw['pred'][i] == at_start[rounds - 1] and raw['pred_oracle'][i] == at_start[k]      # n = k + 1 rounds


def test_depth_metrics():
    k, B = 2, 4
    data = fixed_depth(k, n=B, seed=3)
    wrong = (data.answer + 1) % rc.N_VAL
    hits = torch.zeros(B, k, 4, dtype=torch.bool)
    hits[:, 0, 0] = True                                # sig right at hop 1 only
    hits[:2, 1, 2] = True                               # acc right at hop 2 for half of the examples
    raw = {
        'pred': torch.where(torch.arange(B) < 3, data.answer, wrong),
        'pred_oracle': data.answer,
        'halt': torch.tensor([2, 2, 5, 1]),
        'hop_gold': hits,
        'cos_loop': torch.tensor([[1.0, 0.0]] * B),
    }
    m = depth_metrics(raw, data)
    assert tuple(m) == METRICS
    assert (m['n'], m['acc'], m['acc_oracle'], m['halt_exact'], m['mean_steps']) == (B, 0.75, 1.0, 0.5, 2.5)
    assert m['hop_acc_gold'] == {'sig': [1.0, 0.0], 'val': [0.0, 0.0], 'acc': [0.0, 0.5], 'stop': [0.0, 0.0]}
    assert m['hop_cos_loop'] == [1.0, 0.0]
    # what the arm does not produce stays None
    assert all(m[name] is None for name in ('hop_acc_loop', 'hop_cos_gold', 'rank_gold', 'rank_pred', 'acc_by_round'))
    m = depth_metrics({'pred': wrong, 'by_round': torch.stack([wrong, data.answer, data.answer], 1)}, data)
    assert m['acc'] == 0.0 and m['acc_by_round'] == [0.0, 1.0, 1.0] and m['acc_oracle'] is None


def test_evaluate_over_sets():
    sets = {k: fixed_depth(k, n=12, seed=k) for k in (1, 3)}
    model = make('stepjepa').float()
    whole = evaluate(model, sets, T_MAX, rounds=None)
    chunked = evaluate(model, sets, T_MAX, rounds=None, chunk=5)
    assert set(whole['depth']) == {'1', '3'}
    for k in whole['depth']:
        a, b = whole['depth'][k], chunked['depth'][k]
        assert a['n'] == 12 and len(a['hop_cos_gold']) == int(k) and len(a['hop_acc_loop']['acc']) == int(k)
        assert (a['acc'], a['acc_oracle'], a['halt_exact']) == (b['acc'], b['acc_oracle'], b['halt_exact'])
        assert abs(a['rank_gold'] - b['rank_gold']) < 1e-3
    health = whole['health']
    assert set(health) == {'rank_gold', 'sigreg_gold', 'n_gold', 'rank_pred', 'sigreg_pred', 'n_pred', 'gold_dec'}
    assert health['n_gold'] == 12 * (2 + 4) * 2 and health['n_pred'] == 12 * (1 + 3) * 2       # slot vectors
    assert set(health['gold_dec']) == set(rc.FIELDS)
    assert isinstance(is_collapsed(health), bool)

    assert evaluate(make('direct').float(), sets, T_MAX, rounds=None)['health'] is None
    assert evaluate(make('cot_hard').float(), sets, T_MAX, rounds=None)['health'] is None
    loop = evaluate(make('loop_node').float(), sets, T_MAX, rounds=5)['depth']['3']
    assert len(loop['acc_by_round']) == 5 and loop['halt_exact'] is None

    # arms without a decoder get linear probes instead, on request
    for arm, keys in (('stepjepa_nodec', {'rank_gold', 'rank_pred'}), ('lat_ans', {'rank_pred'})):
        model = make(arm).float()
        assert 'probe' not in evaluate(model, sets, T_MAX, rounds=None)['health']
        health = evaluate(model, sets, T_MAX, rounds=None, probes=True)['health']
        assert set(health['probe']) == set(rc.FIELDS) and keys <= set(health) and 'gold_dec' not in health
        assert isinstance(is_collapsed(health), bool)


def test_probe_accuracy():
    g = torch.Generator().manual_seed(0)
    x = torch.randn(4000, 32, generator=g)
    separable = (x @ torch.randn(32, 8, generator=g)).argmax(1)
    assert probe_accuracy(x[:2000], separable[:2000], x[2000:], separable[2000:], 8) > 0.95
    noise = torch.randint(0, 8, (4000,), generator=g)
    assert probe_accuracy(x[:2000], noise[:2000], x[2000:], noise[2000:], 8) < 0.2


def test_gate_collapse_and_pooling():
    per_depth = {str(k): {'n': 100, 'acc': a, 'acc_oracle': None} for k, a in zip((1, 2, 3, 4, 8), (1.0, 0.95, 0.9, 0.91, 0.0))}
    assert trained_gate(per_depth)
    per_depth['3']['acc'] = 0.89
    assert not trained_gate(per_depth)
    per_depth['8']['n'] = 300
    assert abs(pooled_accuracy(per_depth, (4, 8), 'acc') - 0.91 * 100 / 400) < 1e-12
    assert pooled_accuracy(per_depth, (4, 8), 'acc_oracle') is None

    good = {'gold_dec': dict.fromkeys(rc.FIELDS, 1.0), 'rank_gold': 30.0, 'rank_pred': 25.0}
    assert not is_collapsed(good)
    assert is_collapsed({**good, 'rank_pred': 1.9})
    assert is_collapsed({**good, 'gold_dec': {**good['gold_dec'], 'acc': 0.98}})
    assert is_collapsed({'probe': {**good['gold_dec'], 'sig': 0.5}, 'rank_pred': 25.0})
    assert not is_collapsed({'probe': good['gold_dec'], 'rank_pred': 25.0})


def test_budgets_of_the_test_evaluation():
    """14 rounds and T_max 16; 24 and 24 on the extended sets; the re-rooted queries (depths 1-4 inside
    the far and extended databases) run under the standard budget. Uses stand-in sets, not the test stream."""
    calls = []
    real_evaluate, real_test_sets = evaluation.evaluate, rc.test_sets

    def spy(model, sets, **budget):
        calls.append((tuple(sets), budget))
        return real_evaluate(model, sets, **budget)

    evaluation.evaluate = spy
    rc.test_sets = lambda: rc.fixed_sets(9, sum(rc.TEST_DEPTHS.values(), ()), 4)
    try:
        with tempfile.TemporaryDirectory() as out:
            config = dict(d=128, layers=4, heads=4, mlp_ratio=4, K=2, M=2)
            torch.save({'model': make('loop_node').float().state_dict(), 'config': config}, os.path.join(out, 'loop_node_s0.pt'))
            result = evaluation.evaluate_on_test('loop_node', 0, out)
    finally:
        evaluation.evaluate, rc.test_sets = real_evaluate, real_test_sets
    standard, extended, rerooted = {'t_max': 16, 'rounds': 14}, {'t_max': 24, 'rounds': 24}, ((1, 2, 3, 4), {'t_max': 16, 'rounds': 14})
    assert calls == [((1, 2, 3, 4), standard), ((5, 6), standard), ((8, 10, 12), standard), rerooted, rerooted, rerooted,
                     ((16, 20), extended), rerooted, rerooted]
    assert len(result['depth']['12']['acc_by_round']) == 14 and len(result['depth']['20']['acc_by_round']) == 24
    assert result['rerooted']['20']['3']['n'] == 4 and set(result['rerooted']['20']) == {'1', '2', '3', '4'}
