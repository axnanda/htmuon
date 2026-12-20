"""CPU stand-ins for the CuTe DSL kernels.

Each function reproduces what the corresponding kernel computes, driven by the
same inputs (in particular the tile table), in plain PyTorch. They are used to
test the dispatch plan and the autograd glue on machines without a GPU, and as
the ground truth the real kernels are compared against in test_gpu.py.
"""

import torch
import torch.nn.functional as F


def _wide(t):
    """Accumulate in fp32 like the kernels do (fp64 inputs stay fp64 for exact tests)."""
    return t if t.dtype == torch.float64 else t.float()


def grouped_gemm(a, pool, tiles, transpose_b=False):
    cols = pool.shape[2] if transpose_b else pool.shape[1]
    # Rows no tile covers are left as NaN so a gap in the tile table is caught.
    c = torch.full((a.shape[0], cols), float("nan"), dtype=a.dtype, device=a.device)
    for expert, begin, end, _ in tiles.tolist():
        w = pool[expert] if transpose_b else pool[expert].t()
        c[begin:end] = (_wide(a[begin:end]) @ _wide(w)).to(a.dtype)
    return c


def swiglu_scale(gu, scale):
    hidden = gu.shape[1] // 2
    g, u = _wide(gu[:, :hidden]), _wide(gu[:, hidden:])
    return (F.silu(g) * u * scale.to(g.dtype)[:, None]).to(gu.dtype)


def combine_topk(out, slot_of):
    return _wide(out)[slot_of.long()].sum(1).to(out.dtype)


def install(monkeypatch):
    """Route moue.kernels.runtime through the emulation (pytest fixture helper)."""
    from moue.kernels import runtime

    monkeypatch.setattr(runtime, "grouped_gemm", grouped_gemm)
    monkeypatch.setattr(runtime, "swiglu_scale", swiglu_scale)
    monkeypatch.setattr(runtime, "combine_topk", combine_topk)
