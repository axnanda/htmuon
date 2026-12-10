# lens-theory: toy models that PREDICT the memorize-vs-generalize transition

Generated 2026-12-10. Lens: theory (capacity thresholds, MDL, simplicity bias, kernel vs feature learning, associative-memory capacity). Every idea carries one sharp, falsifiable number.

## Source (fetched, source_ok = true)

**arXiv:2604.12596 -- KumoRFM-2: Scaling Foundation Models for Relational Learning** (Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey; v1 14 Apr 2026). Abstract and HTML body fetched.

- A pre-trained foundation model for relational (multi-table) data that supports in-context learning (ICL) and fine-tuning, operating natively on connected tables without flattening, with temporal consistency.
- Pre-trained on a large corpus of synthetic and real data across four axes: row and column (table level), foreign key and cross-sample (database level).
- Unlike v1, it injects task information as early as possible, which the authors credit for sharper selection of task-relevant columns and robustness to noisy data.
- 41 benchmarks; claims up to 8% over supervised and foundation baselines, the first few-shot foundation model to beat supervised approaches on common benchmarks, further gains from fine-tuning, robustness under cold start, feature/link scarcity and noisy features, and billion-scale operation.
- It argues fixed-function column-wise flattening has an expressivity gap, and remarks that LLM baselines are competitive only where data leakage / memorization in large pre-trained models is likely.

Relevance to the thesis is indirect. What I take from it: (a) a system that is a context-reader by construction (synthetic pretraining, no entity to memorize) is the clean opposite pole of a recalling LM; (b) "early task injection" is a concrete, testable mechanism for context selection (idea 8); (c) ICL-then-fine-tune is the in-context vs in-weights axis in another modality.

Other IDs in the task list, abstracts fetched only: 2612.04288v1 is PENNe (a machine-learned interatomic potential, unrelated); 2610.12871 is ROSETTA (training-free cross-encoder rotation alignment, unrelated); 2611.11460v1 is Neural Gromov-Monge Alignment (identifiable unpaired representation alignment, tangential); 2612.06321 is "Linear? Representation? Hypothesis?" (Heinzerling and Inui: decoding succeeds while transfer and probe-based intervention fail -- a caution for logit/Jacobian-lens "knows" readouts: decodable does not imply used). The LessWrong post was not fetched. None of these is described beyond its abstract.

Prior work cited below from memory (pre-2026, verify before writing up): Allen-Zhu and Li 2024 (about 2 bits/parameter of knowledge); Morris et al. 2025 (about 3.6 bits/parameter, double descent when data exceeds capacity); Nichani et al. 2024 and Cabannes et al. 2023 (associative-memory capacity linear in parameters); Nguyen and Reddy 2024 (differential kinetics of memorization vs ICL); Raventos et al. 2023 (task-diversity threshold); Chan et al. 2022; Wang et al. 2024 (grokked implicit reasoning, ratio phi); Wang et al. 2025 (Muon on tail-end associative memory); Baik-Ben Arous-Peche 2005 (BBP); Kaushal et al. 2024 (Spectra).

---

## Idea 1 (score 9) -- Quantization = isotropic weight noise: one-curve collapse of PTQ context leakage

**Hypothesis.** Fact readout is a high-rank, low-margin sum limited by interference (SNR about sqrt(d/N)); copying from context is low-rank and high-margin. b-bit PTQ only adds weight noise of variance step^2/12, so memory logits die before copy logits. The pilot's "3-bit PTQ raises indiscriminate leakage" is a memory failure, not better reading.

**Design.** Models: FloatLM 99M, 190M, 390M, 560M, 1.1B. Manipulations: (i) QuantLM 3/4/6/8-bit; (ii) Gaussian noise added to FloatLM at 12 matched per-matrix noise-to-signal ratios (NSR); (iii) noise restricted to MLP-only, attention-only, embedding-only. Measurements: neighbour-leakage rate, conflict adherence, no-context accuracy, dual-track "knows" (mid-layer context support). Controls: 5 noise seeds; a norm-preserving noise variant; per-layer HT-SR alpha as a predictor of layer fragility.

**Prediction (falsifiable).** Leakage vs NSR is a single curve across all bit-widths and Gaussian noise (R^2 > 0.9 on the logit scale). MLP-only noise reproduces at least 80% of the leakage; attention-only less than 20%. Layers with lower alpha are more robust (Spearman > 0.5). The "knows" track is unchanged while "says" shifts.

**Outcomes.** Collapse: PTQ leakage is a generic SNR effect, and "context use" under quantization must always be reported against a noise baseline. No collapse: rounding structure (zeroing small weights, pruning-like) matters, pointing to a specific circuit.

**Cost.** Inference only, about 6 GPU-hours, $10-15.

