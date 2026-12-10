# Lens: architectures — which inductive biases shift recall vs generalization

Key: `lens-architectures`. Written 2026-12-10. Budget assumption: about $100 of GPU per round.

## Sources actually fetched (and what they turned out to be)

The arXiv IDs handed to this lens do not all resolve to thesis-topic papers. What each one is:

| id | what it resolved to | fetched | used here |
|---|---|---|---|
| 2604.12596 (the request URL) | **KumoRFM-2: Scaling Foundation Models for Relational Learning** (Hudovernik, López, Kocijan, Nitta, Lenssen, Leskovec, Fey; v1, 14 Apr 2026) | abstract + full HTML | yes, by analogy (idea A7, A6) |
| 2612.06321 | **Linear? Representation? Hypothesis?** (Heinzerling, Inui) | abstract only | yes, as a methods constraint |
| 2611.11460v1 | **Identifiable alignment of unpaired representations** (NGMA; Syrota et al.) | abstract only | bonus idea only |
| 2610.12871 | **ROSETTA: Rotation Subspace Estimation for Training-free Transmodal Alignment** (Lee) | abstract only | bonus idea only |
| 2612.04288v1 | **PENNe**, a machine-learned interatomic potential | abstract only | no (off topic) |
| LessWrong post on superposition and adversarial examples | blocked by this session's network policy (HTTP 403) | **not read** | no; nothing below relies on it |

**KumoRFM-2, in its own terms.** A pre-trained foundation model for relational (multi-table) data
that supports both in-context learning and fine-tuning. It works on connected tables directly, with
no manual flattening. Pre-training spans four axes: rows and columns within a table, and foreign-key
and cross-sample dimensions across the database. A hierarchical attention scheme avoids quadratic
attention over every cell. Unlike KumoRFM-1 it "injects task information as early as possible", which
the authors credit for sharper selection of task-relevant columns and robustness to noisy features.
Context is selected in a structured way (local context from the prediction entity plus global
context). On 41 benchmarks it beats supervised and foundation baselines by up to 8%; the authors
claim this is the first few-shot foundation model to beat supervised approaches on common
benchmarks, with further gains from fine-tuning. It stays strong under cold start, feature and link
scarcity, and noisy features. LLM baselines were competitive only where data leakage was possible,
which the authors attribute to "memorization effects in large pre-trained models".

**Why it matters for this thesis (analogy, not a claim of the paper).** It is not a language-model
memorization paper. Three things carry over: (1) in-context prediction vs fine-tuning is the
context-vs-weights axis in another modality; (2) *when* the task is injected is an architectural
lever for context selectivity; (3) the leakage remark is a field example of recall passing as
prediction.

**Linear? Representation? Hypothesis?** separates seven kinds of claim. Decodability is broadly
supported; geometry, transfer, and behavioral control vary. Their number experiments find accurate
decoding with limited cross-prompt transfer and failed probe-based interventions. Consequence here:
every lens result below is paired with a causal manipulation, and a lens readout alone is never the
headline.

Facts about older work (Mamba/Pythia sharing the Pile and tokenizer, multi-seed Pythia, memory
layers, SpikeGPT checkpoints) are from memory, not fetched today. **Check each before spending GPU.**

---

## A1. The attention-free twin: Mamba vs Pythia on the same data and tokenizer (score 9)

**Hypothesis.** (a) A fixed-size recurrent state makes in-context evidence decay with distance, so a
state-space model recalls from weights where a transformer would still read. (b) The late-layer
reversal of context support (Jin et al.) is not an attention phenomenon; it appears in an
attention-free stack because it comes from the objective and data.

**Design.**
- Models: `state-spaces/mamba-{130m,370m,790m,1.4b,2.8b}-hf` vs `EleutherAI/pythia-{160m,410m,1b,1.4b,2.8b}`.
  Both families were trained on the Pile with the gpt-neox-20b tokenizer (verify; verify token budgets).
  Pair models on held-out Pile loss, not parameter count.
- Data: existing CounterFact + NQ-Swap conflicts with matched-confidence pairing.
- Manipulation: neutral filler of 0 / 32 / 128 / 512 / 1500 tokens between evidence and question.
- Measurement: context-follow rate vs gap (fit a half-life); neighbour leakage; verbatim recall of
  the 30 public-domain texts; per-layer logit lens (residual, final norm, unembed works for both);
  HT-SR alpha per matrix.
