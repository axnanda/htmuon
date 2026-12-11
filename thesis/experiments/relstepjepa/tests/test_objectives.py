"""Objective tests (SPEC.md sections 5 and 6.1): SIGReg, the rollout shortcut, the stop-gradient, the arm
flags, and every arm's loss against a per-example recomputation on the naive reference."""
import math

import numpy as np
import torch
import torch.nn.functional as F

import reference
import relchain as rc
from model import NO_DECODER, RelModel, unit_norm
from objectives import (LATENT_TERMS, compute_loss, cot_loss, lat_ans_loss, latent_loss, predictor_passes,
                        row_loss, sigreg, step_index)

TOL = 1e-9


def make(arm, seed=0):
    torch.manual_seed(seed)
    return RelModel(arm).double()


def batch(n=5, seed=0):
    b = rc.sample_train(np.random.default_rng(seed), n)
    assert len(b.depth.unique()) > 2                    # mixed depths, so the padding logic is exercised
    return b


def generator(seed=0):
    return torch.Generator().manual_seed(seed)


def gradients(model, loss):
    model.zero_grad()
    loss.backward()
    return {name: p.grad.clone() for name, p in model.named_parameters() if p.grad is not None}


def same_gradients(a, b, rel=1e-8):
    assert a.keys() == b.keys()
    for name in a:
        assert (a[name] - b[name]).abs().max() <= rel * max(b[name].abs().max().item(), 1e-3), name


# ---- SIGReg ----

def full_grid_sigreg(v, gen, n_dir=256):
    """The printed formula on the full 17-point grid over [-4, 4], with complex exponentials."""
    u = torch.randn(n_dir, v.shape[1], generator=gen, dtype=v.dtype)
    u = u / u.norm(dim=1, keepdim=True)
    xi = torch.linspace(-4, 4, 17, dtype=v.dtype)
    ecf = torch.exp(1j * (v @ u.T)[:, :, None] * xi).mean(0)            # (n_dir, 17)
    gauss = torch.exp(-xi ** 2 / 2)
    return torch.trapezoid((ecf - gauss).abs() ** 2 * gauss, xi, dim=1).mean()


def gaussian(n, d=128, seed=0, rank=None):
    g = generator(seed)
    if rank is None:
        return torch.randn(n, d, generator=g, dtype=torch.double)
    return torch.randn(n, rank, generator=g, dtype=torch.double) @ torch.randn(rank, d, generator=g, dtype=torch.double)


def test_sigreg_half_grid_equals_full_grid():
    for v in (gaussian(300), unit_norm(gaussian(300, rank=3)), 0.3 * gaussian(50) + 2):
        assert abs(sigreg(v, generator(1)) - full_grid_sigreg(v, generator(1))) < 1e-12
    v = gaussian(10000, d=16)                           # more than one memory chunk
    assert abs(sigreg(v, generator(1)) - full_grid_sigreg(v, generator(1))) < 1e-12


def test_sigreg_scale():
    """Near zero for Gaussian samples, clearly larger for collapsed ones; the values quoted in the spec."""
    value = {name: sigreg(v, generator(2)).item() for name, v in {
        'large': gaussian(20000),
        'n896': unit_norm(gaussian(896)), 'n224': unit_norm(gaussian(224)),
        'rank8': unit_norm(gaussian(896, rank=8)), 'rank1': unit_norm(gaussian(896, rank=1)),
        'identical': unit_norm(gaussian(1)).expand(896, -1),
    }.items()}
    assert value['large'] < 2e-4
    assert abs(value['n896'] - 0.0012) < 0.0004 and abs(value['n224'] - 0.0047) < 0.0015    # about 1 / n
    assert 0.02 < value['rank8'] < 0.06                 # spec: 0.037
    # closed forms for a random direction: rank 1 puts the projections on two points +-c, c ~ N(0, 1)
    s = math.sqrt(2 * math.pi)
    assert abs(value['rank1'] - (s / 2 + s / (2 * math.sqrt(5)) - s / math.sqrt(3))) < 0.06     # 0.367; spec: 0.35
    assert abs(value['identical'] - (s - s / math.sqrt(3))) < 0.08                              # 1.059; spec: 1.05
    assert value['identical'] > value['rank1'] > value['rank8'] > 10 * value['n896']

    v = unit_norm(gaussian(224))
    assert abs(sigreg(v, generator(3), times_n=True) - 224 * sigreg(v, generator(3))) < 1e-12


