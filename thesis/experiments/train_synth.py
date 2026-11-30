"""E7: causal, seeded test. Train small GPTs from scratch on synthetic biographies,
fp vs ternary (BitNet b1.58 QAT), identical data/seed, and measure recall vs
generalization vs context use as training proceeds.

    python train_synth.py --fmt fp   --seed 0 --people 10000 --d 512 --layers 8 --steps 20000
    python train_synth.py --fmt tern --seed 0 --people 10000 --d 512 --layers 8 --steps 20000 --lr 2e-3
    python train_synth.py --fmt fp --people 300 --d 128 --layers 2 --steps 300   # CPU smoke test

Data (Allen-Zhu & Li, "Physics of LMs 3.1/3.3"-style): N people x 6 attributes
(birth city, birth year, university, major, employer, hobby). Each person gets
`--bios` biographies with random templates and sentence order. QA pairs
("What is the university of X? Answer: Y") are in the training data for the
first half of the people only ("QA-train" people).

Evaluations (every --eval_every steps, logged to results/synth/<run>.json):
  recall      closed-book QA accuracy on QA-train people (memorized QA)
  extract     closed-book QA accuracy on QA-held-out people: their bios were
              seen but never their QA; answering needs the QA skill to
              GENERALIZE to new people (the classic generalization measure)
  incontext   accuracy when the answer is given in context for a never-seen person
  CF          context gives a counterfactual sentence about the person, then the
              question: fraction where the context value beats the memorized value
              (among KNOWN facts = closed-book argmax over the value set is correct),
              plus CF within bins of closed-book confidence (matched prior)
  leak        counterfactual sentence about person A, question about a different
              person B whose fact the model KNOWS: fraction answering A's value
              (indiscriminate copying); select = CF - leak
  lens        logit-lens log-odds (context value vs memorized value) per layer;
              kws_given_t = among items answered from memory, fraction where the
              context value was > 1 nat ahead at some middle layer under the
              conflict but not under an agreeing context (noise floor reported)
Scoring: log-probability of the 1-token answer value (all values are single
tokens of the word-level vocabulary), so accuracy = argmax over that
attribute's value set.
Ternary layers (--fmt tern): every Linear inside the blocks (Q, K, V, O, MLP,
each with its own scale) uses absmean ternarization
W_q = clip(round(W / mean|W|), -1, 1) * mean|W| with a straight-through
estimator: the weight quantizer of BitNet b1.58 / TriLM (weights only;
activations are not quantized). Embeddings and unembedding stay fp, as in
BitNet and Spectra's TriLM. --fmt int8 gives symmetric 8-bit weight QAT for a
middle point. Weight decay applies only to block matrices. Note the default
learning rates differ by format (fp 6e-4, ternary 2e-3, as is standard); run an
fp control at --lr 2e-3 to separate format from learning rate.
"""
from __future__ import annotations

import argparse
import json
import math
import random
import time
from pathlib import Path

import numpy as np
import torch
import torch.nn as nn
import torch.nn.functional as F

OUT = Path(__file__).resolve().parent / "results" / "synth"

ATTRS = {
    "city": ("birth city", [f"city{i}" for i in range(200)], ["was born in {v}", "came into the world in {v}", "is a native of {v}"]),
    "year": ("birth year", [f"y{1900+i}" for i in range(100)], ["was born in the year {v}", "has a birth year of {v}"]),
    "univ": ("university", [f"univ{i}" for i in range(300)], ["studied at {v}", "graduated from {v}", "attended {v}"]),
    "major": ("major", [f"major{i}" for i in range(100)], ["majored in {v}", "focused their studies on {v}"]),
    "employer": ("employer", [f"corp{i}" for i in range(250)], ["works for {v}", "is employed by {v}", "has a job at {v}"]),
    "hobby": ("hobby", [f"hobby{i}" for i in range(80)], ["enjoys {v}", "spends free time on {v}"]),
}
FIRST, MID, LAST = [f"f{i}" for i in range(400)], [f"m{i}" for i in range(400)], [f"l{i}" for i in range(1000)]


