"""Run a whole experiment plan as a resumable queue of subprocess jobs.

    python run_queue.py --plan pilot_cpu      # tonight: CPU, small models
    python run_queue.py --plan gpu_main       # tomorrow: one GPU, all sizes
    python run_queue.py --plan gpu_ckpts      # tomorrow: training dynamics
    python run_queue.py --plan gpu_main --dry # list jobs and rough cost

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

# token-aligned checkpoints: FloatLM steps are 2M tokens, TriLM steps 1M tokens
CKPT_TOKENS_B = [10, 20, 40, 80, 120, 160, 200, 240, 280]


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
        for size in ["99M", "190M", "390M", "560M"]:
            for fam in ["float", "tri"]:
                J += jobs_for_model(fam, size, conflict_args=ca, memgap_args=ma)
        for bits in [4, 3]:  # post-training quantization: is it low bits, or training at low bits?
            J += jobs_for_model("quant", "390M", bits, conflict_args=ca, memgap_args=ma)
        for tb in [10, 40, 80, 160, 280]:  # training dynamics, smallest pair
            for fam in ["float", "tri"]:
                J += jobs_for_model(fam, "99M", revision=ckpt_rev(fam, tb),
                                    conflict_args="--n_cf 600 --n_nq 100 --bs 16", memgap=False,
                                    arith=False)
    elif name == "gpu_main":
        ca, ma = "--n_cf 4000 --n_nq 1500 --bs 64", "--n_docs 2000 --max_tok 1024 --bs 16"
        for size in C.SIZES:
            for fam in ["float", "tri"]:
                J += jobs_for_model(fam, size, conflict_args=ca, memgap_args=ma)
        for size in ["560M", "1.1B", "3.9B"]:
            for bits in [8, 6, 4, 3]:
                J += jobs_for_model("quant", size, bits, conflict_args=ca, memgap_args=ma)
    elif name == "gpu_ckpts":
        for size in ["1.1B", "3.9B"]:
            for tb in CKPT_TOKENS_B:
                for fam in ["float", "tri"]:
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
        cmd += f" --out {root / exp}"
        if not a.keep and last[tag] == i:
            cmd += " --purge"
        t0 = time.time()
        print(f"[queue] start {exp} {tag}", flush=True)
        r = subprocess.run([sys.executable] + cmd.split(), cwd=HERE)
        print(f"[queue] {'ok' if r.returncode == 0 else 'FAILED rc=%d' % r.returncode} {exp} {tag} "
              f"{time.time()-t0:.0f}s", flush=True)


if __name__ == "__main__":
    main()