## Idea 2 (score 9) -- Is over-recall Bayes-rational? Slope-1 test of conflict arbitration

**Hypothesis.** Conflict behaviour is the posterior of a two-source model: log-odds(context answer) = logit(r) - logit(q), where r is the training-time reliability of in-context statements and q the model's memory confidence. The thesis title effect is then a measurable deviation: slope below 1 in logit(r), or a memory-favouring offset in nats.

**Design.** Synthetic-biography trainer. Each training document states the attribute in context before the query; with probability 1-r the stated value is wrong. r in {0.5, 0.7, 0.9, 0.99}; entity repetitions n in {1, 4, 16, 64}; fp vs ternary QAT; 3 seeds (96 tiny runs). Test with conflicts; regress logit P(context answer) on logit(r) and on the model's own no-context logit margin. Real-model arm (free): on Spectra and Pythia, using the existing matched-confidence pairs, test whether entity frequency or verbatim-memorized status predicts the conflict outcome beyond the no-context margin.

**Prediction.** Slope in logit(r) = 1.0 +/- 0.15; n matters only through q (no residual n effect at matched q); ternary changes q, not the slope. Real models: partial coefficient of log-frequency is zero at matched confidence ("margin sufficiency").

**Outcomes.** Slope 1: over-recall is a data-statistics effect (the lever is context reliability in the corpus, not architecture), which also explains why ternary does not read context better. Slope below 0.7, or a residual frequency effect: a genuine inductive bias toward recall with a hidden variable (storage redundancy across layers) that output confidence does not capture -- a target for the Jacobian lens.

**Cost.** About $25.

## Idea 3 (score 8) -- Bits, not parameters: capacity collapse of ternary under-memorization

**Hypothesis.** Recall is governed by information capacity = parameters x usable bits per weight. Ternary is capped at log2(3) = 1.58 bits/weight, below the roughly 2 to 3.6 bits/parameter reported for float GPTs. So TriLM's memorization deficit is capacity, not a different algorithm, and capacity says nothing about the arbitration rule (hence the pilot null on context use).

**Design.** (a) Spectra 99M-3.9B: verbatim recall and no-context CounterFact accuracy plotted against parameters x bits for TriLM, FloatLM, QuantLM; fit one sigmoid in log-bits. (b) From scratch: number of facts N x width sweep x {fp, ternary QAT}; measure N* (50% recall) and stored bits per parameter (dataset entropy minus residual NLL). Control: count float embeddings and scales separately from ternary matrices.

**Prediction.** N*_ternary / N*_fp is width-independent and at most 0.79 (0.44 if float stores 3.6 bits/parameter); TriLM(P) overlays FloatLM(cP) with a single constant c across sizes. QuantLM does not collapse (it keeps FloatLM recall at fewer bits), showing FloatLM is under-occupied.

**Outcomes.** Collapse: the ternary effect is an effective-parameter rescaling. Width-dependent ratio: QAT changes learning dynamics, go to idea 5.

**Cost.** $15 inference + $25 tiny training.

## Idea 4 (score 8) -- Optimizer spectral exponent sets the frequency law of memorization (HTMuon)

