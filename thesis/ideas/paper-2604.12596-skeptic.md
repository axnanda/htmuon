# Skeptic notes: arXiv 2604.12596 — KumoRFM-2: Scaling Foundation Models for Relational Learning

Key: paper-2604.12596-skeptic. Source fetched OK (arxiv.org/abs and arxiv.org/html, 2026-12-10).
Read: abstract, Sec. 1, Sec. 3 (architecture, lagged targets, training data, ensembling, expressivity, fine-tuning),
"Comparison to LLMs", Sec. 4.4 (robustness), Sec. 4.5 + Table 9 (fine-tuning), Sec. 6.
NOT read in detail: per-task tables of Sec. 4.1-4.3, Sec. 5 (best practices / resources). Statements of the form
"the paper does not show X" below are limited to the sections read.

## 1. What the paper is

Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey (14 Apr 2026). Not a language-model paper: a pre-trained
relational foundation model (RFM) that predicts on multi-table databases by in-context learning (ICL), optionally fine-tuned.

- Architecture: two attention stages. A light network does alternating column/row attention inside each table, with context
  targets injected early ("task-conditioned" row embeddings); a larger network does foreign-key graph attention plus
  cross-sample attention over context examples.
- Context: "local context drawn from the prediction entity itself" (its own lagged targets and prior subgraphs) plus
  "global context from the most recent database snapshots".
- Pre-training: synthetic SCM-generated tables/graphs plus public real relational databases with predictive queries, staged.
- Ensembling over column/class-order shuffles, number of hops, post-processing.
- Claims: beats supervised and foundation baselines by up to 8% on 41 benchmarks (RelBenchV1/V2, SALT, 4DBInfer); "first
  time a few-shot foundation model surpasses supervised approaches"; robust to feature scarcity, to removal of up to 75% of
  links, and to injected noise columns; fine-tuning on SALT (100% of labels vs 0.5% in context) lifts mean MRR 0.83 -> 0.89,
  mostly on the many-class tasks (Sales Group 0.61 -> 0.74, Payment Terms 0.68 -> 0.86), in under two minutes per task.
- Two sentences that sit exactly on the thesis axis (context vs parametric):
  1. Fine-tuning: "the model weights now encode domain- and task-specific information, resulting in richer parametric
     knowledge. Consequently, fine-tuning reduces reliance on in-context learning and context selection."
  2. LLM baselines: "competitive performance only in cases with potential data leakage (e.g., f1) due to memorization
     effects in large pre-trained models."

## 2. Skeptic's reading: what it does NOT show

S1. ICL is equated with generalization, but the context contains the query entity's own lagged labels. For autocorrelated
    targets (churn, DNF) "in-context learning" can be in-context recall: copy the last label. The paper's own Fig. 6(c)
    observation (f1 driver-dnf peaks at neighbourhood size 4 and declines with more context) is what a recency-copy
    heuristic predicts. No persistence baseline is reported in the sections read.
S2. Recency confound. Context comes from "the most recent database snapshots"; a supervised baseline trained on the
    training split sees older labels. Beating supervised may be freshness, not function learning.
S3. "Reduces reliance on ICL" is asserted, never measured (no context ablation, label shuffle, or conflict test after
    fine-tuning). Table 9 confounds parametric knowledge with 200x more labels; gains concentrate where the class count is
    largest, i.e. where a 0.5% context cannot cover the label vocabulary. Coverage, not knowledge, may be the variable.
    Evaluation is not under rule/temporal shift, where reduced context reliance would be a cost.
S4. "Memorization effects" in LLMs is an attribution without a counterfactual: no anonymized-entity, name-only, or
    swapped-history control. Alternative explanations: f1 is small/easy; history copying; serialization budget.
