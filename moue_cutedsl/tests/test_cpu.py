"""Tests that need neither a GPU nor the CuTe DSL."""

import math

import pytest
import torch
import torch.nn.functional as F

import kernel_emulation
from moue import (
    ExpertPool,
    MoUEConfig,
    MoUETopology,
    MoUETransformer,
    build_plan,
    expert_ffn_cute,
    expert_ffn_reference,
    standard_load_balance_loss,
    uelb_loss,
    universal_logit_bias,
)
from moue.router import RouteResult


# ---- topology ---------------------------------------------------------------
def test_staggered_topology_matches_eq5():
    topo = MoUETopology(num_layers=12, local_per_layer=2, num_universal=6, window=4, group_size=3, stride=2)
    assert topo.num_experts == 12 * 2 + 6
    for layer in range(12):
        g = layer // 3
        expected_ue = sorted((g * 2 + i) % 6 for i in range(4))
        allow = topo.allow_list(layer).tolist()
        assert allow[:2] == [layer * 2, layer * 2 + 1]
        assert sorted(a - topo.universal_offset for a in allow[2:]) == expected_ue
    # layers of one group share the UE window, adjacent groups differ by the stride
    assert topo.allow_list(0)[2:].tolist() == topo.allow_list(2)[2:].tolist()
    assert topo.allow_list(0)[2:].tolist() != topo.allow_list(3)[2:].tolist()


def test_exposure_counts():
    topo = MoUETopology(num_layers=6, local_per_layer=3, num_universal=4, window=2, group_size=2, stride=1)
    c = topo.exposure()
    assert (c[: topo.universal_offset] == 1).all()
    # groups 0,1,2 see UEs {0,1}, {1,2}, {2,3}; two layers per group
    assert c[topo.universal_offset :].tolist() == [2, 4, 4, 2]
    assert int(c.sum()) == topo.virtual_experts()


@pytest.mark.parametrize("scheme,per_layer", [("local_only", 0), ("all_to_all", 5), ("fixed_window", 3)])
def test_ablation_schemes(scheme, per_layer):
    topo = MoUETopology(num_layers=4, local_per_layer=2, num_universal=5, window=3, group_size=2, scheme=scheme)
    assert topo.universal_per_layer == per_layer
    assert topo.allow_list(0)[2:].tolist() == topo.allow_list(3)[2:].tolist()


# ---- dispatch plan ----------------------------------------------------------
@pytest.mark.parametrize("tokens,k,experts", [(1, 1, 3), (7, 2, 5), (1000, 2, 4), (513, 8, 70)])
def test_plan_tiles_cover_every_row_once(tokens, k, experts):
    g = torch.Generator().manual_seed(tokens)
    ids = torch.stack([torch.randperm(experts, generator=g)[:k] + 10 for _ in range(tokens)])
    plan = build_plan(ids)
    flat = ids.reshape(-1)
    assert torch.equal(flat[plan.order], flat.sort().values)
    covered = torch.zeros(plan.num_rows, dtype=torch.int64)
    for e, b, end, pad in plan.tiles.tolist():
        assert 0 < end - b <= 128 and pad == 0
        assert (flat[plan.order][b:end] == e).all()
        covered[b:end] += 1
    assert (covered == 1).all()
    # slot_of is the inverse of the sort
    assert torch.equal(plan.order[plan.slot_of.long().reshape(-1)], torch.arange(plan.num_rows))
    assert torch.equal(plan.tok_of_row[plan.slot_of.long()], torch.arange(tokens)[:, None].expand(-1, k))


# ---- expert FFN ---------------------------------------------------------------
def _problem(tokens=300, k=2, experts=9, d=16, h=8, dtype=torch.float64, seed=0):
    torch.manual_seed(seed)
    pool = ExpertPool(experts, d, h).to(dtype)
    with torch.no_grad():
        pool.w_in.mul_(20)
        pool.w_out.mul_(20)
    x = torch.randn(tokens, d, dtype=dtype, requires_grad=True)
    ids = torch.stack([torch.randperm(experts)[:k] for _ in range(tokens)])
    gates = torch.rand(tokens, k, dtype=dtype).requires_grad_()
    return pool, x, ids, gates


