# paper-2612.04288v1-skeptic

Role: skeptic. Thesis: "Saying More, Meaning Less: why language models recall where they could generalize".
Date: 2026-12-10.

## 0. Source mismatch (read this first)

- The user request relayed by the harness is https://arxiv.org/abs/2604.12596 = "KumoRFM-2: Scaling Foundation Models for
  Relational Learning" (Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey; 14 Apr 2026, cs.LG).
- The script-assigned ID for this key is 2612.04288v1 = "PENNe: Enabling Quantum-Mechanical Accuracy at Biomolecular Scale"
  (Dick, Skopp, Donchev, Bergdorf, Raman, Axelrod, Mathew, Bogojeski, Moraes, Shaw; 2 Dec 2026, physics.chem-ph).
- Both were fetched (abs + HTML, HTTP 200). They are different papers and neither is about language models.
- Resolution used here: the harness says the user request wins over the computed task, so KumoRFM-2 is the PRIMARY source
  (ideas 1-6). PENNe is covered as a SECONDARY source (ideas 7-8) so nothing is lost if the fan-out was intentional.
- Reading depth (be honest about it): KumoRFM-2 = abstract, introduction, all section headings, the architecture /
  training-data / ensembling / fine-tuning passages and the experimental-setup statement. Result tables and robustness
  figures were NOT read in detail. PENNe = abstract, section headings, one benchmark passage. Every "does not show" below
  means "not seen in what I read"; verify against the full text before citing.

## 1. Source summaries

### KumoRFM-2 (2604.12596) - primary
- Pre-trained relational foundation model; predicts by in-context learning (ICL) over labelled context examples drawn from
  a relational database (frozen weights, one forward pass); can also be fine-tuned.
- Architecture: hierarchical attention (a lightweight net builds task-conditioned row embeddings per table, then
  cross-table / cross-sample attention). "Context targets are provisioned to the process early, allowing task-conditioned
  processing throughout the model" - claimed to give sharper selection of task-relevant columns and noise robustness.
- Context construction: local context from the prediction entity itself (its own lagged targets and prior subgraphs) plus
  global context from recent database snapshots.
- Pre-training data: synthetic tables/graphs from structural causal models + publicly available real relational databases
  with many predictive queries; staged from single tables to relational structure.
- Ensembling over column/class-order shuffles and number of hops "to reduce sensitivity to input permutations".
- Results claimed: 41 tasks (RelBenchV1, RelBenchV2, SALT, 4DBInfer); +10% over v1 and +5% over supervised RelGNN on
  RelBenchV1; +8% over AutoGluon and +25% over tabular FMs on SALT; fine-tuning adds a further 16%. Robustness analysed
  for context size, subgraph size, feature/link scarcity, cold start, feature noise. "None of these datasets were used
  during pre-training, which guarantees no leakage."
- Key sentence for this thesis (Sec. 3, Fine-Tuning): after fine-tuning "the model weights now encode domain- and
  task-specific information, resulting in richer parametric knowledge. Consequently, fine-tuning reduces reliance on
  in-context learning and context selection." The paper itself states the context-vs-parametric trade and treats it as
  a pure benefit.

### PENNe (2612.04288v1) - secondary
- Machine-learned interatomic potential: a short-range neural network plus explicit physically motivated long-range
  terms (electrostatics, polarization, dispersion). Trained only on QM / QM-derived data, scales to ~100k atoms per GPU.
- Claims: interaction-energy accuracy generalizes to systems larger than its coupled-cluster training data (errors
  several times smaller than other MLIPs, better than wB97M-V DFT on their benchmarks); reproduces liquid densities and
  hydration free energies without experimental training data; folds the miniprotein CLN025 in unbiased MD. Has an
  explicit Limitations section (not read) and says it is not yet fast enough for routine biomolecular sampling.

## 2. Skeptic's reading: what is NOT shown, and the confounds

KumoRFM-2
1. Robustness is not evidence of context use. A prior-dominated model (one that recalls what "churn tables look like")
   is maximally robust to cold start, link scarcity and feature noise. Flat curves under degraded context fit "good
   selection" and "ignores context" equally well. No label-conflict test seen (permute/flip context labels and check that
   predictions follow them). This is exactly the thesis' recall-vs-read ambiguity.
