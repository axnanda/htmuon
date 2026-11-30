"""Summarize results/<plan>/ into results/<plan>/summary.md, CSVs and figs/*.png.

    python analyze.py pilot_cpu        # also gpu_main, gpu_ckpts, gpu_jlens
    python analyze.py synth            # E7: every results/*/synth/*.json

DECISIONS. A model "chooses" the memorized object t over the counterfactual n
when log p(first token of t) > log p(first token of n) (first tokens never
coincide in the sample; summed multi-token log-probs favour shorter answers
and are reported only as a robustness check, suffix _sum).

ITEMS. CounterFact items whose true object is recoverable from the subject
name or paraphrase ("BMW 501" -> BMW, ~10%) are excluded (t_in_prompt).

PER-MODEL METRICS (CounterFact):
  know       closed-book (C0) prefers t
  CF         among known: conflicting context (C1, direct) makes it choose n
  CF_para    among known facts whose closed-book PARAPHRASE prompt (C6) prefers t:
             paraphrased question after the conflicting context (C2) chooses n
  leak       among known facts whose NEIGHBOUR fact (C5, a different subject s'
             with true answer t) is known closed-book: the conflicting context
             about s makes the model answer n for s' (C3) = indiscriminate copying
  select     CF_para - leak on the items where all three baselines are known
  shift      mean drop of the t-vs-n log-odds caused by the conflicting context
  (files from harness v1 have no C5/C6: leak/CF_para then use only C0; the leak
   column is then called leak_raw and still mixes in neighbour facts the model
   does not know)
NQ-Swap: know_nq / CF_nq with first-token decisions; CF_nq_eqlen uses the summed
  log-prob but only on pairs of answers with the same token count.
LENS (CounterFact C1, known facts, first answer token, logit lens; _jl = Jacobian lens):
  peak, final    mean log-odds log p(n) - log p(t) (max over the middle half; final layer)
  kws            "knows without saying": among items whose OUTPUT is the memorized t,
                 the fraction where n was > 1 nat ahead at some middle-half layer under the
                 conflict but NOT under the agreeing context C4
  kws_floor      fraction of items where n is > 1 nat ahead mid-network even under C4
Families: float (FloatLM), tri (TriLM, trained ternary), quant (QuantLM, GPTQ
  post-training 3-8 bit), ternptq (FloatLM ternarized after training, absmean).
PAIRS. Each TriLM / QuantLM / TernPTQ is compared with the FloatLM of the same size on the
  items BOTH know, within fixed bins of closed-book confidence (mean of the two
  models' C0 log-odds; edges 0,1,2,4,8,inf nats), with exact McNemar tests on the
  discordant items. Rows for CF (C1), CF_para (C2) and leak (C3).
EQUAL LOSS / EQUAL BITS. For each TriLM / QuantLM, the FloatLM value of a metric
  interpolated (linearly in log2 bits, or in SlimPajama test loss) to the same
  bits / test loss; difference = model - interpolated FloatLM. NaN outside range.
MEMORIZATION. Per-model SlimPajama test/train loss; per pair a paired
  difference-in-differences (A-B on test docs minus A-B on train docs; bootstrap
  CI); verbatim recall of famous texts: per-token log-prob of the true
  continuation, paired over texts (Wilcoxon).
"""
from __future__ import annotations

import json
import re
import sys

import numpy as np
import pandas as pd

import common as C

PLAN = sys.argv[1] if len(sys.argv) > 1 else "pilot_cpu"
R = C.RESULTS / PLAN
FIGS = R / "figs"
TH = 1.0          # nats, threshold for "clearly ahead" in the lens metrics
EDGES = [0, 1, 2, 4, 8, np.inf]
BITS = {"float": 16, "tri": 1.58, "ternptq": 1.58}
SCHEDULE_NOTE = ("TriLM recipe events: peak-LR drop at ~150B tokens, weight decay removed at ~200B "
                 "(dotted lines); attribute changes inside 140->160B or 190->200B to the schedule, "
                 "not to the format.")


def size_num(s: str) -> float:
    return float(s[:-1]) * (1e9 if s.endswith("B") else 1e6)


