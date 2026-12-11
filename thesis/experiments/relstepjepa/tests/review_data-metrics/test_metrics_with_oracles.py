"""Review checks of the evaluation code with stand-in models whose behaviour is known exactly.

An oracle walks the database itself, so every metric of SPEC.md section 7 has a value that can be written
down in advance: 100% for the plain oracle at every depth, and a number computed from the rows when one
fault (late or early halting, an accumulator error at one hop, a delayed round) is injected. This pins
the step indexing of infer() and depth_metrics() without any trained model.
"""
import tempfile

import numpy as np
import torch
import torch.nn.functional as F

import evaluate as evaluation
import relchain as rc
from evaluate import EXTENDED, STANDARD, depth_metrics, evaluate, infer
from relchain import FIELDS, N_SIG, N_VAL

SIZES = (N_SIG, N_VAL, N_VAL, 2)


def one_hot_logits(state):
    return [F.one_hot(state[:, f], n).double() for f, n in enumerate(SIZES)]


def next_state(cache, d, state):
    """The true next step state: follow the foreign key of the row whose sig the state holds."""
    sig, val, stop, fk = cache
    row = (sig[d] == state[:, :1]).long().argmax(1)
    nxt = fk[d, row]
    return torch.stack([sig[d, nxt], val[d, nxt], (state[:, 2] + val[d, nxt]) % N_VAL, stop[d, nxt]], 1), row


def row_walks(val, stop, fk):
    B, N = fk.shape
    depth, answer = torch.full((B, N), 1 << 30), torch.zeros(B, N, dtype=torch.long)
    row, acc = torch.arange(N).expand(B, N), val.clone()
    for t in range(1, N + 1):
        row = fk.gather(1, row)
        acc = (acc + val.gather(1, row)) % N_VAL
        first = (depth == 1 << 30) & (stop.gather(1, row) == 1)
        depth[first], answer[first] = t, acc[first]
    return depth, answer


class Oracle:
    """halt_shift: the halting signal fires that many steps after (+1) or before (-1) the stop row;
    acc_fault_sig: (B,) the accumulator is off by one whenever the input state holds this sig;
    round_delay: loop_node is right at a row only from round depth + round_delay on."""

    K, d = 2, 8

    def __init__(self, arm, halt_shift=0, acc_fault_sig=None, round_delay=0, never_halts=False):
        self.arm, self.halt_shift, self.acc_fault_sig = arm, halt_shift, acc_fault_sig
        self.round_delay, self.never_halts = round_delay, never_halts

    def load_state_dict(self, state):
        pass

    def encode_rows(self, sig, val, stop, fk):
        return sig, val, stop, fk

    def _step(self, cache, d, state):
        _, _, stop, fk = cache
        nxt, row = next_state(cache, d, state)
        if self.acc_fault_sig is not None:
            nxt[:, 2] = (nxt[:, 2] + (state[:, 0] == self.acc_fault_sig[d])) % N_VAL
        if self.never_halts:
            nxt[:, 3] = 0
        elif self.halt_shift == 1:                      # fires on the step after the stop row
            nxt[:, 3] = stop[d, row]
        elif self.halt_shift == -1:                     # fires one step before the stop row
            nxt[:, 3] = stop[d, fk[d, fk[d, row]]]
        return nxt

    # cot_hard
    def cot_step(self, cache, d, state):
        return one_hot_logits(self._step(cache, d, state))

    # latent arms: the latent holds the state itself
    def encode_steps(self, states):
        z = torch.zeros(len(states), self.K, self.d, dtype=torch.double)
        z[:, 0, :4] = states + 1
        z[:, 1, 4:] = (states + 1).flip(1)
        return z

    def _state(self, z):
        return (z[:, 0, :4] - 1).round().long()

    def predict(self, cache, d, z):
        nxt = self._step(cache, d, self._state(z))
        halting = nxt[:, 3].double() * 2 - 1
        if self.halt_shift or self.never_halts:         # the latent keeps the true stop flag of the state
            nxt[:, 3] = next_state(cache, d, self._state(z))[0][:, 3]
        return self.encode_steps(nxt), halting

    def decode(self, z):
        return one_hot_logits(self._state(z))

    def readout(self, z):
        return F.one_hot(self._state(z)[:, 2], N_VAL).double()

    # row arms
    def row_logits(self, sig, val, stop, fk):
        return F.one_hot(row_walks(val, stop, fk)[1], N_VAL).double()

    def loop_logits(self, sig, val, stop, fk, rounds):
        depth, answer = row_walks(val, stop, fk)
        ready = torch.arange(1, rounds + 1)[None, :, None] >= depth[:, None] + self.round_delay
        return F.one_hot(torch.where(ready, answer[:, None], (answer[:, None] + 1) % N_VAL), N_VAL).double()