S5. Robustness to deleting 75% of links is ambiguous between redundancy ("multiple alternative paths", the paper's story)
    and disuse (the model is mostly a single-table model plus lagged targets; at 100% removal it equals TabICLv2).
    Deletion can never separate these; only contradiction can.
S6. "Filters irrelevant information early in the pipeline" is a layer-localization claim inferred from an architecture
    change. v1 vs v2 also differ in training data and ensembling; no mechanistic evidence of where filtering happens.
S7. Fig. 4 (label = A and B co-occur in one child row; AUROC 1.0 vs 0.5 for column-wise encoders) shows the architecture
    can express row alignment. With an SCM prior, the test task may be inside the pre-training support: recall of a task
    family, not extrapolation. No task-diversity ablation, no distance-to-prior measure, no list of real pre-training
    databases in the Training Data paragraph (overlap with evaluation databases cannot be checked from what was read).
S8. Ensembling over column/class order exists because the base model is order-sensitive, i.e. not a set-function learner.

Thesis translation: every one of these is the question "is it recalling or computing?", asked of a model family that has
no parametric facts about entities, plus two direct claims about fine-tuning and LLM memorization that the thesis harness
can test where the paper could not.

## 3. Experiments

### E1. Copy vs compute: decompose "context use" (score 9)
Hypothesis. What the conflict harness (and lagged-target ICL) counts as using context is mostly copying an answer token
already present in context. Computing an answer from context is a separate, weaker capability, and quantization moves the
two in opposite directions.
Design.
- Models: Spectra TriLM / FloatLM / QuantLM (3-, 4-bit) at 99M, 190M, 390M, 560M (1.1B if time).
- Data: 2k CounterFact conflict items in four forms. COPY: context states the new object verbatim. PARAPHRASE: new object
  stated under a different surface relation. COMPUTE: new object absent from the context sentence about the subject; it
  must be derived by a 2-hop chain or an in-context rule ("everyone on list L works in Z"; "X is on L"). DISTRACT: an
  answer-type token about a neighbour entity (existing neighbour-leakage control).
- Measurement: context-follow rate at matched parametric confidence (existing paired test); layer of first emergence of
  the context answer under logit lens and J-lens.
- Controls: evidence position first/last (recency slope, cf. S8); fictional entities with no conflict (pure compute
  ability); random-token distractor.
Outcomes. COMPUTE much lower than COPY and PTQ raising COPY and DISTRACT together: the pilot's "context use" is token
leakage and "ternary does not use context better" must be restated per capability. COMPUTE close to COPY: context use is
genuine integration and the pilot conclusion stands.
Prediction (falsifiable). At 560M and below, COMPUTE follow rate is at most one third of COPY in every family; 3-bit PTQ
raises COPY and DISTRACT by the same absolute amount (within 3 points) while lowering COMPUTE.
Cost. Inference only, about 3 GPU-hours, under $10.

### E2. Task-diversity threshold for in-context generalization, fp vs ternary, with alpha (score 9)
Hypothesis. "Generalizes to unseen tasks" holds only above a pre-training task-diversity threshold; below it the model
recalls tasks from its prior (S7). Ternary QAT, having less memorization capacity, shifts the threshold, and the
transition shows up as a drop in HT-SR alpha.
Design.
- Models: 6-layer d=256 transformers (about 5M parameters), full precision vs ternary QAT (existing trainer), plus a looped
  variant (one block iterated 6 times). 3 architectures x 9 diversity levels x 2 seeds = 54 runs of about 10 GPU-minutes.
- Data: synthetic relational ICL episodes modelled on the paper's Fig. 4: parent entities with child rows of 16 binary
  features; label is a Boolean function of child rows. Pre-training pool of M distinct row-aligned 2-feature functions,
  M in {2^2, ..., 2^18}. Each episode: 32 labelled context entities plus one query.
- Measurement: accuracy on seen tasks, unseen in-family tasks, and out-of-family tasks (3-way conjunction, count >= 2,
  parity); distance to the Bayes predictor over the finite pool (the memorizing solution); per-layer alpha at each M.
- Controls: stable rank and weight norm (is alpha more than a norm proxy); equal-bit-budget fp model (fewer parameters).
Outcomes. Lower threshold for ternary: capacity limits force generalization in ICL even though the pilot found none for
factual conflicts. Same or higher threshold: ternary's low memorization is lost capacity, not a generalization bias
(kinetics, not capacity, governs the transition). Out-of-family at chance for all M: a Fig. 4 style demo shows
expressivity, never extrapolation.
Prediction (falsifiable). Ternary threshold at least 4x lower in M than fp at equal parameter count; mean alpha falls by
at least 0.3 across the transition in both; parity stays below 60% at every M and architecture except possibly looped.
Cost. About 10 GPU-hours, $20-30.

### E3. Fine-tuning installs a late, local override; its gain over ICL is label coverage (score 8)
Hypothesis. Fine-tuning does not reduce reliance on ICL globally (S3). It adds entity/class-specific overrides in late
layers; the gain over ICL is explained by class coverage and reverses under rule shift.
Design.
- Models: from-scratch synthetic-biography LMs (fp and ternary QAT) pre-trained so attribute questions are answerable from
  context and from memory; fine-tune on domain D (500 entities, K-class attribute, K in {8, 64, 512}).
- Manipulations: (a) ICL context covering 10/50/100% of classes vs fine-tuning; (b) test-time rule flip where the context
  shows a mapping that contradicts the fine-tuned one; (c) entities inside D vs outside D.
- Measurement: accuracy/MRR; context-follow under flip; per-layer logit-lens/J-lens log-odds of context answer vs
  fine-tuned answer; per-layer change in alpha before/after fine-tuning.
- Controls: shuffled-label fine-tune (pure memorization signature in alpha); ICL with retrieval-selected context at
  matched label count.
Outcomes. Matched-coverage gap near zero: Table 9 style gains are coverage. Context-follow drops only inside D with the
context answer still decodable mid-depth: late local override (knows, does not say). Drop everywhere: the paper's global
claim is right.
Prediction (falsifiable). Under flip, context-follow falls by more than 30 points for fine-tuned entities and less than 5
outside D; the mid-layer J-lens peak of the context answer changes by less than 10%; alpha shifts concentrate in the final
third of layers; at 100% class coverage fine-tuning beats ICL by at most 1 MRR point; ternary shows a smaller override.
Cost. Tiny models, about 4 GPU-hours, under $10.

### E4. Name vs history: test the "LLMs only compete through leakage" claim (score 8)
Hypothesis. If LLM competitiveness on f1 is memorization (S4), an LM's predictions must follow driver names over supplied
histories. At thesis scale it will not.
Design.
- Models: Spectra FloatLM / TriLM 560M-3.9B; Pythia 1.4B / 2.8B / 6.9B; optionally one open 7-8B instruct model.
- Data: RelBench rel-f1 (driver-dnf, driver-top3), 1k test rows serialized as text with last-5-race history.
- Conditions: REAL (name + history); ANON (opaque ID + history); NAME-ONLY (no history); SWAP (name of driver A with the
  history of an opposite-propensity driver B: a naturalistic knowledge conflict); FICT (invented names + real history).
- Measurement: AUROC from yes/no log-odds; regression of the SWAP logit on name-propensity and history-propensity;
  per-layer lens profile of which one the residual stream carries.
- Controls: a re-sampled synthetic clone of the database (cannot have leaked); answer-prior calibration with a null prompt.
Outcomes. NAME-ONLY above 0.6 and REAL minus ANON above 0.03: memorization confirmed and SWAP becomes a predictive-task
conflict benchmark beyond CounterFact. NAME-ONLY at chance: the leakage attribution fails for these models and f1
competitiveness is history copying (S1).
Prediction (falsifiable). For models at or below 4B, NAME-ONLY AUROC is below 0.58 on dnf; in SWAP the history coefficient
is at least 3x the name coefficient; TriLM's name coefficient is at most half of FloatLM's at matched size.
Cost. Inference, about 4 GPU-hours, under $10, plus half a day of data preparation.

### E5. Early filter or late suppression: where distractors die, and what PTQ breaks (score 8)
Hypothesis. The paper credits noise robustness to early filtering without mechanistic evidence (S6). In LMs, distractor
robustness is late suppression, and post-training quantization breaks exactly that stage, which is the pilot's leakage.
Design.
- Models: FloatLM, QuantLM 3/4/8-bit, TriLM at 390M, 560M, 1.1B. QuantLM is a PTQ of FloatLM, so residual streams align.
- Data: 2k neighbour-leakage items and 2k irrelevant-context items from the harness.
- Measurement: per layer, J-lens and logit-lens log-odds of distractor object vs parametric object at the answer position;
  "filter depth" = first layer where distractor log-odds falls to half its peak; patch FloatLM residual updates into
  QuantLM by layer band (first 30%, middle 30%, last 40%) and record how much leakage each band removes.
- Controls: true-conflict items (suppression must be selective); random-token distractor; 8-bit as a no-damage reference.
Outcomes. Divergence only in the last 40%: leakage is failed late suppression, the "says" stage is the quantization-fragile
one. Early divergence: PTQ corrupts relevance filtering at the input, and the paper's early-filter frame transfers.
Prediction (falsifiable). Mid-depth distractor log-odds agree between FloatLM and 3-bit QuantLM within 10%; patching only
the last 40% removes at least 70% of the leakage gap; TriLM shows a lower mid-depth distractor peak than FloatLM.
Cost. Inference plus patching, about 5 GPU-hours, about $10.

### E6. Pythia checkpoints: is "fine-tuning reduces ICL reliance" just ICL transience, and does alpha see it (score 7.5)
Hypothesis. Continued training on a fixed distribution converts context use into parametric recall; the paper's
fine-tuning remark is this generic effect. Late-layer alpha tracks it beyond what loss and step explain.
Design.
- Models: Pythia 70M / 160M / 410M / 1B, 40 log-spaced checkpoints each (of the 154).
- Data: harness conflicts (CounterFact, NQ-Swap) at matched confidence; verbatim-recall probes; fictional-entity context QA
  (context skill without any memory to override).
- Measurement: context-follow, verbatim recall, per-layer alpha per checkpoint; partial Spearman of alpha with
  context-follow controlling for log-step and eval loss; lead-lag cross-correlation.
Outcomes. Conflict context-follow peaks then declines while fictional-entity QA keeps rising: the override grows, the
skill is not lost. Partial correlation above 0.5: alpha is a regime indicator. Near zero: alpha is a clock.
Prediction (falsifiable). Context-follow on conflicts peaks before 30% of training and drops at least 10 points by the end
in at least 3 of 4 sizes; partial |rho| of late-layer alpha with context-follow is at least 0.5; alpha moves first.
Cost. About 160 checkpoint evaluations, 8 GPU-hours, $15-20.

### E7. Copyability audit of the benchmark (score 7)
Hypothesis. The headline margin over supervised models tracks how much of each task is solvable by recalling the entity's
own lagged label from fresh context (S1, S2), not by learning a function in context.
Design.
- Data: RelBench v1 classification tasks (public) and the paper's per-task result tables. No model access needed.
- Compute per task: persistence AUROC (last label), entity-mean lagged-label AUROC, label autocorrelation; LightGBM with
  lagged-target features trained on a recency-matched window.
- Measurement: Spearman between per-task margin (KumoRFM-2 minus best supervised) and copyability; share of the margin
  closed by lag + recency LightGBM.
- Control: same analysis on SALT, where targets are attributes of new documents and lagged labels are less available.
Outcomes. Strong correlation and gap closure: the claimed generalization is context recall plus freshness. No correlation:
the margin is function learning and S1/S2 are wrong.
Prediction (falsifiable). Spearman at least 0.5; lag + recency LightGBM closes at least half the margin on at least 60% of
tasks; driver-dnf ranks in the top three by copyability.
Cost. CPU only, $0, one day.

### E8. Redundancy or disuse: deletion vs contradiction dose-response (score 6.5)
Hypothesis. Robustness to deleting context (the paper's 75% link removal, S5) cannot separate redundant use from non-use.
Contradiction sensitivity can.
Design.
- Models: Spectra families, 99M-1.1B.
- Data: NQ-Swap / CounterFact items with k=8 short paraphrased evidence sentences.
- Manipulation: for fraction f in {0, .25, .5, .75, 1}: delete, flip to a contradicting object, or replace with irrelevant
  text.
- Measurement: context-follow curves; use index U = contradiction slope minus deletion slope; leakage ratio = irrelevant
  slope / contradiction slope.
Outcomes. Flat under deletion, steep under contradiction: redundant use. Flat under both: disuse, and robustness claims of
this kind are vacuous. Steep under irrelevant text: leakage.
Prediction (falsifiable). TriLM at 560M and below has U below 0.1; FloatLM has U above 0.3; 3-bit QuantLM has leakage ratio
above 0.7.
Cost. Inference, under $5.

## 4. Priority
E1 and E5 first (they reinterpret both pilot results with existing code), then E2 (the only one that addresses WHEN
generalization appears, with alpha), then E3/E4. E7 is free and directly audits the paper.
