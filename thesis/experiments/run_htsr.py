"""Experiment 4: heavy-tailed self-regularization (HT-SR) metrics of the weights.

For every linear layer, the empirical spectral density (ESD) of W^T W and the
fitted power-law exponent alpha (WeightWatcher, Martin & Mahoney; the metric
used throughout Prof. Yang's group, e.g. AlphaDecay / HTMuon). Smaller alpha =
heavier tail = (per HT-SR) more strongly "trained"/correlated structure.

Questions: does ternarization change the per-layer alpha profile compared to
the matched FloatLM? Does alpha in the late layers (where Jin et al. locate
prior restoration) predict the late-layer reversal measured in run_conflict.py
across models and checkpoints?

For TriLM the "Unpacked" weights are ternary values times a per-matrix scale,
so the ESD is that of a {-1,0,+1} matrix; heavy tails there can only come from
correlations in the sign pattern, not from large individual weights.
Also recorded: stable rank, spectral norm, and for TriLM the fraction of zeros.

Output: results/htsr/<tag>.csv
"""
from __future__ import annotations

import argparse
import time
from pathlib import Path

import numpy as np
import pandas as pd
import torch

import common as C


def powerlaw_alpha(ev: np.ndarray, xmin_quantile_grid=np.linspace(0.5, 0.95, 19)) -> tuple[float, float]:
    """Clauset-Shalizi-Newman continuous power-law fit of the ESD tail:
    alpha = 1 + n / sum(log(x/xmin)), xmin chosen to minimize the KS distance.
    (Same estimator WeightWatcher uses; reimplemented to avoid its heavy deps.)"""
    ev = np.sort(ev[ev > 1e-12])
    best = (np.inf, np.nan, np.nan)
    for q in xmin_quantile_grid:
        xmin = np.quantile(ev, q)
        tail = ev[ev >= xmin]
        if len(tail) < 10:
            continue
        a = 1 + len(tail) / np.sum(np.log(tail / xmin))
        emp = np.arange(len(tail)) / len(tail)
        fit = 1 - (tail / xmin) ** (1 - a)
        ks = np.max(np.abs(emp - fit))
        if ks < best[0]:
            best = (ks, a, xmin)
    return float(best[1]), float(best[0])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--family", required=True, choices=["tri", "float", "quant", "ternptq"])
    ap.add_argument("--size", required=True)
    ap.add_argument("--bits", type=int, default=None)
    ap.add_argument("--revision", default=None)
    ap.add_argument("--purge", action="store_true")
    ap.add_argument("--out", default=str(C.RESULTS / "htsr"))
    a = ap.parse_args()
    C.set_threads()
    tag = C.model_tag(a.family, a.size, a.bits, a.revision)
    path = Path(a.out) / f"{tag}.csv"
    if path.exists():
        print(f"[skip] {path} exists"); return
    t0 = time.time()
    model, _ = C.load(a.family, a.size, a.bits, a.revision, dtype=torch.float32)
    rows = []
    dev = C.pick_device()
    for name, mod in model.named_modules():
        if not isinstance(mod, torch.nn.Linear) or name == "lm_head":
            continue
        W = mod.weight.detach().to(dev, torch.float32)
        s = torch.linalg.svdvals(W).cpu().numpy()
        ev = s ** 2
        alpha, ks = powerlaw_alpha(ev)
        layer = int(name.split(".")[2]) if name.startswith("model.layers.") else -1
        # control: alpha after absmean-ternarizing THIS matrix (TriLM's quantizer family). For a
        # float model this separates "ternarization changes the ESD" from "ternary TRAINING
        # learned different structure"; for TriLM it is (up to scale) the identity.
        sc = W.abs().mean().clamp(min=1e-12)
        Wt = (W / sc).round().clamp(-1, 1)
        alpha_tern, _ = powerlaw_alpha((torch.linalg.svdvals(Wt).cpu().numpy()) ** 2)
        rows.append({"name": name, "layer": layer, "kind": name.split(".")[-1],
                     "alpha": alpha, "ks": ks, "alpha_ternarized": alpha_tern, "spectral_norm": float(s[0]),
                     "stable_rank": float((s ** 2).sum() / s[0] ** 2),
                     "frac_zero": float((W == 0).float().mean()),
                     "n_unique": int(min(torch.unique(W[:64]).numel(), 99))})
    path.parent.mkdir(parents=True, exist_ok=True)
    pd.DataFrame(rows).to_csv(path, index=False)
    print(f"[done] {tag}: {len(rows)} matrices, median alpha {np.nanmedian([r['alpha'] for r in rows]):.2f} "
          f"in {time.time()-t0:.0f}s", flush=True)
    rid = C.repo_id(a.family, a.size, a.bits, ckpt=a.revision is not None)
    C.free(model, purge_cache_for=rid if a.purge else None)


if __name__ == "__main__":
    main()