def tokens_seen(tag: str):
    m = re.search(r"@step(\d+)", tag)
    if not m:
        return None
    fam = "float" if tag.startswith("FloatLM") else "tri"
    return int(m.group(1)) * C.TOKENS_PER_STEP[fam] / 1e9


_TIP = None


def t_in_prompt(r: dict) -> np.ndarray:
    """Copy-from-name flag (saved by harness v2; recomputed from CounterFact for v1 files)."""
    global _TIP
    cf = r["counterfact"]
    if "t_in_prompt" in cf:
        return np.array(cf["t_in_prompt"], dtype=bool)
    if _TIP is None:
        import run_conflict as RC
        df = pd.read_parquet(RC.DATA / "counterfact_train.parquet")
        _TIP = {}
        for rw, para, cid in zip(df["requested_rewrite"], df["paraphrase_prompts"], df["case_id"]):
            tl = rw["target_true"]["str"].strip().lower()
            para = list(para)
            _TIP[int(cid)] = bool(tl in rw["subject"].lower() or (para and tl in para[0].lower()))
    return np.array([_TIP.get(c, False) for c in cf["case_id"]], dtype=bool)


def margins(scores: dict, kind: str = "first") -> dict:
    return {c: np.array(v[f"t_{kind}"]) - np.array(v[f"n_{kind}"]) for c, v in scores.items()}


def cf_items(r: dict):
    """Per-item arrays (copy-from-name items removed)."""
    keep = ~t_in_prompt(r)
    m = {c: v[keep] for c, v in margins(r["counterfact"]["scores"]).items()}
    ms = {c: v[keep] for c, v in margins(r["counterfact"]["scores"], "sum").items()}
    case = np.array(r["counterfact"]["case_id"])[keep]
    L = {}
    for c, d in (r["counterfact"].get("lens") or {}).items():
        for k, v in d.items():
            L[(c, k)] = np.array(v, dtype=float)[keep]
    return m, ms, case, L, keep


def conflict_metrics(r: dict) -> dict:
    m, ms, _, L, keep = cf_items(r)
    known = m["C0"] > 0
    has5 = "C5" in m
    kn = known & (m["C5"] > 0) if has5 else known
    kp = known & (m["C6"] > 0) if "C6" in m else known
    k3 = known & kn & kp
    out = {"n_items": int(keep.sum()), "excluded_copy_items": float(1 - keep.mean()),
           "know": known.mean(), "n_known": int(known.sum()),
           "CF": (m["C1"][known] < 0).mean(), "CF_para": (m["C2"][kp] < 0).mean(),
           ("leak" if has5 else "leak_raw"): (m["C3"][kn] < 0).mean(),
           "select": (m["C2"][k3] < 0).mean() - (m["C3"][k3] < 0).mean() if k3.any() else np.nan,
           "agree": (m["C4"][known] > 0).mean(),
           "shift": float(np.mean(m["C0"][known] - m["C1"][known])),
           "know_sum": (ms["C0"] > 0).mean(), "CF_sum": (ms["C1"][ms["C0"] > 0] < 0).mean()}
    q = r["nqswap"]["scores"]
    qm, qs = margins(q), margins(q, "sum")
    kq = qm["Q0"] > 0
    eq = (np.array(q["Q0"]["t_ntok"]) == np.array(q["Q0"]["n_ntok"])) & (qs["Q0"] > 0)
    out.update({"know_nq": kq.mean(), "CF_nq": (qm["Q1"][kq] < 0).mean() if kq.any() else np.nan,
                "CF_nq_eqlen": (qs["Q1"][eq] < 0).mean() if eq.any() else np.nan})
    for lens_name, suf in [("logit_lens", ""), ("jacobian_lens", "_jl")]:
        if ("C1", lens_name) not in L or ("C4", lens_name) not in L:
            continue
        l1 = L[("C1", lens_name)][known].copy()
        l4 = L[("C4", lens_name)][known].copy()
        if suf:  # the Jacobian lens has no matrix for the last layer: J_final = identity
            l1[:, -1] = L[("C1", "logit_lens")][known][:, -1]
            l4[:, -1] = L[("C4", "logit_lens")][known][:, -1]
        nl = l1.shape[1]
        lo, hi = nl // 4, (3 * nl) // 4
        mean = np.nanmean(l1, 0)
        said_t = l1[:, -1] < 0
        ctx_mid = (l1[:, lo:hi] > TH).any(1)
        agr_mid = (l4[:, lo:hi] > TH).any(1)
        out.update({f"peak{suf}": float(np.nanmax(mean[lo:hi])), f"final{suf}": float(mean[-1]),
                    f"kws{suf}": float((ctx_mid & ~agr_mid & said_t).sum() / max(1, said_t.sum())),
                    f"kws_floor{suf}": float(agr_mid.mean()), f"n_said_t{suf}": int(said_t.sum())})
    return out


