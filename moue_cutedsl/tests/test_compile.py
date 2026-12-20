"""Compile every CuTe DSL kernel variant. Needs the DSL, but no GPU."""

import pytest
import torch

from moue.kernels import runtime

pytestmark = pytest.mark.skipif(not runtime.available(), reason="nvidia-cutlass-dsl / apache-tvm-ffi not installed")


@pytest.mark.parametrize("dtype", [torch.bfloat16, torch.float16])
@pytest.mark.parametrize("transpose_b", [False, True])
def test_grouped_gemm_compiles(dtype, transpose_b):
    assert callable(runtime.compiled_gemm(dtype, transpose_b))


@pytest.mark.parametrize("dtype", [torch.bfloat16, torch.float16])
def test_elementwise_kernels_compile(dtype):
    assert callable(runtime.compiled_swiglu_scale(dtype))
    assert callable(runtime.compiled_combine_topk(dtype))
