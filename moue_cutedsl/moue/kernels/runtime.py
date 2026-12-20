"""Compile-once / call-many glue between PyTorch tensors and the CuTe DSL kernels.

Kernels are compiled against *fake* tensors with symbolic shapes, so one
compiled kernel per (dtype, variant) serves every problem size, and compiling
does not need a GPU. Compiled functions take ``torch.Tensor`` arguments
directly through the TVM FFI calling convention.
"""

from functools import lru_cache

import torch

_TORCH_TO_CUTLASS = None


def _dtype_map():
    global _TORCH_TO_CUTLASS
    if _TORCH_TO_CUTLASS is None:
        import cutlass

        _TORCH_TO_CUTLASS = {
            torch.float16: cutlass.Float16,
            torch.bfloat16: cutlass.BFloat16,
            torch.float32: cutlass.Float32,
        }
    return _TORCH_TO_CUTLASS


def available() -> bool:
    """True if the CuTe DSL (and its TVM FFI calling convention) can be imported."""
    try:
        import cutlass  # noqa: F401
        import cutlass.cute  # noqa: F401
        import tvm_ffi  # noqa: F401
    except Exception:
        return False
    return True


def _fake_matrix(dtype, rows, cols, align=16):
    from cutlass.cute.runtime import make_fake_compact_tensor

    return make_fake_compact_tensor(dtype, (rows, cols), stride_order=(1, 0), assumed_align=align)


@lru_cache(maxsize=None)
def compiled_gemm(torch_dtype: torch.dtype, transpose_b: bool):
    """Pooled grouped GEMM: ``fn(A, pool, C, tiles, stream)``."""
    import cutlass
    import cutlass.cute as cute
    from cutlass.cute.runtime import make_fake_compact_tensor, make_fake_stream

    from .pooled_grouped_gemm import TILE_TABLE_WIDTH, PooledGroupedGemm

    dtype = _dtype_map()[torch_dtype]
    rows, num_tiles, num_experts = cute.sym_int(), cute.sym_int(), cute.sym_int()
    # Row starts must be 16-byte aligned for the 128-bit async copies.
    n, k = cute.sym_int(divisibility=8), cute.sym_int(divisibility=8)
    a_cols, c_cols = (n, k) if transpose_b else (k, n)
    pool = make_fake_compact_tensor(
        dtype, (num_experts, n, k), stride_order=(2, 1, 0), assumed_align=16
    )
    tiles = make_fake_compact_tensor(
        cutlass.Int32, (num_tiles, TILE_TABLE_WIDTH), stride_order=(1, 0)
    )
    return cute.compile(
        PooledGroupedGemm(dtype, dtype, transpose_b=transpose_b),
        _fake_matrix(dtype, rows, a_cols),
        pool,
        _fake_matrix(dtype, rows, c_cols),
        tiles,
        make_fake_stream(),
        options="--enable-tvm-ffi",
    )


@lru_cache(maxsize=None)
def compiled_swiglu_scale(torch_dtype: torch.dtype):
    """``fn(GU, scale, out, stream)``."""
    import cutlass
    import cutlass.cute as cute
    from cutlass.cute.runtime import make_fake_compact_tensor, make_fake_stream

    from . import simt

    dtype = _dtype_map()[torch_dtype]
    rows, hidden, hidden2 = cute.sym_int(), cute.sym_int(), cute.sym_int()
    return cute.compile(
        simt.swiglu_scale,
        _fake_matrix(dtype, rows, hidden2, align=None),
        make_fake_compact_tensor(cutlass.Float32, (rows,)),
        _fake_matrix(dtype, rows, hidden, align=None),
        make_fake_stream(),
        options="--enable-tvm-ffi",
    )


@lru_cache(maxsize=None)
def compiled_combine_topk(torch_dtype: torch.dtype):
    """``fn(out, slot_of, y, stream)``."""
    import cutlass
    import cutlass.cute as cute
    from cutlass.cute.runtime import make_fake_compact_tensor, make_fake_stream

    from . import simt

    dtype = _dtype_map()[torch_dtype]
    rows, tokens, width, top_k = (cute.sym_int() for _ in range(4))
    return cute.compile(
        simt.combine_topk,
        _fake_matrix(dtype, rows, width, align=None),
        make_fake_compact_tensor(cutlass.Int32, (tokens, top_k), stride_order=(1, 0)),
        _fake_matrix(dtype, tokens, width, align=None),
        make_fake_stream(),
        options="--enable-tvm-ffi",
    )


def compile_all(dtypes=(torch.bfloat16, torch.float16)):
    """Compile every kernel variant (useful as a GPU-free smoke test)."""
    for dt in dtypes:
        compiled_gemm(dt, False)
        compiled_gemm(dt, True)
        compiled_swiglu_scale(dt)
        compiled_combine_topk(dt)


def current_stream(device: torch.device):
    import cuda.bindings.driver as cuda

    return cuda.CUstream(torch.cuda.current_stream(device).cuda_stream)


_INT32_MAX = 2**31 - 1


def _check_matrix(name, t, dtype, cols_div8=False):
    if t.dtype != dtype:
        raise TypeError(f"{name}: expected {dtype}, got {t.dtype}")
    if not t.is_contiguous():
        raise ValueError(f"{name} must be contiguous")
    if cols_div8 and t.shape[-1] % 8:
        raise ValueError(f"{name}: last dimension ({t.shape[-1]}) must be a multiple of 8")


def grouped_gemm(a, pool, tiles, transpose_b=False):
    """``C[rows of tile] = A[rows of tile] @ pool[expert]^T`` (or ``@ pool[expert]``)."""
    dtype = a.dtype
    _check_matrix("A", a, dtype, cols_div8=True)
    _check_matrix("pool", pool, dtype, cols_div8=True)
    if pool.shape[1] % 8:
        raise ValueError("pool: both matrix dimensions must be multiples of 8")
    n, k = pool.shape[1], pool.shape[2]
    a_cols, c_cols = (n, k) if transpose_b else (k, n)
    if a.shape[1] != a_cols:
        raise ValueError(f"A has {a.shape[1]} columns, pool expects {a_cols}")
    c = torch.empty(a.shape[0], c_cols, dtype=dtype, device=a.device)
    if tiles.shape[0] > 0:
        compiled_gemm(dtype, transpose_b)(a, pool, c, tiles, current_stream(a.device))
    return c


def swiglu_scale(gu, scale):
    """``out = silu(gu[:, :H]) * gu[:, H:] * scale[:, None]``."""
    _check_matrix("GU", gu, gu.dtype)
    hidden = gu.shape[1] // 2
    if gu.shape[0] * hidden > _INT32_MAX:
        raise ValueError("swiglu_scale: more than 2^31 output elements")
    scale = scale.to(torch.float32).contiguous()
    out = torch.empty(gu.shape[0], hidden, dtype=gu.dtype, device=gu.device)
    if out.numel() > 0:
        compiled_swiglu_scale(gu.dtype)(gu, scale, out, current_stream(gu.device))
    return out


def combine_topk(out, slot_of):
    """``y[t] = sum_i out[slot_of[t, i]]``."""
    _check_matrix("out", out, out.dtype)
    if slot_of.shape[0] * out.shape[1] > _INT32_MAX:
        raise ValueError("combine_topk: more than 2^31 output elements")
    y = torch.empty(slot_of.shape[0], out.shape[1], dtype=out.dtype, device=out.device)
    if y.numel() > 0:
        compiled_combine_topk(out.dtype)(out, slot_of, y, current_stream(out.device))
    return y
