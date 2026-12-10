# paper-2612.06321-extend

## Read this first: two different arXiv IDs were in play

- The workflow step assigned to this key names **arXiv:2612.06321**.
- The user request that triggered the run names **arXiv:2604.12596**.
- These are different papers. Both were fetched (abs + HTML, 2026-12-10) and both are covered below, labelled per idea with `[LRH]` or `[RFM]`. Nothing here is from memory.
- Not checked: `PLAN.md` and the harness code were not opened, so "reuses asset X" relies on the asset list given in the task.

## Source A (assigned): arXiv:2612.06321

**"Linear? Representation? Hypothesis?"** Benjamin Heinzerling, Kentaro Inui. cs.CL, 3 Dec 2026. Code: github.com/bheinzerling/linear-representation-hypothesis

Claim: "the linear representation hypothesis" is used for seven different empirical claims, which should be tested separately.

| Claim | Test |
|---|---|
| Decodability (D) | linear probe predicts target on held-out examples |
| Efficiency (E) | probe complexity at matched performance, or description length |
| Robustness (R) | directions/subspaces agree across resamples, analysis choices, training seeds |
| Invariance (I) | frozen probe or direction transfers across target-preserving prompt variants, domains, value ranges |
| Structural correspondence (SC) | activation geometry preserves target relations (distances, operations) |
| Necessity (N) | selectively removing the information lowers task performance |
| Sufficiency (S) | causal: editing activations yields predicted behaviour; mechanistic: the account explains ordinary computation |

Method: evidence review of 30 studies scored per claim, plus illustrative number-representation experiments.

Findings reported:
- Literature: decodability broadly supported; geometry, transfer and behavioural control are more variable.
- Accurate linear probing is compatible with nonlinear (helix/circular) structure; an MDL comparison orders probes differently from accuracy.
- Invariance: across five prompt variants, magnitude-probe directions have mean cosine 0.53 to 0.78 (six models, eleven relative layers); frozen-probe error is about 4x higher on other variants. Mean-alignment reduces but does not close the gap.
- Necessity (Llama-3.1-8B): removing a subspace fit to magnitude plus nineteen categorical properties drops addition accuracy from 100% to 1.4%, versus 78% for a same-dimension subspace fit to shuffled labels. Parity and magnitude comparison are equally affected by both deletions.
- Sufficiency: a parity direction fit on parity questions produces "273 even"-style contradictions in 93/100 cases (3/100 for a norm-matched random direction). Parity directions fit on addition formulas produce none, despite perfect decoding there.
- Summing edits predicted for individual properties gave no correct counterfactual sums; a joint linear predictor gave the intended sum in most cases.
- Caveat they raise: removal pushes activations off-distribution, so behaviour change can reflect distribution shift rather than loss of the target information.

Relevance to the thesis: Jin et al.'s "knows vs says" is exactly a D-versus-S gap. The paper supplies the controls (shuffled-label subspace, norm-matched random direction, cross-format transfer) needed to say whether "knows" means more than "a probe can read it".

## Source B (user's URL): arXiv:2604.12596

**"KumoRFM-2: Scaling Foundation Models for Relational Learning"** Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey. cs.LG, 14 Apr 2026.

- Pre-trained foundation model for relational databases; supports in-context learning (ICL) and fine-tuning; works on multiple connected tables without flattening, preserving temporal consistency.
- Pre-trained on synthetic and real data across four axes: row, column, foreign key, cross-sample. ICL runs in two attention stages (within-table, across-table).
- Design change versus v1: task information is injected as early as possible, which the authors say gives sharper selection of task-relevant columns and robustness to noisy data.
- 41 benchmarks (RelBenchV1/V2, SALT, 4DBInfer): reported up to 8% better than supervised and foundation baselines; claimed first few-shot foundation model to beat supervised approaches on common benchmarks; fine-tuning improves further; scales to billion-scale data.
- Robustness section covers sample efficiency, more relational context, feature scarcity, link scarcity / cold start, noisy and uninformative features.
- Their critique of earlier relational foundation models: ICL formulated as label propagation "restricts effective context utilization and often reduces predictions to its historical mean".

Relevance to the thesis: not a language-model paper. What transfers are three design ideas about context use: early task injection, label propagation versus task-conditioned reading, and ICL versus fine-tuning as two routes for the same information.

---

## Ideas (ranked by insight per dollar)

### 1. [LRH] Memory override or weak reading? Necessity test with a shuffled-label control (score 9)