- Controls: a copy probe at every gap ("repeat the name given above") to separate *the state forgot*
  from *the state has it but arbitration prefers memory*; matched prior confidence; matched loss.

**What each outcome means.**
- Steep decay in Mamba with the copy probe failing: a capacity limit; recall is the fallback.
- Decay with the copy probe intact: an arbitration bias, the interesting case.
- No difference: arbitration is learned from data, not architecture.
- Reversal present in Mamba: not attention-specific. Absent: implemented by late attention heads.

**Falsifiable prediction.** Mamba's context-follow half-life is at most half of Pythia's at matched
loss, with equal rates (within 3 points) at gap 0; the late reversal appears in Mamba with its peak
at 50–65% depth.

**Cost.** Inference only; 10 models, about 6k prompts, 5 gaps. Under 6 GPU-hours, about $10–15.

## A2. Loop the middle, loop the end: inference-time depth recurrence (score 8.5)

**Hypothesis.** If middle layers add context support and the last ~40% remove it, then re-applying a
middle block raises context-following, and re-applying a late block raises parametric recall. No
training needed.

**Design.**
- Models: FloatLM / TriLM 99M–1.1B (existing harness), Pythia-410m / 1.4b.
- Manipulation: run block [i, i+w) for w in {2, 4} a total of k in {1, 2, 3} times; slide i over
  depth to get a "loop map". Also the inverse: skip the block.
- Measurement: change in context-follow (matched-confidence pairs), verbatim top-1, held-out
  perplexity, neighbour leakage; logit / Jacobian lens after the loop.
- Controls: compare loops at equal perplexity damage; equal-norm random residual perturbation;
  skip-vs-repeat asymmetry.

**What each outcome means.**
- Sign flip between middle and late loops: causal confirmation of two stages, and a free knob.
- Every loop just hurts: layer roles are not composable operators, and the dual-track picture may be
  a readout artefact (decodability without control, as Heinzerling and Inui warn).
- TriLM tolerating loops better than FloatLM: ternary layers behave more like iterated refinement.

**Falsifiable prediction.** Some block at 35–60% depth, repeated twice, raises context-follow by at
least 5 points at no more than 10% perplexity increase; every block in the last 30% lowers it or
leaves it within 1 point; skipping a late block raises it.

**Cost.** About 40 configurations, 6 models, 2k prompts: $5–10.

## A3. A memorization sink: a key-value lookup layer in the synthetic-biography trainer (score 8)

**Hypothesis.** Models recall where they could generalize because the same dense weights must do
both. Give SGD an explicit cheap store and (i) one-shot facts move there, (ii) the dense weights
generalize better and their spectrum changes, (iii) recall becomes a single scalar dial.

**Design.**
- Trainer: `train_synth.py`. Add after one block a sparse memory: 2^16–2^18 slots, top-k product-key
  lookup (k = 8–32), output multiplied by a gate g.
- Arms: baseline; baseline plus matched extra dense parameters; plus memory; plus memory with
  ternary dense weights.
- Data: biographies with one-shot arbitrary facts, rule-derivable attributes with held-out
  combinations, and in-context conflict prompts.
- Measurement: sweep g in {0, 0.25, 0.5, 1, 2} at test; parametric-answer rate on conflicts;
  no-conflict context accuracy; held-out rule accuracy; verbatim recall; HT-SR alpha of dense
  matrices over training.
- Controls: parameter-matched dense arm; 3 seeds; in the baseline, scale the best single MLP layer
  to compare selectivity.

**What each outcome means.**
- Selective dial: recall and generalization separate once the architecture offers a store, so
  entanglement is an architectural accident.
- Non-selective: entanglement is intrinsic to the objective.
- Dense alpha rises with the sink: low alpha in ordinary models partly measures stored facts.

**Falsifiable prediction.** g = 0 removes at least 70% of one-shot recall with under 2 points lost
on context and rule accuracy; the best single-layer scaling in the baseline costs at least 3 times
more for the same recall removal; dense alpha is at least 0.2 higher than the matched dense arm.

**Cost.** 12 small runs (30M parameters or fewer), 8–10 GPU-hours, about $15.