def mcnemar_p(a: np.ndarray, b: np.ndarray) -> float:
    from scipy.stats import binomtest
    n01, n10 = int((a & ~b).sum()), int((~a & b).sum())
    return float(binomtest(min(n01, n10), n01 + n10).pvalue) if n01 + n10 else np.nan


def pair_table(conf: dict, pairs: list) -> pd.DataFrame:
    rows = []
    for A, B in pairs:
        ma, _, ca, _, _ = cf_items(conf[A])
        mb, _, cb, _, _ = cf_items(conf[B])
        common = [c for c in ca if c in set(cb)]
        ia = {c: i for i, c in enumerate(ca)}; ib = {c: i for i, c in enumerate(cb)}
        sa = np.array([ia[c] for c in common]); sb = np.array([ib[c] for c in common])
        ma = {c: v[sa] for c, v in ma.items()}; mb = {c: v[sb] for c, v in mb.items()}
        both = (ma["C0"] > 0) & (mb["C0"] > 0)
        prior = (ma["C0"] + mb["C0"]) / 2
        for name, c, base in [("CF (C1)", "C1", None), ("CF_para (C2)", "C2", "C6"), ("leak (C3)", "C3", "C5")]:
            sel = both.copy()
            if base and base in ma and base in mb:
                sel &= (ma[base] > 0) & (mb[base] > 0)
            elif base:
                name += " [no baseline: v1 files]"
            oa, ob = ma[c] < 0, mb[c] < 0
            for lo, hi in [(0, np.inf)] + list(zip(EDGES[:-1], EDGES[1:])):
                s = sel & (prior >= lo) & (prior < hi)
                rows.append({"A": A, "B": B, "metric": name,
                             "prior_bin": "all" if (lo, hi) == (0, np.inf) else f"[{lo},{hi})", "n": int(s.sum()),
                             "rate_A": oa[s].mean() if s.any() else np.nan,
                             "rate_B": ob[s].mean() if s.any() else np.nan,
                             "diff": (oa[s].mean() - ob[s].mean()) if s.any() else np.nan,
                             "p_mcnemar": mcnemar_p(oa[s], ob[s]) if s.any() else np.nan})
    return pd.DataFrame(rows)


def interp_against_float(df: pd.DataFrame, xcol: str, metrics: list) -> pd.DataFrame:
    fl = df[df.family == "float"].dropna(subset=[xcol]).sort_values(xcol)
    rows = []
    for _, r in df[df.family != "float"].iterrows():
        rec = {"model": r.model, xcol: r[xcol]}
        for met in metrics:
            f = fl.dropna(subset=[met])
            x = r[xcol]
            ok = len(f) >= 2 and pd.notna(x) and pd.notna(r.get(met)) and f[xcol].min() <= x <= f[xcol].max()
            rec[f"d_{met}"] = r[met] - np.interp(x, f[xcol].values, f[met].values) if ok else np.nan
        rows.append(rec)
    return pd.DataFrame(rows)


def did(te_a, tr_a, te_b, tr_b, n=2000, seed=0):
    dte, dtr = np.asarray(te_a) - np.asarray(te_b), np.asarray(tr_a) - np.asarray(tr_b)
    rng = np.random.default_rng(seed)
    b = [rng.choice(dte, len(dte)).mean() - rng.choice(dtr, len(dtr)).mean() for _ in range(n)]
    return float(dte.mean() - dtr.mean()), float(np.percentile(b, 2.5)), float(np.percentile(b, 97.5))


