"""Run the CuTe DSL kernels on a GPU and compare them with PyTorch.

    pytest tests/test_gpu.py -v
"""

import pytest
import torch
import torch.nn.functional as F

import kernel_emulation as emu
from moue import ExpertPool, MoUEConfig, MoUETransformer, build_plan, expert_ffn_cute, expert_ffn_reference, uelb_loss
from moue.kernels import runtime

pytestmark = pytest.mark.skipif(
    not (torch.cuda.is_available() and runtime.available()),
    reason="needs an NVIDIA GPU with nvidia-cutlass-dsl and apache-tvm-ffi",
)

DEV = "cuda"
DTYPES = [torch.bfloat16, torch.float16]


def close(actual, expected, tol=2e-2):
    """Half-precision comparison: tolerance relative to the size of the values."""
    actual, expected = actual.float(), expected.float()
    assert torch.isfinite(actual).all()
    scale = expected.abs().max().clamp_min(1e-6)
    err = (actual - expected).abs().max() / scale
    assert err < tol, f"max error {err:.4f} of scale"


def ragged_ids(counts, expert_ids, seed=0):
    """(R, 1) expert ids with the given number of rows per expert, shuffled."""
    g = torch.Generator().manual_seed(seed)
    ids = torch.cat([torch.full((c,), e) for c, e in zip(counts, expert_ids)])
    return ids[torch.randperm(ids.numel(), generator=g)].view(-1, 1).to(DEV)


CASES = [
    # counts per expert,                 expert ids,           K,   N
    ([1], [0], 8, 8),
    ([1, 2, 3], [0, 1, 2], 24, 16),
    ([127, 128, 129], [5, 0, 9], 40, 136),
    ([500, 1, 300, 64], [3, 4, 11, 0], 768, 384),
    ([1000], [7], 192, 768),
    ([33, 257, 5, 5, 5, 900], [0, 2, 4, 6, 8, 15], 96, 1536),
]


@pytest.mark.parametrize("dtype", DTYPES)
@pytest.mark.parametrize("transpose_b", [False, True])
@pytest.mark.parametrize("counts,experts,k,n", CASES)
def test_grouped_gemm(dtype, transpose_b, counts, experts, k, n):
    torch.manual_seed(0)
    plan = build_plan(ragged_ids(counts, experts))
    pool = torch.randn(16, n, k, device=DEV, dtype=dtype) / k**0.5
    a = torch.randn(plan.num_rows, n if transpose_b else k, device=DEV, dtype=dtype)
    c = runtime.grouped_gemm(a, pool, plan.tiles, transpose_b)
    close(c, emu.grouped_gemm(a, pool, plan.tiles, transpose_b))


@pytest.mark.parametrize("dtype", DTYPES)
def test_grouped_gemm_only_writes_its_tiles(dtype):
    """Rows outside the tile table, and the guard band around C, stay untouched."""
    torch.manual_seed(0)
    k, n, rows, guard = 40, 136, 700, 256
    pool = torch.randn(4, n, k, device=DEV, dtype=dtype)
    a = torch.randn(rows, k, device=DEV, dtype=dtype)
    buf = torch.full((rows + 2 * guard, n), 7.0, device=DEV, dtype=dtype)
    c = buf[guard : guard + rows]
    tiles = torch.tensor([[2, 10, 11, 0], [1, 200, 328, 0], [3, 650, 700, 0]], dtype=torch.int32, device=DEV)
    runtime.compiled_gemm(dtype, False)(a, pool, c, tiles, runtime.current_stream(a.device))
    torch.cuda.synchronize()
    expected = torch.full_like(c, 7.0)
    for e, b, end, _ in tiles.tolist():
        expected[b:end] = (a[b:end].float() @ pool[e].float().t()).to(dtype)
    close(c, expected)
    untouched = torch.ones(rows, dtype=torch.bool)
    for _, b, end, _ in tiles.tolist():
        untouched[b:end] = False
    assert (c[untouched.to(DEV)] == 7.0).all()
    assert (buf[:guard] == 7.0).all() and (buf[guard + rows :] == 7.0).all()


