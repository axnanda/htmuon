"""Elementwise CuTe DSL kernels for the MoUE expert pool.

These are plain one-thread-per-output-element kernels. Consecutive threads
touch consecutive elements of the row-major output, so loads and stores are
coalesced. They sit between the two tensor-core GEMMs of the expert FFN:

``swiglu_scale``
    ``out[r, j] = silu(gu[r, j]) * gu[r, H + j] * scale[r]``

    One pass that fuses the SwiGLU activation with the router gate. Because
    the down projection is linear, scaling the hidden activation by the gate
    probability is the same as scaling the expert output, and it removes a
    separate pass over the (wider) output.

``combine_topk``
    ``y[t, j] = sum_i out[slot_of[t, i], j]``

    Folds the ``k`` expert outputs of every token back into token order. Each
    output element has exactly one writer, so no atomics are needed and the
    result is deterministic.
"""

import cuda.bindings.driver as cuda

import cutlass
import cutlass.cute as cute

THREADS_PER_BLOCK = 256


@cute.kernel
def _swiglu_scale_kernel(mGU: cute.Tensor, mScale: cute.Tensor, mOut: cute.Tensor):
    tidx, _, _ = cute.arch.thread_idx()
    bidx, _, _ = cute.arch.block_idx()
    rows = mOut.shape[0]
    hidden = mOut.shape[1]

    idx = bidx * THREADS_PER_BLOCK + tidx
    r = idx // hidden
    j = idx - r * hidden
    if r < rows:
        gate = mGU[r, j].to(cutlass.Float32)
        up = mGU[r, hidden + j].to(cutlass.Float32)
        scale = mScale[r].to(cutlass.Float32)
        # silu(x) = x * sigmoid(x)
        act = gate / (1.0 + cute.math.exp(-gate))
        mOut[r, j] = (act * up * scale).to(mOut.element_type)


@cute.jit
def swiglu_scale(
    mGU: cute.Tensor,  # (R, 2H)  [gate | up] pre-activations
    mScale: cute.Tensor,  # (R,)     router gate per routed slot
    mOut: cute.Tensor,  # (R, H)
    stream: cuda.CUstream,
):
    total = cute.size(mOut, mode=[0]) * cute.size(mOut, mode=[1])
    _swiglu_scale_kernel(mGU, mScale, mOut).launch(
        grid=(cute.ceil_div(total, THREADS_PER_BLOCK), 1, 1),
        block=(THREADS_PER_BLOCK, 1, 1),
        stream=stream,
    )


@cute.kernel
def _combine_topk_kernel(mOut: cute.Tensor, mSlotOf: cute.Tensor, mY: cute.Tensor):
    tidx, _, _ = cute.arch.thread_idx()
    bidx, _, _ = cute.arch.block_idx()
    tokens = mY.shape[0]
    width = mY.shape[1]

    idx = bidx * THREADS_PER_BLOCK + tidx
    t = idx // width
    j = idx - t * width
    if t < tokens:
        acc = cutlass.Float32(0.0)
        for i in range(mSlotOf.shape[1]):
            acc += mOut[mSlotOf[t, i], j].to(cutlass.Float32)
        mY[t, j] = acc.to(mY.element_type)


@cute.jit
def combine_topk(
    mOut: cute.Tensor,  # (R, D)   expert outputs in sorted-slot order
    mSlotOf: cute.Tensor,  # (T, k)   int32, sorted-slot row of token t's i-th expert
    mY: cute.Tensor,  # (T, D)
    stream: cuda.CUstream,
):
    total = cute.size(mY, mode=[0]) * cute.size(mY, mode=[1])
    _combine_topk_kernel(mOut, mSlotOf, mY).launch(
        grid=(cute.ceil_div(total, THREADS_PER_BLOCK), 1, 1),
        block=(THREADS_PER_BLOCK, 1, 1),
        stream=stream,
    )