def test_sigreg_gradients_are_finite():
    for v in (gaussian(256), unit_norm(gaussian(256, rank=1)), unit_norm(gaussian(1)).expand(256, -1).clone(),
              gaussian(256).float()):
        v.requires_grad_()
        sigreg(v, generator(4)).backward()
        assert torch.isfinite(v.grad).all() and v.grad.abs().max() > 0


def test_sigreg_gradient_spreads_collapsed_vectors():
    v = (unit_norm(gaussian(1)) + 0.01 * gaussian(256)).requires_grad_()
    before = sigreg(v, generator(5))
    before.backward()
    after = sigreg(v.detach() - 50 * v.grad, generator(5))
    assert after < before


# ---- step layout and the rollout shortcut ----

def test_step_index_layout():
    depth = torch.tensor([2, 1, 4, 3])
    sb, st, tgt = step_index(depth)
    assert sb.tolist() == [0, 0, 0, 1, 1, 2, 2, 2, 2, 2, 3, 3, 3, 3]
    assert st.tolist() == [0, 1, 2, 0, 1, 0, 1, 2, 3, 4, 0, 1, 2, 3]
    pb, pt = sb[tgt], st[tgt]
    assert pt.tolist() == [1, 2, 1, 1, 2, 3, 4, 1, 2, 3]
    assert torch.equal(sb[tgt - 1], pb) and torch.equal(st[tgt - 1], pt - 1)       # previous state, same example
    later = (pt >= 2).nonzero().squeeze(1)
    assert torch.equal(pb[later - 1], pb[later]) and torch.equal(pt[later - 1], pt[later] - 1)
    assert torch.equal((pt == depth[pb]).nonzero().squeeze(1), torch.tensor([1, 2, 6, 9]))


def test_rollout_recomputes_only_later_steps():
    """Pass s of the rollout recomputes only the steps t >= s; three naive full passes give the same."""
    b = batch(8)
    model = make('stepjepa')
    with torch.no_grad():
        rows = model.encode_rows(b.sig, b.val, b.stop, b.fk)
        sb, st, tgt = step_index(b.depth)
        z = model.encode_steps(b.states[sb, st])
        pb, pt = sb[tgt], st[tgt]
        first = pt == 1

        naive = [model.predict(rows, pb, z[tgt - 1])]
        for _ in range(2):
            # every step again: step 1 from the gold z_0, step t from the previous pass's step t-1
            inputs = torch.where(first[:, None, None], z[tgt - 1], naive[-1][0].roll(1, 0))
            naive.append(model.predict(rows, pb, inputs))

        for s_ro in (1, 2, 3):
            base, final = predictor_passes(model, rows, z, sb, st, tgt, s_ro)
            for fast, slow in zip(base + final, naive[0] + naive[s_ro - 1]):
                assert (fast - slow).abs().max() < TOL
        # the passes do differ where they should: step t of pass s changes for t >= s only
        moved = [(naive[s][0] - naive[s - 1][0]).abs().amax((1, 2)) > 1e-6 for s in (1, 2)]
        assert torch.equal(moved[0], pt >= 2) and torch.equal(moved[1], pt >= 3)


# ---- every arm's loss against a per-example recomputation ----

def cross_entropy_per_field(logit_sets, states):
    """Mean over steps and the four fields; logit_sets holds one list of four field logits per step."""
    per_field = [F.cross_entropy(torch.stack([lg[f] for lg in logit_sets]), states[:, f]) for f in range(4)]
    return torch.stack(per_field)


