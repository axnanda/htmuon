# Lens: capacity limits and quantization (key: lens-capacity-quantization)

Date: 2026-12-10. Scope: what to run next on Spectra, building on the 99M-560M pilot.

## Source check (fetched, not recalled)

Requested source: https://arxiv.org/abs/2604.12596 -- fetched (abstract page and full HTML).

- **2604.12596 = "KumoRFM-2: Scaling Foundation Models for Relational Learning"** (Hudovernik, Lopez,
  Kocijan, Nitta, Lenssen, Leskovec, Fey; 14 Apr 2026). It is NOT a language-model memorization or
  quantization paper. It is a pre-trained foundation model for relational (multi-table) data that
  predicts by in-context learning (labelled context examples at prediction time) and can also be
  fine-tuned. Pre-training uses synthetic plus real data across four axes (row, column, foreign key,
  cross-sample). Main architectural change vs KumoRFM-1: task information is injected "as early as
  possible", which the authors say sharpens selection of task-relevant columns and improves
  robustness to noisy data. Claims: 41 benchmarks, up to 8% over supervised and foundation
  baselines, first few-shot foundation model to beat supervised approaches on common benchmarks,
  further gains from fine-tuning, billion-scale databases. Robustness section (4.4): context size,
  subgraph size, feature scarcity, link scarcity / cold start, number of noisy columns (Fig. 7).