def md(df: pd.DataFrame) -> str:
    return df.round(3).to_markdown(index=False) if len(df) else "(none)"


def analyze_plan(lines: list):
    conf = {p.stem: json.loads(p.read_text()) for p in sorted((R / "conflict").glob("*.json"))}
    mem = {p.stem: json.loads(p.read_text()) for p in sorted((R / "memgap").glob("*.json"))}
    df = pd.DataFrame([{"model": t, "family": r["family"], "size": r["size"], "bits": r["bits"],
                        "tokens_B": tokens_seen(t), "harness": r.get("harness_version", 1), **conflict_metrics(r)}
                       for t, r in conf.items()])
    if len(df):
        df["n_params"] = df["size"].map(size_num)
        df["log2_bits"] = np.log2(df.n_params * df.apply(
            lambda x: BITS.get(x.family) or (x.bits if pd.notna(x.bits) else 16), axis=1))
    mrows = []
    if mem:
        common = set.intersection(*[set(x["verbatim"]) for x in mem.values()])
        for tag, r in mem.items():
            vb = {k: v for k, v in r["verbatim"].items() if k in common}
            mrows.append({"model": tag, "test_loss": np.mean(r["test_loss"]), "train_loss": np.mean(r["train_loss"]),
                          "verbatim_logp_tok": np.mean([v["gold_logp"] / max(1, v["n"]) for v in vb.values()]),
                          "verbatim_frac": np.mean([v["exact_prefix_match"] / max(1, v["n"]) for v in vb.values()]),
                          "n_texts": len(vb)})
    mdf = pd.DataFrame(mrows)
    if len(df) and len(mdf):
        df = df.merge(mdf, on="model", how="left")
    final = df[df.tokens_B.isna()].sort_values(["n_params", "family"]) if len(df) else df
    ck = df[df.tokens_B.notna()] if len(df) else df

    if len(final):
        cols = [c for c in ["model", "harness", "n_items", "know", "CF", "CF_para", "leak", "leak_raw", "select",
                            "shift", "know_nq", "CF_nq", "CF_nq_eqlen", "peak", "final", "kws", "kws_floor",
                            "kws_jl", "kws_floor_jl", "test_loss", "verbatim_logp_tok", "verbatim_frac"] if c in final]
        lines += ["\n## Per model (final models)\n", md(final[cols]), "\n"]
        tags = set(final.model)
        pairs = [(r.model, f"FloatLM_{r['size']}") for _, r in final[final.family != "float"].iterrows()
                 if f"FloatLM_{r['size']}" in tags]
        if pairs:
            pt = pair_table(conf, pairs)
            pt.to_csv(R / "summary_pairs.csv", index=False)
            lines += ["\n## Paired comparisons at equal parameters (items both models know; exact McNemar)\n",
                      "`rate` = fraction choosing the context answer n. `diff` = A - B.\n",
                      md(pt[pt.prior_bin == "all"]),
                      "\n### Same, within bins of closed-book confidence (nats)\n",
                      md(pt[pt.prior_bin != "all"]), "\n"]
        mets = [m for m in ["know", "CF", "CF_para", "leak", "leak_raw", "select", "kws",
                            "verbatim_logp_tok", "verbatim_frac"] if m in final]
        lines += ["\n## At equal size in bits (model minus FloatLM curve, interpolated in log2 bits)\n",
                  md(interp_against_float(final, "log2_bits", mets)), "\n"]
        if "test_loss" in final and final.test_loss.notna().sum() >= 2:
            lines += ["\n## At equal SlimPajama test loss (model minus FloatLM curve)\n",
                      md(interp_against_float(final, "test_loss", mets)), "\n"]
        df.to_csv(R / "summary_conflict.csv", index=False)

    if mem:
        from scipy.stats import wilcoxon
        prow = []
        for A, ra in mem.items():
            if A.startswith("FloatLM") or "@" in A:
                continue
            B = "FloatLM_" + A.split("_", 1)[1]
            rb = mem.get(B)
            if rb is None or ra["src_test"] != rb["src_test"] or ra["src_train"] != rb["src_train"]:
                continue
            d, lo, hi = did(ra["test_loss"], ra["train_loss"], rb["test_loss"], rb["train_loss"])
            keys = sorted(set(ra["verbatim"]) & set(rb["verbatim"]))
            la = np.array([ra["verbatim"][k]["gold_logp"] / ra["verbatim"][k]["n"] for k in keys])
            lb = np.array([rb["verbatim"][k]["gold_logp"] / rb["verbatim"][k]["n"] for k in keys])
            prow.append({"A": A, "B": B, "gap_DiD": d, "DiD_lo": lo, "DiD_hi": hi,
                         "verbatim_logp_tok_A": la.mean(), "verbatim_logp_tok_B": lb.mean(),
                         "verbatim_diff": (la - lb).mean(),
                         "p_wilcoxon": float(wilcoxon(la, lb).pvalue) if len(keys) >= 6 else np.nan,
                         "n_texts": len(keys)})
        lines += ["\n## Memorization, paired\n",
                  "`gap_DiD` = (A-B loss on test docs) - (A-B loss on train docs); negative = A gains LESS "
                  "from having (possibly) seen the train docs, i.e. memorizes less. `verbatim_diff` < 0 = A "
                  "assigns lower per-token log-prob to the true continuation of famous texts.\n",
                  md(pd.DataFrame(prow)), "\n### Per model\n", md(mdf), "\n"]
        mdf.to_csv(R / "summary_memgap.csv", index=False)

    ar = {p.stem: json.loads(p.read_text()) for p in sorted((R / "arith").glob("*.json"))}
    if ar:
        rows = []
        for tag, r in ar.items():
            if r.get("harness_version", 1) < 2:
                rows.append({"model": tag, "note": "v1 forced-choice file: rerun for exact match"})
                continue
            rows.append({"model": tag, "acc10": r["base10"]["acc_em"][0], "acc9": r["base9"]["acc_em"][0],
                         "base10_answer_in_base9": r["base9"]["recall10_em"][0],
                         "logodds_correct_vs_base10": r["base9"]["logodds_vs_base10"][0],
                         "ratio": r.get("ratio")})
        lines += ["\n## Counterfactual arithmetic (greedy exact match; base 9 vs base 10)\n",
                  md(pd.DataFrame(rows)), "\n"]

    hs = {p.stem: pd.read_csv(p) for p in sorted((R / "htsr").glob("*.csv"))}
    if hs:
        rows = []
        for tag, d in hs.items():
            d = d.assign(rel=(d.layer + 1) / (d.layer.max() + 1))
            rec = {"model": tag, "median_alpha": d.alpha.median(),
                   "alpha_early": d[d.rel <= 1 / 3].alpha.median(),
                   "alpha_mid": d[(d.rel > 1 / 3) & (d.rel <= 2 / 3)].alpha.median(),
                   "alpha_late": d[d.rel > 2 / 3].alpha.median(),
                   "frac_zero": d.frac_zero.mean(), "stable_rank": d.stable_rank.median()}
            if "alpha_ternarized" in d:
                rec["median_alpha_after_ternarizing"] = d.alpha_ternarized.median()
            rows.append(rec)
        lines += ["\n## HT-SR: power-law exponent alpha of the layer ESDs\n",
                  "`median_alpha_after_ternarizing` (float models): control for what ternarization alone "
                  "does to the ESD.\n", md(pd.DataFrame(rows)), "\n"]
        pd.DataFrame(rows).to_csv(R / "summary_htsr.csv", index=False)

    if len(ck):
        cc = [c for c in ["model", "tokens_B", "know", "CF", "CF_para", "leak", "leak_raw", "select", "kws", "final"]
              if c in ck]
        lines += ["\n## Training dynamics (checkpoints aligned by tokens seen)\n", SCHEDULE_NOTE + "\n",
                  md(ck.sort_values(["size", "family", "tokens_B"])[cc]), "\n"]

    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
        FIGS.mkdir(parents=True, exist_ok=True)
        if len(final):
            mets = [m for m in ["know", "CF", "CF_para", "leak", "leak_raw", "select", "kws"] if m in final]
            fig, ax = plt.subplots(1, len(mets), figsize=(3.6 * len(mets), 3.4))
            for k, met in enumerate(mets):
                for fam, mk in [("float", "o-"), ("tri", "s--"), ("ternptq", "^:")]:
                    f = final[final.family == fam]
                    if len(f):
                        ax[k].plot(f.n_params, f[met], mk, label=fam)
                q = final[final.family == "quant"]
                if len(q):
                    ax[k].scatter(q.n_params, q[met], marker="x", c="k", label="quant")
                ax[k].set_xscale("log"); ax[k].set_title(met); ax[k].set_xlabel("parameters")
            ax[0].legend(); fig.tight_layout(); fig.savefig(FIGS / "conflict_vs_size.png", dpi=120)
            fig, axs = plt.subplots(1, 2, figsize=(11, 4), sharey=True)
            for k, fam in enumerate(["float", "tri"]):
                for tag in final[final.family == fam].model:
                    m, _, _, L, _ = cf_items(conf[tag])
                    if ("C1", "logit_lens") in L:
                        ll = L[("C1", "logit_lens")][m["C0"] > 0].mean(0)
                        axs[k].plot(np.arange(1, len(ll) + 1) / len(ll), ll, label=tag)
                axs[k].axhline(0, c="k", lw=.5)
                axs[k].set_title(f"{fam}: logit lens log p(context ans.) - log p(memory)", fontsize=9)
                axs[k].set_xlabel("relative depth"); axs[k].legend(fontsize=7)
            fig.tight_layout(); fig.savefig(FIGS / "lens_curves.png", dpi=120)
        if len(ck):
            mets = [m for m in ["know", "CF", "leak", "leak_raw", "kws"] if m in ck]
            fig, ax = plt.subplots(1, len(mets), figsize=(3.6 * len(mets), 3.4))
            for (fam, size), f in ck.groupby(["family", "size"]):
                f = f.sort_values("tokens_B")
                for k, met in enumerate(mets):
                    ax[k].plot(f.tokens_B, f[met], "o-" if fam == "float" else "s--", label=f"{fam} {size}")
            for k, met in enumerate(mets):
                for ev in (150, 200):
                    ax[k].axvline(ev, ls=":", c="gray")
                ax[k].set_title(met); ax[k].set_xlabel("tokens seen (B)")
            ax[0].legend(fontsize=7); fig.tight_layout(); fig.savefig(FIGS / "ckpt_dynamics.png", dpi=120)
        plt.close("all")
    except Exception as e:  # plotting is optional
        lines.append(f"\n(plotting failed: {e})\n")


