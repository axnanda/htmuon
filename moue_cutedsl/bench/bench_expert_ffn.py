"""Time the MoUE expert FFN: CuTe DSL kernels vs. the PyTorch reference.

    python bench/bench_expert_ffn.py                       # MoE-160M-like shapes
    python bench/bench_expert_ffn.py --hidden 1536 --expert-hidden 96 --reachable 64 --top-k 8
"""

import argparse
import os
import sys
import time

import torch

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))

from moue import ExpertPool, build_plan, expert_ffn_cute, expert_ffn_reference  # noqa: E402


def timed(fn, iters, warmup=3):
    for _ in range(warmup):
        fn()
    torch.cuda.synchronize()
    t0 = time.perf_counter()
    for _ in range(iters):
        fn()
    torch.cuda.synchronize()
    return (time.perf_counter() - t0) / iters * 1e3


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--tokens", type=int, default=65536)
    p.add_argument("--hidden", type=int, default=768)
    p.add_argument("--expert-hidden", type=int, default=192)
    p.add_argument("--pool", type=int, default=120, help="experts in the whole pool")
    p.add_argument("--reachable", type=int, default=12, help="experts reachable from this layer")
    p.add_argument("--top-k", type=int, default=2)
    p.add_argument("--dtype", default="bfloat16", choices=["bfloat16", "float16"])
    p.add_argument("--iters", type=int, default=20)
    args = p.parse_args()
    if not torch.cuda.is_available():
        sys.exit("This benchmark needs an NVIDIA GPU.")

    dev, dtype = "cuda", getattr(torch, args.dtype)
    torch.manual_seed(0)
    pool = ExpertPool(args.pool, args.hidden, args.expert_hidden).to(dev)
    x = torch.randn(args.tokens, args.hidden, device=dev, dtype=dtype)
    allow = torch.randperm(args.pool, device=dev)[: args.reachable]
    scores = torch.rand(args.tokens, args.reachable, device=dev)
    gates, idx = scores.topk(args.top_k, dim=-1)
    gates = gates / gates.sum(-1, keepdim=True)
    plan = build_plan(allow[idx])
    w_in, w_out = pool.cast(dtype)

    def fwd_cute():
        with torch.no_grad():
            return expert_ffn_cute(x, w_in, w_out, plan, gates)

    def fwd_ref():
        with torch.no_grad():
            return expert_ffn_reference(x, w_in, w_out, plan, gates)

    xg = x.clone().requires_grad_()

    def train_cute():
        pool.zero_grad()
        expert_ffn_cute(xg, w_in, w_out, plan, gates, pool).float().sum().backward()

    def train_ref():
        pool.zero_grad()
        with torch.autocast("cuda", dtype=dtype):
            y = expert_ffn_reference(xg, pool.w_in, pool.w_out, plan, gates)
        y.float().sum().backward()

    err = (fwd_cute().float() - fwd_ref().float()).abs().max() / fwd_ref().float().abs().max()
    print(f"{torch.cuda.get_device_name()}  tokens={args.tokens} k={args.top_k} d={args.hidden} "
          f"h={args.expert_hidden} reachable={args.reachable} {args.dtype}")
    print(f"max forward difference vs reference: {err:.4f} of scale")
    rows = [
        ("forward", timed(fwd_cute, args.iters), timed(fwd_ref, args.iters)),
        ("forward + backward", timed(train_cute, args.iters), timed(train_ref, args.iters)),
    ]
    print(f"{'':20s}{'CuTe DSL':>12s}{'PyTorch':>12s}{'speedup':>10s}")
    for name, cute_ms, ref_ms in rows:
        print(f"{name:20s}{cute_ms:10.2f}ms{ref_ms:10.2f}ms{ref_ms / cute_ms:9.2f}x")


if __name__ == "__main__":
    main()