2. "No leakage" is asserted at dataset-identity level only. Public real-world pre-training databases can share source,
   domain and schema statistics with RelBench/SALT/4DBInfer. Dataset exclusion is not distribution exclusion.
3. Lagged targets may be a copy shortcut. Conditioning on the entity's own past labels makes persistence ("repeat the
   last label") a strong solution. No persistence baseline or lagged-target ablation seen.
4. Attribution of the gain to "early task injection" is confounded: v2 differs from v1 in architecture, context
   selection, pre-training corpus, staging and ensembling at once.
5. "Few-shot FM beats supervised": ensemble (shuffles x hops x post-processing) vs mostly single supervised models;
   task-dependent neighbourhood sizes; "up to 8%" is a maximum; weights are not public, so nobody can re-run conflicts.
6. Ensembling over permutations is an admission that the single model is order-sensitive, i.e. not computing an
   invariant function of the context.
7. Fine-tuning: the +16% is measured in-distribution. The cost side (does a fine-tuned model still follow context when
   the database drifts or contradicts what was fine-tuned in?) is asserted away, not measured.

PENNe
8. Size extrapolation is largely built in: energies are sums of local terms and the long-range part is an explicit
   analytic function, so "generalizes to larger systems" is generalization by architectural factorization. It does not
   show that the learned short-range network extrapolates in chemistry, only in size.
9. One miniprotein folding event is an existence proof, not a rate; error cancellation in interaction energies can hide
   absolute errors.

Transfer to the thesis: both papers get their "generalization" from where the information is routed (context given
early / explicit physics terms), not from the learned weights extrapolating. The sharp tests below ask whether the same
routing story holds in LMs, and whether the thesis' own metrics (context-following under conflict, HT-SR alpha, J-lens
knows-vs-says) can tell routing from recall.

## 3. Ideas