def naive_latent_terms(model, b, gen, s_ro=3):
    gold, z, base, final = [], [], [], []               # per step, pooled over examples
    last_gold, last_final = [], []
    for i in range(len(b)):
        k = b.depth[i].item()
        z_i = [reference.encode_step(model, b, i, b.states[i, t])[0] for t in range(k + 1)]
        passes = [[reference.predict(model, b, i, z_prev)[:2] for z_prev in z_i[:k]]]
        for _ in range(s_ro - 1):
            inputs = [z_i[0]] + [z_hat for z_hat, _ in passes[-1][:k - 1]]
            passes.append([reference.predict(model, b, i, z_prev)[:2] for z_prev in inputs])
        for t in range(k + 1):
            gold.append((i, t))
            z.append(z_i[t])
        base += passes[0]
        final += passes[-1]
        last_gold.append(z_i[k])
        last_final.append(passes[-1][k - 1][0])

    states = torch.stack([b.states[i, t] for i, t in gold])
    is_target = torch.tensor([t >= 1 for _, t in gold])
    is_last = torch.tensor([float(t == b.depth[i]) for i, t in gold if t >= 1], dtype=torch.double)
    target = torch.stack(z)[is_target].detach()
    z_base, z_final = torch.stack([zh for zh, _ in base]), torch.stack([zh for zh, _ in final])

    def decode_loss(latents, example_steps):
        logits = [reference.decode(model, b, i, latent) for latent, (i, _) in zip(latents, example_steps)]
        return cross_entropy_per_field(logits, torch.stack([b.states[i, t] for i, t in example_steps])).mean()

    transitions = [(i, t) for i, t in gold if t >= 1]
    examples = range(len(b))
    return {
        'jepa': ((z_base - target) ** 2).mean() + ((z_final - target) ** 2).mean(),
        'sigreg': sum(sigreg(v.flatten(0, 1), gen) for v in (torch.stack(z), z_base, z_final)) / 3,
        'rec': decode_loss(z, gold),
        'pdec': decode_loss(z_base, transitions) + decode_loss(z_final, transitions),
        'done': (F.binary_cross_entropy_with_logits(torch.stack([d for _, d in base]), is_last)
                 + F.binary_cross_entropy_with_logits(torch.stack([d for _, d in final]), is_last)),
        'ans': 0.5 * F.cross_entropy(torch.stack([reference.readout(model, b, i, last_final[i]) for i in examples]), b.answer)
               + 0.5 * F.cross_entropy(torch.stack([reference.readout(model, b, i, last_gold[i]) for i in examples]), b.answer),
    }


def test_stepjepa_loss_matches_per_example_recomputation():
    b = batch()
    model = make('stepjepa')
    for s_ro, lam_j in ((3, 0.4), (2, 1.0)):
        total, terms = latent_loss(model, b, lam_j, generator(), s_ro=s_ro)
        naive = naive_latent_terms(model, b, generator(), s_ro=s_ro)
        assert terms.keys() == naive.keys()
        for name in terms:
            assert abs(terms[name] - naive[name]) < TOL, name
        naive_total = lam_j * naive['jepa'] + sum(v for name, v in naive.items() if name != 'jepa')
        assert abs(total - naive_total) < TOL
        # the same gradients: stop-gradient on the JEPA targets only, encoder gradients everywhere else
        same_gradients(gradients(model, total), gradients(model, naive_total))


def test_lat_ans_loss_matches_per_example_recomputation():
    b = batch()
    model = make('lat_ans')
    answers, done, is_last = [], [], []
    for i in range(len(b)):
        z = reference.encode_step(model, b, i, b.states[i, 0])[0]
        for t in range(1, b.depth[i] + 1):
            z, logit, _ = reference.predict(model, b, i, z)
            done.append(logit)
            is_last.append(float(t == b.depth[i]))
        answers.append(reference.readout(model, b, i, z))
    naive = (F.cross_entropy(torch.stack(answers), b.answer)
             + F.binary_cross_entropy_with_logits(torch.stack(done), torch.tensor(is_last, dtype=torch.double)))
    total, terms = lat_ans_loss(model, b)
    assert set(terms) == {'ans', 'done'} and abs(total - naive) < TOL
    assert abs(total - terms['ans'] - terms['done']) < 1e-12
    same_gradients(gradients(model, total), gradients(model, naive))