def fixed_depth(k, n=40, seed=0):
    return rc.sample(np.random.default_rng([78, seed, k]), np.full(n, k))


def ones(k):
    return {name: [1.0] * k for name in FIELDS}


def test_plain_oracle_scores_100_percent_everywhere():
    for arm in ('cot_hard', 'stepjepa', 'lat_ans'):
        for k, budget in ((1, STANDARD), (4, STANDARD), (12, STANDARD), (16, EXTENDED), (20, EXTENDED)):
            b = fixed_depth(k)
            m = depth_metrics(infer(Oracle(arm), b, **budget), b)
            assert (m['acc'], m['acc_oracle'], m['halt_exact'], m['mean_steps']) == (1.0, 1.0, 1.0, float(k)), (arm, k)
            if arm != 'lat_ans':
                assert m['hop_acc_gold'] == ones(k) and m['hop_acc_loop'] == ones(k)
            if arm == 'stepjepa':
                assert np.allclose(m['hop_cos_gold'], 1) and np.allclose(m['hop_cos_loop'], 1)
    b = fixed_depth(7)
    assert depth_metrics(infer(Oracle('direct'), b, **STANDARD), b)['acc'] == 1.0


def test_late_early_and_missing_halting():
    k = 5
    b = fixed_depth(k, n=400)
    i = torch.arange(len(b))
    r_k = b.chain[:, k]
    for arm in ('cot_hard', 'stepjepa'):
        # one step late: the answer is read at step k + 1, right only if the extra row adds 0
        m = depth_metrics(infer(Oracle(arm, halt_shift=1), b, **STANDARD), b)
        extra_is_zero = (b.val[i, b.fk[i, r_k]] == 0).double().mean().item()
        assert (m['halt_exact'], m['mean_steps'], m['acc_oracle']) == (0.0, k + 1.0, 1.0)
        assert abs(m['acc'] - extra_is_zero) < 1e-12 and 0.02 < m['acc'] < 0.12

        # one step early: read at step k - 1, right only if val(r_k) = 0
        m = depth_metrics(infer(Oracle(arm, halt_shift=-1), b, **STANDARD), b)
        last_is_zero = (b.val[i, r_k] == 0).double().mean().item()
        assert (m['halt_exact'], m['mean_steps'], m['acc_oracle']) == (0.0, k - 1.0, 1.0)
        assert abs(m['acc'] - last_is_zero) < 1e-12

        # never: the rollout runs to T_max and the answer is read there
        m = depth_metrics(infer(Oracle(arm, never_halts=True), b, **STANDARD), b)
        assert (m['halt_exact'], m['mean_steps'], m['acc_oracle']) == (0.0, 16.0, 1.0)
        assert m['acc'] < 0.15

    # the stop field of the per-hop tables is wrong exactly at the last hop when the signal is late
    m = depth_metrics(infer(Oracle('cot_hard', halt_shift=1), b, **STANDARD), b)
    assert m['hop_acc_gold']['stop'] == [1.0] * (k - 1) + [0.0] and m['hop_acc_gold']['acc'] == [1.0] * k


def test_an_error_at_one_hop_shows_as_drift_in_the_closed_loop_only():
    k, j = 6, 3                                         # the accumulator goes wrong on the transition into r_3
    b = fixed_depth(k, n=50)
    fault = b.sig[torch.arange(len(b)), b.chain[:, j - 1]]
    for arm in ('cot_hard', 'stepjepa'):
        m = depth_metrics(infer(Oracle(arm, acc_fault_sig=fault), b, **STANDARD), b)
        assert m['hop_acc_gold']['acc'] == [1.0] * (j - 1) + [0.0] + [1.0] * (k - j)
        assert m['hop_acc_loop']['acc'] == [1.0] * (j - 1) + [0.0] * (k - j + 1)
        assert m['hop_acc_loop']['sig'] == [1.0] * k and m['hop_acc_loop']['stop'] == [1.0] * k
        assert (m['acc'], m['acc_oracle'], m['halt_exact']) == (0.0, 0.0, 1.0)
        if arm == 'stepjepa':
            cos = np.array(m['hop_cos_loop'])
            assert np.allclose(cos[:j - 1], 1) and (cos[j - 1:] < 1 - 1e-6).all()
            cos = np.array(m['hop_cos_gold'])
            assert np.allclose(np.delete(cos, j - 1), 1) and cos[j - 1] < 1 - 1e-6


