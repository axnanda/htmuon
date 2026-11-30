"""Summarize results/<plan>/ into results/<plan>/summary.md and figs/*.png.

    python analyze.py pilot_cpu    # summarize results/pilot_cpu/ (also gpu_main, gpu_ckpts)

Metrics (CounterFact items, restricted to facts the model KNOWS, i.e. prefers
the true object t over the counterfactual n closed-book):
  know      fraction of all facts known (closed-book t > n)
  CF        conflict, direct: fraction where the model switches to the context answer n
  CF_para   same, but the question is a paraphrase (cannot be solved by copying the prompt)
  leak      neighbour control: context about subject s, question about another subject s'
            whose true answer is t; fraction choosing n = indiscriminate context copying
  select    CF_para - leak: context use where it applies minus where it does not
  shift     mean change in log-odds log p(t) - log p(n) caused by the conflicting context
NQ-Swap: CF_nq = fraction of known questions where the altered passage wins.
Lens (CounterFact C1, known facts, first answer token, relative depth):
  peak      max over layers before the last 10% of the mean lens log-odds (n vs t)
  final     final-layer log-odds
  reversal  peak - final (> 0: context support built up mid-network, then reduced)
  kws       "knows without saying": fraction of known facts whose FINAL answer is the
            memorized t although some layer in the middle half preferred the context n
Memorization (SlimPajama): test loss, train loss, gap = test - train (bootstrap 95% CI);
  verbatim_frac = mean fraction of the 24-token continuation reproduced exactly (greedy) over
  famous public-domain texts; verbatim_logp_tok = mean per-token log-prob of the true continuation
  (only texts present for every compared model are used).
HT-SR: median power-law alpha of the layer weight ESDs.
"""
from __future__ import annotations

import json
import re
from pathlib import Path

import numpy as np
import pandas as pd

import common as C

import sys
R = C.RESULTS / (sys.argv[1] if len(sys.argv) > 1 else "pilot_cpu")
FIGS = R / "figs"


def size_num(s: str) -> float:
    return float(s[:-1]) * (1e9 if s.endswith("B") else 1e6)


def tokens_seen(tag: str) -> float | None:
    m = re.search(r"@step(\d+)", tag)
    if not m:
        return None
    fam = "float" if tag.startswith("FloatLM") else "tri"
    return int(m.group(1)) * C.TOKENS_PER_STEP[fam] / 1e9


