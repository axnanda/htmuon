# Lens: data statistics (frequency, duplication, burstiness, long tail, in-context vs in-weights)

Key: `lens-data-statistics`. Written 2026-12-10. Budget frame: about $100 of GPU per round.

## Source check (read this first)

Requested source: https://arxiv.org/abs/2604.12596. Fetched (abstract and full HTML). It is
**KumoRFM-2: Scaling Foundation Models for Relational Learning** (Hudovernik, Lopez, Kocijan,
Nitta, Lenssen, Leskovec; 14 Apr 2026). It is not a paper about language-model memorization.

What it says: a pre-trained foundation model for relational (multi-table) data that predicts by
in-context learning (labelled examples given at prediction time) and can also be fine-tuned. It is
pre-trained on synthetic plus real data along four axes (row, column, foreign key, cross-sample).
Compared with its predecessor it "injects task information as early as possible", which the authors
say gives sharper selection of task-relevant columns and robustness to noisy data. It reports wins of
up to 8% on 41 benchmarks, robustness under cold start (entities with little or no history), link
and feature scarcity, and noisy or uninformative columns, and scaling to billion-row databases.

How I used it: only two analogies, both labelled below. (1) Cold start is the zero-frequency end of
a fact-frequency ladder, so fictitious entities are the anchor in ideas 1-3. (2) Early task
injection motivates idea 8. Everything else comes from the thesis context and existing assets.

Other IDs in the task, fetched for abstracts only:
- 2612.06321, "Linear? Representation? Hypothesis?" (Heinzerling and Inui): relevant caution for the
  lens tools. Decoding is broadly supported; transfer across prompts and intervention from probe
  predictions are not. So lens results below are always paired with a behavioural measure.
- 2612.04288 (PENNe, a machine-learned interatomic potential), 2610.12871 (ROSETTA, cross-sensor
  alignment), 2611.11460 (unpaired representation alignment): unrelated to this lens, not used.
- The LessWrong post was blocked by the network policy and was not read.
- None of these IDs is the Gurnee et al. or Jin et al. paper named in the thesis brief. I did not
  describe those papers beyond what the brief itself states.

Facts taken from `experiments/PLAN.md`: Spectra families share the same 300B-token SlimPajama subset
and tokenizer; TriLM and FloatLM have intermediate checkpoints; TriLM has schedule events near 150B
and 200B tokens that must be bracketed in any checkpoint analysis.

Not verified in this session (check before running): that the infini-gram count API is reachable
from the GPU box, and the exact epoch counts of the Pythia deduplicated twins.

---

## Idea 1. What replaces memory in ternary models: the marginal prior, not the context (score 9)

**Hypothesis.** A non-context answer has three possible in-weights sources: the fact-specific
memorized object, the relation-marginal mode (the most frequent object for that relation, such as
"English" or "London"), or noise. Ternary training removes the first and inflates the second. That
would explain the pilot: far less verbatim memory, yet no gain in context use.

**Design.**
- Models: Spectra TriLM, FloatLM, QuantLM (3/4/8-bit), 99M to 3.9B.
- Data: the existing CounterFact and NQ-Swap conflict sets, reusing saved logits where possible.
- Marginal estimate: for each relation, average the next-token distribution over 20 fictitious
  subjects (the cold-start anchor); cross-check against object counts in a SlimPajama sample.
- Measurement: classify every non-context answer as true object, relation-marginal top-3, or other.
- Manipulation: swap the context object between the top and bottom marginal-frequency quintile for
  the same relation, to test whether "context use" is partly prior-compatible copying.
- Controls: matched-confidence pairs; drop items where the true object is the marginal mode.

**Outcomes.** Shift to the marginal mode means recall-versus-context is a three-way competition and
low capacity falls back on frequency statistics. Shift to "other" means ternary has a weak readout.
A context-object frequency effect in every family means conflict benchmarks overstate reading.

**Prediction.** At 99M-560M the marginal-mode share of non-context answers is at least 1.5x higher
in TriLM than FloatLM, the true-object share at most 0.6x, and context-following is 10 or more
points higher when the context object is top-quintile.

**Cost.** Under $5.

## Idea 2. Exchange rate: in-context mentions per decade of training frequency (score 9)

**Hypothesis.** Models add in-weights evidence (log training frequency) and in-context evidence (log
number of mentions) in logit space: logit P(ctx) = a + b*log2(k) - c*log10(f). The ratio b/c is one
constant per model. High-frequency facts break additivity through the late-layer reversal.

