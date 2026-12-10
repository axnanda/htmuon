# Skeptic notes (key: paper-2612.06321-skeptic)

## READ THIS FIRST: source mismatch

- The user request that triggered this run was the URL `https://arxiv.org/abs/2604.12596`.
  That ID resolves to **"KumoRFM-2: Scaling Foundation Models for Relational Learning"**
  (Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey; 2026-04-14).
- The workflow task text (and this file's key) names `2612.06321`, which resolves to a
  DIFFERENT paper: **"Linear? Representation? Hypothesis?"** (Heinzerling and Inui, 2026-12-03),
  a seven-category framework for linear-representation claims (decodability well supported;
  geometry / transfer / behavioural control more variable; number-probe interventions fail).
- The harness rule is that the user request wins on conflict, so **everything below analyses
  2604.12596 (KumoRFM-2)**. Nothing below is based on 2612.06321 beyond its abstract quoted above.
  If 2612.06321 was the intended source, re-run this step with it.
- Both pages were fetched (HTTP 200) on 2026-12-10: abs page + arxiv.org/html full text for 2604.12596.

## Source summary (arXiv 2604.12596, fetched)

KumoRFM-2 is a pre-trained relational foundation model that predicts by in-context learning (ICL)
over a temporal heterogeneous graph built from a relational database, with optional fine-tuning.

- Architecture: hierarchical attention (column/row attention inside tables, then foreign-key and
  cross-sample attention); task information injected early ("task-conditioned" intra-table
  processing) so irrelevant columns are filtered early.
- Context: "local context drawn from the prediction entity itself" (its own lagged targets and
  prior subgraphs) plus "global context from the most recent database snapshots".
- Pre-training: synthetic SCM tables/graphs plus real-world public relational databases, staged
  from single tables to relational structure. Authors state none of the benchmark datasets were
  used in pre-training.
- Ensembling: column/class order shuffles, ensembling over hops, post-processing.
- Evaluation: 41 tasks on RelBenchV1, RelBenchV2, SALT, 4DBInfer; at most 10k context examples
  taken from train AND validation splits (ICL coverage as low as 0.2 percent of training rows).
- Headline claims: about +10 percent over KumoRFM-1, about +5 percent over supervised RelGNN on
  RelBenchV1, about +8 percent over AutoGluon ensembles on SALT; "first time a few-shot foundation
  model surpasses supervised approaches on common benchmark tasks".
- Robustness figures: context size, subgraph depth/breadth, feature scarcity, link scarcity
  (robust to 75 percent of edges removed; at 100 percent it matches TabICLv2), injected noisy columns
  (near-constant performance; v1 degrades).
- Fine-tuning (SALT, MRR): ICL 0.83 -> tuned 0.89; biggest gains on Sales Group (0.61 -> 0.74) and
  Payment Terms (0.68 -> 0.86), the tasks with most classes; "under two minutes per task". The text
  says fine-tuned weights "encode domain- and task-specific information, resulting in richer
  parametric knowledge" and that this "reduces reliance on in-context learning".
- LLM baselines: "competitive performance only in cases with potential data leakage (e.g., f1)
  due to memorization effects".
- Availability: SDK (`pip install kumoai`) and benchmark scripts; I saw no statement that weights
  are released, so treat it as a black box.

## Skeptic: what the paper does NOT show

1. **"Uses context" is never separated from "uses a prior".** There is no conflict test (context
   labels contradicting what the prior or the entity history predicts). All evidence is accuracy.
2. **Lagged-target confound.** The model conditions on the entity's own past labels. Churn / LTV /
   ERP-field targets are strongly autocorrelated, so part of the win may be persistence (recall of
   the entity's last label), not a function learned from context. I did not see a persistence
   baseline or a with/without-history breakdown in the sections I read.
3. **Recency confound.** Context comes from train + validation and from "the most recent database
   snapshots"; supervised baselines normally fit on train only. The margin over supervised models
   may be label recency, not model class.
4. **Noise robustness is confounded with context-insensitivity.** The test injects only
   uninformative columns. A model that ignores unfamiliar context is perfectly robust to that.
   No test with a novel informative column, a misleading column, or label noise.
5. **Fine-tuning claim is unmeasured.** "Reduces reliance on ICL" is asserted, never measured.
   Gains concentrate on high-cardinality, near-static fields (Payment Terms, Sales Group) where an
   entity -> value lookup may be enough. No seen-entity vs unseen-entity split, no shift test.
6. **Leakage guarantee is dataset-level, not distribution-level.** Excluding benchmark databases
   does not exclude same-domain public databases (e-commerce reviews, Q&A dumps) in the real-world
   pre-training mix.
7. **No component attribution.** A text search of the HTML for "ablat" returns nothing: early task
   injection, lagged targets, real data, context selection and ensembling are not separated.
8. **"LLMs only win by memorization" is asserted from one dataset (f1), not tested** (no
   anonymised or counterfactual version of f1).
9. **Closed weights**: none of the mechanistic story (early filtering of irrelevant columns) can be
   checked with lenses or weight spectra on KumoRFM-2 itself.

Why this matters for the thesis: this paper is the optimistic mirror image of the pilot. It claims a
model class that generalises from context instead of recalling, and that fine-tuning moves knowledge
into weights. Both claims are exactly the memorize-vs-generalize axis, and both are untested there.

## Ideas

### 1. SALT lookup audit: is the fine-tuning gain an entity -> value table? (score 9)
- Hypothesis: the 0.83 -> 0.89 MRR gain from "two-minute" fine-tuning is mostly memorised
  customer/sales-org -> field-value mappings, i.e. recall, not better generalisation.
- Design. Data: public SALT (8 tasks). Models: none needed for the core test (CPU). Build
  (a) a most-frequent-value-per-entity lookup from the training period, (b) lookup with back-off to
  parent keys, (c) XGBoost with and without entity-ID features. Split test rows into seen vs unseen
  entities and by entity training frequency. Optional: TabICL/TabPFN-v2 in-context vs fine-tuned on
  the same split (1-2 GPU-hours).
- Measurement: MRR per task, per seen/unseen bucket; share of the paper's ICL -> tuned delta that the
  lookup reproduces.
- Controls: temporal split identical to the benchmark; random-entity-relabel control to confirm the
  lookup is not exploiting leakage through IDs.
- Outcomes: lookup >= tuned numbers on Payment Terms / Sales Group means fine-tuning = memorisation
  and the paper's "richer parametric knowledge" is a lookup table. Lookup far below tuned on unseen
  entities with tuned still strong means real generalisation.
- Falsifiable prediction: lookup with back-off reaches MRR >= 0.80 on Payment Terms and >= 0.65 on
  Sales Group, and >= 70 percent of test rows belong to seen entities.
- Cost: under $5 (CPU); $20 with the optional fine-tuned open model.

### 2. Lagged-target conflict: persistence vs in-context function learning (score 8)
- Hypothesis: for autocorrelated relational targets, an ICL model's prediction is dominated by the
  entity's own lagged label (a copy/recall route), and the "beats supervised" margin shrinks to
  about zero once history and recency are matched.
- Design. Data: RelBenchV1 churn/LTV tasks, SALT. Models: open in-context tabular models
  (TabICL, TabPFN-v2; check licences for v2/2.5) on flattened subgraphs with explicit lagged-target
  columns; KumoRFM-2 through the SDK only if access is free. Manipulations: (i) drop lagged targets,
  (ii) counterfactual lagged targets that contradict the cross-entity pattern (matched-confidence
  pairs, as in the CounterFact harness), (iii) context = oldest vs most recent snapshot, (iv) train-only
  vs train+val context.
- Measurement: copy rate (prediction follows the edited lag), AUROC by bucket (entities with zero
  history vs long history), margin over a last-label persistence baseline and over a supervised model
  retrained on train+val.
- Controls: shuffle lagged targets across entities (keeps marginals, breaks identity).
- Outcomes: high copy rate plus zero-history AUROC at tabular-FM level means "ICL" here is mostly
  recall of entity history. Low copy rate with intact zero-history AUROC supports true function
  learning.
- Falsifiable prediction: copy rate > 60 percent on churn tasks; zero-history entities lose more
  than half of the margin over supervised baselines; recency-matched supervised baseline closes
  >= 50 percent of the gap.
- Cost: about $10-20.

### 3. Robust or just deaf? Discriminating context use from context neglect (score 8)
- Hypothesis: "robust to noisy columns" partly measures neglect of unfamiliar context. A robust
  model should ignore noise AND exploit a novel informative column AND be hurt by a misleading one.
  Post-training quantization should break this discrimination (pilot: 3-bit PTQ leaks indiscriminately).
- Design. Models: TabICL / TabPFN-v2 at fp, 8-bit, 4-bit, 3-bit PTQ; Spectra TriLM / FloatLM /
  QuantLM on the same tasks serialised as text. Data: 10-20 RelBench/OpenML-style tasks plus SCM
  synthetic tasks with known ground truth. Inject three column types at matched marginal statistics:
  (a) pure noise, (b) novel label-determining column present in context and query, (c) column that
  predicts the label in context but is anti-correlated at the query.
- Measurement: discrimination index D = gain(b) - |drift(a)|; susceptibility S = loss(c).
  Per-layer readout (logit-lens analogue through the decoder head) of when (b) enters the prediction.
- Controls: column-name randomisation; matched-confidence pairs; number of injected columns swept.
- Outcomes: high D means genuine selective context use. Low drift(a) with low gain(b) means the
  paper's robustness figure cannot distinguish robustness from neglect. PTQ raising drift(a) and S
  without raising gain(b) replicates the pilot in a domain with ground-truth informativeness.
- Falsifiable prediction: 3-bit PTQ at least doubles drift(a) while gain(b) changes by < 10 percent;
  ternary-trained models show the same D as fp at matched size.
- Cost: about $15-25.

### 4. Synthetic + real pre-training: where does in-context learning flip to in-weights recall? (score 8)
- Hypothesis: mixing recurring "real" tables into a synthetic-prior curriculum installs in-weights
  recall that overrides context on those tables; the flip is a sharp function of repetition and task
  diversity; ternary QAT moves the boundary toward ICL (less capacity to memorise) without improving
  conflict behaviour.
- Design. Reuse the from-scratch trainer (fp vs ternary QAT), replacing biographies with small
  in-context regression/classification tasks drawn from an SCM prior, plus K fixed "real" tables
  repeated r times. Sweep K in {8, 64, 512}, r in {1, 10, 100, 1000}, model width 2 sizes.
  Test: on the recurring tables give contexts with flipped / re-mapped labels.
- Measurement: context-following rate on recurring vs fresh tables; checkpoint-wise HT-SR alpha per
  layer; J-lens/logit-lens trajectory of context-label vs memorised-label support.
- Controls: same token budget; recurring tables with shuffled labels at train time (pure memorisation
  target); fresh-table ICL accuracy must stay matched across arms.
- Outcomes: a sharp boundary means the paper's "no leakage because datasets differ" guarantee is
  insufficient (same-domain repetition is what matters). If ternary shifts the boundary but
  conflict-following at matched recall is equal, the pilot result generalises beyond text.
- Falsifiable prediction: context-following on recurring tables falls below 50 percent once
  r * (1/K-normalised exposure) exceeds a threshold, alpha drops by >= 0.2 in the layers where the
  memorised label first appears, and ternary needs >= 3x more repetitions for the same flip.
- Cost: about $40-60 (one night, many tiny runs).

### 5. rel-f1 conflict set: test the paper's "LLMs win only by memorisation" claim (score 7)
- Hypothesis: LLM competitiveness on f1 is parametric recall of F1 history, and it survives even
  when the context says otherwise; recall strength tracks entity popularity and model size, and
  ternary models recall less but follow counterfactual context no better.
- Design. Data: RelBench f1 serialised to text in three versions: original, anonymised (driver /
  constructor names -> random IDs, years shifted), counterfactual (results swapped between drivers
  inside the context). Models: Spectra TriLM / FloatLM / QuantLM 99M-3.9B, Pythia final and
  checkpoints. Measure accuracy gap original - anonymised (memorisation share) and, in the
  counterfactual arm, context-following rate with the existing matched-confidence paired test.
- Measurement: dual-track readout (logit lens and J-lens) of context-answer vs memory-answer support
  by layer; popularity-binned curves.
- Controls: neighbour-leakage control already in the harness; a non-famous sports table of the same
  schema as a no-memory baseline.
- Outcomes: gap near zero at these scales means the paper's memorisation explanation does not apply
  to small LMs, and the f1 anomaly needs another explanation. Large gap plus low counterfactual
  following gives a new real-world, temporally structured conflict benchmark for the thesis.
- Falsifiable prediction: gap grows monotonically with size and driver popularity; middle-layer
  context support rises and is reversed in the last 40 percent of layers for popular drivers only.
- Cost: about $20-30 (inference).

### 6. Does fine-tuning actually "reduce reliance on ICL"? Measure it along the trajectory (score 7)
- Hypothesis: context reliance decays within the first few hundred fine-tuning steps, before
  accuracy saturates, and the decay is visible as heavier tails (lower alpha) in late layers.
- Design. Models: an open in-context tabular model (TabICL or TabPFN-v2) fine-tuned on 4 SALT /
  RelBench tasks, checkpoints every 25 steps; parallel text arm with Pythia or FloatLM / TriLM
  fine-tuned on serialised rows. At each checkpoint: accuracy with correct context, with
  label-shuffled context, with empty context, and under label conflict.
- Measurement: context reliance = acc(correct) - acc(shuffled); conflict-following rate; HT-SR alpha
  per layer; seen vs unseen entity accuracy.
- Controls: fine-tune on a task with fresh entities at test (no lookup possible); learning-rate sweep.
- Outcomes: reliance collapsing while unseen-entity accuracy stalls means fine-tuning trades
  generalisation for recall, the thesis claim in a non-language model. Reliance preserved falsifies
  the paper's own statement and the thesis prediction.
- Falsifiable prediction: reliance drops by >= 50 percent within 10 percent of the steps needed to
  saturate accuracy; alpha change in the last third of layers correlates (r > 0.6) with the drop.
- Cost: about $25-40.

### 7. Binding vs marginals: the paper's adversarial task as a compute-vs-shortcut probe (score 7)
- Hypothesis: the Fig. 4 task (y = 1 iff features A and B co-occur in at least one related child
  row; column-wise marginals give AUROC 0.5) separates models that compute a binding from models that
  recall marginal statistics. Models take the marginal shortcut whenever it works on a fraction q of
  training tasks, and ternary QAT / looped weight sharing change the critical q.
- Design. From-scratch small transformers (fp, ternary QAT, looped with shared layers) trained on
  serialised parent/child tables where marginals are predictive in a fraction q of tasks
  (q in {0, 0.25, 0.5, 0.75, 0.9}). Evaluate only on marginal-uninformative tasks, with more child
  rows than seen in training (length extrapolation). Inference-only arm: Spectra models few-shot.
- Measurement: AUROC on the adversarial split, extrapolation curve, alpha per layer over training,
  attention-pattern check for row-level alignment.
- Controls: same task with the row alignment destroyed (should be unsolvable); parameter-matched arms.
- Outcomes: a critical q beyond which no arm learns the binding is a clean, exact-ground-truth
  instance of "recall where they could generalise". Looped models surviving higher q would support
  the looped-transformer variant of the thesis.
- Falsifiable prediction: fp models fail (AUROC < 0.6) for q >= 0.75; looped models hold AUROC > 0.9
  up to q = 0.75; ternary matches fp in critical q but extrapolates worse in child-row count.
- Cost: about $20-30.

### 8. Is the late-layer "reversal" installed by real-data pre-training? Dual-track lens on tabular ICL models (score 6)
- Hypothesis: the knows-vs-says late reversal (context support built mid-stack, overwritten late)
  is absent in models pre-trained only on synthetic priors and appears after continued pre-training on
  repeated real tables; so the reversal is a signature of memorised priors, not of the architecture.
- Design. Models: an open synthetic-prior tabular ICL model, the same model after continued
  pre-training on a fixed set of real tables (Real-TabPFN-style recipe, cited by the paper), small
  runs only. Apply the decoder head to every layer's query state (logit-lens analogue) and fit the
  existing Jacobian-lens fitter on the same states. Stimuli: label-conflict contexts on the
  continued-pre-training tables vs fresh tables.
- Measurement: per-layer context-label vs prior-label support; layer of reversal; alpha per layer
  before/after continued pre-training.
- Controls: continued pre-training on fresh non-repeating tables with the same step count.
- Outcomes: reversal only after repeated-table training gives a causal account for Jin et al.'s
  pattern and predicts where KumoRFM-2's real-data stage would override context. Reversal in the
  synthetic-only model too means it is architectural and the thesis must look elsewhere.
- Falsifiable prediction: synthetic-only model shows monotone context support (no reversal);
  after >= 100 repetitions per table the last 30-40 percent of layers reverse it on those tables only.
- Cost: about $40-60.

## Links to thesis tools (summary)
- Knowledge conflicts: ideas 2, 3, 4, 5, 8 port the matched-confidence paired test to tables
  (edited lagged targets, misleading columns, flipped labels, swapped F1 results).
- J-lens / dual-track: ideas 3, 5, 8 (layer at which context enters, and whether it is reversed).
- HT-SR alpha: ideas 4, 6, 8 as a checkpoint-wise marker of the switch to in-weights recall.
- Ternary / quantized: ideas 3 (PTQ leakage), 4 and 7 (QAT moves the memorisation boundary?), 5 (TriLM vs FloatLM).
- Caveat: KumoRFM-2 itself is SDK-only; every mechanistic test above uses open proxies, so results
  bound what the paper could be showing rather than directly refuting it.