- **Hypothesis.** In FloatLM the late-layer reversal of context support is caused by a linearly removable parametric-answer subspace. In TriLM it is not: context is under-read, not overridden. That would explain the pilot result that less memorization buys no extra context use.
- **Models / data.** Spectra TriLM and FloatLM, 560M and 1.1B (3.9B if time). CounterFact + NQ-Swap matched-confidence pairs.
- **Manipulation.** Fit a PLS subspace (k = 8 to 20) that decodes the memory answer on no-context prompts at 50 to 70% depth. Project it out at the subject and last token on conflict prompts.
- **Controls.** Same-dimension subspace fit to shuffled labels (the paper's control); norm-matched random subspace; neighbour-leakage set.
- **Measurement.** Change in context-following rate and in neighbour leakage.
- **Outcomes.** Gain in FloatLM only: override story. No gain anywhere: memory is not linearly removable, or the reversal is not memory competition. Gain in both: ternary is equally overridden, so verbatim recall is the wrong proxy for memory strength.
- **Prediction.** FloatLM gains at least 15 points over the shuffled control; TriLM under 5.
- **Cost.** Inference only, about 3 GPU-hours, about $6.

### 2. [LRH] Is PTQ leakage just an off-distribution edit? (score 8.5)

- **Hypothesis.** The indiscriminate context leakage under 3-bit post-training quantization is the generic response to any norm-matched activation perturbation, not loss of a specific gating code.
- **Models / data.** FloatLM 560M and its 3-bit QuantLM; conflict set with neighbour-leakage control.
- **Manipulation.** Measure per-layer perturbation delta = h(QuantLM) - h(FloatLM). Inject into FloatLM: (a) Gaussian noise with matched per-layer norm; (b) delta projected onto the context/memory probe subspace; (c) delta with that subspace removed.
- **Outcomes.** (a) reproduces leakage: quantization is acting as noise, and "leakage" is a robustness failure. (b) reproduces it: PTQ damages a specific code, which is then localized.
- **Prediction.** (a) reproduces at least 70% of the leakage increase; (b) under 20%. Falsified if (a) gives under 30%.
- **Cost.** About 2 GPU-hours, under $5.

### 3. [LRH] Seven-claim scorecard for "knowing without saying" (score 8)

- **Hypothesis.** The mid-layer "knows" signal is decodability only. It fails invariance and causal sufficiency, so "knows vs says" is a probe-versus-use gap rather than suppressed knowledge.
- **Models / data.** TriLM / FloatLM / QuantLM, 99M to 1.1B; variable = identity of the context answer, per layer.
- **Measurement.** D: held-out probe and Jacobian-lens/logit-lens readout. E: online description length against a shuffled-label baseline. R: direction agreement over 5 resamples. I: frozen transfer CounterFact to NQ-Swap and across 5 templates (error ratio, cosine). N: projection versus shuffled-label subspace. S: add the direction, count flips to the context answer versus a norm-matched random direction.
- **Outcomes.** High D with low I and S: the dual-track picture overstates what the model "knows". High mid-layer S: real suppressed knowledge, and the layer where S collapses localizes the suppressor.
- **Prediction.** D at least 90% by mid-depth in every family; transfer error ratio at least 3x; mid-layer steering flips under 20% of items.
- **Cost.** About 6 GPU-hours, about $12.

### 4. [RFM] Early task injection: question-first conflicts (score 8)

- **Hypothesis.** Context is ignored partly because it is encoded before the model knows the task. Putting the question before the passage sharpens selection: more context-following without more neighbour leakage.
- **Models / data.** Spectra, three families, 99M to 3.9B. NQ-Swap + CounterFact matched-confidence pairs.
- **Manipulation.** Three prompt orders: context then question; question then context; question, context, question.
- **Measurement.** Context-following, neighbour leakage, per-layer dual-track profile and reversal onset layer.
- **Outcomes.** Following up and leakage down: selection improved, so part of the "memorize" behaviour is a prompt-order artifact. Both up: copy bias, not selection.
- **Prediction.** Question-first adds at least 8 points of context-following and cuts leakage by at least 25% relative, most for 3-bit PTQ; reversal onset moves later.
- **Cost.** About 3 GPU-hours, about $6.

### 5. [RFM] Is context use label propagation? The 1/(k+1) test (score 7.5)

- **Hypothesis.** Small and PTQ models use context by copying a type-matched token (label propagation collapsing to the context "mean"), not by reading the relation.
- **Data.** NQ-Swap contexts augmented with k in {0, 1, 3, 7} type-matched distractor entities outside the queried relation, position-balanced.
- **Measurement.** P(correct context answer) and the distribution over candidates, per model.
- **Outcomes.** Accuracy tracking 1/(k+1): propagation, and the pilot's "indiscriminate leakage" is the same mechanism. Flat accuracy: genuine reading.
- **Prediction.** Sub-1B and 3-bit PTQ models fall within 10 points of 1/(k+1); FloatLM at 1.1B and above stays over 70% at k = 7; TriLM crosses over at a larger size.
- **Cost.** About 4 GPU-hours, about $8.

### 6. [LRH] Invariance ratio as a memorization meter (score 7.5)

- **Hypothesis.** Memorized facts have format-bound codes: perfectly decodable in the training template, not transferable across templates. Invariance is set by paraphrase diversity, not exposure count.
- **Models / data.** Synthetic-biography trainer, fp versus ternary QAT. Facts trained at exposures {1, 4, 16, 64} crossed with templates {1, 8}.
- **Measurement.** PLS attribute probe at the name token on template A, tested frozen on held-out templates. Invariance ratio = transfer error / within-template error (the paper reports about 4x for numbers). Verbatim recall alongside.
- **Outcomes.** Ratio tracks diversity: a weight-free, behaviour-free memorization meter usable on open checkpoints. Ratio flat: decodable codes are format-general even for memorized facts.
- **Prediction.** One-template, 64-exposure facts: D near 100%, ratio above 3. Eight-template facts: ratio under 1.5 at equal D. Ternary QAT has the lower ratio at matched D.
- **Cost.** About 6 GPU-hours, about $12.

### 7. [RFM] Exposures-to-override: the same fact in context versus in weights (score 7)

- **Hypothesis.** Memory beats context after a critical number of gradient exposures k*. Ternary QAT raises k* but leaves pre-k* context-following unchanged: storage and context use are separate knobs.
- **Models / data.** Synthetic-biography trainer, fp versus ternary QAT, 3 seeds. Fact A trained with k in {0, 1, 2, 4, ..., 128} exposures; test context asserts fact B.
- **Measurement.** Context-following versus k, the 50% crossover k*, per-layer HT-SR alpha along checkpoints.
- **Outcomes.** k* shifts, baseline equal: matches the pilot and gives it a mechanism. k* equal: ternary's low verbatim recall is a readout effect, not a storage effect.
- **Prediction.** k*(ternary) is at least 4x k*(fp); context-following at k = 0 equal within 3 points; alpha falls fastest in the window around k*.
- **Cost.** About 8 GPU-hours, about $16.

### 8. [RFM] Evidence exchange rate between context and memory (score 6.5)

- **Hypothesis.** The decision follows a log-linear rule: logit(follow context) = a log(context repeats) - b log(training frequency) + c. Quantization moves the bias c, not the exchange rate b/a.
- **Manipulation.** Robustness sweeps in the style of the KumoRFM-2 analysis: context repeats r in {1, 2, 4, 8}; uninformative filler sentences n in {0, 4, 16}; "cold start" with the supporting sentence removed. Memory strength from subject popularity bins or verbatim-recall score.
- **Measurement.** Per-model logistic fit; report b/a as a single number per model.
- **Outcomes.** Stable b/a: one quotable "when" law across families. Interaction terms dominating: no single rule.
- **Prediction.** b/a within 20% across TriLM and FloatLM at matched size; filler reduces a by over 30% below 1B.
- **Cost.** About 4 GPU-hours, about $8.

### Extra, not in the structured return. [LRH] Summed versus joint edits: lookup or composition

- **Hypothesis.** A generalizing model has attribute codes that compose additively; a memorizing model has entity-specific joint codes.
- **Design.** Synthetic biographies. Fit per-attribute probe-derived edit vectors and a joint linear predictor from the attribute tuple to the name-token activation. Inject and score counterfactual outputs. Compare few-entity (memorizing) versus many-entity (generalizing) training, fp versus ternary.
- **Prediction.** Summed single-attribute edits succeed under 10% in the memorizing regime and over 50% in the generalizing regime; the joint predictor exceeds 60% in both.
- **Cost.** About 8 GPU-hours, about $16. Higher implementation risk.

## Suggested one-night bundle

Ideas 1, 2 and 4 share prompts, models and the conflict harness and fit in one night for about $20. Idea 3 reuses the probes fit for idea 1.