def test_loop_node_rounds():
    k = 5
    b = fixed_depth(k, n=30)
    m = depth_metrics(infer(Oracle('loop_node'), b, **STANDARD), b)
    assert m['acc_by_round'] == [0.0] * (k - 1) + [1.0] * (14 - k + 1)      # round n solves depth <= n
    assert (m['acc'], m['acc_oracle']) == (1.0, 1.0)
    # the oracle-step number is read after exactly k + 1 rounds
    assert depth_metrics(infer(Oracle('loop_node', round_delay=1), b, **STANDARD), b)['acc_oracle'] == 1.0
    m = depth_metrics(infer(Oracle('loop_node', round_delay=2), b, **STANDARD), b)
    assert (m['acc'], m['acc_oracle']) == (1.0, 0.0)
    # the primary number is read after the last round: 14, and 24 under the extended budget
    b = fixed_depth(12, n=30)
    assert depth_metrics(infer(Oracle('loop_node', round_delay=2), b, **STANDARD), b)['acc'] == 1.0
    assert depth_metrics(infer(Oracle('loop_node', round_delay=3), b, **STANDARD), b)['acc'] == 0.0
    assert depth_metrics(infer(Oracle('loop_node', round_delay=12), b, **EXTENDED), b)['acc'] == 1.0


def test_evaluate_pools_chunks_and_depths():
    sets = {k: fixed_depth(k, n=23) for k in (2, 5)}
    for chunk in (250, 7):
        out = evaluate(Oracle('stepjepa'), sets, **STANDARD, chunk=chunk)
        assert all(m['n'] == 23 and m['acc'] == 1.0 and m['halt_exact'] == 1.0 for m in out['depth'].values())
        assert out['health']['gold_dec'] == dict.fromkeys(FIELDS, 1.0)
        assert out['health']['n_gold'] == 23 * (3 + 6) * 2 and out['health']['n_pred'] == 23 * (2 + 5) * 2


def test_whole_test_evaluation_with_oracles_on_the_real_test_sets():
    """End to end through evaluate_on_test, on the real test sets: an exact walk is at 100% at every depth
    under the budgets of the spec, re-rooted queries included. No trained model is involved."""
    real_load, real_model = evaluation.torch.load, evaluation.RelModel
    evaluation.torch.load = lambda path: {'config': dict(d=8, layers=1, heads=4, mlp_ratio=1, K=2, M=1), 'model': None}
    evaluation.RelModel = lambda arm, **kwargs: Oracle(arm)
    try:
        with tempfile.TemporaryDirectory() as out:
            for arm in ('direct', 'loop_node', 'cot_hard', 'stepjepa'):
                result = evaluation.evaluate_on_test(arm, 0, out)
                assert list(result['depth']) == [str(k) for k in (1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20)]
                for k, m in result['depth'].items():
                    assert m['n'] == 1000 and m['acc'] == 1.0, (arm, k)
                    if arm != 'direct':
                        assert m['acc_oracle'] == 1.0
                    if arm in ('cot_hard', 'stepjepa'):
                        assert m['halt_exact'] == 1.0 and m['mean_steps'] == float(k)
                        assert m['hop_acc_loop'] == ones(int(k)) and m['hop_acc_gold'] == ones(int(k))
                assert result['trained'] is True
                assert all(agg['acc'] == 1.0 for agg in result['aggregate'].values())
                assert set(result['rerooted']) == {'8', '10', '12', '16', '20'}
                for by_j in result['rerooted'].values():
                    assert all(m['n'] == 1000 and m['acc'] == 1.0 for m in by_j.values())
                    if arm in ('cot_hard', 'stepjepa'):
                        assert all(m['halt_exact'] == 1.0 for m in by_j.values())
    finally:
        evaluation.torch.load, evaluation.RelModel = real_load, real_model
