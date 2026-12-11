"""Backbone tests: the role masks, the row cache and the initialisation rules of SPEC.md section 3.

The fast paths of model.py are compared, in double precision, with the naive joint masked forward of
tests/reference.py. The spec asks for agreement to 1e-5; double precision allows 1e-9."""
import numpy as np
import torch

import reference
import relchain as rc
from model import ARMS, LATENT_ARMS, NO_DECODER, ROW_ARMS, RelModel, unit_norm

TOL = 1e-9


def make(arm, seed=0):
    torch.manual_seed(seed)
    return RelModel(arm).double()


def batch(n=4, seed=0):
    return rc.sample_train(np.random.default_rng(seed), n)


def rows_of(b):
    return b.sig, b.val, b.stop, b.fk


def random_latents(*shape, seed=0):
    return unit_norm(torch.randn(*shape, generator=torch.Generator().manual_seed(seed), dtype=torch.double))


def other_database(b, seed=99):
    """The same queries placed in front of entirely different rows."""
    other = batch(len(b), seed)
    assert not torch.equal(other.sig, b.sig)
    return other


def close(a, b, tol=TOL):
    return (a - b).abs().max().item() <= tol


# ---- row pass ----

def test_row_pass_matches_reference():
    b = batch()
    with torch.no_grad():
        model = make('direct')
        fast = model.row_logits(*rows_of(b))
        assert all(close(fast[i], reference.row_logits(model, b, i)) for i in range(len(b)))
        model = make('direct_x2')
        assert len(model.layers) == 8
        fast = model.row_logits(*rows_of(b))
        assert all(close(fast[i], reference.row_logits(model, b, i)) for i in range(len(b)))
        model = make('loop_node')
        assert len(model.layers) == 1
        fast = model.loop_logits(*rows_of(b), 7)
        assert all(close(fast[i], reference.loop_logits(model, b, i, 7)) for i in range(len(b)))
        # the rounds are a prefix-consistent iteration of one layer
        assert torch.equal(model.loop_logits(*rows_of(b), 3), fast[:, :3])


def test_relational_heads_follow_the_foreign_keys():
    """Row i's state may depend on another row only through the edges the heads allow. With the global
    heads silenced, one layer lets information travel exactly one hop along fk, in either direction."""
    b = batch(1)
    model = make('loop_node')
    layer = model.layers[0]
    with torch.no_grad():
        g = 2 * layer.dh
        layer.v.weight[-g:] = 0                         # global heads return nothing
        layer.v.bias[-g:] = 0
        base = model.loop_logits(*rows_of(b), 1)[0, 0]
        fk = b.fk[0]
        for j in range(rc.N_ROWS):
            val = b.val.clone()
            val[0, j] = (val[0, j] + 1) % rc.N_VAL
            changed = (model.loop_logits(b.sig, val, b.stop, b.fk, 1)[0, 0] - base).abs().amax(1) > 1e-12
            neighbours = (torch.arange(rc.N_ROWS) == j) | (fk == j)
            neighbours[fk[j]] = True                    # j's own target sees it through the reverse head
            assert torch.equal(changed, neighbours), j


# ---- role masks and the row cache ----

def test_rows_do_not_depend_on_other_tokens():
    b = batch(2)
    model = make('stepjepa')
    N, K = rc.N_ROWS, model.K
    with torch.no_grad():
        for i in range(len(b)):
            alone = reference.joint_forward(model, reference.row_tokens(model, b, i), reference.role_masks(b.fk[i], {}, {}))
            _, _, with_latents = reference.predict(model, b, i, random_latents(K, model.d, seed=1))
            _, _, other_latents = reference.predict(model, b, i, random_latents(K, model.d, seed=2))
            _, with_content = reference.encode_step(model, b, i, b.states[i, 0])
            # bit-identical whatever the other tokens hold; present or absent changes the size of the
            # matrix products and with it, at most, their rounding
            assert torch.equal(with_latents, other_latents)
            assert close(alone, with_latents, 1e-12) and close(alone, with_content, 1e-12)


def test_cache_does_not_depend_on_the_query():
    b = rc.sample(np.random.default_rng(3), np.full(4, 6))
    other_start = rc.reroot(b, 2)
    assert not torch.equal(b.start, other_start.start)
    model = make('stepjepa')
    with torch.no_grad():
        for (k1, v1), (k2, v2) in zip(model.encode_rows(*rows_of(b)), model.encode_rows(*rows_of(other_start))):
            assert torch.equal(k1, k2) and torch.equal(v1, v2)


def predictor_outputs(model, b, db, z_prev, cached):
    if cached:
        return model.predict(model.encode_rows(*rows_of(b)), db, z_prev)
    outs = [reference.predict(model, b, i, z)[:2] for i, z in zip(db.tolist(), z_prev)]
    return torch.stack([z for z, _ in outs]), torch.stack([done for _, done in outs])