**Design.**
- Models: all Spectra families; Pythia and OLMo where exact corpus counts are available.
- Frequency: five bins from fictitious (zero) to 10^4 or more subject-object co-occurrences, from
  infini-gram indexes (Pile, RedPajama, Dolma) or a local SlimPajama sample plus page views.
- Manipulation: the counterfactual statement appears k = 1, 2, 4, 8 times, verbatim or paraphrased,
  with length-matched filler.
- Measurement: P(context object), P(memory object), neighbour leakage per cell; fit the logistic per
  model and per layer (logit lens and Jacobian lens) to see where b and c live.
- Controls: repeat an irrelevant fact k times to get a leakage slope b_leak; matched confidence.

**Outcomes.** Additive with a stable ratio means near-Bayesian evidence pooling, and each variant
(ternary, quantized, looped, merged) becomes a point on one (b, c) plane. A negative interaction
means hard override. b_leak close to b means context use is indiscriminate copying.

**Prediction.** The interaction is negative only for f above 10^3; b/c drops at least 2x from 99M to
3.9B; 3-bit QuantLM has b_leak/b of 0.5 or more versus under 0.2 for FloatLM; c is carried by the
last 40% of layers while b is readable mid-stack.

**Cost.** About $15.

## Idea 3. Per-fact transience: is context use lost the moment a fact is memorized? (score 8.5)

**Hypothesis.** In-weights learning displaces in-context use fact by fact. Context-following for a
fact drops at that fact's own memorization time t50, and t50 is ordered by training frequency.

**Design.**
- Models: Pythia 160M/410M/1B at 40 log-spaced checkpoints of the 154; Spectra TriLM and FloatLM
  checkpoints as replication, bracketing the TriLM schedule events.
- Data: 2k CounterFact facts across frequency bins plus 500 fictitious-entity controls.
- Measurement per checkpoint: closed-book P(true), conflict P(context), per-layer lens gap.
- Analysis: event study. Align each fact's curves to its own t50 and average.
- Controls: fictitious entities (no t50) give the pure in-context skill curve; never-memorized facts;
  random re-alignment placebo.

**Outcomes.** An aligned drop means memorization causes loss of context use per fact. A global
decline with no alignment means a late-training shift unrelated to individual facts. No decline
means the two are independent and conflicts are decided elsewhere.

**Prediction.** Aligned context-following falls 15 or more points within one checkpoint-decade after
t50 while fictitious-entity context-following is flat or rising; t50 against log frequency has
Spearman of -0.5 or lower.

**Cost.** About $30.

## Idea 4. Pythia dedup twins: duplication builds string memory, not fact recall (score 8)

**Hypothesis.** Duplicate documents drive verbatim memorization. Fact recall and context override
depend on paraphrased repetition across distinct documents, which deduplication leaves intact. The
two memory types dissociate, as they did under ternarization in the pilot.

**Design.**
- Models: Pythia 70M-2.8B and their `-deduped` twins, final plus 12 checkpoints.
- Measurement: existing harness. Verbatim recall on Pile sequences stratified by duplicate count,
  conflicts at matched confidence, HT-SR alpha.
- Control: the deduplicated twins see more passes over less data, so singleton sequences serve as
  the control for exposure count.

**Outcomes.** Verbatim gap without a conflict gap means "memorization" must be split into string
memory and fact memory with different data causes. Both gaps means duplication is a common cause.
No verbatim gap means within-document repetition or epochs dominate.

**Prediction.** Extraction of high-duplicate sequences drops 30% or more (relative) in the
deduplicated twins; context-following differs by under 3 points; alpha differs by under 0.1.

**Cost.** $15-20.

## Idea 5. Chan et al. in the biography trainer: frequency x burstiness x paraphrase (score 8)

**Hypothesis.** Within-document restatement trains a copy circuit. Paraphrased repetition across
documents trains fact memory. Exact duplication trains string memory. Ternary training only shifts
the frequency threshold for in-weights storage and leaves the burstiness effect unchanged.

**Design.**
- Models: the existing synthetic-biography trainer, fp versus ternary QAT at equal size.
- Data: 20k entities with exposure counts 1 to 128.
- Factors (2x2x2): bursty (fact restated 2-3 times in a document) versus spread; eight paraphrase
  templates versus exact strings; Zipf versus uniform exposure.
- Tests: verbatim completion, paraphrase cloze, conflict override with a counterfactual biography in
  context, held-out-template generalization.
