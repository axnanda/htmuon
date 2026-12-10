# paper-2610.12871-skeptic

## Source note (read this first)

**ID mismatch.** This workflow slot is keyed to arXiv 2610.12871, but the request that triggered the run was `https://arxiv.org/abs/2604.12596`. The harness rule is that the user's request wins, so these notes analyse **2604.12596**. Both pages were fetched on 2026-12-10.

| arXiv ID | Paper | Status here |
|---|---|---|
| 2604.12596 (user's URL) | "KumoRFM-2: Scaling Foundation Models for Relational Learning", Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey, cs.LG, 14 Apr 2026 | Analysed below |
| 2610.12871 (slot ID) | "ROSETTA: Rotation Subspace Estimation for Training-free Transmodal Alignment", Alex Junho Lee, cs.CV, 9 Oct 2026 | Not analysed; see appendix |

If 2610.12871 was the intended paper, this slot needs a rerun; nothing below is about it except the appendix.

**What I read of 2604.12596:** abstract, Sections 1-3, the Section 4 setup, the Section 4.1 text and the RelBenchV2 table, Section 4.4 (robustness), Section 4.5 with Table 9 (fine-tuning). **Not read closely:** Tables 3 and 5-8, Sections 4.2-4.3, Section 5. Numbers typeset as math (for example the context-size cap) were lost when stripping tags, so I do not quote them.

## What the paper claims

- KumoRFM-2 is a pre-trained relational foundation model. It predicts by in-context learning (ICL) over multi-table subgraphs with frozen weights, and can also be fine-tuned.
- Architecture: column/row attention inside each table, then foreign-key and cross-sample attention across tables and context examples. Context targets are injected early ("task-conditioned").
- Context selection mixes **local context from the prediction entity itself, including its own lagged targets**, with global context from recent snapshots.
- Pre-training data: synthetic tables and graphs from structural causal models, plus "publicly available relational databases" with predictive queries, in multiple stages. The corpus is not listed in what I read.
- Headline: on RelBenchV1 binary classification (12 tasks) it reports average AUROC 79.60, which is 1.54 above supervised RelGNN, 2.89 above KumoRFM-1 and 3.98 above the best tabular model, using about 0.2% of the labelled data as context. It calls this the first time a few-shot foundation model beats supervised approaches on common benchmarks.
- The paper itself says supervised models keep an edge on the large-training-set tasks (amazon, stack, hm), and KumoRFM-2 wins most on small-data tasks (f1, avito, event, trial).
- Leakage: "None of these datasets were used during pre-training, which guarantees no leakage of information." It also notes that LLM baselines are competitive only where leakage is plausible (f1).
- Robustness (Section 4.4): accuracy is nearly constant under injected noisy columns, holds up to 75% of foreign-key links removed, and falls to TabICLv2 level at 100%. On f1 driver-dnf accuracy peaks at a small neighbourhood and then declines as more context is added.
- Fine-tuning (Sections 3, 4.5): "the model weights now encode domain- and task-specific information, resulting in richer parametric knowledge. Consequently, fine-tuning reduces reliance on in-context learning and context selection." On SALT, average MRR goes 0.83 (ICL) to 0.89 (tuned), with the largest gains on Sales Group (0.61 to 0.74) and Payment Terms (0.68 to 0.86), in under two minutes per task.
- Weights are closed. Access is through a Python SDK; benchmark scripts are at github.com/kumo-ai/kumo-rfm.

## Skeptic's reading: what it does not show

In thesis terms the claim is "a frozen model computes its answer from context (generalizes) rather than recalling it, and this beats task-specific learning". The evidence leaves these gaps.

1. **Input-information confound (lagged targets).** KumoRFM-2 conditions on the entity's own past labels. As far as the paper describes, the supervised relational baselines are not given that input (to verify against the RelGNN setup). Copying a persistent label is in-context recall, not relational inference. The paper criticises Griffin and RT for reducing predictions "to its historical mean" yet offers no persistence baseline for itself.
2. **No component ablation that I found.** Lagged targets, ensembling (column and class shuffles, hop ensembling, post-processing), train-plus-validation context, and the real-versus-synthetic pre-training mix are all bundled into one number.
3. **The leakage guarantee is an assertion.** Weights and corpus are closed. Public sources (Amazon reviews, StackExchange, F1, clinical trials) circulate under many dataset names, and column semantics or calendar time can carry priors even without row-level overlap.
4. **"0.2% of the data" counts labels only.** Each context example brings a subgraph of database history, and the pre-trained prior stands in for far more data.
5. **The win is a small-data average.** Supervised models lead where training sets are large. That supports "a prior beats data-starved training", not "ICL beats learning".
6. **Robustness curves are ambiguous.** Flat accuracy under noise or link removal is what a good filter produces, and also what a model that barely reads that context produces. There is no paired sensitivity test.
7. **No conflict test.** Every perturbation degrades context; none makes context contradict the prior. Whether the model follows context against its prior is unmeasured.
8. **The expressivity example shows capacity only.** AUROC 1.0 on a toy row-alignment task does not show that benchmark gains come from row-level reasoning.
9. **The fine-tuning claim is unmeasured.** "Reduces reliance on in-context learning" is stated, not tested. Gains concentrate on the highest-cardinality tasks, which is where a customer-to-label lookup would help most. There is no seen-versus-unseen entity split and no check of ICL ability after tuning.
10. **More context can hurt** (driver-dnf), which the paper treats as a tuning detail. For this thesis it is the "saying more, meaning less" pattern in another modality.
11. **Nothing mechanistic is possible on the model itself.** Closed weights rule out logit lens, J-lens and HT-SR alpha on KumoRFM-2. White-box work needs open proxies: in-context tabular models with open weights, or small from-scratch models.

## Ideas

Ordered by insight per dollar. Ideas 1-3 use the thesis's language-model assets; 4-8 test the paper directly.

### 1. Does fine-tuning turn context use into recall? (score 9)

- **Hypothesis.** Fine-tuning does not only add parametric facts. It lowers context-following for the whole prompt format, including entities that were never fine-tuned. Ternary models memorize more slowly but show the same shift at matched memorization strength.
- **Models.** Spectra FloatLM and TriLM at 560M, plus the 99M pair; Pythia-410M as an outside check.
- **Data and manipulation.** Fine-tune on synthetic biographies (about 2k entities, 5 attributes) with checkpoints at 1, 3, 10, 30 and 100 exposures per fact.
- **Measurement at each checkpoint.** (a) Conflicts on tuned entities. (b) Conflicts on untuned entities in the same template. (c) NQ-Swap and CounterFact items untouched by tuning. Context-following at matched confidence, J-lens dual-track peak and reversal depth, per-layer alpha change from base.
- **Controls.** Fine-tuning on shuffled biographies (same tokens, no consistent facts) to separate "any fine-tuning" from "fact storage"; matched learning rate; neighbour-leakage control.
- **Outcomes.** A large drop on (b) means fine-tuning suppresses context reading at the format level, so the paper's "parametric knowledge substitutes for context" is not benign. A drop only on (a) means the shift is item-local and the paper's framing holds.
- **Prediction.** Tuned-entity context-following falls below 50% by about 30 exposures in FloatLM. Untuned same-template entities drop at least 15 points. NQ-Swap drops under 5. Alpha falls mainly in the last 40% of layers. Falsified if the untuned drop is under 3 points.
- **Cost.** $40-60, one A100 night.

### 2. ICL versus in-weights phase diagram: fresh worlds versus recurring worlds (score 8.5)

- **Hypothesis.** KumoRFM-2's generalization depends on its unreported mix of never-repeated synthetic tasks and real databases with recurring entities. A critical fraction of recurring entities flips a model from reading context to recalling. Ternary QAT moves that threshold without improving context use.
- **Models.** Tiny transformers (10-30M) from the synthetic-biography trainer, full precision versus ternary QAT.
- **Manipulation.** A fraction p of sequences reuse fixed entity facts; the rest resample facts per sequence and state them in context. Sweep p over 0, 0.1, 0.3, 0.5, 0.7, 0.9, 1 with 2 seeds. Add three curricula: fresh then recurring, mixed, recurring then fresh.
- **Measurement.** Fresh-world ICL accuracy, no-context recall of recurring facts, conflict-following when context contradicts a recurring fact, alpha per checkpoint.
- **Controls.** Zipf exponent of entity frequency held fixed, then varied once; matched token budget across p.
- **Outcomes.** A sharp threshold means "when" has a data-distribution answer. A ternary shift without ICL gain reproduces the pilot from scratch. Alpha leading behaviour would make HT-SR an early-warning signal.
- **Prediction.** Conflict-following drops from above 80% to below 30% within 0.2 of p. Ternary shifts the threshold up by at least 0.1 with no ICL gain below it. Fresh-then-recurring erodes ICL early in stage 2. The alpha drop precedes the behavioural flip by at least one checkpoint. Falsified by identical thresholds or alpha lagging.
- **Cost.** $20-40 for about 30 tiny runs.

### 3. Heavy tails with nothing to memorize: HT-SR and PTQ on pure-ICL models (score 8.5)

- **Hypothesis.** If heavy-tailed spectra indicate memorization, models trained only on never-repeated synthetic tasks should have light tails. If they are as heavy-tailed as language models, alpha measures learned structure, not recall. This would explain the pilot's ternary result (heavier tails, less verbatim memory).
- **Models.** Open in-context tabular models with synthetic-only pre-training (TabPFN v2, TabICL) versus size-matched Pythia (14M-70M) and TinyStories models.
- **Measurement.** Per-layer alpha with the existing fitter. Then 3-bit and ternary PTQ on the tabular models: accuracy, plus leakage from label-shuffled distractor rows in context.
- **Controls.** Match layer shapes when comparing alpha; random-init spectra as the floor.
- **Outcomes.** Heavy tails without memorization break the "alpha tracks memorization" reading. PTQ leakage in a model with no stored facts would show the pilot's leakage is attention-selectivity damage, not compensation for lost memory.
- **Prediction.** Tabular ICL models show alpha at or below Pythia's. 3-bit PTQ at least doubles distractor leakage. Falsified if their alpha exceeds 6 or leakage is unchanged.
- **Cost.** Under $5.

### 4. Persistence audit: is "few-shot beats supervised" the lagged label? (score 8)

- **Hypothesis.** The 1.54-AUROC margin over RelGNN comes largely from conditioning on the entity's own lagged targets.
- **Data.** RelBenchV1's 12 binary classification tasks, CPU only.
- **Measurement.** Last-label, entity-mean and lag-only LightGBM baselines (last five labels, count of past positives, time since first seen). Per-task label autocorrelation. Correlate both with the paper's per-task KumoRFM-2 minus RelGNN gap.
- **Controls.** trial study-outcome as a negative control, since each study has no label history. With SDK access, also evaluate the cold-start subset of test entities.
- **Outcomes.** High correlation means the headline is an input-information confound. Low correlation, or large gains on history-free tasks, means real cross-sample inference.
- **Prediction.** Spearman at least 0.6 between gap and autocorrelation. Lag-only LightGBM within 3 AUROC of RelGNN on four or more tasks. Falsified if the correlation is under 0.2 or the largest gains are on history-free tasks.
- **Cost.** $0-3, one day.

### 5. Anti-persistence conflict: a knowledge-conflict test for in-context relational models (score 7.5)

- **Hypothesis.** A model pre-trained on real databases carries a persistence prior and semantic column priors. When context shows the opposite rule it under-follows context, as language models do.
- **Data.** Synthetic relational databases (users, transactions) with P(label repeats) set to 0.9, 0.7, 0.5, 0.3, 0.1; semantic versus anonymized column names; context sizes 8 to 2048.
- **Models.** KumoRFM-2 through the SDK (black box). TabPFN v2 and TabICL on the flattened version (white box), with the output head applied to intermediate layers to look for an early prediction that is reversed late.
- **Controls.** Mirror pairs (0.9 versus 0.1) have identical information content, so any asymmetry is prior.
- **Outcomes.** Asymmetry gives the thesis a second modality where memory beats context. Symmetry gives a clean contrast class: a training regime that does produce context use.
- **Prediction.** Synthetic-only models are symmetric. KumoRFM-2 scores at least 3 AUROC lower at 0.1 than at 0.9 with 128 context examples, and worse with semantic names. Falsified by symmetric curves and no name effect.
- **Cost.** About $5 plus an SDK key; quota and pricing unknown.

### 6. Lookup-table audit of the SALT fine-tuning gain (score 7)

- **Hypothesis.** The fine-tuning gain is entity-keyed lookup memorization of customer-to-label pairs, which will recall stale labels when context disagrees.
- **Measurement.** Customer-majority lookup MRR on SALT; test rows split by seen versus unseen customer.
- **Proxy.** Fine-tune open TabICL or TabPFN v2 on flattened SALT. Compare how often it follows a changed in-context label for a seen customer before and after tuning.
- **Outcomes.** Lookup matching the tuned model means "richer parametric knowledge" is a lookup table. Equal gains on unseen customers means rule learning.
- **Prediction.** Lookup lands within 0.05 MRR of the tuned model on Sales Group and Payment Terms. At least 70% of the proxy gain is on seen customers. Conflict-following drops 30 points. Falsified by equal unseen-customer gains.
- **Cost.** Lookup is free; proxy fine-tuning $10-15.

### 7. Robust, or just not reading? Paired noise and signal injection (score 7)

- **Hypothesis.** Flat accuracy under noisy columns or 75% link removal is equally produced by a model that barely reads that context. Robustness and context use are one gain knob, not a filter.
- **Design.** Pair every robustness curve with a matched sensitivity curve: K noise columns, versus one label-revealing column planted among K. Run on KumoRFM-2 (SDK) and TabPFN v2. Same for Spectra models with distractor versus answer-bearing passages at matched length and position.
- **Measurement.** Selectivity = signal uptake minus noise leakage. Also check whether the lag-only baseline from idea 4 is flat under link removal.
- **Outcomes.** A model flat to noise and at ceiling on signal is a real filter. Uptake falling with K under a flat noise curve means dilution, and the robustness claim is hollow.
- **Prediction.** Planted-signal uptake halves by K=64 where the noise curve stays flat. Across Spectra models, distractor-insensitivity correlates above 0.5 with low answer uptake. Falsified by a model flat to noise and at ceiling on signal at every K.
- **Cost.** $5-10.

### 8. Scramble audit of the "no leakage" guarantee (score 6)

- **Hypothesis.** Part of the measured ICL is recall of surface semantics, calendar time or source data.
- **Design.** Isomorphic copies of each RelBenchV1 database: permuted primary keys, anonymized table and column names, remapped categories, timestamps shifted 30 years. Query KumoRFM-2 through the SDK on each.
- **Controls.** Key permutation should change nothing (sanity). A retrained GNN baseline is the invariance reference.
- **Outcomes.** A drop comparable to the RelGNN margin means the headline depends on recalled priors. No drop supports pure context reasoning.
- **Prediction.** Renaming plus time shift costs at least 1.5 AUROC on average, most on f1. Falsified if every scramble moves AUROC by under 0.3.
- **Cost.** $0-10 of API use; needs an SDK key.

## How the thesis tools map on

| Tool | Where it is used |
|---|---|
| Knowledge conflicts | Ideas 1, 2, 5, 6: context contradicts tuned facts, recurring facts, a persistence prior, a memorized customer label |
| Logit lens / J-lens dual track | Ideas 1, 2 on language models; idea 5 as a layerwise readout on open tabular models |
| HT-SR alpha | Ideas 1, 2 (dynamics), idea 3 (models that cannot memorize) |
| Ternary / quantized | Ideas 1, 2 (QAT), idea 3 (PTQ on a pure-ICL model) |

## Appendix: the slot's other ID (2610.12871, abstract only)

ROSETTA claims that the transformation between two independently trained encoders is a rotation in whitened feature space, that the cross-covariance between encoder outputs has low effective rank, and that a local rotation can be estimated by EM without co-observation at query time. It is validated on driving datasets across LiDAR, camera, thermal and event sensors. It makes no memorize-versus-generalize claim. One untested connection, from the abstract alone: fit a whitened orthogonal alignment between FloatLM and TriLM residual streams (same data and tokenizer) and check whether a J-lens fitted on one transfers to the other.