def test_cot_loss_matches_per_example_recomputation():
    b = batch()
    model = make('cot_hard')
    logits, targets = [], []
    for i in range(len(b)):
        for t in range(1, b.depth[i] + 1):
            logits.append(reference.cot_step(model, b, i, b.states[i, t - 1]))      # teacher forced
            targets.append(b.states[i, t])
    naive = cross_entropy_per_field(logits, torch.stack(targets)).sum()             # sum over fields of step means
    total, terms = cot_loss(model, b)
    assert list(terms) == list(rc.FIELDS) and abs(total - naive) < TOL
    same_gradients(gradients(model, total), gradients(model, naive))


def test_row_losses_match_per_example_recomputation():
    b = batch(6)
    model = make('direct')
    logits, targets = [], []
    for i in range(len(b)):
        out = reference.row_logits(model, b, i)
        for row in range(rc.N_ROWS):
            if b.row_depth[i, row] <= 4:                # dense labels: every row whose own walk has depth <= 4
                logits.append(out[row])
                targets.append(b.row_answer[i, row])
    naive = F.cross_entropy(torch.stack(logits), torch.stack(targets))
    total, _ = row_loss(model, b, max_depth=4)
    assert len(targets) > 4 * len(b) and abs(total - naive) < TOL
    same_gradients(gradients(model, total), gradients(model, naive))

    model = make('loop_node')
    rounds = 6
    logits, targets = [], []
    for i in range(len(b)):
        out = reference.loop_logits(model, b, i, rounds)
        for j in range(1, rounds + 1):
            for row in range(rc.N_ROWS):
                if b.row_depth[i, row] <= 4 and j >= b.row_depth[i, row]:
                    logits.append(out[j - 1, row])
                    targets.append(b.row_answer[i, row])
    naive = F.cross_entropy(torch.stack(logits), torch.stack(targets))
    total, _ = row_loss(model, b, max_depth=4, rounds=rounds)
    assert abs(total - naive) < TOL
    same_gradients(gradients(model, total), gradients(model, naive))


# ---- stop-gradient ----

def test_jepa_sends_no_gradient_into_targets():
    b = batch()
    model = make('stepjepa')
    captured = []
    encode = model.encode_steps

    def spy(states):
        z = encode(states)
        z.retain_grad()
        captured.append(z)
        return z

    model.encode_steps = spy
    _, terms = latent_loss(model, b, 1.0, generator())
    terms['jepa'].backward()
    grad = captured[0].grad.abs().amax((1, 2))
    sb, st, tgt = step_index(b.depth)
    terminal, initial = st == b.depth[sb], st == 0
    # A terminal state is only ever a JEPA target, the initial state only ever context.
    assert (grad[terminal] == 0).all()
    assert (grad[initial] > 0).all()
    # Context latents carry the gradient on into the encoder.
    assert model.pool_q.grad.abs().max() > 0 and model.e_step.grad.abs().max() > 0

    # Without the stop-gradient the same targets would receive gradient: the check above has teeth.
    z = captured[0].detach().requires_grad_()
    rows = model.encode_rows(b.sig, b.val, b.stop, b.fk)
    F.mse_loss(model.predict(rows, sb[tgt], z[tgt - 1])[0], z[tgt]).backward()
    assert (z.grad.abs().amax((1, 2))[terminal] > 0).all()


# ---- arm flags ----

