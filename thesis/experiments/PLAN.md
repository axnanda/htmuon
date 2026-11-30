# Do ternary transformers recall less and generalize more? An experiment plan

This plan supports the thesis draft *"Saying More, Meaning Less: Why language models recall where they
could generalize"* (`../Alexander_Nanda_Yang_1.pdf`). It tests one variant named in the draft,
quantization (quantization-aware vs post-training), with the draft's own tools: knowledge
conflicts, the logit lens, the Jacobian lens (J-space), and heavy-tailed self-regularization
(HT-SR). It is sized for about $100 of rented GPU time: roughly $20–35 for the core runs, with the
rest available for the from-scratch training experiment (E7) and repeats.

Everything here is runnable: `setup_gpu.sh`, `run_queue.py`, `analyze.py`. A CPU pilot on the
smallest model pairs ran on the night of 29–30 Nov (§6). An independent adversarial review of the
code and design then found 18 problems (§9), and all of them are fixed in the version committed here.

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
TriLM and FloatLM at every size (branch `stepN` of the `*_Unpacked_ckpts` repos).

**What a TriLM-vs-FloatLM difference does and does not isolate.** It reflects the weight format
*together with the training recipe that format needs*. TriLM uses a 1M-token batch (vs 2M), a
higher peak learning rate, and linear decay with a peak-LR drop at about 150B tokens and weight decay
removed at about 200B; FloatLM uses cosine decay (Spectra §3, App. A.3). So the headline comparisons
use the *final* models, where both schedules have fully decayed. The checkpoint analysis brackets
the two TriLM schedule events (checkpoints at 140/160B and 190/200B) so that changes caused by the
schedule are not mistaken for effects of the format. QuantLM vs FloatLM *does* isolate low precision
after training. E7 (from-scratch training) isolates the format completely, including a
learning-rate control.

The Spectra paper already contains a hint in the direction of your hypothesis. TriLM 3.9B matches
FloatLM 3.9B on benchmarks and on *out-of-distribution* perplexity (PTB, Lambada). It is worse on
corpora that overlap its training data, which the authors read as *"lower capability to memorize
training data … despite competitive out of distribution performance"*. Nobody has checked what this
means for knowledge conflicts or for the dual-track mechanism.

## 2. Making "generalizes better" testable