def _dense(pool, x, ids, gates):
    y = torch.zeros_like(x)
    h = pool.expert_hidden
    for t in range(x.shape[0]):
        for i in range(ids.shape[1]):
            e = int(ids[t, i])
            gu = pool.w_in[e] @ x[t]
            y[t] += gates[t, i] * (pool.w_out[e] @ (F.silu(gu[:h]) * gu[h:]))
    return y


def test_reference_matches_dense_definition():
    pool, x, ids, gates = _problem(tokens=40)
    y = expert_ffn_reference(x, pool.w_in, pool.w_out, build_plan(ids), gates)
    torch.testing.assert_close(y, _dense(pool, x, ids, gates))


def test_cute_path_forward_and_gradients_match_reference(monkeypatch):
    kernel_emulation.install(monkeypatch)
    pool, x, ids, gates = _problem()
    plan = build_plan(ids)
    target = torch.randn_like(x)

    ref = expert_ffn_reference(x, pool.w_in, pool.w_out, plan, gates)
    gx, gg, gwi, gwo = torch.autograd.grad((ref * target).sum(), [x, gates, pool.w_in, pool.w_out])

    w_in, w_out = pool.cast(torch.float64)
    out = expert_ffn_cute(x, w_in, w_out, plan, gates, pool)
    torch.testing.assert_close(out, ref)
    (out * target).sum().backward()
    torch.testing.assert_close(x.grad, gx)
    torch.testing.assert_close(gates.grad, gg)
    torch.testing.assert_close(pool.w_in.grad, gwi)
    torch.testing.assert_close(pool.w_out.grad, gwo)


def test_cute_path_weight_grads_without_input_grad(monkeypatch):
    kernel_emulation.install(monkeypatch)
    pool, x, ids, gates = _problem(tokens=50)
    x, gates = x.detach(), gates.detach()
    plan = build_plan(ids)
    ref = expert_ffn_reference(x, pool.w_in, pool.w_out, plan, gates)
    gwi, gwo = torch.autograd.grad(ref.sum(), [pool.w_in, pool.w_out])
    w_in, w_out = pool.cast(torch.float64)
    expert_ffn_cute(x, w_in, w_out, plan, gates, pool).sum().backward()
    torch.testing.assert_close(pool.w_in.grad, gwi)
    torch.testing.assert_close(pool.w_out.grad, gwo)


def test_cute_path_accumulates_over_reused_experts(monkeypatch):
    """A Universal Expert used by two layers gets the sum of both gradients."""
    kernel_emulation.install(monkeypatch)
    pool, x, ids, gates = _problem(tokens=60)
    ids2 = ids.flip(0)
    p1, p2 = build_plan(ids), build_plan(ids2)

    def two_layers(ffn, *extra):
        w = extra[:2] if extra else (pool.w_in, pool.w_out)
        y = ffn(x, *w, p1, gates, *extra[2:])
        return ffn(x + y, *w, p2, gates, *extra[2:])

    gwi, gwo = torch.autograd.grad(two_layers(expert_ffn_reference).sum(), [pool.w_in, pool.w_out])
    two_layers(expert_ffn_cute, *pool.cast(torch.float64), pool).sum().backward()
    torch.testing.assert_close(pool.w_in.grad, gwi)
    torch.testing.assert_close(pool.w_out.grad, gwo)


# ---- UELB ---------------------------------------------------------------------
def _uniform_routes(topo):
    n = topo.reachable_per_layer
    u = torch.full((n,), 1.0 / n)
    return [RouteResult(None, None, u.clone().requires_grad_(), u.clone()) for _ in range(topo.num_layers)]


def test_uelb_removes_exposure_penalty():
    topo = MoUETopology(num_layers=4, local_per_layer=2, num_universal=4, window=2, group_size=2, stride=2)
    routes = _uniform_routes(topo)
    # every UE is reachable from exactly 2 layers -> universal branch is halved
    n = topo.reachable_per_layer
    local, uni = n * 2 / n**2, n * 2 / n**2
    assert math.isclose(standard_load_balance_loss(routes).item(), 1.0, rel_tol=1e-6)
    assert math.isclose(uelb_loss(routes, topo, 1.0, 1.0).item(), local + uni / 2, rel_tol=1e-6)
    assert math.isclose(
        uelb_loss(routes, topo, 1.0, 1.0, connectivity_normalization=False).item(), 1.0, rel_tol=1e-6
    )
    uelb_loss(routes, topo).backward()
    g = routes[0].probs_mean.grad
    assert (g[:2] > g[2:]).all()  # locals are pushed harder than shared experts