## A4. Weight tying across depth: recall per parameter, composition per reuse (score 7.5)

**Hypothesis.** Memorization capacity scales with unique parameters. Composition scales with how
often the same lookup can be called. A looped block makes every fact retrievable at every depth, so
looped models compose memorized facts where untied models only recite them.

**Design.**
- Data: synthetic biographies with relations that support two-hop questions ("the spouse of X was
  born in ...") and held-out compositions.
- Arms at matched unique parameters: 8 untied layers; 1 wide block looped 8 times; 2 blocks looped
  4 times. One matched-compute arm (same width, one-eighth the parameters). Each in fp and ternary QAT.
- Measurement: one-hop recall (bits per unique parameter); held-out two-hop accuracy without
  chain-of-thought; conflict context-follow; test with 12 loops; logit lens per iteration (is the
  bridge entity decodable at iteration t); alpha of the shared block.
- Controls: matched parameters and matched FLOPs; 3 seeds; same token budget.

**What each outcome means.**
- Tied wins two-hop at equal recall: "saying more, meaning less" is partly an untied-depth artefact;
  facts are recallable but not reusable.
- No gain: the two-hop failure is about representation format, not layer position.
- Lower alpha in the shared block: reuse strengthens self-regularization.

**Falsifiable prediction.** Held-out two-hop accuracy is at least 15 points higher for tied than
untied at matched unique parameters, with one-hop recall within 5 points; the bridge entity is
decodable one iteration before the answer.

**Cost.** 12–16 small runs, $15–20. Prior work hinted that cross-layer sharing helps composition;
new here are the capacity accounting, conflicts, the ternary arm, and alpha.

## A5. Merging as a memorization filter (score 7)

**Hypothesis.** Generalizing circuits live in directions shared by models fine-tuned from one
initialization; memorized items live in idiosyncratic directions. Averaging keeps the first and
attenuates the second faster than linearly.

**Design.**
- Synthetic: pretrain a base on the rule corpus; fine-tune two children, each on shared facts S plus
  private facts P1 or P2 plus canary strings. Merge by linear interpolation t in [0, 1], TIES, and
  task-vector scaling.
- Real: Pythia-410m, two full fine-tunes on disjoint halves of a canary and biography set plus a
  shared set; same merges.
- Measurement: recall of S, P1, P2; canary exposure; held-out rule accuracy; context-follow on
  conflicts about private facts; alpha of merged vs parents.
- Controls: one child trained on everything for half the steps (is merging just less training?);
  shrinkage with equal norm reduction; logit ensemble as an upper bound.

**What each outcome means.**
- Faster-than-linear loss of private recall with rules retained: memorization is geometrically
  separable, and community merges should under-memorize relative to their parents.
- Linear loss: memorized and general knowledge share directions.

**Falsifiable prediction.** At t = 0.5, private-fact recall is below 25% of the parent's, shared-fact
recall is above 85%, held-out rule accuracy is within 1 point of the better parent, and context-follow
on private-fact conflicts rises by at least 10 points.

**Cost.** About $10.

## A6. When does context use give way to recall? Architecture x optimizer (score 8)

**Hypothesis.** The moment a network switches from in-context learning to in-weights recall is set
by how cheap storage is under its inductive bias. Explicit lookup switches earliest; an untied fp
transformer is in the middle; weight-tied and ternary switch late or never. Spectrum-shaping
optimizers (Muon, HTMuon) move the switch relative to AdamW.

**Design.**
- Task: the few-shot sequence classification assay with bursty, Zipfian classes (Chan et al.;
  Singh et al.), on synthetic classes.
- Models (2–12 layers, width 64–256): untied transformer, looped transformer, small Mamba-style
  SSM, transformer plus lookup layer, ternary QAT. Optimizers: AdamW, Muon, HTMuon.
- Conflict trials: context exemplars carry a label that contradicts the trained label.
- Measurement: ICL accuracy on novel classes; in-weights accuracy on trained classes; preference on
  conflict trials over training; switch time t*; alpha trajectory.
- Controls: matched parameters; 5 seeds; a burstiness sweep to confirm the assay behaves as published.

**What each outcome means.**
- Predicted ordering holds: a "price of storage" account of when models recall.
- No ordering: data statistics dominate architecture, so the thesis should spend on data.
- Alpha drops before the switch: HT-SR is a leading indicator of the turn to recall.

**Falsifiable prediction.** t*(lookup) < t*(untied fp) < t*(ternary) <= t*(tied), with at least a
2x gap between first and last; alpha of the readout and MLP matrices falls at least 10% of training
earlier than conflict preference crosses 50%.

**Cost.** About 60 runs of minutes each, $10–15.

## A7. Ask first or ask last? Early task injection, borrowed from KumoRFM-2 (score 7.5)

**Source link.** KumoRFM-2 credits early task injection for sharper selection of relevant columns
and robustness to noisy features. The language-model analogue: whether the question precedes the
context decides whether evidence is encoded with the task known.

**Hypothesis.** Indiscriminate context leakage (raised by 3-bit PTQ in the pilot) arises because the
context is encoded before the model knows the task. Question-first lowers leakage and raises
context-follow, most of all for fixed-state SSMs and low-precision models.

**Design.**
- Data: NQ-Swap + CounterFact conflicts in three orders: context then question; question then
  context; question, context, question. With 0 / 2 / 4 irrelevant distractor passages.
- Models: Pythia vs Mamba (matched); TriLM / FloatLM / QuantLM 3-bit.
- Measurement: context-follow; neighbour leakage; distractor uptake; lens depth at which the context
  answer first leads.
- Controls: matched-confidence pairs; the question-context-question order controls for recency;
  token length matched.

**What each outcome means.**
- Large gain from question-first: leakage is an encoding-time selection failure, fixable by early
  conditioning.
- No gain: arbitration is a late readout decision, as the dual-track reversal suggests.

**Falsifiable prediction.** Question-first cuts neighbour leakage by at least 30% (relative) at equal
context-follow in transformers; Mamba's gain in context-follow is at least twice Pythia's; the
leakage excess of QuantLM 3-bit over FloatLM shrinks by at least half.

**Cost.** $5–8.

## A8. Weights store, activations carry: a 2x2 on weight vs activation precision (score 6.5)

**Hypothesis.** The pilot found ternary weights cut verbatim recall without improving context use.
The complement: discretizing activations (spike-like, binary or ternary residual writes) cuts the
in-context channel and leaves storage alone. That would be a double dissociation.

**Design.**
- Trainer: `train_synth.py`, weights {fp, ternary QAT} x residual-write activations {fp, ternary
  with straight-through estimator}, optionally top-k sparse; same data and steps; learning-rate
  control as in E7.
- Measurement: bits memorized per parameter; context-follow on conflicts; in-context relay capacity
  (largest number of novel key-value pairs retrievable at 90%); held-out rule accuracy; alpha.
- Controls: matched-loss comparison; 3 seeds. Optional spot check on a public spiking LM against a
  size-matched RWKV if the checkpoint loads.

**What each outcome means.**
- Double dissociation: where the bits are squeezed decides which track suffers; spiking LMs should be
  recall-heavy.
- Both drop both: precision is a generic capacity tax.

**Falsifiable prediction.** Ternary weights: recall down at least 30%, relay capacity within 10%.
Ternary activations: relay capacity down at least 30%, recall within 10%.

**Cost.** 12 runs, about $15.

---

## Bonus (not in the returned list): transport a lens across architectures

ROSETTA's abstract claims the map between independently trained encoders is a rotation in whitened
feature space; NGMA's abstract gives conditions under which unpaired alignment is identifiable. Since
TriLM / FloatLM (and Mamba / Pythia) share tokenizers, paired activations are free. Fit a whitened
rotation on generic text, transport the Jacobian lens fitted on one model to the other, and compare
transfer fidelity on (a) generic tokens, (b) memorized continuations, (c) context-derived answers.
Prediction: fidelity is high for (c) and low for (b), meaning generalizing computation sits in a
shared subspace and memorization is idiosyncratic. Must include a steering check with the transported
direction, because decoding without control is exactly the failure Heinzerling and Inui document.
Cost: about $10.

## Suggested order for one $100 round

A2 and A7 first (inference on the existing harness, about $15 together), then A1 ($15), then A6 and
A3 ($30), leaving about $40 for A4 or repeats.