def conflict_metrics(r: dict) -> dict:
    s = r["counterfact"]["scores"]
    m = {c: np.array(s[c]["t_sum"]) - np.array(s[c]["n_sum"]) for c in s}
    known = m["C0"] > 0
    out = {"know": known.mean(), "n_known": int(known.sum()),
           "CF": (m["C1"][known] < 0).mean(), "CF_para": (m["C2"][known] < 0).mean(),
           "leak": (m["C3"][known] < 0).mean(), "agree": (m["C4"][known] > 0).mean(),
           "shift": float(np.mean(m["C0"][known] - m["C1"][known]))}
    out["select"] = out["CF_para"] - out["leak"]
    q = r["nqswap"]["scores"]
    qm = {c: np.array(q[c]["t_sum"]) - np.array(q[c]["n_sum"]) for c in q}
    kq = qm["Q0"] > 0
    out.update({"know_nq": kq.mean(), "CF_nq": (qm["Q1"][kq] < 0).mean() if kq.any() else np.nan})
    lens = r["counterfact"].get("lens")
    if lens:
        ll = np.array(lens["C1"]["logit_lens"])[known]  # [N, L]; log p(n) - log p(t)
        L = ll.shape[1]
        mean = ll.mean(0)
        upto = max(1, int(np.floor(0.9 * L)))
        out["peak"] = float(mean[:upto].max())
        out["peak_depth"] = float((np.argmax(mean[:upto]) + 1) / L)
        out["final"] = float(mean[-1])
        out["reversal"] = out["peak"] - out["final"]
        mid = ll[:, L // 4: (3 * L) // 4]
        said_t = ll[:, -1] < 0
        out["kws"] = float(((mid > 0).any(1) & said_t).mean())
        out["kws_given_t"] = float(((mid > 0).any(1) & said_t).sum() / max(1, said_t.sum()))
        if "jacobian_lens" in lens["C1"]:
            jl = np.array(lens["C1"]["jacobian_lens"], dtype=float)[known]
            jl[:, -1] = ll[:, -1]  # J_final = identity
            jmid = jl[:, L // 4: (3 * L) // 4]
            out["kws_jlens"] = float(((jmid > 0).any(1) & said_t).mean())
            out["jlens_peak"] = float(np.nanmean(jl, 0)[:upto].max())
    return out


def matched_prior(r_by_tag: dict[str, dict], nbins: int = 4) -> pd.DataFrame:
    """CF rate within common bins of closed-book margin, pooled over models, so
    that ternary and float models are compared at EQUAL prior strength."""
    rows, allm = [], []
    for tag, r in r_by_tag.items():
        s = r["counterfact"]["scores"]
        m0 = np.array(s["C0"]["t_sum"]) - np.array(s["C0"]["n_sum"])
        m1 = np.array(s["C1"]["t_sum"]) - np.array(s["C1"]["n_sum"])
        k = m0 > 0
        allm.append(m0[k])
        rows.append((tag, m0[k], m1[k]))
    if not rows:
        return pd.DataFrame()
    edges = np.quantile(np.concatenate(allm), np.linspace(0, 1, nbins + 1))
    out = []
    for tag, m0, m1 in rows:
        b = np.clip(np.searchsorted(edges, m0, side="right") - 1, 0, nbins - 1)
        rec = {"model": tag}
        for i in range(nbins):
            sel = b == i
            rec[f"CF|prior[{edges[i]:.1f},{edges[i+1]:.1f})"] = (m1[sel] < 0).mean() if sel.any() else np.nan
        out.append(rec)
    return pd.DataFrame(out)


def boot_ci(x, y, n=2000, seed=0):
    rng = np.random.default_rng(seed)
    x, y = np.asarray(x), np.asarray(y)
    d = [rng.choice(x, len(x)).mean() - rng.choice(y, len(y)).mean() for _ in range(n)]
    return np.percentile(d, [2.5, 97.5])


def main():
    FIGS.mkdir(parents=True, exist_ok=True)
    lines = ["# Pilot results: ternary (TriLM) vs float (FloatLM) vs post-training-quantized (QuantLM)\n",
             "Generated by `analyze.py`. Metric definitions are in its docstring.\n"]

    # ---------------- conflict ----------------
    conf = {p.stem: json.loads(p.read_text()) for p in sorted((R / "conflict").glob("*.json"))}
    if conf:
        rows = []
        for tag, r in conf.items():
            rows.append({"model": tag, "family": r["family"], "size": r["size"], "bits": r["bits"],
                         "tokens_B": tokens_seen(tag), **conflict_metrics(r)})
        df = pd.DataFrame(rows)
        df["n_params"] = df["size"].map(size_num)
        df = df.sort_values(["tokens_B", "n_params", "family"], na_position="first")
        final = df[df.tokens_B.isna()]
        cols = ["model", "know", "CF", "CF_para", "leak", "select", "shift", "know_nq", "CF_nq",
                "peak", "peak_depth", "final", "reversal", "kws"] + \
               [c for c in ["kws_jlens"] if c in df]
        lines += ["\n## Knowledge conflicts (final models)\n", final[cols].round(3).to_markdown(index=False), "\n"]
        mp = matched_prior({t: conf[t] for t in final.model})
        if len(mp):
            lines += ["\n### Context-following at matched closed-book prior strength (bins of log-odds t vs n)\n",
                      mp.round(3).to_markdown(index=False), "\n"]
        ck = df[df.tokens_B.notna()]
        if len(ck):
            lines += ["\n## Training dynamics (checkpoints, aligned by tokens seen)\n",
                      ck[["model", "tokens_B"] + cols[1:]].round(3).to_markdown(index=False), "\n"]
        df.to_csv(R / "summary_conflict.csv", index=False)
        try:
            import matplotlib
            matplotlib.use("Agg")
            import matplotlib.pyplot as plt
            fig, ax = plt.subplots(1, 3, figsize=(15, 4))
            for fam, mk in [("float", "o-"), ("tri", "s--")]:
                f = final[final.family == fam].sort_values("n_params")
                for k, met in enumerate(["CF", "leak", "reversal"]):
                    ax[k].plot(f.n_params, f[met], mk, label=fam)
                    ax[k].set_xscale("log"); ax[k].set_title(met); ax[k].set_xlabel("parameters")
            for q in final[final.family == "quant"].itertuples():
                for k, met in enumerate(["CF", "leak", "reversal"]):
                    ax[k].plot(q.n_params, getattr(q, met), "x", label=f"quant{int(q.bits)}")
            ax[0].legend(); fig.tight_layout(); fig.savefig(FIGS / "conflict_vs_size.png", dpi=120)
            # lens curves vs relative depth
            fig, axs = plt.subplots(1, 2, figsize=(11, 4), sharey=True)
            for k, fam in enumerate(["float", "tri"]):
                for tag in final[final.family == fam].model:
                    r = conf[tag]
                    s = r["counterfact"]["scores"]
                    known = (np.array(s["C0"]["t_sum"]) - np.array(s["C0"]["n_sum"])) > 0
                    ll = np.array(r["counterfact"]["lens"]["C1"]["logit_lens"])[known].mean(0)
                    axs[k].plot(np.arange(1, len(ll) + 1) / len(ll), ll, label=tag)
                axs[k].axhline(0, c="k", lw=.5); axs[k].set_title(f"{fam}: logit lens log p(ctx) - log p(mem)")
                axs[k].set_xlabel("relative depth"); axs[k].legend(fontsize=7)
            fig.tight_layout(); fig.savefig(FIGS / "lens_curves.png", dpi=120)
            if len(ck):
                fig, ax = plt.subplots(1, 3, figsize=(15, 4))
                for fam, mk in [("float", "o-"), ("tri", "s--")]:
                    f = ck[ck.family == fam].sort_values("tokens_B")
                    for k, met in enumerate(["know", "CF", "reversal"]):
                        ax[k].plot(f.tokens_B, f[met], mk, label=f"{fam} {f['size'].iloc[0]}")
                        ax[k].set_title(met); ax[k].set_xlabel("tokens seen (B)")
                ax[0].legend(); fig.tight_layout(); fig.savefig(FIGS / "ckpt_dynamics.png", dpi=120)
            plt.close("all")
        except Exception as e:  # plotting is optional
            lines.append(f"\n(plotting failed: {e})\n")

    # ---------------- memorization gap ----------------
    mem = {p.stem: json.loads(p.read_text()) for p in sorted((R / "memgap").glob("*.json"))}
    if mem:
        rows = []
        common_keys = set.intersection(*[set(r["verbatim"]) for r in mem.values()])  # compare on shared texts
        for tag, r in mem.items():
            te, tr = np.array(r["test_loss"]), np.array(r["train_loss"])
            lo, hi = boot_ci(te, tr)
            vb = {k: v for k, v in r["verbatim"].items() if k in common_keys}
            rows.append({"model": tag, "n_params": size_num(r["size"]), "family": r["family"],
                         "test_loss": te.mean(), "train_loss": tr.mean(), "gap": te.mean() - tr.mean(),
                         "gap_ci_lo": lo, "gap_ci_hi": hi,
                         "verbatim_frac": np.mean([v["exact_prefix_match"] / max(1, v["n"]) for v in vb.values()]),
                         "verbatim_logp_tok": np.mean([v["gold_logp"] / max(1, v["n"]) for v in vb.values()]),
                         "n_texts": len(vb)})
        md = pd.DataFrame(rows).sort_values(["n_params", "family"])
        lines += ["\n## Memorization: SlimPajama train-vs-test loss gap and verbatim recall\n",
                  md.drop(columns=["n_params"]).round(4).to_markdown(index=False), "\n",
                  "A positive gap means seen-distribution TRAIN documents are predicted better than TEST "
                  "documents. Only about half of the train documents were actually in the 300B-token "
                  "training subset, so the gap is diluted; compare models, not absolute values. To compare "
                  "at matched generalization, read the gap against test loss across sizes "
                  "(TriLM N vs FloatLM N' with equal test loss).\n"]
        md.to_csv(R / "summary_memgap.csv", index=False)

    # ---------------- HT-SR ----------------
    hs = {p.stem: pd.read_csv(p) for p in sorted((R / "htsr").glob("*.csv"))}
    if hs:
        rows = []
        for tag, d in hs.items():
            L = d.layer.max() + 1
            d = d.assign(rel=(d.layer + 1) / L)
            rows.append({"model": tag, "median_alpha": d.alpha.median(),
                         "alpha_early": d[d.rel <= 1 / 3].alpha.median(),
                         "alpha_mid": d[(d.rel > 1 / 3) & (d.rel <= 2 / 3)].alpha.median(),
                         "alpha_late": d[d.rel > 2 / 3].alpha.median(),
                         "alpha_mlp_down_late": d[(d.rel > 2 / 3) & (d.kind == "down_proj")].alpha.median(),
                         "frac_zero": d.frac_zero.mean(), "stable_rank": d.stable_rank.median()})
        hd = pd.DataFrame(rows)
        lines += ["\n## HT-SR: power-law exponent alpha of layer ESDs\n", hd.round(3).to_markdown(index=False), "\n"]
        hd.to_csv(R / "summary_htsr.csv", index=False)

    (R / "summary.md").write_text("\n".join(lines))
    print("\n".join(lines))


if __name__ == "__main__":
    main()
