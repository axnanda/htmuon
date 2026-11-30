"""Run a whole experiment plan as a resumable queue of subprocess jobs.

    python run_queue.py --plan pilot_cpu      # tonight: CPU, small models
    python run_queue.py --plan gpu_main       # tomorrow: one GPU, all sizes
    python run_queue.py --plan gpu_ckpts      # tomorrow: training dynamics
    python run_queue.py --plan gpu_jlens      # tomorrow: Jacobian lens, 560M + 1.1B pairs
    python run_queue.py --plan gpu_synth_s0   # E7 (one seed; _s1, _s2 for the others)
    python run_queue.py --plan gpu_main --dry # list jobs

Every job writes results/<plan>/<exp>/<tag>.{json,csv} and is skipped if that file
already exists, so the queue can be killed and restarted at any time. Model
weights are deleted from the Hugging Face cache after the last job that needs
them (--keep to disable), which keeps disk use to one or two models at a time.
"""
from __future__ import annotations

import argparse
import subprocess
import sys
import time
from pathlib import Path

import common as C

HERE = Path(__file__).resolve().parent

# token-aligned checkpoints: FloatLM steps are 2M tokens, TriLM steps 1M tokens.
# 140/160 and 190/200 bracket TriLM's recipe events (peak-LR drop at ~150B tokens,
# weight-decay removal at ~200B; Spectra Sec. 3), so a change concentrated in
# those intervals can be attributed to the schedule rather than to the format.
CKPT_TOKENS_B = [10, 20, 40, 80, 120, 140, 160, 190, 200, 240, 280]
TRILM_SCHEDULE_EVENTS_B = [150, 200]

# E7 grid: (format, learning rate or None for the default) x width x seed.
# fp at lr 2e-3 is the learning-rate control for the ternary runs.
SYNTH_FORMATS = [("fp", None), ("fp", 2e-3), ("tern", None), ("int8", None)]
SYNTH_WIDTHS = [128, 256, 512]


def ckpt_rev(family: str, tokens_b: int) -> str:
    return f"step{tokens_b * 1_000_000_000 // C.TOKENS_PER_STEP[family]}"


def jobs_for_model(family, size, bits=None, revision=None, conflict_args="", memgap_args="",
                   htsr=True, memgap=True, arith=True):
    tag = C.model_tag(family, size, bits, revision)
    m = f"--family {family} --size {size}" + (f" --bits {bits}" if bits else "") + \
        (f" --revision {revision}" if revision else "")
    J = [("conflict", tag, f"run_conflict.py {m} {conflict_args}", "json")]
    if memgap:
        J.append(("memgap", tag, f"run_memgap.py {m} {memgap_args}", "json"))
    if htsr:
        J.append(("htsr", tag, f"run_htsr.py {m}", "csv"))
    if arith:
        J.append(("arith", tag, f"run_arith.py {m}", "json"))
    return J