- Controls: equal total tokens and equal mention counts across cells; 3 seeds.

**Outcomes.** Maps each data statistic to one memory type and shows whether ternary changes
thresholds (capacity) or mechanisms. An fp-by-ternary interaction on burstiness would mean the
weight format itself changes how context circuits form.

**Prediction.** Bursty corpora raise context-following by 20 or more points in both precisions with
no precision interaction; ternary needs at least 2x the exposures for 50% paraphrase-cloze recall;
exact-duplicate corpora give high verbatim and low cloze.

**Cost.** $40-60.

## Idea 6. A bits law for verbatim memory: does k50 collapse on parameters x bits? (score 7.5)

**Hypothesis.** The duplicate count needed for 50% verbatim extraction (k50) depends only on the
weight bits present during training. Ternary's low memorization is then capacity accounting, and
post-training quantization leaves the threshold untouched until the model breaks.

**Design.**
- Models: Spectra, nine sizes, TriLM (1.58-bit), FloatLM (16-bit), QuantLM (3/4/6/8-bit).
- Data: SlimPajama 50-token sequences in five duplicate-count strata (1, 2-10, 10-100, 100-1k,
  above 1k), 500 each; counts by hashing windows on a local sample or by infini-gram.
- Measurement: greedy 50-token extraction; logistic fit in log count; k50 against parameters and
  against parameters x bits.
- Controls: QuantLM separates training-time bits from storage-time bits; post-cutoff text as floor.

**Outcomes.** Collapse on bits means a capacity law. No collapse means ternary training changes the
inductive bias. QuantLM tracking FloatLM means memory is fixed at training time.

**Prediction.** TriLM k50 matches a FloatLM with about one tenth the parameters within 0.3 log10
units; QuantLM k50 stays within 0.2 log10 of FloatLM down to 4 bits.

**Cost.** About $20.

## Idea 7. Does the data's tail write the weights' tail? Zipf exponent versus alpha (score 7)

**Hypothesis.** HT-SR alpha is partly a readout of training-data skew: a steeper entity-frequency
Zipf law gives heavier-tailed weight spectra. The ternary alpha gap (3.7 versus 4.0 in the pilot)
arises because ternary fits only the head of the distribution.

**Design.**
- Models: biography trainer, fp versus ternary, 3 seeds; optional AdamW versus HTMuon arm.
- Manipulation: Zipf exponent 0, 0.5, 1, 1.5, 2 at fixed total tokens.
- Measurement: per-layer alpha, recall per frequency bin, context-following.

**Outcomes.** Monotone alpha means cross-model alpha comparisons must control for data. Flat alpha
means it is an architecture and optimizer property. If the optimizer arm changes tail-fact recall at
a fixed exponent, the optimizer shifts the head-versus-tail allocation.

**Prediction.** Alpha falls monotonically with the exponent (Spearman -0.8 or lower over the five
levels); the ternary-fp alpha gap on uniform data is under half the gap at exponent 1.

**Cost.** About $40.

## Idea 8. Early task injection: question-first prompts versus indiscriminate leakage (score 6.5)

**Hypothesis.** Borrowed from KumoRFM-2's claim about early task information. In a causal model,
context read before the question is encoded task-blind, so leakage of irrelevant context is an
encoding failure, not a readout failure. Stating the question first should cut leakage most where
leakage is worst, in post-training-quantized models.

**Design.**
- Models: Spectra families.
- Manipulation: prompt order context-question, question-context-question, question-context; 0, 2 or
  8 same-relation distractor sentences about other subjects (the "noisy columns").
- Measurement: context-following, neighbour leakage, first layer at which the context object is
  lens-decodable, size of the late reversal.
- Controls: a repeated neutral sentence instead of the question to match length; frequency bins.

**Outcomes.** Leakage falls with question-first: task-blind encoding is the cause and quantization
damages selection. No change: the failure is at the final-position readout.

**Prediction.** Question-first cuts neighbour leakage by 30% or more (relative) in 3-bit QuantLM and
moves first decodability 2 or more layers earlier; FloatLM true context-following changes by under
5 points.

**Cost.** Under $5.

---

## Suggested order for one $100 night

Ideas 1, 8 and 2 first (about $25, all inference on models already cached). Then 3 and 4 on Pythia
(about $50). Ideas 5 and 7 share the biography trainer and can share runs: the Zipf-versus-uniform
factor in idea 5 is two of the five exponent levels in idea 7.