**Hypothesis.** In a linear associative memory with Zipfian facts and near-orthogonal keys, the gradient's singular values track fact frequency p_i. Gradient flow memorizes fact i in time proportional to 1/p_i. Muon's orthogonalized update sets all singular values to 1, so memorization time is frequency-independent. A heavy-tailed correction that maps sigma to sigma^p gives time proportional to p_i^(-p): one knob for tail memorization. (Assumption to verify in the repo: HTMuon's correction acts as a monotone singular-value map of this kind.)

**Design.** (a) Exact simulation of the linear model on CPU. (b) Synthetic biographies with Zipfian entity frequency (s = 1), trained with AdamW, Muon, HTMuon at three spectral settings. From checkpoints: per-entity time-to-memorize, conflict adherence by frequency bin, per-layer alpha.

**Prediction.** Slope of log time-to-memorize vs log frequency: AdamW between -1 and -0.5; Muon |slope| < 0.15; HTMuon intermediate and monotone in its setting. Consequently Muon models resist context on tail facts as strongly as on head facts; HTMuon restores a frequency gradient in conflict adherence.

**Outcomes.** Confirmed: memorize-vs-read on tail knowledge is optimizer-controlled, and HT-SR alpha of the update is the control variable (a design principle for HTMuon). Refuted: frequency dependence lives in the data/architecture, not the update spectrum.

**Cost.** About 30 tiny runs, $20.

## Idea 5 (score 7) -- Differential-kinetics race predicts K*, and why ternary leaves it unchanged

**Hypothesis.** Memorization time grows with the number of distinct entities K (t_mem proportional to K^nu) while the context-copy circuit's acquisition time is K-independent; behaviour flips at the crossing K*. Ternary QAT slows both circuits by the same factor, so K* and arbitration are invariant.

**Design.** Biography trainer, K = 2^8 ... 2^16, burstiness b (fraction of documents with the answer in context). Measure t_mem from b = 0 runs and t_ctx from fresh-entity-every-batch runs (the KumoRFM-style "nothing to memorize" pole); predict K*; then locate the conflict flip in mixed runs. Repeat for ternary QAT and for one learning-rate change as a positive control.

**Prediction.** Predicted K* matches the observed flip within a factor of 2. The ratio t_ctx / t_mem changes by less than 1.3x under ternarization. If ternary slows only memorization by factor f, K* must drop by f^(1/nu).

**Outcomes.** Invariant ratio: the pilot null is explained mechanistically. Shifted K*: the Spectra null is a data-regime artefact (web text far above K*), and small-data ternary models should read context better -- a new claim to test.

**Cost.** About 40 tiny runs, $20.

## Idea 6 (score 7) -- BBP spike theory: memorized facts are a spectral noise floor that hides rules

**Hypothesis.** N arbitrary facts stored in a d x d matrix behave like a sum of random rank-1 terms: a Marchenko-Pastur-like bulk whose edge grows with N/d. A rank-k rule is a spike that detaches from the bulk only above the BBP threshold. Generalization onset is that transition, and HT-SR alpha measures the spike-to-bulk balance (lazy bulk vs rich spikes).

**Design.** Biography trainer where a fraction rho of attributes is derivable from a k-class latent rule; sweep the number of arbitrary facts N_arb and rule examples n_rule. At each checkpoint: bulk edge, outlier count and alpha in the fact-writing MLP matrices, plus held-out rule accuracy. fp vs ternary.

**Prediction.** Outlier count reaches k at the checkpoint where held-out rule accuracy crosses 50% (within 2 checkpoints). Critical n_rule scales as N_arb^0.5 (exponent within 0.15). Alpha falls monotonically with rho and is at least 4 at rho = 0. Ternary's lower alpha (3.7 vs 4.0) appears as a suppressed bulk, not extra spikes.

**Outcomes.** Confirmed: memorization load quantitatively delays rule discovery, and alpha gets a mechanistic reading. Rule onset independent of N_arb: memory and rule live in separate subspaces (no shared noise floor).

**Cost.** About 30 tiny runs plus SVDs, $20.

## Idea 7 (score 7) -- Weight tying as capacity starvation: looped models must compute what untied ones look up

**Hypothesis.** MDL: a model memorizes two-hop facts until their description length exceeds spare capacity, then switches to composing atomic facts. Tying weights across L loops cuts capacity L-fold at equal compute depth, so looped (and ternary) models generalize from fewer examples.

**Design.** Two-hop synthetic biographies ("birth city of X's advisor"). Untied 4-layer vs one block looped 4 times, matched width; fp vs ternary. Sweep the number of training two-hop facts at fixed inferred/atomic ratio phi, and phi at fixed count. Measure held-out two-hop accuracy onset and logit-lens decodability of the bridge entity.

**Prediction.** The fact count at generalization onset is proportional to capacity bits: looped about 1/4 of untied, ternary about 0.5 of fp, both about 1/8. Falsified if onset depends only on phi (the ratio account) regardless of capacity.

**Outcomes.** Capacity law: lookup layers and width are the direct cause of "recall where it could generalize". Ratio law: data composition dominates and architecture variants are second-order.

**Cost.** About 48 tiny runs, $25.

## Idea 8 (score 6) -- Early task injection as selection SNR (KumoRFM-2 analogue)

**Hypothesis.** KumoRFM-2 attributes its noise robustness to injecting the task early. In a causal LM, context encoded before the question is task-agnostic, so the relevant answer is diluted among k passages while the memory logit stays constant: adherence = sigmoid(g - m - c log k) for question-last, with c near 0 for question-first.

**Design.** Spectra and Pythia. NQ-Swap / CounterFact conflicts with k in {0, 1, 2, 4, 8, 16} same-relation, different-subject distractor passages (reusing the neighbour control). Orders: question-context-question vs context-question. Dual-track by layer and token position. TriLM vs FloatLM.

**Prediction.** The question-first gain is about 0 at k = 0 and grows by at least 0.3 logits per doubling of k; c is equal for TriLM and FloatLM. A k-independent gain means priming or recency, not selection.

**Cost.** Inference only, about $10.

---

## Suggested order for one $100 night

Ideas 1 and 8 (inference, $25 total) plus the real-model arm of idea 2 run first on existing harness outputs. Then ideas 2 and 4 on the from-scratch trainer ($45). Idea 3(a) reuses pilot numbers once the 1.1B-3.9B Spectra points are added.