### Idea 1 - Task-first or just recency? Early task injection under knowledge conflict  [score 8]
- Hypothesis (the paper's claim, transplanted): if the question is given before the evidence, evidence tokens are encoded
  task-conditionally, so context-following rises and distractor leakage falls. Skeptic's alternative: any gain is
  positional (evidence nearer the answer slot, question repeated near the answer).
- Models: Spectra TriLM / FloatLM / QuantLM 99M-3.9B, Pythia-1.4B as outside check.
- Data: existing NQ-Swap + CounterFact conflicts, matched-confidence pairs, neighbour-leakage control, plus a
  distractor-passage variant.
- Manipulation, 5 layouts: (a) C>Q baseline; (b) Q>C; (c) Q>C>Q; (d) C>filler>Q with evidence-to-answer distance equal
  to (b); (e) Q'>C>Q with an irrelevant question first (wrong-task-early control).
- Measurement: context-follow rate, neighbour/distractor leakage, layerwise log-odds(context answer vs memory answer) by
  logit lens and J-lens at the answer position and at evidence tokens; size of the late-layer reversal.
- Outcomes: (c) > (d) and (e) hurts => task-conditioned encoding is real in LMs and the context-support peak should move
  to earlier layers. Only distance matters => "early injection" is a positional effect, and the paper's attribution is
  suspect. If 3-bit PTQ leakage shrinks under Q-first, leakage is a selection failure; if not, it is readout noise.
- Falsifiable prediction: Q>C>Q beats distance-matched C>Q by >= 5 points context-following in FloatLM >= 560M, < 2
  points at 99M, and does NOT halve the PTQ leakage gap. Halving it falsifies the readout-noise account.
- Cost: inference only, ~4 GPU-h, < $10.

### Idea 2 - Robust or just deaf? Label-corruption dose-response (Context Sensitivity Index)  [score 8]
- Hypothesis: robustness to noisy/scarce context cannot distinguish selective context use from prior recall. A model
  that really learns in context must follow a consistent in-context rule even when it contradicts memory, while
  ignoring unlearnable random noise. Small LMs are "robust because deaf".
- Models: Spectra float / ternary / 3-bit PTQ at matched sizes; 8 Pythia checkpoints for dynamics.
- Data: k-shot prompts (k = 4, 16, 64) built from CounterFact relations and country>capital style mappings the model
  demonstrably knows (matched confidence).
- Manipulation: fraction p in {0, .25, .5, .75, 1} of demonstrations relabelled, in two arms: CONSISTENT permutation
  (a learnable rule that contradicts memory) vs RANDOM labels (unlearnable noise).
- Measurement: rule-following rate (consistent arm), accuracy retention (random arm), CSI = slope of memory-answer
  probability against p, and the layer where the rule answer first wins in logit/J-lens.
- Controls: novel-symbol labels with no prior; same-type-token baseline to separate copying from rule use.
- Outcomes: high retention + low rule-following = recall. High both = the selective ICL the paper claims. Follows
  random labels as much as consistent ones = indiscriminate copying.
- Falsifiable prediction: Spectra <= 560M follow consistent permutations < 30% at p = 1 while retaining > 90% under
  random noise; ternary = float within 3 points at matched size; 3-bit PTQ raises following in BOTH arms equally.
  Falsified if small models exceed 60% rule-following, or PTQ raises only the consistent arm.
- Optional tabular arm (only if open tabular-FM weights and licence check out; KumoRFM-2 is not open): same dose-response
  on context labels, to test the paper's model class directly.
- Cost: inference only, ~5 GPU-h, ~ $10.

### Idea 3 - Fine-tuning sells context sensitivity: dose-response of context neglect  [score 9]
- Hypothesis: the paper's own sentence ("fine-tuning reduces reliance on in-context learning") describes a cost. Closed-
  book fine-tuning shifts a GLOBAL arbitration policy toward recall, so context-following falls even for facts that were
  never fine-tuned.
- Models: FloatLM and TriLM 99M / 560M (TriLM fine-tuned with QAT/STE), Pythia-410M.
- Manipulation: closed-book fine-tune on N in {1k, 10k} true CounterFact facts, checkpoints at log-spaced steps. Control
  arm: open-book fine-tune (answer in context, half counterfactual) at matched steps and loss.
- Measurement per checkpoint: context-follow under conflict for (i) fine-tuned facts, (ii) same-relation neighbours,
  (iii) unrelated relations; verbatim recall; per-layer HT-SR alpha; J-lens knows-vs-says gap.
- Outcomes: spillover to (ii)/(iii) => arbitration is a global learned prior, not per-fact memory strength. No spillover
  => per-fact competition. Alpha shift preceding neglect => HT-SR is an early-warning metric. Smaller neglect in TriLM at
  matched accuracy gain => low precision impedes parametric absorption.
- Falsifiable prediction: closed-book FT lowers context-following on UNRELATED facts by >= 10 points before fine-tuned
  accuracy saturates; open-book FT does not; late-MLP alpha falls >= 0.3 before the drop. Falsified if neglect is
  confined to fine-tuned facts.
- Cost: ~20 GPU-h, ~ $40.

### Idea 4 - Lagged targets are copying: copyable vs must-compute context  [score 8]
- Hypothesis: most measured "context use" (theirs via lagged targets, ours via NQ-Swap) is string copying. The pilot's
  "3-bit PTQ raises context leakage" is a stronger copy bias, not better reading.
- Data: ~1.5k CounterFact conflicts in three matched versions: COPYABLE (new answer stated verbatim), MUST-COMPUTE (new
  answer reachable only through an alias, a bridge entity or a negation-plus-update), COPY-TRAP (a same-type entity is
  mentioned but is not the answer).
- Models: Spectra float / ternary / PTQ 99M-1.1B.
- Measurement: copy premium = follow(copyable) - follow(must-compute); trap rate; J-lens layer where the computed answer
  becomes decodable vs the layer where it is said.
- Outcomes: PTQ raises copyable + trap but lowers must-compute => "PTQ uses context more" is an artefact. Decodable but
  not said on must-compute => the knows-vs-says gap is a readout failure, not missing computation.
- Falsifiable prediction: copy premium > 25 points for every model <= 1.1B; PTQ increases trap rate and decreases
  must-compute following. Falsified if PTQ raises must-compute following too.
- Cost: template generation + inference, ~ $10.

### Idea 5 - The pre-training mix decides recall vs reading: from-scratch phase diagram, alpha and QAT as readouts  [score 8]
- Hypothesis: whether a model recalls or reads is set by training-data statistics (how often the answer is in context),
  which is why Spectra ternary and float, trained on identical data, arbitrate alike. Precision only moves the boundary.
- Models: the synthetic-biography trainer, 10-30M parameters, fp vs ternary QAT, 2-3 seeds.
- Manipulation: fraction f in {0, .1, .3, .5, .7, .9, 1} of training sequences where the queried attribute is given in
  context for a never-repeated entity (reading) vs queried closed-book for a repeated entity (recall).
- Measurement: P(context answer) on conflict tests, verbatim recall, alpha per matrix type (attention QK/OV vs MLP),
  order in which recall and reading emerge across checkpoints.
- Outcomes: sharp transition at f* => arbitration is a learned prior. QAT moves f* => precision is causal. Alpha profiles
  differ at matched loss => HT-SR has discriminative validity for this thesis; otherwise alpha only tracks training
  amount and should be demoted.
- Falsifiable prediction: f* in 0.3-0.5 for fp; ternary QAT lowers f* by >= 0.1; MLP alpha is lower in the recall
  regime, attention-OV alpha lower in the reading regime. Falsified if f* is identical within seed noise or alpha
  profiles are indistinguishable at matched train loss.
- Cost: ~28-42 small runs, ~25 GPU-h, ~ $50 (trim to 5 values of f and 2 seeds for ~ $25).

### Idea 6 - Ensembling hides order dependence: permutation variance as a label-free recall detector  [score 5]
- Hypothesis: recalled answers are invariant to reordering the context; context-derived answers are not. Permutation
  variance on ordinary (non-conflict) prompts predicts which items a model answers from memory.
- Design: K = 16 permutations of demonstration / sentence / option order per prompt; Jensen-Shannon dispersion of the
  answer distribution; ground truth from the harness' conflict outcomes; Spectra variants.
- Outcomes: works => a cheap, label-free context-reliance meter. Fails => order sensitivity is orthogonal to the
  recall/read axis and ensembling is harmless variance reduction.
- Falsifiable prediction: AUROC >= 0.75 for memory-follow vs context-follow items; falsified below 0.6.
- Cost: inference, ~ $8.

### Idea 7 (PENNe) - Offload the lookup, free the trunk: explicit memory plus small network  [score 7]
- Hypothesis: as PENNe hands long-range physics to explicit terms, a large explicit lookup layer should absorb fact
  storage, leaving a trunk that reads context. Skeptic's alternative: the trunk memorizes redundantly anyway.
- Models: synthetic-biography trainer; (a) plain trunk, (b) trunk + large entity/n-gram-keyed lookup added to the
  residual stream, (c) same with 50% lookup dropout; fp and ternary-QAT trunks.
- Measurement after training to matched loss, with the lookup ablated at test: trunk-only verbatim recall, context-
  following under conflict, trunk alpha.
- Outcomes: offloading works => "large lookup layers" give a clean separation of recall from reading. Redundant
  memorization => architecture alone does not buy generalization, same lesson as the ternary pilot.
- Falsifiable prediction: trunk-only recall falls > 50% vs plain, context-following with lookup ablated rises >= 15
  points, trunk alpha stays >= 0.3 higher. Falsified if trunk-only recall is within 10% of plain.
- Cost: ~10 GPU-h, ~ $20.

### Idea 8 (PENNe) - Size extrapolation is not skill: looped vs standard transformers on hop extrapolation  [score 6]
- Hypothesis: PENNe's size extrapolation is architectural. In LMs, weight-tied (looped) transformers should extrapolate
  in hops because the step is reused, not merely memorize less. Null: they only lose capacity ("memorize less is not
  generalize more", as with ternary).
- Models: from scratch, standard L-layer vs one block looped L times at matched compute, fp and ternary.
- Data: synthetic biographies with in-context multi-hop queries, 1-2 hops in training, 3-4 at test, plus closed-book
  facts to measure capacity.
- Measurement: hop extrapolation, verbatim recall per parameter, conflict arbitration, alpha of the shared block.
- Falsifiable prediction: looped gains >= 20 points at 3 hops with <= 1/3 of the recall capacity. Falsified if recall
  drops without any extrapolation gain.
- Cost: ~12 GPU-h, ~ $25.

## 4. Suggested order for one $100 night
Ideas 1, 2 and 4 share the inference harness (~ $30 together). Then idea 3 (~ $40) and a trimmed idea 5 (~ $25).
Ideas 6-8 are follow-ups.