def plan(name: str):
    J = []
    if name == "pilot_cpu":
        ca, ma = "--n_cf 1000 --n_nq 200 --bs 16", "--n_docs 250 --max_tok 256 --bs 8"
        # (no arithmetic in the pilot: models <= 560M cannot add two-digit numbers even in base 10)
        for size in ["99M", "190M", "390M", "560M"]:
            for fam in ["float", "tri"]:
                J += jobs_for_model(fam, size, conflict_args=ca, memgap_args=ma, arith=False)
        for bits in [4, 3]:  # post-training quantization: is it low bits, or training at low bits?
            J += jobs_for_model("quant", "390M", bits, conflict_args=ca, memgap_args=ma, arith=False)
        for tb in [10, 40, 80, 160, 280]:  # training dynamics: TriLM only (see TernPTQ note below)
            J += jobs_for_model("tri", "99M", revision=ckpt_rev("tri", tb),
                                conflict_args="--n_cf 600 --n_nq 100 --bs 16", memgap=False, arith=False)
        for size in ["99M", "190M", "390M", "560M"]:  # FloatLM ternarized after training (PTQ) vs TriLM (QAT)
            J += jobs_for_model("ternptq", size, conflict_args=ca, memgap_args=ma, arith=False)
    elif name == "gpu_main":
        ca, ma = "--n_cf 4000 --n_nq 1500 --bs 64", "--n_docs 2000 --max_tok 1024 --bs 16"
        for size in C.SIZES:
            for fam in ["float", "tri"]:
                J += jobs_for_model(fam, size, conflict_args=ca, memgap_args=ma)
        for size in ["560M", "1.1B", "3.9B"]:
            for bits in [8, 6, 4, 3]:
                J += jobs_for_model("quant", size, bits, conflict_args=ca, memgap_args=ma)
        # FloatLM ternarized after training collapses to chance at 99M-560M (pilot); keep it only as a
        # cheap negative control at two larger sizes (conflict + verbatim recall), not a full arm
        for size in ["1.1B", "3.9B"]:
            J += jobs_for_model("ternptq", size, conflict_args=ca, memgap_args=ma, htsr=False, arith=False)
    elif name == "gpu_jlens":
        # fit a Jacobian lens per model, then re-score the conflict prompts through it
        for size in ["560M", "1.1B"]:
            for fam in ["float", "tri"]:
                tag = C.model_tag(fam, size)
                m = f"--family {fam} --size {size}"
                J.append(("jlens", tag, f"fit_jlens.py {m} --n_prompts 120", "pt"))
                J.append(("conflict", tag, f"run_conflict.py {m} --n_cf 2000 --n_nq 200 --bs 64 "
                                           f"--jlens {{root}}/jlens/{tag}.pt", "json"))
    elif name.startswith("gpu_synth"):
        # gpu_synth = all seeds; gpu_synth_s0 / _s1 / _s2 = one seed each (run shards in parallel)
        seeds = [int(name[-1])] if name[-2:-1] == "s" else [0, 1, 2]
        for seed in seeds:
            for fmt, lr in SYNTH_FORMATS:
                for d in SYNTH_WIDTHS:
                    tagx = f"_lr{lr:g}" if lr else ""
                    run = f"{fmt}_N40000_d{d}_L6_s{seed}{tagx}"
                    J.append(("synth", run, f"train_synth.py --fmt {fmt} --seed {seed} --people 40000 "
                                            f"--d {d} --layers 6 --heads {max(2, d // 64)} --steps 20000"
                                            + (f" --lr {lr:g} --tag {tagx}" if lr else ""), "json"))
    elif name == "gpu_ckpts":
        # TriLM only: Spectra's FloatLM *_Unpacked_ckpts repos contain TERNARIZED weights (3 distinct
        # values per matrix; checked at 99M, 1.1B, 3.9B), so no fp16 training checkpoints exist.
        # Float-vs-ternary training dynamics come from E7 (train_synth.py) instead.
        for size in ["1.1B", "3.9B"]:
            for tb in CKPT_TOKENS_B:
                for fam in ["tri"]:
                    J += jobs_for_model(fam, size, revision=ckpt_rev(fam, tb),
                                        conflict_args="--n_cf 2000 --n_nq 500 --bs 64",
                                        memgap_args="--n_docs 1000 --max_tok 1024 --bs 16",
                                        arith=False)
    else:
        raise ValueError(name)
    return J


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--plan", required=True)
    ap.add_argument("--dry", action="store_true")
    ap.add_argument("--keep", action="store_true", help="keep downloaded weights")
    a = ap.parse_args()
    J = plan(a.plan)
    if a.plan.startswith("gpu") and not a.dry:
        import torch
        assert torch.cuda.is_available(), (
            "gpu plan but torch sees no CUDA device: check `nvidia-smi` and that torch's CUDA build "
            "matches the driver (see setup_gpu.sh); refusing to run on CPU")
    # purge weights after the last job of each model
    last = {}
    for i, (_, tag, _, _) in enumerate(J):
        last[tag] = i
    # each plan writes to its own tree: results/<plan>/<exp>/<tag>.<ext>
    root = C.RESULTS / a.plan
    todo = [(i, j) for i, j in enumerate(J) if not (root / j[0] / f"{j[1]}.{j[3]}").exists()]
    print(f"[queue] {a.plan}: {len(J)} jobs, {len(todo)} to do", flush=True)
    if a.dry:
        for _, j in todo:
            print("  ", j[2])
        return
    for i, (exp, tag, cmd, _ext) in todo:
        cmd = cmd.replace("{root}", str(root)) + f" --out {root / exp}"
        if not a.keep and last[tag] == i and exp != "synth":
            cmd += " --purge"
        t0 = time.time()
        print(f"[queue] start {exp} {tag}", flush=True)
        r = subprocess.run([sys.executable] + cmd.split(), cwd=HERE)
        print(f"[queue] {'ok' if r.returncode == 0 else 'FAILED rc=%d' % r.returncode} {exp} {tag} "
              f"{time.time()-t0:.0f}s", flush=True)


if __name__ == "__main__":
    main()
