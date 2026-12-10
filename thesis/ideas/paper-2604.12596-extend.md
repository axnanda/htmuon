# paper-2604.12596-extend

Source: arXiv:2604.12596v1 (cs.LG, 14 Apr 2026), "KumoRFM-2: Scaling Foundation Models for Relational Learning",
Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey.
Fetch status: abstract page and full arXiv HTML fetched and read (sections 1-5; appendix tables only skimmed).
Inline numbers that live in math markup (e.g. the maximum context size) were lost in tag stripping and are not quoted here.

## 0. Fit to the thesis (read this first)

This is NOT a paper about LLM memorization. It is a systems/benchmark paper on a relational foundation model (RFM)
that predicts from multi-table databases by in-context learning (ICL). It is still useful for the thesis because it
is a deployed model family whose whole design is "answer from context, not from weights", and it makes five
statements that map directly onto memorize-vs-generalize:

1. Fine-tuning "reduces reliance on in-context learning and context selection" because "the model weights now
   encode domain- and task-specific information, resulting in richer parametric knowledge". Asserted, never measured.
2. v2 "injects task information as early as possible"; robustness to noisy columns is attributed to this
   task-conditioned early filtering (v1 degrades steadily with noise, v2 stays nearly flat).
3. Context = local context (the prediction entity's own lagged targets and prior subgraphs) + global context
   (recent snapshots of other entities). That is a copy source and a rule-induction source side by side.
4. LLM baselines are "competitive only in cases with potential data leakage (e.g. f1) due to memorization effects".
5. Under link scarcity / cold start the model degrades gracefully to a single-table model (matches TabICLv2 at
   100% links removed, robust to 75% removed).

## 1. Faithful summary of the paper

Claims
- KumoRFM-2 is a pre-trained foundation model for relational data supporting ICL and fine-tuning; it operates on
  several connected tables without flattening or manual target generation and preserves temporal consistency.
- Across 41 benchmarks (RelBenchV1, RelBenchV2, SALT, 4DBInfer; none used in pre-training) it outperforms
  supervised and foundation baselines by up to 8%. Intro numbers: +10% over KumoRFM-1 and +5% over the supervised
  RelGNN on RelBenchV1; on SALT +8% over AutoGluon ensembles and +25% over recent tabular foundation models.
  Claimed first few-shot foundation model to beat supervised approaches on common benchmark tasks.
- Fine-tuning on SALT (100% of labels versus 0.5% in context): average MRR 0.83 (ICL) -> 0.89 (tuned), versus
  0.77 DS+AutoGluon and 0.79 DS+CARTE; under two minutes per task; largest gains on the tasks with most classes.
- Scales to billion-row databases (database pushdown or an SSD-based graph engine).

Methods
- Relational DB as a temporal heterogeneous graph; a task table of (entity, time, label) rows are the context
  examples; frozen weights, one forward pass.
- Hierarchical attention: a lightweight network makes task-conditioned row embeddings with alternating column and
  row attention inside each table (context targets are written into the input tables early); a larger network
  then applies foreign-key graph attention and cross-sample attention over context examples.
- Context selection: local (own lagged targets, prior subgraphs) plus global (most recent snapshots).
- Pre-training on synthetic tables/graphs from Structural Causal Models plus public real relational databases
  with many predictive queries; staged from single tables to relational structure.
- Ensembling over column/class order shuffles and number of hops.
- Expressivity argument (Fig. 4): label is positive iff binary features A and B co-occur in at least one connected
  child row. Column-wise fixed aggregations (deep feature synthesis) see uninformative marginals (AUROC 0.5);
  KumoRFM-2 reaches AUROC 1.0.
- Robustness studies: context size (competitive at 0.05% of training examples), subgraph depth (0 hops matches
  TabICLv2, sharp gain at 1 hop, saturates near 4), neighborhood breadth (task dependent: driver-dnf on f1 peaks
  with a small neighborhood then declines; item-churn on amazon keeps improving), feature scarcity, link scarcity,
  noisy columns.
- Availability: Python SDK (pip install kumoai), public inference endpoint for ICL; fine-tuning only in enterprise
  deployments; benchmark scripts at github.com/kumo-ai/kumo-rfm. Weights are not released, so no lens or
  weight-spectrum analysis on KumoRFM-2 itself.

Not verified in this pass: whether the sandbox can reach the Kumo endpoint or RelBench downloads; whether
TabICLv2 / TabPFN-v2 weights are openly downloadable (assumed, check before budgeting). Prior work cited below from
memory, not re-fetched: Raventos et al. 2023 (task-diversity threshold for ICL regression), Chan et al. 2022
(burstiness/Zipf drive ICL vs in-weights learning), Garg et al. 2022 (ICL of function classes).

## 2. Experiments

### Idea 1 (score 9). Task-diversity phase boundary under ternary QAT, PTQ and HT-SR

Hypothesis. In synthetic-prior ICL pre-training (the paradigm KumoRFM-2 and TabPFN rest on) a transformer memorizes
the pre-training task pool below a diversity threshold K* and implements a general in-context algorithm above it.
Ternary QAT reduces capacity to store task vectors and so lowers K*. Post-training quantization of a memorizing fp
model destroys the memorized solution without creating the algorithm.

Design.
- Models: existing from-scratch trainer, 8 layers, d=256 (about 6M params); arms fp and ternary QAT
  (width-matched and a 2x-wide bit-matched ternary); post-hoc 3-bit PTQ and post-hoc ternarization of every fp
  checkpoint; optional AdamW vs HTMuon arm.
- Data: in-context linear regression, dimension 8, 16 (x, y) pairs, noise variance 0.25; pre-training tasks drawn
  from a fixed pool of K weight vectors, K in {2^1, 2^3, ..., 2^19, infinite}.
- Measurement: on fresh tasks, memorization index = (MSE_model - MSE_ridge) / (MSE_dMMSE - MSE_ridge), where dMMSE
  is the Bayes estimator under the discrete pool prior. K* is where the index crosses 0.5. Per-layer HT-SR alpha
  for each K and across training checkpoints (is generalization transient?).
- Controls: equal steps, 3 seeds, fp arm must reproduce the published threshold shape before interpreting ternary.

Outcomes.
- K*_ternary < K*_fp: low precision is an implicit bias toward algorithms; consistent with "memorizes less verbatim".
  If ternary is also worse than fp at K=infinite, that explains the pilot's second half (no better context use):
  capacity removes memory without improving the in-context algorithm.
- K* equal: memorization here is not capacity limited; the pilot's ternary effect is specific to verbatim sequences.
- Alpha changes slope at K*: a weights-only detector of the memorization regime. Flat: alpha is blind to it.

Prediction (falsifiable). K*_ternary is at least 4x smaller than K*_fp at matched width; 3-bit PTQ of sub-threshold
fp models never moves the index below 0.5; alpha-versus-log-K changes slope within one octave of K*.

Cost. 12 K values x 2 arms x 3 seeds = 72 runs at about 12 minutes = 14 A100-hours, about $30.

### Idea 2 (score 8.5). Question-first prompts: "early task injection" for LM knowledge conflicts

Hypothesis. KumoRFM-2 attributes noise robustness to conditioning on the task from the first layer. A causal LM
given context-then-question encodes the passage task-agnostically and must select late, where the parametric prior
competes; this is one cause of the late-layer reversal of context support (Jin et al.). Question-first makes
context encoding task-conditioned and should reduce distractor uptake and shrink the reversal.

Design.
- Models: Spectra TriLM / FloatLM / QuantLM (3-bit, 4-bit) at 99M, 560M, 1.1B, 3.9B.
- Data: NQ-Swap and CounterFact conflict items from the harness, matched-confidence pairs, neighbour-leakage control.
- Manipulation: prompt order {Q-C, C-Q, Q-C-Q, irrelevant-Q-C} x distractor passages k in {0, 1, 2, 4, 8}
  (same answer type, different entity: the analogue of noisy columns) x gold-passage position; length-matched fillers.
- Measurement: three-way outcome (context / memory / distractor answer); logit-lens and Jacobian-lens log-odds of
  context vs memory per layer; reversal magnitude = mid-layer peak minus final-layer support.
- Controls: Q-C-Q separates "task known early" from recency; irrelevant-Q-C controls for extra leading tokens.

Outcomes.
- Q-first cuts distractors and reversal: failure to use context is an encoding-time selection problem, fixable by
  prompt order or by early-conditioning architectures.
- Mid-layer support rises but final answer does not change: the reversal is a readout-stage prior (a "says" problem).
- Largest gain in 3-bit PTQ: its indiscriminate leakage (pilot) is a selection deficit.

Prediction. At k=8, Q-first raises context-following by at least 10 points over C-Q for FloatLM at 560M and above,
reduces distractor answers by 30% relative, shrinks reversal magnitude by 25%, and helps 3-bit QuantLM most.

Cost. Inference only, about 3k items x 20 conditions x 12 checkpoints: 6-8 A100-hours, about $15.

### Idea 3 (score 8). Copy versus compute: a lagged-target conflict inside the context

Hypothesis. "Using context" is two abilities: same-entity copying (KumoRFM-2's lagged targets) and cross-row rule
induction (its global context). LMs over-copy relative to the evidence, and ternary models keep copying but lose
computing. Standard conflict benchmarks only measure copying, which is why ternary looks no better on them.

Design.
- Models: Spectra pairs at all sizes; Pythia checkpoints for when each ability emerges.
- Data: serialized task tables "entity | f1 | f2 | label" over nonsense entity names (no parametric knowledge),
  label = simple rule (f1 > f2, f1 AND f2, category lookup), 16-64 global rows; the query entity reappears
  m in {0, 1, 2, 4} times earlier with a stale label that contradicts the rule for its current features.
- Measurement: P(copy label) vs P(rule label); rule-only (m=0) and copy-only (exact duplicate row) baselines;
  copy preference normalized by the two baselines; lens trajectory of both candidates.
- Controls: matched-confidence pairs between copy-only and rule-only; position of lagged rows; a persistence
  data-generating process where copying is correct, so a Bayes-optimal copy rate exists for each mixture.

Outcomes.
- Copy preference above Bayes in every model: a recall bias exists with zero parametric memory (thesis headline:
  the bias is about lookup versus computation, not about weights versus context).
- Ternary: rule-only drops, copy-only intact: dissociation confirmed, explains the pilot.
- Ternary equal on both: the pilot null is not a copy/compute effect.

Prediction. With m >= 2, models choose the stale copied label more than 70% of the time at matched baseline
confidence; TriLM rule-only accuracy trails same-size FloatLM by 10+ points while copy-only differs by under 3;
in Pythia copying emerges at least 5x earlier in training than rule use.

Cost. Inference only, about 5 A100-hours, about $10.

### Idea 4 (score 8). Cold-start crossover: exposure-count dose response for memory versus context

Hypothesis. KumoRFM-2 falls back gracefully to population-level prediction when entity history is removed. The LM
analogue: when memory of an entity is cold (few training exposures) the model should fall back to context. There is
a sharp exposure count N* above which the trained fact overrides conflicting context. Ternary QAT raises N* but
opens a "neither" region (answers that follow neither source), so weaker memory does not become better context use.

Design.
- Models: synthetic-biography trainer, fp vs ternary QAT, width-matched and bit-matched, 3 seeds.
- Data: Zipfian entity exposure counts {1, 2, 4, ..., 1024}; fraction of training documents containing an
  in-context restatement of the fact in {0, 10, 50}% (the burstiness knob).
- Test: counterfactual attribute in context; three-way outcome (memory / context / other) per exposure bin;
  no-context recall and novel-entity context-only accuracy as baselines; matched-confidence pairs.
- Measurement: N* where P(memory) = P(context); mass of "other" near N*; N* across training checkpoints;
  per-layer alpha against N*.

Outcomes.
- N*_ternary > N*_fp with little "other": ternary is genuinely more context-reliant and the pilot null comes from
  benchmarks dominated by high-exposure entities.
- Large "other": ternary loses memory without gaining routing to context.
- N* insensitive to precision but sensitive to restatement fraction: data statistics, not weights, decide.

Prediction. N*_ternary >= 2x N*_fp at matched width with at least twice the "other" mass near N*; N* drops by 4x
when the restatement fraction goes from 50% to 0%.

Cost. 36 small runs, 15-20 A100-hours, about $35.

### Idea 5 (score 7.5). Fine-tuning as a measured shift from context to weights

Hypothesis. The paper's unmeasured claim is true and stronger than rational: after fine-tuning, an ICL model needs
more conflicting context than a Bayes-optimal learner to abandon the fine-tuned answer. The excess is the
quantity "recalls where it could generalize". It appears as alpha drops in late layers and depends on optimizer
and precision.

Design.
- Models: the K=infinite ICL regressors from Idea 1 (Bayes-optimal posterior is known in closed form) and one open
  tabular ICL model on 5 OpenML tasks. KumoRFM-2 cannot be used (closed weights, enterprise-only fine-tuning).
- Manipulation: fine-tune on a single task w* for s in {0, 10, 30, 100, 300, 1k, 3k} steps with AdamW, Muon,
  HTMuon; fp or ternary-QAT fine-tuning. Probe with contexts generated from -w* (or label-flipped), n = 1..64.
- Measurement: fitted prior weight lambda(s, n) between the fine-tuned answer and the context-implied answer,
  against Bayes-optimal lambda*(n); per-layer alpha; layer-freezing to localize the change.
- Controls: fine-tuning on a task mixture for the same steps (generic drift vs a targeted prior); ICL accuracy on
  unrelated tasks (is the in-context ability itself retained?).

Outcomes.
- lambda > lambda*: fine-tuning manufactures recall beyond what its evidence licenses; gives a "safe steps" number.
- lambda ~ lambda*: fine-tuned models mix rationally; LM stubbornness must come from elsewhere (frequency, format).
- An optimizer that keeps lambda near lambda* at equal in-distribution gain is a concrete result for HTMuon.

Prediction. By 300 steps, at half the final in-distribution gain, models need at least 4x more conflicting examples
than Bayes-optimal to switch; alpha in the last two blocks drops by 0.3 or more while early layers stay unchanged.

Cost. Tiny-model arm about 4 A100-hours, open tabular arm about 6, about $20.

### Idea 6 (score 6). Leakage-by-name: LMs as relational predictors on rel-f1

Hypothesis. The LLM advantage the paper attributes to leakage on f1 is name-keyed recall, not computation over the
supplied history. It vanishes under pseudonymization, the name wins when name and history disagree, and the recall
credit is smaller in ternary models.

Design.
- Models: Spectra 560M-3.9B; Pythia final plus about 10 checkpoints; OLMo if time.
- Data: RelBench rel-f1 (driver-dnf, driver-top3); serialize the last 5-10 race rows per driver. Conditions: real
  names and dates; pseudonymized names/teams with shifted years; famous name attached to another driver's history;
  name only.
- Measurement: AUROC from yes/no logit difference; recall credit = AUROC(real) - AUROC(pseudonymized); in the
  transplant condition, whether predictions track the name's true label or the history-implied label (logistic
  regression on history features as reference).
- Controls: identical few-shot examples across conditions; seasons after a model's data cutoff, where available.

Outcomes. Large credit and name dominance: a real-data structured-prediction instance of recall replacing
computation, confirming the paper's conjecture. No credit: sub-4B LMs do not hold this knowledge; drop the idea.

Prediction. Recall credit >= 0.05 AUROC for FloatLM-3.9B and the largest Pythia; name-only AUROC > 0.55;
TriLM-3.9B credit under half of FloatLM-3.9B; transplant predictions follow the name.

Cost. About 6 A100-hours, about $12. Risks: RelBench download reachability; small LMs at chance.

### Idea 7 (score 6.5). Row-alignment task (paper Fig. 4): binding versus marginal shortcut

Hypothesis. On "positive iff A and B co-occur in one child row", models learn column marginals first whenever
marginals are even weakly predictive in training, and learn row binding late. Ternary QAT and fixed-state
(state-space) models delay or miss the switch; looped transformers extrapolate in row count.

Design.
- Models: tiny from-scratch fp transformer, ternary-QAT transformer, looped (weight-tied) transformer, small
  state-space model, 5-10M params each.
- Data: serialized entities with 2-16 child rows of binary (A, B); training marginal-label correlation rho in
  {0, 0.3, 0.6, 0.9}; test on a marginal-balanced adversarial split (marginal-only AUROC 0.5) and on 32 rows.
- Measurement: adversarial AUROC per checkpoint (time-to-binding), shortcut reliance = accuracy gap between
  splits, alpha per checkpoint.
- Controls: rho = 0 arm proves the rule is learnable by each architecture; parameter matching.

Outcomes. Delay growing with rho quantifies shortcut-first dynamics; extra delay under ternary says quantization
favours low-complexity statistics, a mechanism for "does not use context better".

Prediction. Time-to-binding grows at least 3x from rho 0 to 0.9 in fp; ternary at rho 0.9 stays below 0.6
adversarial AUROC at the step where fp exceeds 0.95; looped holds accuracy at 32 rows, standard loses 15 points.

Cost. 4 architectures x 4 rho x 2 seeds = 32 runs, about 8 A100-hours, about $15.

### Idea 8 (score 5.5). Over-persistence audit of in-context foundation models against Bayes

Hypothesis. Even a model with no parametric facts over-weights the prediction entity's own lagged targets after an
observable regime shift. If true, "recall where it could generalize" is a property of attention-based context use,
not only of parametric memory.

Design.
- Models: KumoRFM-2 through the public ICL endpoint (the SDK exposes lag_timesteps, num_neighbors and explicit
  context tables) if access works; open TabICL / TabPFN with lagged targets added as feature columns otherwise.
- Data: synthetic two-table databases from a known SCM: label = pi * entity persistence + (1 - pi) * feature rule,
  pi in {0.1, 0.5, 0.9}; the entity effect is redrawn for 20% of entities at the anchor time, flagged by a feature.
- Manipulation: lags in {0, 1, 2, 5, 10}; global context size.
- Measurement: regress predictions on lagged target and rule-implied label; compare the persistence weight with
  the Bayes-optimal one; error on shifted entities.

Outcomes. Over-persistence: the bias is architectural or prior-induced. At or below Bayes: diverse synthetic-prior
training removes the bias, which points back to Idea 1 as the causal lever.

Prediction. On shifted entities with 5+ lags and pi = 0.5 the persistence weight exceeds Bayes-optimal by at least
0.15 and shrinks as global context grows.

Cost. Under $10. Risks: closed weights, API key, rate limits, endpoint reachability; behavioural evidence only.

## 3. Suggested order

One night: Ideas 2 and 3 (inference only, about $25 together) plus Idea 1 (about $30). Idea 4 and 5 the next round;
5 reuses Idea 1's checkpoints. Ideas 6-8 only if the earlier ones leave budget.
