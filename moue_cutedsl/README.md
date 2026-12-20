# MoUE with CuTe DSL expert kernels

An implementation of **Mixture of Universal Experts** ([arXiv:2603.04971](https://arxiv.org/abs/2603.04971))
whose expert computation runs on GPU kernels written in NVIDIA's
[CuTe DSL](https://github.com/NVIDIA/cutlass/tree/main/python/CuTeDSL) (the Python front end of CUTLASS).

MoUE reuses one pool of layer-agnostic *Universal Experts* across layers, so depth turns into
"virtual width" at a fixed per-token activation budget. This package stores every expert of the
model, layer-local and universal, in a single pool tensor and lets the kernels read experts out of
it in place by global expert id. Reusing an expert in another layer costs no weight copy.

## Status

| Part | State |
| --- | --- |
| Model code (topology, router, UELB, pool, autograd) | Tested on CPU: `tests/test_cpu.py`, 19 tests |
| CuTe DSL kernels | **Compile** for sm_80 (`tests/test_compile.py`); **not yet run on a GPU** |
| Kernels vs. PyTorch on a GPU | `tests/test_gpu.py`, 45 tests, written but never executed |

The kernels were developed on a machine without a GPU. They pass the DSL compiler and emit
`mma.sync` / `cp.async` PTX, and the surrounding logic is tested against a CPU emulation of each
kernel, but nobody has launched them yet. Run `pytest tests/test_gpu.py -v` before relying on them.

## What is implemented

| Paper | Here |
| --- | --- |
| Staggered Rotational Topology, Eq. 5 | `moue/topology.py` (plus `fixed_window`, `all_to_all`, `local_only` for ablations) |
| Universal Router, Eq. 7 and 8 | `moue/router.py` |
| UELB, Eq. 6, and the logit-bias warmup | `moue/uelb.py` |
| Warm-start logit suppression, Eq. 9 | `universal_logit_bias(..., suppression=1e4, suppression_frac=...)` |
| Expert computation, Eq. 3 | `moue/pool.py`, `moue/kernels/` |
| A small causal LM to train end to end | `moue/model.py` |

Not implemented: selecting Universal Experts from an existing MoE checkpoint by activation rate
(warm-start step 1), and the paper's group-wise estimate of the UELB statistics (the loss is
evaluated per layer instead). Where the paper is not specific, the choice made is written in the
module docstring; the main one is that the router's fast-weight state covers the shared UE window
of a connectivity group and biases universal experts only.

## The kernels

One MoE sublayer is `y[t] = sum_i gate[t,i] * W_out[e] (silu(W_gate[e] x[t]) * (W_up[e] x[t]))`
over the `k` experts `e` chosen for token `t`. Routed (token, expert) slots are sorted by expert id
and processed by four kernel launches:

1. **Pooled grouped GEMM** (`kernels/pooled_grouped_gemm.py`): `[gate | up] = X @ W_in[e]^T`.
   Tensor cores (`mma.sync` 16x8x16, fp32 accumulate), four-stage `cp.async` pipeline. Each thread
   block reads one row of a *tile table* `[expert id, row begin, row end]` and takes its weight
   operand directly from the pool. Ragged groups need no padding: rows past `row end` are masked.
2. **`swiglu_scale`** (`kernels/simt.py`): SwiGLU and the router gate in one pass.
3. **Pooled grouped GEMM** again for `W_out`.
4. **`combine_topk`**: sums each token's `k` expert outputs back into token order, one writer per
   element, deterministic.

Backward: the input gradient reuses kernel 1 with the pool transposed. Weight gradients are
computed per active expert with `torch.addmm_` and accumulated directly into `pool.w_in.grad` /
`pool.w_out.grad` in fp32, because returning a dense pool-sized gradient to autograd for every
layer would allocate the whole pool once per layer per step. Consequence: they are produced by
`loss.backward()` but are invisible to `torch.autograd.grad`.

Requirements of the kernel path: NVIDIA GPU with sm_80 or newer, fp16 or bf16 compute,
`hidden_size` and `expert_hidden` divisible by 8, one GPU per process. Otherwise the model falls
back to the PyTorch path (`backend="auto"`).

The GEMM is derived from NVIDIA's BSD-3 Ampere example `tensorop_gemm.py`; the licence notice is
kept in the file. It was chosen because it runs on every tensor-core GPU. On Blackwell, NVIDIA's
`examples/python/CuTeDSL/cute/blackwell/kernel/moe/torch_grouped_mm.py` (TMA + `tcgen05`) will be
faster and could replace kernel 1 behind the same tile-table interface.

## Use

```bash
pip install -r requirements.txt
```

```bash
pytest tests/test_cpu.py tests/test_compile.py
```

```bash
pytest tests/test_gpu.py -v
```

```bash
python bench/bench_expert_ffn.py
```

```python
import torch, torch.nn.functional as F
from moue import MoUEConfig, MoUETransformer, uelb_loss

cfg = MoUEConfig(hidden_size=768, num_layers=18, expert_hidden=192, top_k=2,
                 local_per_layer=4, num_universal=16, window=8, group_size=5, stride=1)
model = MoUETransformer(cfg).cuda()
opt = torch.optim.AdamW(model.parameters(), lr=5e-4, betas=(0.9, 0.95), weight_decay=0.1)

for step, tokens in enumerate(batches):          # tokens: (batch, seq) int64 on cuda
    model.experts.set_progress(step / total_steps)   # UELB warmup bias on universal logits
    with torch.autocast("cuda", dtype=torch.bfloat16):
        logits, routes = model(tokens[:, :-1])
    loss = F.cross_entropy(logits.float().flatten(0, 1), tokens[:, 1:].flatten())
    (loss + 1e-3 * uelb_loss(routes, model.experts.topology)).backward()
    opt.step(); opt.zero_grad()
```

To use MoUE layers inside another model, call `MoUEExperts.begin(h)` once per forward pass and
`MoUEExperts.layer(i, h, ctx)` in place of layer `i`'s feed-forward block.