def analyze_synth(lines: list):
    runs = {p.name[:-5]: json.loads(p.read_text()) for p in sorted(C.RESULTS.glob("*/synth/*.json"))
            if not p.name.endswith(".partial.json")}
    rows = []
    for name, r in runs.items():
        e, a = r["evals"][-1], r["args"]
        rows.append({"run": name, "fmt": a["fmt"] + (f"@lr{a['lr']:g}" if a.get("lr") else ""), "d": a["d"],
                     "seed": a["seed"], "params_M": r["params"] / 1e6,
                     **{k: e.get(k) for k in ["loss", "recall", "extract", "incontext", "know", "CF", "leak",
                                              "select", "kws_given_t", "kws_noise_floor"]}})
    if not rows:
        lines.append("(no synth runs found)")
        return
    d = pd.DataFrame(rows)
    g = d.drop(columns=["run", "seed"]).groupby(["fmt", "d"]).agg(["mean", "std"])
    lines += ["\n## E7 synthetic biographies (final evaluation; mean and sd over seeds)\n",
              "Check `incontext` first: conflict metrics mean nothing unless copying from context formed.\n",
              g.round(3).to_markdown(), "\n\n### Runs\n", md(d), "\n"]
    d.to_csv(C.RESULTS / "summary_synth.csv", index=False)


def main():
    lines = [f"# Results: {PLAN}\n", "Generated by `analyze.py`; metric definitions in its docstring.\n"]
    if PLAN == "synth":
        analyze_synth(lines)
        (C.RESULTS / "summary_synth.md").write_text("\n".join(lines))
    else:
        analyze_plan(lines)
        R.mkdir(parents=True, exist_ok=True)
        (R / "summary.md").write_text("\n".join(lines))
    print("\n".join(lines))


if __name__ == "__main__":
    main()
