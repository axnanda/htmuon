"""Review probes: side channels. Row order, batch composition, the depth, gold states the model must not
have seen, and at inference every field of an example that the arm's inference procedure may not use.

    OMP_NUM_THREADS=1 python3 tests/review_model-leaks/test_leaks_side_channels.py
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT), str(ROOT / 'tests')]

import numpy as np
import torch

import relchain as rc
from evaluate import infer
from model import ARMS, LATENT_ARMS, ROW_ARMS, RelModel
from objectives import compute_loss, predictor_passes, step_index

torch.set_num_threads(1)
TOL = 1e-10
T_MAX, ROUNDS = 8, 8


def make(arm, seed=0):
    torch.manual_seed(seed)
    return RelModel(arm).double()


def rows_of(b):
    return b.sig, b.val, b.stop, b.fk


def replace(b, **changes):
    return rc.Batch(**{**vars(b), **changes})


def permuted(b, seed=0):
    """The same examples with the rows of every database stored in another order."""
    g = torch.Generator().manual_seed(seed)
    perm = torch.stack([torch.randperm(rc.N_ROWS, generator=g) for _ in range(len(b))])    # new position -> old row
    inverse = perm.argsort(1)                                                              # old row -> new position
    moved = {name: getattr(b, name).gather(1, perm) for name in ('sig', 'val', 'stop', 'row_depth', 'row_answer')}
    chain = torch.where(b.chain >= 0, inverse.gather(1, b.chain.clamp(min=0)), -1)
    return replace(b, **moved, fk=inverse.gather(1, b.fk.gather(1, perm)), chain=chain, start=chain[:, 0]), perm


def loss_of(model, b, rounds=6):
    return compute_loss(model, b, lam_j=0.7, generator=torch.Generator().manual_seed(0), max_depth=4, rounds=rounds)[0]


# ---- rows are a set ----

def test_row_order_carries_no_information():
    b = rc.sample_train(np.random.default_rng(0), 6)
    p, perm = permuted(b)
    assert not torch.equal(p.fk, b.fk)
    # the permuted example is a valid example of the same query
    i = torch.arange(len(b))
    assert torch.equal(p.sig[i, p.start], b.sig[i, b.start]) and torch.equal(p.fk[i, p.start], p.chain[:, 1])
    with torch.no_grad():
        for arm in ARMS:
            model = make(arm)
            assert abs(loss_of(model, b) - loss_of(model, p)) < TOL, arm
            if arm in ('direct', 'direct_x2'):
                logits = model.row_logits(*rows_of(b))
                assert (model.row_logits(*rows_of(p)) - logits.gather(1, perm[:, :, None].expand(-1, -1, rc.N_VAL))).abs().max() < TOL
            elif arm == 'loop_node':
                logits = model.loop_logits(*rows_of(b), 5)
                index = perm[:, None, :, None].expand(-1, 5, -1, rc.N_VAL)
                assert (model.loop_logits(*rows_of(p), 5) - logits.gather(2, index)).abs().max() < TOL


def test_inference_is_the_same_under_a_row_permutation():
    for arm in ARMS:
        b = rc.sample(np.random.default_rng(1), np.full(6, 3))
        p, _ = permuted(b, seed=1)
        model = make(arm)
        with torch.no_grad():
            first, second = infer(model, b, T_MAX, ROUNDS), infer(model, p, T_MAX, ROUNDS)
        assert first.keys() == second.keys()
        for name in first:
            if first[name].dtype == torch.double:
                assert (first[name] - second[name]).abs().max() < TOL, (arm, name)
            else:
                assert torch.equal(first[name], second[name]), (arm, name)


# ---- no statistics shared across a batch ----

def test_an_example_does_not_depend_on_its_batch():
    b = rc.sample(np.random.default_rng(2), np.full(5, 3))
    for arm in ARMS:
        model = make(arm)
        with torch.no_grad():
            together = infer(model, b, T_MAX, ROUNDS)
            for i in range(len(b)):
                alone = infer(model, b.take(slice(i, i + 1)), T_MAX, ROUNDS)
                for name in together:
                    if together[name].dtype == torch.double:
                        assert (together[name][i] - alone[name][0]).abs().max() < TOL, (arm, name)
                    else:
                        assert torch.equal(together[name][i], alone[name][0]), (arm, name)


def training_predictions(model, b, s_ro=3):
    rows = model.encode_rows(*rows_of(b))
    sb, st, tgt = step_index(b.depth)
    z = model.encode_steps(b.states[sb, st])
    (z_base, done_base), (z_ro, done_ro) = predictor_passes(model, rows, z, sb, st, tgt, s_ro)
    return sb[tgt], st[tgt], torch.cat([z_base.flatten(1), done_base[:, None]], 1), torch.cat([z_ro.flatten(1), done_ro[:, None]], 1)


def test_training_predictions_do_not_depend_on_the_batch_or_on_the_depth():
    """The base pass and the rollout of an example are the same alone, in a mixed-depth batch, and when
    the example is declared shallower than it is: nothing the predictor is given depends on the depth."""
    b = rc.sample(np.random.default_rng(3), np.array([4, 2, 4, 1, 3, 4]))
    model = make('stepjepa')
    with torch.no_grad():
        pb, pt, base, final = training_predictions(model, b)
        for i in range(len(b)):
            _, _, base_i, final_i = training_predictions(model, b.take(slice(i, i + 1)))
            assert (base[pb == i] - base_i).abs().max() < TOL and (final[pb == i] - final_i).abs().max() < TOL

        cut = 2                                         # the depth-4 examples, declared to have depth 2
        deep = (b.depth == 4).nonzero().squeeze(1)
        short = b.take(deep)
        short = replace(short, depth=torch.full_like(short.depth, cut), states=short.states[:, :cut + 1], chain=short.chain[:, :cut + 1])
        qb, qt, base_s, final_s = training_predictions(model, short)
        for n, i in enumerate(deep.tolist()):
            keep = (pb == i) & (pt <= cut)
            assert (base[keep] - base_s[qb == n]).abs().max() < TOL
            assert (final[keep] - final_s[qb == n]).abs().max() < TOL


# ---- which gold states a prediction has seen ----

def test_gold_states_seen_by_each_training_prediction():
    """Base pass: step t has seen s_{t-1} and nothing else. Final rollout with S_ro = 3: step t has seen
    s_{max(t-3, 0)} and nothing else. In particular no prediction has seen its own target s_t."""
    b = rc.sample(np.random.default_rng(4), np.array([4, 4, 3, 2, 1]))
    model = make('stepjepa')
    with torch.no_grad():
        pb, pt, base, final = training_predictions(model, b)
        for i in range(len(b)):
            for j in range(int(b.depth[i]) + 1):
                states = b.states.clone()
                states[i, j] = (states[i, j] + 1) % 2   # another value in every field of s_j
                _, _, base_c, final_c = training_predictions(model, replace(b, states=states))
                moved_base = (base_c - base).abs().amax(1) > 0
                moved_final = (final_c - final).abs().amax(1) > 0
                assert torch.equal(moved_base, (pb == i) & (pt - 1 == j)), (i, j)
                assert torch.equal(moved_final, (pb == i) & ((pt - 3).clamp(min=0) == j)), (i, j)


def test_readout_and_decoder_inputs_in_training():
    """The answer term reads the final-rollout latent of step k and the gold latent of step k, in example
    order, and nothing else; the decoder reads latents only. Captured at the model's own entry points."""
    b = rc.sample(np.random.default_rng(5), np.array([3, 1, 4, 2, 4]))
    model = make('stepjepa')
    seen = {}
    readout, decode = model.readout, model.decode
    model.readout = lambda z: seen.setdefault('readout', z) is None or readout(z)
    model.decode = lambda z: seen.setdefault('decode', z) is None or decode(z)
    with torch.no_grad():
        loss_of(model, b)
        pb, pt, base, final = training_predictions(model, b)
        sb, st, tgt = step_index(b.depth)
        z = model.encode_steps(b.states[sb, st])
    K, d = model.K, model.d
    last = pt == b.depth[pb]
    assert torch.equal(pb[last], torch.arange(len(b)))
    from_rollout, from_gold = seen['readout'].split(len(b))
    assert (from_rollout.flatten(1) - final[last, :K * d]).abs().max() < TOL
    assert (from_gold - z[tgt[last]]).abs().max() < TOL
    assert seen['readout'].shape == (2 * len(b), K, d)
    n_states, n_steps, n_redone = len(sb), len(tgt), int((pt >= 2).sum())
    assert seen['decode'].shape == (n_states + n_steps + n_redone, K, d)
    assert (seen['decode'][:n_states] - z).abs().max() < TOL
    assert (seen['decode'][n_states:n_states + n_steps].flatten(1) - base[:, :K * d]).abs().max() < TOL
    assert (seen['decode'][n_states + n_steps:].flatten(1) - final[pt >= 2, :K * d]).abs().max() < TOL