- What transfers to this thesis (my reading, not the paper's claim): (a) a model built to answer
  from context rather than from weights; (b) "early task injection" = knowing the question before
  reading the context; (c) cold start = no stored knowledge of the entity; (d) a noisy-column dose
  response = a distractor dose response. Ideas 3 uses these.
- Other IDs in the task, abstracts fetched: 2612.04288v1 = "PENNe: Enabling Quantum-Mechanical
  Accuracy at Biomolecular Scale" (ML interatomic potential; not relevant). 2612.06321 = "Linear?
  Representation? Hypothesis?" (Heinzerling and Inui): seven categories of LRH claims; evidence
  supports linear decodability, mixed for geometry, transfer and behavioural control; number
  probes decode well but transfer poorly across prompts and probe-based interventions fail.
  2610.12871 = "ROSETTA" (training-free alignment of independently trained encoders as a rotation in
  whitened feature space). 2611.11460v1 = "Identifiable alignment of unpaired representations"
  (NGMA, pullback metric, Gromov-Wasserstein). The last three motivate idea 8.
- NOT fetched: the LessWrong post (host blocked by this session's network policy). Not described.
- Facts below marked (memory) come from training knowledge, not from a fetch: Spectra sizes
  (99M, 190M, 390M, 560M, 830M, 1.1B, 1.5B, 2.4B, 3.9B) and Morris et al. 2025 ("How much do
  language models memorize?", about 3.6 bits/parameter for GPT-style float models). Verify before citing.

## Pilot findings these ideas build on

P1 ternary (TriLM) memorizes far less verbatim; P2 but does not use context better (matched
confidence); P3 3-bit PTQ raises indiscriminate context leakage; P4 trained-ternary weights are
heavier-tailed (alpha 3.7 vs 4.0); P5 FloatLM ternarized after training collapses.

Bit arithmetic to keep in view: ternary = log2(3) = 1.58 bits/param maximum. TriLM-3.9B is about
6.2 Gbit, the same as FloatLM-390M at 16 bits and close to QuantLM-4bit at 1.5B (6.0 Gbit). If
float models store about 3.6 bits/param (memory), ternary must store at least 2.3x less per parameter.

---

## Idea 1 (score 9). Per-ability capacity exchange rates on the full Spectra ladder

**Hypothesis.** P1+P2 are one fact: storage scales with bits, context computation scales with
parameters (depth x width). TriLM-N behaves like a smaller FloatLM for verbatim and tail-fact
recall and like a same-size FloatLM for context use.

**Design.** Models: all 9 sizes x {TriLM, FloatLM, QuantLM 3/4/6/8-bit} = 54. Data: existing
harness (verbatim recall, CounterFact, NQ-Swap, neighbour-leakage control) plus held-out
perplexity. Measurement: for each metric, interpolate the FloatLM curve over log(params) and read
off the "FloatLM-equivalent size" of each TriLM/QuantLM; also fit
metric = a log(params) + b log(bits/param) separately for QAT and PTQ. Controls: stratify verbatim
items by estimated duplication, facts by popularity (head/tail); bootstrap over items; report the
offset in size steps with CIs.

**Outcomes.** Different offsets per ability = a dissociation between storage and computation (the
thesis claim in one figure). Equal offsets everywhere = ternary is simply a smaller model; no
special story. Context-use offset below zero = capacity limits actively hurt context use.

**Prediction.** Offset order: verbatim > tail facts > head facts > perplexity > context use
(about 0). TriLM verbatim curve is parallel to FloatLM's, shifted by at least 2 size steps.
Falsified if the context-use offset exceeds one size step or the curves diverge with scale.

**Cost.** Inference only; about 10 A100-hours, $25-35. This is the first thing to run.

## Idea 2 (score 9). Depth-band PTQ chimeras: is 3-bit leakage a broken late veto?

**Hypothesis.** P3 arises because the late stage that reverses context support (Jin et al., last
~40% of layers) depends on fine weight precision, while mid-layer context integration is robust.
Leakage is a failed veto, not stronger copying.

**Design.** Models: FloatLM and QuantLM-3bit at 390M, 830M, 1.1B (identical architecture, so
blocks can be swapped). Manipulation: chimeras with 3-bit blocks only in the early / middle / late
third, only in the last 40%, only attention, only MLP. Control: GPTQ calibrates each layer on
already-quantized inputs, so repeat with per-band round-to-nearest quantization of FloatLM, and a
random-noise control of equal weight-error norm. Measurement: neighbour-prompt leakage, conflict
flip rate, and logit-lens / Jacobian-lens context-support per layer.

**Outcomes.** Late-band effect = the "says" track is the precision-hungry part; quantization
unmasks what the model "knows" from context. Middle-band effect = quantization changes what is
integrated, a different mechanism. Diffuse effect = generic noise, no localization.

**Prediction.** Last-40%-only reproduces at least 70% of the leakage increase with an unchanged
mid-layer lens rise; first-60%-only reproduces under 30%. Falsified if leakage tracks the
early/middle bands or mid-layer context support itself grows.

**Cost.** Inference plus on-the-fly quantization; about 4 A100-hours, $10.

## Idea 3 (score 8). Cold-start decomposition: reading skill minus memory interference

**Hypothesis.** P2 is a cancellation: ternary has weaker memory interference (should raise context
use) and poorer context reading/binding (lowers it). Novel-entity items remove memory and isolate
reading. Borrowed from KumoRFM-2's robustness axes: cold start, noisy columns, early task injection.

**Design.** Models: TriLM, FloatLM, QuantLM-3/4 at 390M, 1.1B, 3.9B. Data: (i) known-entity
conflicts (existing); (ii) invented entities with invented attributes, same templates;
(iii) 0, 1, 2, 4, 8 distractor sentences; (iv) question-first vs context-first order. Measurement:
flip rate, distractor-entity leakage, slope against distractor count; interference term =
reading(novel) - flip(known). Controls: tokenization length of invented names matched; matched
confidence as in the pilot.

**Outcomes.** TriLM worse on novel entities but equal on conflicts = cancellation confirmed, and
ternary has a smaller interference term. Equal on both = the context policy is format-invariant
(stronger and simpler claim). Order effect larger for low-bit models = late selection is the
precision-sensitive step.

**Prediction.** TriLM trails FloatLM on novel-entity reading by at least 5 points while tying on
conflicts; QuantLM-3bit leakage slope is at least 1.5x FloatLM's context-first and shrinks
question-first. Falsified if TriLM equals FloatLM on novel entities.

**Cost.** Inference only; about 3 A100-hours, $8.

## Idea 4 (score 8). Memorize-to-generalize crossover versus measured bits, five compression types

**Hypothesis.** Generalization starts when the data exceed storage capacity in bits. Any capacity
constraint (ternary QAT, 2-bit QAT, low rank, pruning, narrow float) moves the crossover by the
same law: N* proportional to measured capacity.

**Design.** Existing synthetic-biography trainer. Each biography has random attributes
(memorizable only) and rule-derived attributes (computable from other fields). Step 1: measure
capacity in bits for each model type on purely random data (total bits memorized at plateau).
Step 2: sweep biography count N (6 values spanning under- to over-capacity) and find N* where
held-out rule accuracy passes 50%. Models 1-20M params, 3 seeds. Controls: equal optimizer steps;
weight-noise-injected float model (same error norm as ternarization, no capacity limit).

**Outcomes.** One collapsed line = "why recall where they could generalize" has a capacity answer
and ternary is just an efficient way to move along it. Ternary crossing over earlier than its
capacity predicts = QAT adds an inductive bias beyond storage. Noise-injected float behaving like
ternary = it is regularization, not capacity.

**Prediction.** N* vs measured capacity collapses onto one line (R^2 at least 0.9) and ternary
capacity is at most 1.58 bits/param. Falsified by a type-specific offset above 2x.

**Cost.** About 10 A100-hours, $25.

## Idea 5 (score 7). Is heavy-tailed alpha a cause or a symptom of low memorization?

**Hypothesis.** P4 is a symptom of capacity pressure. Forcing float weights to alpha about 3.7
will not reduce verbatim memorization.

**Design.** (a) Biography trainer, 2x2: {float, ternary QAT} x {AdamW, HTMuon or an alpha-targeted
spectral regularizer}; first verify the knob actually moves alpha, then compare memorization at
matched alpha. (b) Spectra checkpoints (weights only, CPU): per-layer alpha and ternary symbol
entropy (used bits/param, at most 1.58) against verbatim recall and context use, bracketing
TriLM's peak-LR drop (about 150B tokens) and weight-decay removal (about 200B). Controls: alpha on
latent vs ternarized weights if latent weights are stored; fit-range sensitivity of alpha.

**Outcomes.** Symptom = HT-SR is a diagnostic of capacity pressure (useful gauge, not a lever).
Cause = an optimizer-level route to less memorization without quantization, which is a direct
HTMuon result.

**Prediction.** Alpha-matched float keeps at least 90% of its memorization; the ternary deficit
persists across optimizers; late MLP layers show the highest ternary entropy and lowest alpha.
Falsified if alpha-matched float closes more than 50% of the gap.

**Cost.** About $15.

## Idea 6 (score 8). Heal the collapsed post-hoc ternary model: what returns first?

**Hypothesis.** Skills are low-dimensional and re-learnable in few steps; memorized content is
not. Healing P5's collapsed model restores context use and perplexity long before verbatim or
tail-fact recall, giving a memory-wiped, skill-preserved model.

**Design.** Ternarize FloatLM-99M and 190M, then QAT fine-tune for 1, 3, 10, 30, 50M tokens on
text disjoint from every probe. Evaluate each checkpoint: perplexity, novel-entity reading,
conflict flips, verbatim recall, facts by frequency. Controls: TriLM of the same size; FloatLM
fine-tuned on the same tokens without ternarization (isolates forgetting from fine-tuning).

**Outcomes.** Skill-first recovery = direct causal evidence that recall and context use are
separable resources. If the memory-wiped model still declines to follow context on formerly known
facts, context reluctance is a policy, not memory competition, which explains P2.

**Prediction.** Context reading recovers to at least 90% of FloatLM while verbatim recall stays
under 20%; facts return in frequency order. Falsified if recall and reading recover together.

**Cost.** About 6 A100-hours, $15.

## Idea 7 (score 8). PTQ forgetting order: which knowledge lives in the low-order bits?

**Hypothesis.** Verbatim sequences live in fine low-magnitude weight detail; generalizable
structure lives in dominant spectral directions. Quantization noise erases memorization first, and
low-rank truncation at equal perplexity damage erases it faster.

**Design.** FloatLM vs QuantLM 8/6/4/3-bit at 4 sizes. Probes: verbatim recall by duplication
stratum, facts by popularity, syntax and in-context probes. Add SVD-truncated and
magnitude-pruned FloatLM variants matched on held-out perplexity. Normalize every loss by the
perplexity loss so that "everything gets worse" is not counted as selectivity.

**Outcomes.** Selective loss = PTQ is a memorization scalpel and gives a cheap unlearning-style
tool. Proportional loss = memorized and general knowledge share the same weights at this
granularity.

**Prediction.** Loss per unit perplexity ordered low-duplication verbatim > tail facts > head
facts > in-context skills; truncation removes more memorization than quantization at matched
perplexity. Falsified if losses are proportional across categories.

**Cost.** About 6 A100-hours, $15.

## Idea 8 (score 6). Same workspace, fewer bits? Cross-format transfer of the Jacobian lens

**Hypothesis.** PTQ models are noisy copies of FloatLM's verbalizable workspace; ternary QAT
models learn a different geometry. Following Heinzerling and Inui, decodability, transfer and
control are tested separately.

**Design.** Fit the Jacobian lens on FloatLM (390M, 1.1B). Map to QuantLM and TriLM with a
whitened orthogonal Procrustes rotation fitted on paired activations (same text, same tokenizer,
so no unpaired method is needed). Measure per layer: transferred vs native lens top-1 agreement,
and steering along the transferred context-support direction (change in conflict flip rate).
Controls: random rotation; an unconstrained linear map (if only that works, geometry differs).

**Outcomes.** Transfer to QuantLM but not TriLM = QAT changes representation, PTQ only perturbs
it. Transfer to both = one lens serves the whole suite, which makes every later lens experiment
cheaper.

**Prediction.** QuantLM 4-8 bit: at least 90% agreement and 80% steering efficacy; TriLM under 60%
agreement in middle layers, better in late layers. Falsified if TriLM transfers as well as QuantLM.

**Cost.** About 4 A100-hours, $10.

---

## Suggested night ($100)

Run 1 (full ladder, $30) and 2 (chimeras, $10) and 3 (cold start, $8) first: all inference, all
reuse the harness, and together they explain P1-P3. Then 6 ($15) and 7 ($15). Ideas 4 and 5 are
the from-scratch pair for a second round; 8 is optional infrastructure.