@pytest.mark.parametrize("dtype", DTYPES)
@pytest.mark.parametrize("rows,hidden", [(1, 8), (7, 24), (1000, 192), (4097, 96)])
def test_swiglu_scale(dtype, rows, hidden):
    torch.manual_seed(0)
    gu = 3 * torch.randn(rows, 2 * hidden, device=DEV, dtype=dtype)
    scale = torch.rand(rows, device=DEV)
    close(runtime.swiglu_scale(gu, scale), emu.swiglu_scale(gu, scale))


@pytest.mark.parametrize("dtype", DTYPES)
@pytest.mark.parametrize("tokens,k,width", [(1, 1, 8), (9, 2, 24), (3000, 8, 96), (513, 2, 768)])
def test_combine_topk(dtype, tokens, k, width):
    torch.manual_seed(0)
    out = torch.randn(tokens * k, width, device=DEV, dtype=dtype)
    slot_of = torch.randperm(tokens * k, device=DEV).view(tokens, k).to(torch.int32)
    close(runtime.combine_topk(out, slot_of), emu.combine_topk(out, slot_of))


@pytest.mark.parametrize("dtype", DTYPES)
def test_expert_ffn_matches_reference_with_gradients(dtype):
    torch.manual_seed(0)
    tokens, k, experts, d, h = 5000, 2, 20, 256, 64
    pool = ExpertPool(experts, d, h).to(DEV)
    with torch.no_grad():
        pool.w_in.mul_(10)
        pool.w_out.mul_(10)
    x = torch.randn(tokens, d, device=DEV, requires_grad=True)
    ids = torch.stack([torch.randperm(experts)[:k] for _ in range(tokens)]).to(DEV)
    gates = torch.rand(tokens, k, device=DEV, requires_grad=True)
    target = torch.randn(tokens, d, device=DEV)
    plan = build_plan(ids)

    ref = expert_ffn_reference(x, pool.w_in, pool.w_out, plan, gates)
    gx, gg, gwi, gwo = torch.autograd.grad((ref * target).sum(), [x, gates, pool.w_in, pool.w_out])

    out = expert_ffn_cute(x, *pool.cast(dtype), plan, gates, pool)
    close(out, ref)
    (out * target).sum().backward()
    close(x.grad, gx, tol=5e-2)
    close(gates.grad, gg, tol=5e-2)
    close(pool.w_in.grad, gwi, tol=5e-2)
    close(pool.w_out.grad, gwo, tol=5e-2)


def test_model_backends_agree():
    torch.manual_seed(0)
    cfg = MoUEConfig(
        hidden_size=128, num_layers=6, expert_hidden=64, top_k=2, local_per_layer=2, num_universal=6,
        window=3, group_size=2, key_dim=16, vocab_size=200, num_heads=4, max_seq_len=64, router_beta=0.0,
    )
    model = MoUETransformer(cfg).to(DEV)
    tokens = torch.randint(0, 200, (4, 64), device=DEV)
    results = {}
    for backend in ("torch", "cute"):
        cfg.backend = backend
        model.zero_grad()
        logits, routes = model(tokens)
        loss = F.cross_entropy(logits.reshape(-1, 200), tokens.reshape(-1)) + uelb_loss(routes, model.experts.topology)
        loss.backward()
        results[backend] = (logits.detach(), model.experts.pool.w_in.grad.clone(), [r.expert_ids for r in routes])
    # Same routing is a precondition for comparing values; half-precision noise
    # can flip a near-tie, so only compare when it did not.
    same = all(torch.equal(a, b) for a, b in zip(results["torch"][2], results["cute"][2]))
    assert same, "routing diverged between backends (near-tie under half precision); rerun with another seed"
    close(results["cute"][0], results["torch"][0], tol=5e-2)
    close(results["cute"][1], results["torch"][1], tol=1e-1)