def test_logit_bias_schedule():
    assert universal_logit_bias(0.0) == pytest.approx(0.75)
    assert universal_logit_bias(0.025) == pytest.approx(0.375)
    assert universal_logit_bias(0.05) == 0.0
    assert universal_logit_bias(0.0, warmup_frac=0.0, suppression=1e4, suppression_frac=0.1) == -1e4
    assert universal_logit_bias(0.2, suppression=1e4, suppression_frac=0.1) == 0.0


# ---- model ----------------------------------------------------------------------
def _tiny(**kw):
    cfg = MoUEConfig(
        hidden_size=32, num_layers=6, expert_hidden=16, top_k=2, local_per_layer=2, num_universal=6,
        window=3, group_size=2, key_dim=8, vocab_size=50, num_heads=4, max_seq_len=16, backend="torch", **kw,
    )
    return cfg, MoUETransformer(cfg)


def test_routing_respects_allow_lists_and_fast_weights_update():
    torch.manual_seed(0)
    cfg, model = _tiny()
    tokens = torch.randint(0, 50, (3, 16))
    before = [s.u.clone() for s in model.experts.states]
    logits, routes = model(tokens)
    assert logits.shape == (3, 16, 50)
    for layer, r in enumerate(routes):
        allowed = set(model.experts.topology.allow_list(layer).tolist())
        assert set(r.expert_ids.reshape(-1).tolist()) <= allowed
        assert r.expert_ids.shape == (48, 2)
        torch.testing.assert_close(r.gates.sum(-1), torch.ones(48))
        assert float(r.load_frac.sum()) == pytest.approx(1.0)
    assert all(not torch.equal(b, s.u) for b, s in zip(before, model.experts.states))
    model.eval()
    frozen = [s.u.clone() for s in model.experts.states]
    model(tokens)
    assert all(torch.equal(b, s.u) for b, s in zip(frozen, model.experts.states))


def test_suppressed_universal_branch_is_never_routed():
    torch.manual_seed(0)
    cfg, model = _tiny()
    model.experts.set_progress(0.0, warmup_frac=0.0, suppression=1e4, suppression_frac=0.5)
    _, routes = model(torch.randint(0, 50, (2, 16)))
    off = model.experts.topology.universal_offset
    assert all((r.expert_ids < off).all() for r in routes)


def test_training_reduces_loss_and_trains_shared_experts():
    torch.manual_seed(0)
    cfg, model = _tiny()
    opt = torch.optim.AdamW(model.parameters(), lr=3e-3)
    tokens = torch.randint(0, 50, (8, 16))
    losses = []
    for step in range(30):
        model.experts.set_progress(step / 30)
        logits, routes = model(tokens[:, :-1])
        loss = F.cross_entropy(logits.reshape(-1, 50), tokens[:, 1:].reshape(-1))
        (loss + 1e-2 * uelb_loss(routes, model.experts.topology)).backward()
        if step == 0:
            off = model.experts.topology.universal_offset
            assert model.experts.pool.w_in.grad[off:].abs().sum() > 0
        opt.step()
        opt.zero_grad()
        losses.append(loss.item())
    assert losses[-1] < 0.7 * losses[0]


def test_backends_agree_end_to_end(monkeypatch):
    kernel_emulation.install(monkeypatch)
    torch.manual_seed(0)
    cfg, model = _tiny()
    model.double()
    tokens = torch.randint(0, 50, (2, 16))
    target = torch.randint(0, 50, (2 * 16,))

    def run(backend):
        model.zero_grad()
        for s in model.experts.states:
            s.u.zero_()
        monkeypatch.setattr(model.experts, "backend_for", lambda h: backend)
        monkeypatch.setattr(cfg, "compute_dtype", "float64")
        logits, routes = model(tokens)
        (F.cross_entropy(logits.reshape(-1, 50), target) + uelb_loss(routes, model.experts.topology)).backward()
        return logits.detach(), {n: p.grad.clone() for n, p in model.named_parameters() if p.grad is not None}

    ref_logits, ref_grads = run("torch")
    logits, grads = run("cute")
    torch.testing.assert_close(logits, ref_logits)
    assert grads.keys() == ref_grads.keys()
    for name in ref_grads:
        torch.testing.assert_close(grads[name], ref_grads[name], msg=name)
