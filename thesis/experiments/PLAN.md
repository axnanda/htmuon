# Do ternary transformers recall less and generalize more? An experiment plan

This plan supports the thesis draft *"Saying More, Meaning Less: Why language models recall where they
could generalize"* (`../Alexander_Nanda_Yang_1.pdf`). It tests one variant named in the draft,
quantization (quantization-aware vs post-training), with the draft's own tools: knowledge
conflicts, the logit lens, the Jacobian lens (J-space), and heavy-tailed self-regularization
(HT-SR). It is sized for about $100 of rented GPU time: roughly $15–25 for the core runs, with the
rest available for repeats or the optional training experiment (E7).

Everything here is runnable: `setup_gpu.sh`, `run_queue.py`, `analyze.py`. A CPU pilot on the four
smallest model pairs ran on the night of 29 Nov; its results are in `results/pilot_cpu/summary.md`
(see "Pilot results" below).

---

## 1. Why this question is answerable cheaply: the Spectra suite

Spectra (Kaushal et al., ICLR 2025, [arXiv:2407.12327](https://arxiv.org/abs/2407.12327); models at
[huggingface.co/SpectraSuite](https://huggingface.co/SpectraSuite)) is a *controlled* family of models:

| family | weights | how obtained | sizes |
|---|---|---|---|
| **TriLM** | ternary {−1, 0, +1} × scale | trained ternary from scratch (QAT) | 99M … 3.9B (9 sizes) |
| **FloatLM** | fp16 | ordinary training | same 9 sizes |
| **QuantLM** | 3/4/6/8-bit | FloatLM after post-training quantization (GPTQ) | same 9 sizes |

All of them share the architecture (LLaMA), the tokenizer, and the training data: the same 300B-token
subset of SlimPajama, in the same order within each family. **Intermediate checkpoints** exist for
TriLM and FloatLM at every size (28 and 30 per run; branch `stepN` of the `*_Unpacked_ckpts` repos).
A difference between TriLM N and FloatLM N is therefore a difference caused by the weight format, and
the checkpoints show when it emerges. This is the controlled comparison the thesis needs. A
comparison such as BitNet-2B vs Llama-3.2-1B would be confounded by data, tokenizer and recipe.

The Spectra paper already contains a hint in the direction of your hypothesis. TriLM 3.9B matches
FloatLM 3.9B on benchmarks and on *out-of-distribution* perplexity (PTB, Lambada). It is worse on
corpora that overlap its training data (SlimPajama test, C4, Dolma, RefinedWeb), which the authors
read as *"lower capability to memorize training data … despite competitive out of distribution
performance"*. Nobody has checked what this means for knowledge conflicts or for the dual-track
mechanism; that gap is what this plan fills.

## 2. Making "generalizes better" testable

"Generalizes better" needs a precise meaning before it can be tested. There are three, and the plan
measures all three on the same models:

| notion | measurement | "ternary generalizes better" predicts |
|---|---|---|
| **G1 data-level** (classic) | loss on SlimPajama *train* docs vs *test* docs (same sources); verbatim recall of famous texts | smaller train–test gap and less verbatim recall **at equal test loss** |
| **G2 knowledge conflicts** (the thesis's notion) | when the context contradicts a memorized fact, does the model use the context? and only where it applies? | higher context-following, **without** more leakage to unrelated questions |
| **G3 reasoning vs reciting** | counterfactual arithmetic (base 9 vs base 10) | smaller drop from default to counterfactual; base-10 answer chosen less often in base-9 context |

**The key confound, and how it is handled.** A ternary model at the same parameter count stores
fewer bits. Allen-Zhu & Li (Physics of LMs 3.3) estimate about 2 bits of knowledge per parameter for
fp models, and less for int4. So TriLM may follow context more *simply because it knows the fact
less strongly*. That would be true, but trivial. Every G2 analysis therefore:

1. uses only facts the model knows (closed-book it prefers the true object);
2. compares context-following **within bins of equal closed-book confidence** (log-odds true vs
   counterfactual), pooled across models (`analyze.py`, "matched prior strength");
3. compares at three matchings: equal parameters (TriLM N vs FloatLM N), equal bits (TriLM 3.9B ≈
   FloatLM 560M–830M in bits), and equal test loss (interpolate along size).

**The genuinely interesting outcome** is a difference that survives the matching: at equal
confidence in the memorized fact, does the ternary model still let context win more often? If so,
the mechanism differs (for example, weaker late-layer prior restoration). The lens experiments test
that directly.

## 3. Hypotheses

* **H1 (G1)** TriLM has a smaller train–test gap and less verbatim recall than FloatLM at equal
  parameters; the key test is whether this still holds at equal test loss.
* **H2 (G2)** TriLM follows conflicting context more often, *even within matched-confidence bins*,
  with no increase in leakage (better selectivity = paraphrase following − neighbour leakage).
* **H3 (mechanism)** The dual-track reversal (Jin et al., *Knowing Without Saying*) is weaker in
  TriLM. Context support rises in the middle layers and is cut back in the last ~40%; TriLM shows a
  smaller drop, and fewer facts are "known but not said" (some middle layer prefers the context
  answer while the output reverts to memory).
* **H4 (QAT vs PTQ)** QuantLM (FloatLM quantized after training) behaves like a noisier FloatLM,
  not like TriLM. If so, the effect comes from *training under* the low-bit constraint, not from low
  precision per se. This is a clean, novel contrast that only Spectra allows.
* **H5 (dynamics)** The reversal (and the TriLM/FloatLM divergence) emerges at an identifiable
  point in training. Checkpoints aligned by tokens seen show whether it appears together with the
  rise in closed-book knowledge.
* **H6 (HT-SR)** The late-layer power-law exponent α of the weight spectra tracks reversal strength
  across sizes, families and checkpoints, linking the result to Prof. Yang's HT-SR line of work.

Each hypothesis can come out either way, and a negative is still a thesis result. A ternary model
that recalls *more* under conflict at matched confidence would contradict the intuition that weaker
memories give way to context. It would also be interesting in its own right.

## 4. The experiments

| id | script | what it measures | cost |
|---|---|---|---|
| E1 | `run_conflict.py` | CounterFact conflicts (C0 closed-book, C1 direct, C2 paraphrase, C3 neighbour leakage, C4 agreeing context) + NQ-Swap passage conflicts | cheap |
| E2 | `run_conflict.py` (lens part), `fit_jlens.py` | logit-lens and **Jacobian-lens** log-odds (context answer vs memory answer) at every layer; reversal; "knows without saying" rate | cheap; J-lens fit ~10–45 min per model ≤1.1B on GPU |
| E3 | `run_memgap.py` | SlimPajama train vs test loss gap (source-matched), verbatim recall of 12 famous texts | cheap |
| E4 | `run_htsr.py` | per-layer ESD power-law α, stable rank, zero fraction | CPU-cheap |
| E5 | `run_arith.py` | base-10 vs base-9 addition; how often the memorized base-10 sum wins in base 9 | cheap |
| E6 | `run_queue.py --plan gpu_ckpts` | E1–E4 over 9 token-aligned checkpoints (10B → 280B tokens) for the 1.1B and 3.9B pairs | moderate (downloads) |
| E7 | `train_synth.py`, see §7 | train small fp / int8 / ternary models from scratch on synthetic biographies, with seeds; causal version of H1–H3 | ~$6–15 |

Design notes:

* **Scoring is teacher-forced log-probability** of the two candidate answers, never sampled text. It
  is deterministic, works for 99M base models, and gives a continuous margin for the matched-prior
  analysis.
* **The CounterFact neighbour control (C3)** gives a fact about subject s in context, then asks about
  a *different* subject s′ whose true answer is the memorized object. Choosing the context answer
  there is indiscriminate copying, not generalization. A model that "uses context more" only counts
  as generalizing better if paraphrase-following rises **without** leakage rising.
* **Lenses** read the residual stream at the last prompt position after every block. The logit lens
  is `lm_head(norm(h_l))`. The J-lens first transports `h_l` with the average Jacobian
  `J_l = E[∂h_final/∂h_l]` (`fit_jlens.py` re-implements the estimator of
  [anthropics/jacobian-lens](https://github.com/anthropics/jacobian-lens)). Disagreement between the
  two lenses in middle layers marks content present in J-space but not yet in token space.
* **Checkpoints are aligned by tokens seen**: FloatLM steps are 2M tokens and TriLM steps 1M, so
  FloatLM `step20000` ↔ TriLM `step40000` = 40B tokens. This is handled in `run_queue.py`.
* **Statistics**: items are paired across models, so use paired bootstrap or McNemar tests on the
  per-item outcomes, which are saved. Spectra has one training run per configuration (no seeds), so
  *consistency across the nine sizes* stands in for replication; E7 adds real seeds.

## 5. Runbook for tomorrow night (~$100)

**Hardware.** One 80 GB A100 or H100 (RunPod, Lambda or Vast; assume roughly $1.5–3 per hour and
check current rates). 80 GB lets two queues share the GPU. Take ≥ 150 GB disk: weights are deleted
after each model's last job, but the largest checkpoints are 7.8 GB each.

```bash
git clone -b claude/vibrant-tesla-31d3tg https://github.com/axnanda/htmuon
cd htmuon/thesis/experiments && bash setup_gpu.sh && source env.sh
python run_queue.py --plan gpu_main --dry | head        # sanity check, lists the jobs
nohup python run_queue.py --plan gpu_main  > results/gpu_main.log  2>&1 &   # E1–E5, all 9 sizes + QuantLM 3/4/6/8-bit at 560M, 1.1B, 3.9B
nohup python run_queue.py --plan gpu_ckpts > results/gpu_ckpts.log 2>&1 &   # E6, 1.1B and 3.9B pairs over training
# J-lens (E2): fit, then re-score the conflict prompts through it
for f in float tri; do for s in 560M 1.1B; do
  python fit_jlens.py --family $f --size $s --n_prompts 120
  python run_conflict.py --family $f --size $s --n_cf 2000 --n_nq 200 --jlens results/jlens/$( [ $f = tri ] && echo TriLM || echo FloatLM )_$s.pt --out results/jlens_conflict
done; done
python analyze.py gpu_main; python analyze.py gpu_ckpts       # -> results/<plan>/summary.md + figs/
```

Both queues can be killed and restarted at any time; finished jobs are skipped. Each job prints its
wall time, so after the first few models you can extrapolate the bill and drop sizes if needed.

**Estimated cost.** Forward-only FLOPs, about 10M tokens per model, plus downloads:

| block | GPU hours (A100) | ≈ cost |
|---|---|---|
| setup + downloads | 0.5 | $1 |
| `gpu_main` (18 models + 12 QuantLMs) | 2.5–3.5 | $5–9 |
| `gpu_ckpts` (36 checkpoints, 1.1B + 3.9B) | 1.5–2.5 | $3–6 |
| J-lens, 560M + 1.1B pairs | 1–2 | $2–5 |
| **core total** | **≈ 6–8** | **≈ $15–25** |
| optional: J-lens for the 3.9B pair (64 prompts) | ~3 | ~$7 |
| optional: E7 synthetic training, 3 formats × 3 widths × 3 seeds | 3–6 | $6–15 |

**What to look at first** (`results/gpu_main/summary.md`):

1. `know` vs size for float/tri/quant: sanity check that TriLM knows fewer facts at small sizes and
   catches up by 3.9B.
2. The **matched-prior table**: is TriLM's context-following higher *within* each confidence bin?
   This is H2, the headline.
3. `select` (paraphrase − leakage): does any extra context use generalize, or is it copying?
4. `reversal` / `kws` and `figs/lens_curves.png`: H3, the mechanism. Compare logit lens vs J-lens.
5. QuantLM rows next to their FloatLM: H4.
6. `summary_memgap.csv`: gap vs test loss, TriLM vs FloatLM (H1).
7. `gpu_ckpts`: when the curves separate (H5).

## 6. Pilot results (CPU, night of 29 Nov)

See `results/pilot_cpu/summary.md` (written by `python analyze.py pilot_cpu`). The pilot covers the
99M–560M TriLM/FloatLM pairs, QuantLM 3/4-bit at 390M, and five token-aligned checkpoints of the 99M
pair, with 1000 CounterFact facts and 200 NQ-Swap questions per model. It is far too small for
conclusions; its purpose is to verify the pipeline end to end and to show which effects are large
enough to see at small scale.

**First pair (99M, ~700 known facts each; directional only):**

* The ternary model knows slightly fewer facts closed-book (67% vs 71%).
* It switches to a conflicting context answer more often (CF 92% vs 88%). Within matched-confidence
  bins this holds in three of four bins (e.g. 98% vs 93%) but reverses in the most confident bin
  (80% vs 83%).
* **But its leakage is higher** (66% vs 59%: the context answer is also given for a *different*
  subject), so selectivity (paraphrase-following − leakage) is lower (0.11 vs 0.22). At this size
  the extra context use looks like *less discriminating copying*, not better generalization. This is
  exactly why the neighbour control is in the design, and it is the first thing to check at 1–4B.
* Verbatim recall of famous texts is lower for ternary (15% vs 25% of tokens reproduced; per-token
  log-prob −2.38 vs −1.63). This is consistent with weaker memorization.
* The SlimPajama train-vs-test loss gap is indistinguishable from zero for both models. Spectra
  trains on less than one epoch of a deduplicated corpus, so single-exposure documents leave little
  trace. Treat the verbatim-recall test, extended to 30 texts, as the primary G1 measure. The loss
  gap may only become visible at 2–4B.
* No late-layer reversal at 99M: under the logit lens, context support rises monotonically to the
  output. Whether the reversal Jin et al. report for large models *emerges with scale* in this suite,
  and at the same scale for both formats, is itself a clean question for the GPU run.

## 7. Optional E7: a causal test with seeds (synthetic biographies)

Spectra gives one training run per configuration. The causal and replicable version: train small
GPT models (20–50M parameters) from scratch on synthetic biographies (Allen-Zhu & Li style: N people
× 6 attributes, several paraphrased bios each). Use fp training vs ternary QAT (BitNet b1.58 recipe:
absmean ternarization with a straight-through estimator, fp latent weights), the same data, and three
seeds each. Evaluate during training:

* **memorization**: closed-book attribute recall for people in the training set;
* **generalization**: QA accuracy on people whose bios were trained on but whose QA pairs were held
  out (knowledge extraction, which requires a generalizing QA skill);
* **conflict**: a counterfactual bio sentence in context, then the question; context-following at
  matched recall confidence, exactly as in E1;
* **lens**: reversal on the same prompts.

This removes every remaining confound (data, recipe, single seed) and lets you vary the format
(fp, 8-bit, ternary), data repetition and model size at will. It is the natural follow-up if the
Spectra results show a matched-prior difference.

The script is `train_synth.py`, already written and smoke-tested on CPU. Two design points matter:

* **The training data contains both routes to the answer.** It has closed-book QA for half the
  people, *agreeing* context documents (a sentence about a known person, then the question, where
  context = memory), and context documents about *novel* people (only copying works). At test time a
  *conflicting* context reveals which route the model prefers. This is your thesis question with
  every variable under control.
* **Check `incontext` first.** It is the accuracy at answering from context for never-seen people.
  The copy skill forms abruptly after a few thousand steps (induction-head-like). At toy CPU scale
  (2M params, < 4k steps) it had *not* formed yet. Conflict numbers mean nothing until
  `incontext` ≈ 1, so if it stays low, raise `--steps` or `--ctx_frac`.

The capacity-limited regime is where formats should differ. Allen-Zhu & Li measure about 2 bits of
knowledge per parameter. A person carries about 46 bits (6 attributes), so 10k people ≈ 0.5M bits:
far below a 25M-param model's capacity, and the formats may then look the same. Sweep model width
at fixed people so that the fp model is just above capacity and the ternary one just below:

```bash
for s in 0 1 2; do for f in fp tern int8; do for d in 128 256 512; do
  python train_synth.py --fmt $f --seed $s --people 40000 --d $d --layers 6 --steps 20000
done; done; done          # 27 runs; d=512 ≈ 15–20 min on an A100, d=128 a few minutes
```

Cost: roughly 3–6 A100-hours for the whole grid (about $6–15). Results go to `results/synth/`,
one JSON per run with the full evaluation trajectory: recall, extract, incontext, CF, leak,
CF at matched prior, and lens reversal.

## 8. How this fits the thesis

* **"Where"**: the lens curves show where the context answer wins and where the memorized answer is
  restored, now compared across a weight-format axis and across training.
* **"Why"**: training under a hard capacity constraint (QAT) vs compressing afterwards (PTQ)
  separates *what the model was forced to learn* from *what it can represent*. This addresses the
  draft's open question of "what determines whether a model decides to use its in-context answer".
* **"How it arises during training"**: E6 checkpoints.
* **HT-SR**: E4 ties the behaviour to weight-spectrum statistics, the group's main theory.
* **Beyond facts**: E5 extends the conflict paradigm to arithmetic, which the draft asks about.

## References

* Kaushal et al., *Surprising Effectiveness of Pretraining Ternary Language Models at Scale* (Spectra), ICLR 2025.
* Jin et al., *Knowing Without Saying: How Contextual Evidence Survives but Fails to Surface in Transformers*.
* Gurnee et al. 2026, *Verbalizable Representations Form a Global Workspace in Language Models* (Jacobian lens; code: github.com/anthropics/jacobian-lens).
* Meng et al. 2022 (ROME), CounterFact dataset. Longpre et al. 2021, *Entity-Based Knowledge Conflicts in QA* (NQ-Swap).
* Wu et al. 2024, *Reasoning or Reciting? Exploring the Capabilities and Limitations of Language Models Through Counterfactual Tasks*.
* Allen-Zhu & Li 2024, *Physics of Language Models, Part 3.3: Knowledge Capacity Scaling Laws*.
* Ma et al. 2024, *The Era of 1-bit LLMs* (BitNet b1.58). Martin & Mahoney, HT-SR / WeightWatcher.