# ---- inference sees only what the arm is allowed to see ----

def scrambled(b, keep, seed=0):
    """Every field not in keep replaced by other valid values."""
    g = torch.Generator().manual_seed(seed)

    def other(x, high):
        return torch.where(x >= 0, (x + torch.randint(1, high, x.shape, generator=g)) % high, x)

    changes = {
        'start': other(b.start, rc.N_ROWS), 'chain': other(b.chain, rc.N_ROWS), 'answer': other(b.answer, rc.N_VAL),
        'row_depth': other(b.row_depth.clamp(max=30), 30), 'row_answer': other(b.row_answer, rc.N_VAL),
        'states_after_0': torch.cat([b.states[:, :1], torch.stack([other(b.states[..., 1:, f], h) for f, h in
                                                                    enumerate((rc.N_SIG, rc.N_VAL, rc.N_VAL, 2))], -1)], 1),
    }
    changes['states'] = changes.pop('states_after_0')
    return replace(b, **{name: value for name, value in changes.items() if name not in keep})


def test_inference_uses_only_the_database_and_the_query():
    """Primary predictions and the halting step are bit-identical when every gold field the arm must not
    use is replaced: the row arms read the rows at `start`; the step-wise arms read the rows and s_0."""
    k = 3
    b = rc.sample(np.random.default_rng(6), np.full(8, k))
    for arm in ARMS:
        model = make(arm)
        other = scrambled(b, keep=('start',) if arm in ROW_ARMS else ())
        assert not torch.equal(other.answer, b.answer) and not torch.equal(other.states[:, 1:], b.states[:, 1:])
        with torch.no_grad():
            first, second = infer(model, b, T_MAX, ROUNDS), infer(model, other, T_MAX, ROUNDS)
        blind = {'pred', 'pred_oracle', 'halt', 'by_round', 'z_loop'} & first.keys()
        assert 'pred' in blind
        for name in blind:
            assert torch.equal(first[name], second[name]), (arm, name)
        # the true depth reaches only the oracle and the diagnostics: declared one hop shallower, the
        # primary prediction and the halting step stay the same
        shallow = replace(b, depth=b.depth - 1, states=b.states[:, :k], chain=b.chain[:, :k])
        with torch.no_grad():
            third = infer(model, shallow, T_MAX, ROUNDS)
        for name in {'pred', 'halt', 'by_round'} & first.keys():
            assert torch.equal(first[name], third[name]), (arm, name)
        if arm in LATENT_ARMS:
            # and the step-wise arms do read s_0
            states = b.states.clone()
            states[:, 0, 0] = b.sig[torch.arange(len(b)), b.chain[:, 1]]
            with torch.no_grad():
                assert not torch.equal(infer(model, replace(b, states=states), T_MAX, ROUNDS)['z_loop'], first['z_loop'])


def test_training_losses_use_only_their_own_supervision():
    b = rc.sample_train(np.random.default_rng(7), 8)
    for arm in ARMS:
        model = make(arm)
        if arm in ROW_ARMS:         # dense row labels only: no query, no step states
            other = scrambled(b, keep=('row_depth', 'row_answer'))
            other = replace(other, depth=b.depth.flip(0))
        else:                       # the steps of one query: no row labels, no row index of the chain
            other = scrambled(b, keep=('states', 'answer'))
        with torch.no_grad():
            assert loss_of(model, b) == loss_of(model, other), arm


if __name__ == '__main__':
    for name, function in list(vars().items()):
        if name.startswith('test_'):
            function()
            print('PASS', name, flush=True)