SPEC_TERMS = {                                          # SPEC.md section 6.1, written out independently
    'stepjepa': {'jepa', 'sigreg', 'rec', 'pdec', 'done', 'ans'},
    'lat_dec': {'sigreg', 'rec', 'pdec', 'done', 'ans'},                # lambda_J = 0, nothing else changes
    'stepjepa_nodec': {'jepa', 'sigreg', 'done', 'ans'},                # w_dec = 0
    'stepjepa_nosig': {'jepa', 'rec', 'pdec', 'done', 'ans'},           # SIGReg removed
}


def test_ablated_terms_contribute_exactly_nothing():
    """Each ablation equals the full objective minus the terms it switches off: same value, same
    gradient on every shared parameter, and no gradient at all into modules that only the removed
    terms use."""
    b = batch()
    lam_j = 0.6
    full = make('stepjepa')
    _, full_terms = latent_loss(full, b, lam_j, generator())
    decoder_only = {name for name, _ in full.named_parameters() if name.startswith(('e_canv', 'field_heads'))}
    assert LATENT_TERMS.keys() == SPEC_TERMS.keys()
    for arm, on in SPEC_TERMS.items():
        model = make(arm, seed=1)
        missing = model.load_state_dict(full.state_dict(), strict=False)
        assert not missing.missing_keys
        assert set(missing.unexpected_keys) == (decoder_only if arm in NO_DECODER else set())

        total, terms = latent_loss(model, b, lam_j, generator())
        assert set(terms) == on
        expected = sum((lam_j if name == 'jepa' else 1.0) * full_terms[name] for name in on)
        assert abs(total - expected) < TOL
        got, want = gradients(model, total), gradients(full, expected)
        if arm == 'stepjepa_nodec':                     # nothing reaches the decoder
            assert decoder_only.isdisjoint(want) and decoder_only.isdisjoint(got)
        same_gradients(got, want)
        full.zero_grad()
        _, full_terms = latent_loss(full, b, lam_j, generator())

    # lambda_J only scales the JEPA term
    model = make('stepjepa')
    values = [latent_loss(model, b, lam, generator())[0] for lam in (0.0, 1.0)]
    assert abs(values[1] - values[0] - latent_loss(model, b, 1.0, generator())[1]['jepa']) < TOL


def test_lat_ans_has_no_step_content_supervision():
    b = batch()
    model = make('lat_ans')
    total, terms = compute_loss(model, b, lam_j=1.0, generator=generator(), max_depth=4)
    assert set(terms) == {'ans', 'done'}
    grads = gradients(model, total)
    assert not any(name.startswith(('e_canv', 'field_heads')) for name, _ in model.named_parameters())
    # Only s_0 is ever encoded, and its acc field equals val: the loss does not depend on the gold later states.
    changed = rc.Batch(**{**vars(b), 'states': torch.cat([b.states[:, :1], torch.zeros_like(b.states[:, 1:])], 1)})
    assert abs(compute_loss(model, changed, lam_j=1.0, generator=generator(), max_depth=4)[0] - total) < 1e-12
    assert all(name in grads for name in ('pool_q', 'u0', 'w_in.weight', 'w_out.weight', 'halt.weight', 'ans_head.weight', 'e_ans'))


def test_compute_loss_dispatch():
    b = batch()
    kwargs = dict(lam_j=0.5, max_depth=4)
    for arm in ('direct', 'direct_x2'):
        model = make(arm)
        assert compute_loss(model, b, generator=None, **kwargs)[0] == row_loss(model, b, 4)[0]
    model = make('loop_node')
    assert compute_loss(model, b, generator=None, rounds=5, **kwargs)[0] == row_loss(model, b, 4, 5)[0]
    model = make('cot_hard')
    assert compute_loss(model, b, generator=None, **kwargs)[0] == cot_loss(model, b)[0]
    for arm in SPEC_TERMS:
        model = make(arm)
        assert compute_loss(model, b, generator=generator(), s_ro=2, **kwargs)[0] == latent_loss(model, b, 0.5, generator(), s_ro=2)[0]
