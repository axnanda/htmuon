"""Review probes: who can influence whom, measured on model.py itself (not on tests/reference.py).

Influence is read from exact autograd zeros in double precision: an output has a zero gradient with
respect to an input exactly when no computational path joins them. Run directly:

    OMP_NUM_THREADS=1 python3 tests/review_model-leaks/test_leaks_dependencies.py
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path[:0] = [str(ROOT), str(ROOT / 'tests')]

import numpy as np
import torch

import relchain as rc
from model import ARMS, RelModel, relational_bias, unit_norm

torch.set_num_threads(1)
N = rc.N_ROWS


def make(arm, seed=0):
    torch.manual_seed(seed)
    return RelModel(arm).double()


def batch(n=3, seed=0):
    return rc.sample_train(np.random.default_rng(seed), n)


def rows_of(b):
    return b.sig, b.val, b.stop, b.fk


def latents(*shape, seed=0):
    g = torch.Generator().manual_seed(seed)
    return unit_norm(torch.randn(*shape, generator=g, dtype=torch.double))


def keep_heads(model, keep):
    """Silence every head not in keep by zeroing its value projection, in every layer."""
    with torch.no_grad():
        for layer in model.layers:
            for h in range(4):
                if h not in keep:
                    layer.v.weight[h * layer.dh:(h + 1) * layer.dh] = 0
                    layer.v.bias[h * layer.dh:(h + 1) * layer.dh] = 0


def influence(outputs, inputs, of=None):
    """outputs: (n_out, ...) built from the leaf inputs (n_in, ...). Returns the boolean matrix
    [output i has a non-zero gradient with respect to input j]. With of = b the inputs are (B, n_in, ...)
    and only the entries of batch element b are reported."""
    g = torch.Generator().manual_seed(1)
    weight = torch.randn(outputs.shape, generator=g, dtype=outputs.dtype)
    rows = []
    for i in range(len(outputs)):
        grad, = torch.autograd.grad((outputs[i] * weight[i]).sum(), inputs, retain_graph=True)
        if of is not None:
            grad = grad[of]
        rows.append(grad.flatten(1).abs().amax(1) > 0)
    return torch.stack(rows)


def walk(fk, hops):
    """reach[i, j]: row j is one of i, fk(i), ..., fk^hops(i)."""
    reach = torch.eye(len(fk), dtype=torch.bool)
    row = torch.arange(len(fk))
    for _ in range(hops):
        row = fk[row]
        reach[torch.arange(len(fk)), row] = True
    return reach


def row_states(model, tokens, fk, n_layers):
    bias = relational_bias(fk, tokens.dtype)
    h = tokens
    for layer in model.layers[:n_layers]:
        h, _ = layer.rows(h, fk, bias)
    return h


# ---- the structural heads ----

def test_head_0_reads_the_foreign_key_target_and_head_1_the_rows_that_point_here():
    b = batch(1)
    fk = b.fk[0]
    for n_layers in (1, 2, 4):
        model = make('direct')
        keep_heads(model, {0})
        tokens = model._row_tokens(b.sig, b.val, b.stop).detach().requires_grad_()
        got = influence(row_states(model, tokens, b.fk, n_layers)[0], tokens, of=0)
        # only head 0: row i hears from the rows on its own walk, exactly n_layers hops deep
        assert torch.equal(got, walk(fk, n_layers)), n_layers

        model = make('direct')
        keep_heads(model, {1})
        tokens = model._row_tokens(b.sig, b.val, b.stop).detach().requires_grad_()
        got = influence(row_states(model, tokens, b.fk, n_layers)[0], tokens, of=0)
        # only head 1: row i hears from the rows whose walk reaches i within n_layers hops
        assert torch.equal(got, walk(fk, n_layers).T), n_layers


def test_global_heads_stay_inside_one_database():
    b = batch(3)
    model = make('direct')
    tokens = model._row_tokens(b.sig, b.val, b.stop).detach().requires_grad_()
    states = row_states(model, tokens, b.fk, 4)
    for i in range(len(b)):
        got = influence(states[i], tokens)            # (N rows of database i, databases)
        assert got[:, i].all() and not got[:, [j for j in range(len(b)) if j != i]].any()
    # within a database every row hears from every row
    g, = torch.autograd.grad(states[0, 5].sum(), tokens)
    assert (g[0].abs().amax(1) > 0).all()


def test_cache_layer_l_holds_an_l_hop_lookahead():
    """What a token can read from the rows at layer l. Along the foreign keys alone (head 0, the other
    heads silenced) the keys and values of row i there depend on exactly i, fk(i), ..., fk^l(i): the
    last layer hands every reader a 3-hop lookahead from the row it attends to."""
    b = batch(1)
    model = make('stepjepa')
    keep_heads(model, {0})
    tokens = model._row_tokens(b.sig, b.val, b.stop).detach().requires_grad_()
    model._row_tokens = lambda *_: tokens
    cache = model.encode_rows(*rows_of(b))
    assert len(cache) == 4
    for l, (k, v) in enumerate(cache):
        assert k.shape == v.shape == (1, 2, N, 32)
        got = influence(torch.cat([k[0], v[0]], -1).transpose(0, 1), tokens, of=0)
        assert torch.equal(got, walk(b.fk[0], l)), l


# ---- the roles: every output depends on its own example only ----

def test_predictor_reads_its_own_database_and_latent_only():
    b = batch(3)
    model = make('stepjepa')
    tokens = model._row_tokens(b.sig, b.val, b.stop).detach().requires_grad_()
    model._row_tokens = lambda *_: tokens
    db = torch.tensor([0, 0, 1, 2, 2, 2])
    z_prev = latents(len(db), model.K, model.d).requires_grad_()
    z, done = model.predict(model.encode_rows(*rows_of(b)), db, z_prev)
    out = torch.cat([z.flatten(1), done[:, None]], 1)

    on_latents = influence(out, z_prev)
    assert torch.equal(on_latents, torch.eye(len(db), dtype=torch.bool))
    on_rows = influence(out, tokens)                    # (transitions, databases)
    assert torch.equal(on_rows, db[:, None] == torch.arange(len(b)))
    # every row of the own database and both committed slots are visible, to the latent and to the halting logit
    # (a latent sums to zero, so it is projected on a random direction, not summed)
    direction = torch.randn(model.d, generator=torch.Generator().manual_seed(2), dtype=torch.double)
    for p in (0, 3):
        for scalar in ((z[p] @ direction).sum(), done[p]):
            g_rows, g_lat = torch.autograd.grad(scalar, (tokens, z_prev), retain_graph=True)
            assert (g_rows[db[p]].abs().amax(1) > 1e-8).all() and (g_lat[p].abs().amax(1) > 1e-8).all()
    # each draft slot hears the other one (draft -> draft), and the second draft pass is the one that is read
    for k in range(model.K):
        g_u0, g_draft = torch.autograd.grad(z[0, k] @ direction, (model.u0, model.e_draft), retain_graph=True)
        assert (g_u0.abs().amax(1) > 1e-8).all() and g_draft.abs().max() > 1e-8
    # rows hear nothing but rows: the cache has no path from any latent
    cache = model.encode_rows(*rows_of(b))
    for k, v in cache:
        assert torch.autograd.grad(k.sum() + v.sum(), z_prev, allow_unused=True)[0] is None


def test_latents_leave_the_parameter_free_layer_norm():
    """E and P hand out LN(.) vectors: zero mean and unit variance in every slot, with no learned scale."""
    b = batch(4)
    model = make('stepjepa')
    with torch.no_grad():
        model.ln_f.weight.mul_(3.0)                     # a learned scale upstream must not show in a latent
        z = model.encode_steps(b.states[:, 0])
        z_hat, _ = model.predict(model.encode_rows(*rows_of(b)), torch.arange(len(b)), z)
        for latent in (z, z_hat):
            assert latent.shape == (len(b), model.K, model.d)
            assert latent.mean(-1).abs().max() < 1e-12 and (latent.var(-1, unbiased=False) - 1).abs().max() < 1e-4


def test_decoder_and_readout_read_their_own_latent_only():
    model = make('stepjepa')
    z = latents(5, model.K, model.d).requires_grad_()
    fields, answer = model.decode(z), model.readout(z)
    for out in (*fields, answer):
        assert torch.equal(influence(out, z), torch.eye(5, dtype=torch.bool))
        g, = torch.autograd.grad(out[0].sum(), z, retain_graph=True)
        assert (g[0].abs().amax(1) > 0).all()           # both slots are read
    # canvas -> canvas: the logits of one field move with the canvas token of every field
    for f in range(4):
        g, = torch.autograd.grad(fields[f].sum(), model.f_field, retain_graph=True)
        assert (g.abs().amax(1) > 0).all()
    # nothing but the latent enters: the row embeddings receive no gradient at all
    model.zero_grad()
    (sum(f.sum() for f in fields) + answer.sum()).backward()
    for name in ('emb_sig.weight', 'emb_val.weight', 'emb_stop.weight', 'e_row', 'u0', 'pool_q', 'e_step', 'e_draft'):
        assert model.get_parameter(name).grad is None, name


def test_step_encoder_and_cot_step_read_their_own_state_only():
    b = batch(4)
    model = make('stepjepa')
    with torch.no_grad():
        base = model.encode_steps(b.states[:, 0])
        for j in range(len(b)):
            for f in range(4):
                states = b.states[:, 0].clone()
                states[j, f] = (states[j, f] + 1) % 2
                changed = (model.encode_steps(states) - base).abs().amax((1, 2)) > 0
                assert torch.equal(changed, torch.arange(len(b)) == j)

    model = make('cot_hard')
    tokens = model._row_tokens(b.sig, b.val, b.stop).detach().requires_grad_()
    model._row_tokens = lambda *_: tokens
    db = torch.tensor([0, 1, 1, 3])
    states = torch.stack([b.states[i, t] for i, t in zip(db.tolist(), (0, 0, 1, 0))])
    out = torch.cat(model.cot_step(model.encode_rows(*rows_of(b)), db, states), 1)
    assert torch.equal(influence(out, tokens), db[:, None] == torch.arange(len(b)))
    with torch.no_grad():
        for j in range(len(db)):
            for f in range(4):
                other = states.clone()
                other[j, f] = (other[j, f] + 1) % 2
                moved = (torch.cat(model.cot_step(model.encode_rows(*rows_of(b)), db, other), 1) - out).abs().amax(1) > 0
                assert torch.equal(moved, torch.arange(len(db)) == j)


# ---- no hidden state ----

def test_models_hold_no_state_between_calls():
    b = batch(4)
    for arm in ARMS:
        model = make(arm)
        assert not list(model.buffers())                # no running statistics of any kind
        assert not [m for m in model.modules() if isinstance(m, (torch.nn.Dropout, torch.nn.modules.batchnorm._BatchNorm))]
    model = make('stepjepa')
    z = latents(len(b), model.K, model.d)
    db = torch.arange(len(b))
    with torch.no_grad():
        first = model.predict(model.encode_rows(*rows_of(b)), db, z)
        model.eval()
        second = model.predict(model.encode_rows(*rows_of(b)), db, z)       # same call, later and in eval mode
        assert torch.equal(first[0], second[0]) and torch.equal(first[1], second[1])


if __name__ == '__main__':
    for name, function in list(vars().items()):
        if name.startswith('test_'):
            function()
            print('PASS', name, flush=True)