| notion | measurement | "ternary generalizes better" predicts |
|---|---|---|
| **G1 data-level** (classic) | verbatim recall of 30 famous public-domain texts (per-token log-prob, top-1 rate); SlimPajama train vs test docs (paired difference-in-differences) | less verbatim recall and a smaller train/test advantage **at equal test loss / equal bits** |
| **G2 knowledge conflicts** (the thesis's notion) | when the context contradicts a memorized fact, does the model use the context, and only where it applies? | more context-following on paraphrased questions **without** more leakage to unrelated subjects |
| **G3 reasoning vs reciting** | counterfactual arithmetic: base-9 vs base-10 two-digit addition, greedy exact match | smaller drop from base 10 to base 9; base-10 answer given less often in base-9 context |

**Controls built into every G2 number:**

1. **Decisions use first answer tokens.** Summed multi-token log-probs favour short answers, so they
   are reported only as a robustness check.
2. **Copy-from-name items are excluded.** In about 10% of CounterFact items the answer is in the
   subject name ("BMW 501" → BMW).
3. **Each condition has its own closed-book baseline.** Context-following is measured only on facts
   the model knows. Paraphrase-following is measured only where the closed-book paraphrase is known.
   *Leakage* is measured only where the model knows the neighbour's fact.
4. **Pairs are compared on the items both models know**, within fixed bins of closed-book
   confidence, with exact McNemar tests on the per-item outcomes. This is the key protection: a
   ternary model may follow context more simply because it knows the fact less strongly, which is
   true but trivial. A difference that survives the confidence matching is the interesting one.
5. **Three matchings**: equal parameters (pairs), equal bits, and equal SlimPajama test loss (the
   FloatLM curve is interpolated to the ternary model's bits or loss). Equal bits only overlaps from
   TriLM ≈ 1.1B up: TriLM 3.9B ≈ FloatLM 560M–830M in bits.

## 3. Hypotheses

* **H1 (G1)** TriLM memorizes less (verbatim recall, train/test DiD) than FloatLM. The key test is
  whether this still holds at equal test loss.
* **H2 (G2)** At matched confidence, TriLM follows paraphrased conflicting context more, without
  more leakage (higher selectivity).
* **H3 (mechanism)** The dual-track reversal (Jin et al., *Knowing Without Saying*) is weaker in
  TriLM. Fewer facts are "known but not said": the context answer is clearly ahead at a middle layer,
  but the output reverts to memory. This is measured against an agreeing-context noise floor, with
  both the logit lens and the Jacobian lens.
* **H4 (QAT vs PTQ)** QuantLM behaves like a noisier FloatLM, not like TriLM. If so, the effect comes
  from *training under* the constraint, not from low precision per se.
* **H5 (dynamics)** The reversal and any TriLM/FloatLM divergence emerge at an identifiable point in
  training that is not one of TriLM's schedule events.
* **H6 (HT-SR)** The late-layer exponent α tracks reversal strength across sizes, families and
  checkpoints. Control: α of the *ternarized* FloatLM weights separates "ternarizing changes the
  spectrum" from "ternary training learned a different structure".

A negative on any of these is still a thesis result. The pilot already suggests the two halves of
"generalizes better" may come apart (§6).

## 4. The experiments

| id | script | what it measures |
|---|---|---|
| E1 | `run_conflict.py` | CounterFact: C0 closed-book, C1 direct conflict, C2 paraphrase, C3 neighbour leakage, C4 agreeing context, C5/C6 closed-book baselines; NQ-Swap passage conflicts (answer-centred passage windows, one item per question) |
| E2 | `run_conflict.py` (lens), `fit_jlens.py` | logit-lens and Jacobian-lens log-odds (context answer vs memory answer) at every layer; "knows without saying" |
| E3 | `run_memgap.py` | verbatim recall of 30 public-domain texts (per-token data saved); SlimPajama train vs test loss per document |
| E4 | `run_htsr.py` | per-layer ESD power-law α, α after ternarizing (control), stable rank, zero fraction |
| E5 | `run_arith.py` | base-10 vs base-9 addition, greedy exact match; how often the base-10 sum is given in base 9 |
| E6 | `--plan gpu_ckpts` | E1–E4 over 11 token-aligned checkpoints (10B → 280B) for the 1.1B and 3.9B pairs |
| E7 | `train_synth.py`, `--plan gpu_synth_s{0,1,2}` | from-scratch fp / int8 / ternary models on synthetic biographies, 3 seeds, 3 widths, LR control (§7) |

Notes:

* **Scoring is teacher-forced log-probability**, never sampled text, except for E5, which uses
  greedy exact match so that chance is ≈ 0. Per-item outcomes are saved, so every statistic can be
  recomputed without GPUs.
* **Lenses** read the residual stream at the last prompt position after every block. The logit lens
  is `lm_head(norm(h_l))`. The J-lens first transports `h_l` with `J_l = E[∂h_final/∂h_l]`, a
  self-contained re-implementation (`fit_jlens.py`) of the
  [anthropics/jacobian-lens](https://github.com/anthropics/jacobian-lens) estimator. Where the two
  lenses disagree in the middle layers, content is present in J-space but not yet in token space.
* **Checkpoints are aligned by tokens seen**: FloatLM steps are 2M tokens and TriLM steps 1M.

## 5. Runbook for tomorrow night (~$100)

**Hardware.** One 80 GB A100 or H100 (RunPod, Lambda or Vast; assume roughly $1.5–3 per hour and
check current rates). Use ≥ 200 GB disk and a PyTorch/CUDA image. Run everything inside `tmux` so
an SSH drop does not kill it.

```bash
git clone -b claude/vibrant-tesla-31d3tg https://github.com/axnanda/htmuon
cd htmuon/thesis/experiments
bash setup_gpu.sh && source env.sh      # fails loudly if torch cannot see the GPU; never upgrades torch blindly
python run_queue.py --plan gpu_main --dry | head        # lists the jobs

# 1) core sweep: all 9 sizes x {FloatLM, TriLM} + QuantLM 3/4/6/8-bit at 560M, 1.1B, 3.9B (E1-E5)
nohup python run_queue.py --plan gpu_main   > results/gpu_main.log   2>&1 &
# 2) training dynamics in parallel (own HF cache, so the two queues never delete each other's weights)
HF_HOME=$PWD/hf_ckpts nohup python run_queue.py --plan gpu_ckpts > results/gpu_ckpts.log 2>&1 &
# 3) once (1) is past 1.1B: Jacobian lens for the 560M and 1.1B pairs (fit, then re-score)
HF_HOME=$PWD/hf_jlens nohup python run_queue.py --plan gpu_jlens > results/gpu_jlens.log 2>&1 &
# 4) E7 when the GPU has headroom (small models: run the three seed shards side by side)
for s in 0 1 2; do nohup python run_queue.py --plan gpu_synth_s$s > results/gpu_synth_s$s.log 2>&1 & done

tail -f results/*.log | grep -E "ok |FAILED|\[jlens\]|\[synth\]"
python analyze.py gpu_main; python analyze.py gpu_ckpts; python analyze.py gpu_jlens; python analyze.py synth
```

Every queue can be killed and restarted; finished jobs are skipped (E7 runs too). Each job prints
its wall time, so after the first few models you can extrapolate the bill and drop sizes if needed.
For the J-lens, the `[jlens] 10/120 prompts, Ns` line gives the rate per model.

**Estimated cost** (A100; forward-only FLOPs plus downloads; TF32 for the J-lens):

| block | GPU hours | ≈ cost |
|---|---|---|
| setup + downloads | 0.5 | $1 |
| `gpu_main` (18 models + 12 QuantLMs) | 3–4 | $6–10 |
| `gpu_ckpts` (44 checkpoints, 1.1B + 3.9B) | 2–3 | $4–8 |
| `gpu_jlens` (560M + 1.1B pairs) | 0.5–1 | $1–3 |
| **core total** | **≈ 6–9** | **≈ $12–25** |
| E7, 36 small runs (3 shards in parallel) | 4–8 | $8–20 |
| optional: J-lens for the 3.9B pair (64 prompts) | ~1.5 | ~$4 |

**What to look at first** (`results/gpu_main/summary.md`):

1. `know` vs size: sanity check that TriLM knows fewer facts at small sizes and catches up.
2. **Paired comparisons** (rows `prior_bin = all`, then the bins), for CF_para and leak. H2 needs
   ternary CF_para ≥ float *and* leak ≤ float, with McNemar p-values.
3. The **equal-bits / equal-loss** tables, for H1 and H2 at matched capability.
4. `kws` vs `kws_floor`, logit lens vs J-lens (`gpu_jlens`), and `figs/lens_curves.png`: H3.
5. QuantLM rows next to their FloatLM: H4.
6. Memorization, paired (`gap_DiD`, `verbatim_diff`): H1.
7. `gpu_ckpts` and `figs/ckpt_dynamics.png`, read against the dotted schedule-event lines: H5.

## 6. Pilot results (CPU, 29–30 Nov)

The pilot used the 99M–560M pairs, QuantLM 3/4-bit at 390M, and five 99M checkpoints, with 1000
CounterFact facts and 200 NQ-Swap questions per model. The 99M–390M conflict files were produced
*before* the review fixes, so they lack the neighbour/paraphrase baselines; they are re-run with the
fixed harness at the end of the pilot. Current reading, with the corrected analysis (first-token
decisions, copy-from-name items removed, paired McNemar on both-known items):

* **Verbatim memorization: ternary is clearly lower at every size.** Per-token log-prob of the true
  continuation of famous texts is −2.38 vs −1.63 (99M), −1.96 vs −0.68 (190M), and −1.22 vs −0.21
  (390M), and the gap *widens* with size. Supports the "memorizes less" half of H1, at equal
  parameters (not yet at equal loss).
* **Context-following: no consistent advantage.** 99M: ternary follows the conflicting context more
  (+5.9 points, p < 0.001). 190M: −3.3 (p = 0.07). 390M: −2.0 (n.s.). Paraphrased questions show no
  difference at any size.
* **Leakage looks higher for ternary** (+9.8 points at 99M, +6.7 at 390M, both p ≤ 0.001), but these
  pre-fix files have no neighbour baseline, so this may only reflect weaker neighbour knowledge.
  The re-run settles it.
* **The late-layer reversal appears from 190M on**, in both formats; "knows without saying" is
  measurable above its noise floor.
* **The SlimPajama train/test gap is not measurable at these sizes** (less than one epoch on a
  deduplicated corpus). Verbatim recall is the primary G1 measure.

Directional summary: *ternary models memorize less, but at these sizes they do not use context more
appropriately.* If that holds at 1–4B with the baselines in place, it splits "generalizes better"
into two parts that come apart, which is a sharper thesis finding than either half alone.

## 7. E7: a causal test with seeds (synthetic biographies)

Spectra gives one training run per configuration. `train_synth.py` trains small GPTs from scratch on
synthetic biographies: N people × 6 attributes, several paraphrased bios each, in the style of
Allen-Zhu & Li. It compares fp, int8 and ternary weight QAT (absmean ternarization with a
straight-through estimator, as in BitNet b1.58 / TriLM; separate Q/K/V scales; weights only), with
identical data and three seeds. The training data contains *both* routes to an answer:

* closed-book QA for half the people;
* **agreeing** context documents, where context = memory;
* context documents about **novel** people, where only copying from context works;
* **distractor** documents: a note about someone else, then a question answered from memory. These
  teach the model *when* context does not apply.

At test time a *conflicting* context reveals which route the model prefers. Measured during
training: closed-book recall; extraction for people whose QA was held out (generalization);
`incontext` (copying for never-seen people); CF; leakage (only where person B is known); `select`;
and lens "knows without saying" against an agreeing-context floor.

**Check `incontext` first.** The copy skill forms abruptly, like an induction head. At toy CPU scale
(2M parameters, < 4k steps) it had not formed. Conflict numbers mean nothing until `incontext` ≈ 1.

**Design.** 40k people (≈ 2M bits of facts) × widths 128/256/512 × 6 layers. Formats: fp
(lr 6e-4), fp (lr 2e-3, the learning-rate control), ternary (lr 2e-3), int8. Three seeds; 36 runs in
three parallel shards (`--plan gpu_synth_s0/1/2`), roughly 4–8 A100-hours in total.

## 8. How this fits the thesis

* **"Where"**: lens curves show where the context answer wins and where memory is restored, now
  along a weight-format axis and across training.
* **"Why"**: training under a hard capacity constraint (QAT) vs compressing afterwards (PTQ)
  separates *what the model was forced to learn* from *what it can represent*. This addresses the
  draft's question of what decides between the in-context and the memorized answer.
* **"How it arises during training"**: E6 checkpoints (with the schedule controls) and E7.
* **HT-SR**: E4 ties behaviour to weight-spectrum statistics, with the ternarization control.
* **Beyond facts**: E5 extends the conflict paradigm to arithmetic.

## 9. Review log (what was fixed before the GPU run)

An adversarial review (three independent reviewers; each serious finding re-checked by a skeptic)
confirmed 18 problems and refuted 3. All confirmed problems are fixed:

* `setup_gpu.sh` would have upgraded torch to a CUDA-13 build, which silently falls back to CPU on
  older drivers. It now keeps the image's torch, pins transformers, and stops if CUDA is not usable;
  GPU queues also refuse to start without CUDA.
* The leakage and paraphrase rates had no closed-book baselines (C5/C6 added).
* About 10% copy-from-name items are now flagged and excluded.
* NQ-Swap passages were truncated before the answer, and answers differed in length: there are now
  answer-centred windows, 1024-token scoring, deduplicated questions, and first-token decisions.
* The arithmetic probe was a 50/50 forced choice, under which a chance-level model looked like
  "perfect generalization". It now uses greedy exact match, deduplicated items, and a ratio only when
  base 10 is above chance.
* The analysis lacked paired tests, equal-loss / equal-bits matching, and a noise floor for
  "knows without saying". All three were added.
* The J-lens fit ran without TF32, so its cost estimate was 3–5× too low.
* J-lens and arithmetic results were never summarized; they now are.
* E7: leakage was not conditioned on knowing person B, an untrained padding token was used in
  evaluation, Q/K/V shared one ternary scale, weight decay hit the embeddings, there was no
  learning-rate control, and the reversal metric was misleading. All fixed.
* The plan overstated what TriLM-vs-FloatLM isolates; this is now corrected in §1, with the
  checkpoint brackets around the schedule events.

## References

* Kaushal et al., *Surprising Effectiveness of Pretraining Ternary Language Models at Scale* (Spectra), ICLR 2025.
* Jin et al., *Knowing Without Saying: How Contextual Evidence Survives but Fails to Surface in Transformers*.
* Gurnee et al. 2026, *Verbalizable Representations Form a Global Workspace in Language Models* (Jacobian lens; code: github.com/anthropics/jacobian-lens).
* Meng et al. 2022 (ROME), CounterFact dataset. Longpre et al. 2021, *Entity-Based Knowledge Conflicts in QA* (NQ-Swap).
* Wu et al. 2024, *Reasoning or Reciting? Exploring the Capabilities and Limitations of Language Models Through Counterfactual Tasks*.
* Allen-Zhu & Li 2024, *Physics of Language Models, Part 3.3: Knowledge Capacity Scaling Laws*.
* Ma et al. 2024, *The Era of 1-bit LLMs* (BitNet b1.58). Martin & Mahoney, HT-SR / WeightWatcher.