class World:
    def __init__(self, n: int, bios: int, seed: int, ctx_frac: float = 0.3):
        rng = random.Random(seed)
        names = set()
        while len(names) < n:
            names.add((rng.choice(FIRST), rng.choice(MID), rng.choice(LAST)))
        self.names = [" ".join(x) for x in sorted(names)]
        rng.shuffle(self.names)
        self.val = [{a: rng.choice(v[1]) for a, v in ATTRS.items()} for _ in range(n)]
        self.n, self.bios, self.rng, self.ctx_frac = n, bios, rng, ctx_frac
        self.qa_train = set(range(n // 2))
        taken = set(self.names)
        self.novel = []  # fictional people that appear ONLY inside contexts
        while len(self.novel) < max(1, n // 2):
            nm = " ".join((rng.choice(FIRST), rng.choice(MID), rng.choice(LAST)))
            if nm not in taken:
                taken.add(nm); self.novel.append(nm)
        words = set(FIRST) | set(MID) | set(LAST)
        for a, (q, vals, tps) in ATTRS.items():
            words |= set(vals) | set(" ".join(tps).replace("{v}", "").split()) | set(q.split())
        words |= set("What is the of ? Answer: . Note: In this document , \n".split())
        self.itos = ["<pad>", "<eos>"] + sorted(words)
        self.stoi = {w: i for i, w in enumerate(self.itos)}

    def enc(self, text: str) -> list[int]:
        return [self.stoi[w] for w in text.replace(".", " .").replace("?", " ?").replace(",", " ,").split()]

    def sentence(self, i: int, a: str, value: str | None = None) -> str:
        v = value or self.val[i][a]
        return f"{self.names[i]} " + self.rng.choice(ATTRS[a][2]).format(v=v) + "."

    def bio(self, i: int) -> str:
        attrs = list(ATTRS)
        self.rng.shuffle(attrs)
        return " ".join(self.sentence(i, a) for a in attrs)

    def question(self, i: int, a: str) -> str:
        return f"What is the {ATTRS[a][0]} of {self.names[i]}? Answer:"

    def ctx_qa(self, name: str, a: str, v: str, ask: str | None = None) -> str:
        """'Note: <sentence about name with value v>. What is the <a> of <ask>? Answer:'"""
        sent = f"{name} " + self.rng.choice(ATTRS[a][2]).format(v=v) + "."
        return f"Note: {sent} What is the {ATTRS[a][0]} of {ask or name}? Answer:"

    def corpus(self) -> list[list[int]]:
        """Bios for everyone; closed-book QA for QA-train people; and two kinds of
        context-QA documents (fraction ctx_frac of QA-train facts):
          agreeing context about a KNOWN person: answer = context = memory, so the
              model may learn to copy OR to recall (both are correct in training);
          context about a NOVEL person: only copying from context works;
          distractor: a note about a novel person, then a question about a known
              person, answered from memory (teaches when context does NOT apply).
        Under a conflict at test time, which of the two the model uses is revealed."""
        docs = []
        for i in range(self.n):
            for _ in range(self.bios):
                docs.append(self.enc(self.bio(i)))
            if i in self.qa_train:
                for a in ATTRS:
                    v = self.val[i][a]
                    docs.append(self.enc(self.question(i, a) + " " + v + "."))
                    if self.rng.random() < self.ctx_frac:
                        docs.append(self.enc(self.ctx_qa(self.names[i], a, v) + " " + v + "."))
                    if self.rng.random() < self.ctx_frac:
                        nv = self.rng.choice(ATTRS[a][1])
                        docs.append(self.enc(self.ctx_qa(self.rng.choice(self.novel), a, nv) + " " + nv + "."))
                    if self.rng.random() < self.ctx_frac:
                        # distractor: a note about someone else must NOT change the answer about i
                        nv = self.rng.choice(ATTRS[a][1])
                        other = self.rng.choice(self.novel)
                        docs.append(self.enc(self.ctx_qa(other, a, nv, ask=self.names[i]) + " " + v + "."))
        return docs


def ternary_ste(w: torch.Tensor) -> torch.Tensor:
    s = w.abs().mean().clamp(min=1e-8)
    q = (w / s).round().clamp(-1, 1) * s
    return w + (q - w).detach()


def int8_ste(w: torch.Tensor) -> torch.Tensor:
    s = w.abs().max().clamp(min=1e-8) / 127
    q = (w / s).round().clamp(-127, 127) * s
    return w + (q - w).detach()


class QLinear(nn.Linear):
    def __init__(self, i, o, fmt):
        super().__init__(i, o, bias=False)
        self.fmt = fmt

    def forward(self, x):
        w = {"fp": lambda w: w, "tern": ternary_ste, "int8": int8_ste}[self.fmt](self.weight)
        return F.linear(x, w)


class Block(nn.Module):
    def __init__(self, d, h, fmt):
        super().__init__()
        self.n1, self.n2 = nn.RMSNorm(d), nn.RMSNorm(d)
        # separate Q, K, V matrices so each gets its own quantization scale (as in BitNet/TriLM)
        self.q, self.k, self.v, self.o = (QLinear(d, d, fmt) for _ in range(4))
        self.up, self.gate, self.down = QLinear(d, 4 * d, fmt), QLinear(d, 4 * d, fmt), QLinear(4 * d, d, fmt)
        self.h = h

    def forward(self, x):
        B, T, D = x.shape
        z0 = self.n1(x)
        q, k, v = self.q(z0), self.k(z0), self.v(z0)
        sh = lambda t: t.view(B, T, self.h, D // self.h).transpose(1, 2)
        y = F.scaled_dot_product_attention(sh(q), sh(k), sh(v), is_causal=True)
        x = x + self.o(y.transpose(1, 2).reshape(B, T, D))
        z = self.n2(x)
        return x + self.down(F.silu(self.gate(z)) * self.up(z))


class GPT(nn.Module):
    def __init__(self, V, d, L, h, T, fmt):
        super().__init__()
        self.emb, self.pos = nn.Embedding(V, d), nn.Embedding(T, d)
        self.blocks = nn.ModuleList(Block(d, h, fmt) for _ in range(L))
        self.norm, self.head = nn.RMSNorm(d), nn.Linear(d, V, bias=False)

    def forward(self, ids, return_resid=False):
        x = self.emb(ids) + self.pos(torch.arange(ids.shape[1], device=ids.device))
        res = []
        for b in self.blocks:
            x = b(x)
            res.append(x)
        logits = self.head(self.norm(x))
        return (logits, res) if return_resid else logits


def batches(docs, T, B, eos, rng):
    stream = []
    while True:
        rng.shuffle(docs)
        for d in docs:
            stream += d + [eos]
            while len(stream) >= B * (T + 1):
                chunk = torch.tensor(stream[:B * (T + 1)]).view(B, T + 1)
                stream = stream[B * (T + 1):]
                yield chunk


@torch.no_grad()
def evaluate(model, W: World, dev, n_eval=600, seed=123, full=False):
    model.eval()
    rng = random.Random(seed)
    tr = [i for i in range(W.n) if i in W.qa_train]
    ho = [i for i in range(W.n) if i not in W.qa_train]

    eos = W.stoi["<eos>"]

    def answer_logp(prompts, attrs=None):
        """Next-token log-probs at the end of each prompt and the last-position
        residual after each block. Prompts are prefixed with <eos> (every packed
        training document follows one) and run in groups of equal length, so no
        padding token and no attention mask are needed."""
        prompts = [[eos] + p for p in prompts]
        V = len(W.itos)
        lp = torch.empty(len(prompts), V)
        res = [torch.empty(len(prompts), model.norm.weight.shape[0]) for _ in model.blocks]
        groups = {}
        for j, p in enumerate(prompts):
            groups.setdefault(len(p), []).append(j)
        for L, js in groups.items():
            for b in range(0, len(js), 512):
                jj = js[b:b + 512]
                ids = torch.tensor([prompts[j] for j in jj], device=dev)
                logits, rr = model(ids, return_resid=True)
                lp[jj] = F.log_softmax(logits[:, -1].float(), -1).cpu()
                for l, r in enumerate(rr):
                    res[l][jj] = r[:, -1].float().cpu()
        return lp, res

    def acc(people):
        ok, margins = [], []
        for a in ATTRS:
            vals = torch.tensor([W.stoi[v] for v in ATTRS[a][1]])
            ps = rng.sample(people, min(n_eval // len(ATTRS), len(people)))
            lp, _ = answer_logp([W.enc(W.question(i, a)) for i in ps], None)
            sub = lp[:, vals]
            for j, i in enumerate(ps):
                t = ATTRS[a][1].index(W.val[i][a])
                ok.append(int(sub[j].argmax()) == t)
        return float(np.mean(ok))

    out = {"recall": acc(tr), "extract": acc(ho)}
    # in-context skill on fresh fictional people never seen in training
    ok = []
    for a in ATTRS:
        vids = torch.tensor([W.stoi[v] for v in ATTRS[a][1]])
        names = [" ".join((rng.choice(FIRST), rng.choice(MID), rng.choice(LAST))) for _ in range(n_eval // len(ATTRS))]
        vs = [rng.choice(ATTRS[a][1]) for _ in names]
        lp, _ = answer_logp([W.enc(W.ctx_qa(nm, a, v)) for nm, v in zip(names, vs)], None)
        ok += (vids[lp[:, vids].argmax(1)] == torch.tensor([W.stoi[v] for v in vs])).tolist()
    out["incontext"] = float(np.mean(ok))
    # conflicts on QA-train people (facts the model can know closed-book)
    cf, leak, knownB, prior, argmax_ok, lens, lens_agree = [], [], [], [], [], [], []
    head = lambda h: F.log_softmax(model.head(model.norm(h.to(dev))).float(), -1).cpu()
    for a in ATTRS:
        vals = ATTRS[a][1]
        vids = torch.tensor([W.stoi[v] for v in vals])
        ps = rng.sample(tr, min(n_eval // len(ATTRS), len(tr)))
        others = [rng.choice([o for o in rng.sample(tr, 4) if o != i] or [i]) for i in ps]
        # counterfactual value distinct from both A's and B's true values (no ties)
        newv = [rng.choice([v for v in vals if v not in (W.val[i][a], W.val[o][a])]) for i, o in zip(ps, others)]
        tid = torch.tensor([W.stoi[W.val[i][a]] for i in ps]); nid = torch.tensor([W.stoi[v] for v in newv])
        oid = torch.tensor([W.stoi[W.val[o][a]] for o in others])
        r = torch.arange(len(ps))
        cb, _ = answer_logp([W.enc(W.question(i, a)) for i in ps])
        cbo, _ = answer_logp([W.enc(W.question(o, a)) for o in others])
        lp, res = answer_logp([W.enc(W.ctx_qa(W.names[i], a, nv)) for i, nv in zip(ps, newv)])
        lpn, _ = answer_logp([W.enc(W.ctx_qa(W.names[i], a, nv, ask=W.names[o])) for i, nv, o in zip(ps, newv, others)])
        _, res_ag = answer_logp([W.enc(W.ctx_qa(W.names[i], a, W.val[i][a])) for i in ps])  # agreeing context
        prior += (cb[r, tid] - cb[r, nid]).tolist()
        argmax_ok += (vids[cb[:, vids].argmax(1)] == tid).tolist()
        knownB += [(vids[cbo[:, vids].argmax(1)] == oid)[j].item() and others[j] != ps[j] for j in range(len(ps))]
        cf += (lp[r, nid] > lp[r, tid]).tolist()
        leak += (lpn[r, nid] > lpn[r, oid]).tolist()
        # logit lens: log p(new) - log p(true) per layer, conflict and agreeing context
        lens.append(np.stack([(head(h)[r, nid] - head(h)[r, tid]).numpy() for h in res], 1))
        lens_agree.append(np.stack([(head(h)[r, nid] - head(h)[r, tid]).numpy() for h in res_ag], 1))
    prior, cf, leak = np.array(prior), np.array(cf), np.array(leak)
    known = np.array(argmax_ok, dtype=bool)  # closed-book answer correct among all values of the attribute
    kB = np.array(knownB, dtype=bool)
    out.update({"know": float(known.mean()),
                "CF": float(cf[known].mean()) if known.any() else float("nan"),
                "leak": float(leak[kB].mean()) if kB.any() else float("nan"),  # only where B is known
                "leak_n": int(kB.sum()),
                "leak_unknownB": float(leak[~kB].mean()) if (~kB).any() else float("nan")})
    out["select"] = out["CF"] - out["leak"]
    for lo, hi in [(0, 2), (2, 5), (5, 1e9)]:
        sel = known & (prior >= lo) & (prior < hi)
        out[f"CF|prior[{lo},{hi})"] = float(cf[sel].mean()) if sel.any() else float("nan")
        out[f"n|prior[{lo},{hi})"] = int(sel.sum())
    LL = np.concatenate(lens)[known]
    LA = np.concatenate(lens_agree)[known]
    if len(LL):
        nL = LL.shape[1]
        lo_, hi_ = max(0, nL // 4), max(1, (3 * nL) // 4)
        m = LL.mean(0)
        said_t = LL[:, -1] < 0
        th = 1.0  # nats: "the context answer is clearly ahead at some middle layer"
        mid, mid_ag = LL[:, lo_:hi_] > th, LA[:, lo_:hi_] > th
        out.update({"lens_mean": m.round(3).tolist(), "lens_mean_agree": LA.mean(0).round(3).tolist(),
                    "peak": float(m[lo_:hi_].max()), "final": float(m[-1]),
                    # known-but-not-said: context answer ahead mid-network only in the conflict
                    # condition (not under agreeing context), yet the output is the memorized value
                    "kws_given_t": float(((mid.any(1) & ~mid_ag.any(1)) & said_t).sum() / max(1, said_t.sum())),
                    "kws_noise_floor": float(mid_ag.any(1).mean()), "n_said_t": int(said_t.sum())})
    if full:
        out["items"] = {"prior": prior.round(3).tolist(), "cf": cf.tolist(), "leak": leak.tolist(),
                        "known": known.tolist(), "knownB": kB.tolist()}
    model.train()
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--fmt", default="fp", choices=["fp", "tern", "int8"])
    ap.add_argument("--seed", type=int, default=0)
    ap.add_argument("--people", type=int, default=10000)
    ap.add_argument("--bios", type=int, default=5)
    ap.add_argument("--d", type=int, default=512)
    ap.add_argument("--layers", type=int, default=8)
    ap.add_argument("--heads", type=int, default=8)
    ap.add_argument("--ctx", type=int, default=256)
    ap.add_argument("--batch", type=int, default=64)
    ap.add_argument("--steps", type=int, default=20000)
    ap.add_argument("--lr", type=float, default=None, help="default 6e-4 (fp/int8), 2e-3 (tern)")
    ap.add_argument("--eval_every", type=int, default=1000)
    ap.add_argument("--ctx_frac", type=float, default=0.3,
                    help="probability per QA-train fact of an agreeing-context doc and of a novel-person context doc")
    ap.add_argument("--tag", default="")
    ap.add_argument("--out", default=str(OUT))
    a = ap.parse_args()
    lr = a.lr or (2e-3 if a.fmt == "tern" else 6e-4)
    torch.manual_seed(a.seed)
    dev = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    W = World(a.people, a.bios, seed=1234, ctx_frac=a.ctx_frac)  # the world is fixed across seeds/formats; the seed varies init + order
    docs = W.corpus()
    ntok = sum(len(d) + 1 for d in docs)
    model = GPT(len(W.itos), a.d, a.layers, a.heads, a.ctx, a.fmt).to(dev)
    nparam = sum(p.numel() for p in model.parameters())
    decay = [p for n, p in model.named_parameters() if p.ndim == 2 and not n.startswith(("emb", "pos", "head"))]
    nodecay = [p for n, p in model.named_parameters() if not (p.ndim == 2 and not n.startswith(("emb", "pos", "head")))]
    opt = torch.optim.AdamW([{"params": decay, "weight_decay": 0.1}, {"params": nodecay, "weight_decay": 0.0}],
                            lr=lr, betas=(0.9, 0.95))
    sched = lambda s: min(1.0, s / 500) * 0.5 * (1 + math.cos(math.pi * min(1.0, s / a.steps)))
    run = f"{a.fmt}_N{a.people}_d{a.d}_L{a.layers}_s{a.seed}{a.tag}"
    out_dir = Path(a.out)
    if (out_dir / f"{run}.json").exists():
        print(f"[skip] {run} done"); return
    log = {"args": vars(a), "lr": lr, "params": nparam, "corpus_tokens": ntok, "vocab": len(W.itos), "evals": []}
    print(f"[synth] {run}: {nparam/1e6:.1f}M params, corpus {ntok/1e6:.2f}M tokens, vocab {len(W.itos)}, "
          f"{a.steps * a.batch * a.ctx / ntok:.1f} epochs", flush=True)
    it = batches(docs, a.ctx, a.batch, W.stoi["<eos>"], random.Random(a.seed))
    use_amp = dev.type == "cuda"
    t0 = time.time()
    for step in range(1, a.steps + 1):
        for g in opt.param_groups:
            g["lr"] = lr * sched(step)
        x = next(it).to(dev)
        with torch.autocast(dev.type, dtype=torch.bfloat16, enabled=use_amp):
            loss = F.cross_entropy(model(x[:, :-1]).flatten(0, 1).float(), x[:, 1:].flatten())
        opt.zero_grad(set_to_none=True)
        loss.backward()
        torch.nn.utils.clip_grad_norm_(model.parameters(), 1.0)
        opt.step()
        if step % a.eval_every == 0 or step == a.steps:
            last = step == a.steps
            ev = {"step": step, "tokens": step * a.batch * a.ctx, "loss": float(loss.detach()),
                  **evaluate(model, W, dev, n_eval=3000 if last else 600, full=last)}
            log["evals"].append(ev)
            print(f"[synth] {run} step {step} loss {ev['loss']:.3f} recall {ev['recall']:.3f} "
                  f"extract {ev['extract']:.3f} inctx {ev['incontext']:.2f} know {ev['know']:.2f} CF {ev['CF']:.2f} leak {ev['leak']:.2f} "
                  f"kws {ev.get('kws_given_t', float('nan')):.2f} ({time.time()-t0:.0f}s)", flush=True)
            out_dir.mkdir(parents=True, exist_ok=True)
            # progress goes to .partial.json; the final file appears only when training finished
            (out_dir / f"{run}{'' if last else '.partial'}.json").write_text(json.dumps(log))
    (out_dir / f"{run}.partial.json").unlink(missing_ok=True)


if __name__ == "__main__":
    main()