def test_cached_predictor_matches_joint_forward_in_outputs_and_gradients():
    b = batch(3)
    model = make('stepjepa')
    assert model.M == 2
    db = torch.tensor([0, 0, 0, 1, 1, 2, 2])            # at least two transitions per database
    z_prev = random_latents(len(db), model.K, model.d)
    weight = torch.randn(len(db), model.K, model.d, generator=torch.Generator().manual_seed(5), dtype=torch.double)

    grads = []
    for cached in (True, False):
        z, done = predictor_outputs(model, b, db, z_prev, cached)
        model.zero_grad()
        ((z * weight).sum() + done.sum()).backward()
        grads.append({name: p.grad.clone() for name, p in model.named_parameters() if p.grad is not None})
        if cached:
            z_cached, done_cached = z.detach(), done.detach()
    assert close(z_cached, z.detach()) and close(done_cached, done.detach())

    assert grads[0].keys() == grads[1].keys()
    for name in grads[0]:
        scale = grads[1][name].abs().max().item()
        assert close(grads[0][name], grads[1][name], 1e-9 * max(scale, 1e-3)), name
    # the cache is not detached: the loss reaches the row encoder through it
    for name in ('emb_sig.weight', 'emb_val.weight', 'emb_stop.weight', 'e_row', 'layers.0.q.weight', 'layers.2.fc1.weight'):
        assert grads[0][name].abs().max() > 1e-6, name


def test_step_encoder_sees_no_rows():
    b = batch()
    model = make('stepjepa')
    with torch.no_grad():
        fast = model.encode_steps(b.states[:, 0])
        other = other_database(b)
        for i in range(len(b)):
            assert close(fast[i], reference.encode_step(model, b, i, b.states[i, 0])[0])
            assert close(fast[i], reference.encode_step(model, other, i, b.states[i, 0])[0])
        # all four fields are read
        for f in range(4):
            states = b.states[:, 0].clone()
            states[:, f] = (states[:, f] + 1) % 2
            assert not close(model.encode_steps(states), fast, 1e-3)


def test_decoder_and_readout_see_no_rows():
    b = batch()
    model = make('stepjepa')
    z = random_latents(len(b), model.K, model.d)
    with torch.no_grad():
        fields, answer = model.decode(z), model.readout(z)
        other = other_database(b)
        for i in range(len(b)):
            for database in (b, other):                 # perturbing the rows changes nothing
                assert all(close(fast[i], slow) for fast, slow in zip(fields, reference.decode(model, database, i, z[i])))
                assert close(answer[i], reference.readout(model, database, i, z[i]))
        assert [f.shape[1] for f in fields] == [rc.N_SIG, rc.N_VAL, rc.N_VAL, 2] and answer.shape[1] == rc.N_VAL


def test_cot_step_matches_reference_and_reads_the_rows():
    b = batch()
    model = make('cot_hard')
    db = torch.tensor([0, 1, 1, 2, 3, 3])
    states = torch.stack([b.states[i, t] for i, t in zip(db.tolist(), [0, 0, 1, 0, 0, 1])])
    with torch.no_grad():
        fast = model.cot_step(model.encode_rows(*rows_of(b)), db, states)
        for p, i in enumerate(db.tolist()):
            assert all(close(f[p], slow) for f, slow in zip(fast, reference.cot_step(model, b, i, states[p])))
        other = other_database(b)
        changed = model.cot_step(model.encode_rows(*rows_of(other)), db, states)
        assert not close(fast[0], changed[0], 1e-3)


# ---- construction ----

def test_shared_modules_start_identical_in_every_arm():
    shared = ('emb_sig.', 'emb_val.', 'emb_stop.', 'e_row', 'layers.', 'ln_f.')
    reference_state = make('stepjepa', seed=7).state_dict()
    for arm in ARMS:
        state = make(arm, seed=7).state_dict()
        names = [n for n in state if n.startswith(shared)]
        common = [n for n in names if n in reference_state]
        # loop_node has one layer and direct_x2 eight; the layers they share with the others are equal
        assert len(common) == len(names) or arm == 'direct_x2'
        assert all(torch.equal(state[n], reference_state[n]) for n in common), arm
        assert any(n.startswith('layers.0.') for n in common)
    assert not torch.equal(make('stepjepa', seed=8).state_dict()['emb_sig.weight'], reference_state['emb_sig.weight'])


def test_initialisation_and_modules_per_arm():
    model = make('stepjepa')
    assert model.w_in.bias is None and model.w_out.bias is None
    for vectors in (model.emb_sig.weight, model.emb_val.weight, model.f_field, model.e_slot, model.pool_q, model.u0):
        assert 0.8 < vectors.std().item() < 1.2                         # N(0, 1)
    assert tuple(model.u0.shape) == (2, 128) and len(model.layers) == 4
    for arm in ARMS:
        names = {n.split('.')[0] for n, _ in make(arm).named_parameters()}
        assert ('row_head' in names) == (arm in ROW_ARMS)
        assert ('w_in' in names) == (arm in LATENT_ARMS)
        assert ('emb_acc' in names) == (arm == 'cot_hard')              # its own table for acc
        has_decoder = arm in LATENT_ARMS and arm not in NO_DECODER
        assert ('e_canv' in names) == has_decoder
        assert ('field_heads' in names) == (has_decoder or arm == 'cot_hard')
