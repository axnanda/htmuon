# Lens: reasoning vs reciting beyond facts

Key: `lens-reasoning-vs-reciting` | written 2026-12-10 | budget frame: about $100 of GPU per round

Scope: counterfactual arithmetic/bases, algorithmic and length generalization, code with altered
semantics, word problems with changed constants. Builds on E5 (`experiments/run_arith.py`, base-9 vs
base-10 addition) and its pilot limitation: Spectra models <= 560M cannot add even in base 10, so E5
is at floor for most of the grid.

## Source status (what was actually fetched)

| id | fetched | what it is | used here |
|---|---|---|---|
| arXiv:2604.12596 (the user-supplied URL) | abstract + full HTML | **KumoRFM-2: Scaling Foundation Models for Relational Learning** (Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec et al.) | by analogy only (ideas 3, 5) |
| arXiv:2612.06321 | abstract | Heinzerling & Inui, *Linear? Representation? Hypothesis?* | ideas 1, 4 |
| arXiv:2611.11460v1 | abstract | Syrota et al., *Identifiable alignment of unpaired representations* (NGMA, pullback metric + Gromov-Wasserstein) | not used (possible TriLM/FloatLM J-space alignment tool) |
| arXiv:2610.12871 | abstract | Lee, *ROSETTA*: training-free rotation alignment between encoders | not used |
| arXiv:2612.04288v1 | abstract | PENNe, a machine-learned interatomic potential | not relevant |
| LessWrong post (superposition / adversarial examples) | **not fetched** | unknown | not used, not described |

### Summary of arXiv:2604.12596 (KumoRFM-2)

Not a language-model or memorization paper. It is a pre-trained foundation model for relational
(multi-table, temporal) data that predicts by in-context learning (labelled context examples at
prediction time) and can also be fine-tuned. Points taken from the text:

* Operates on connected tables directly, without flattening; pre-trained on synthetic plus real data
  across four axes (rows, columns, foreign keys, cross-sample).
* "Injects task information as early as possible", claimed to sharpen selection of task-relevant
  columns and improve robustness to noisy data. Hierarchical attention removes noisy data early.
* Ensembling over column and class-order shuffles to reduce sensitivity to input permutations.
* Expressivity argument against flatten-then-tabular pipelines: an adversarial example where the
  label is positive iff two child features co-occur in the same row, which fixed column-wise
  aggregations cannot capture.
* 41 benchmarks (RelBenchV1/V2, SALT, 4DBInfer); up to 8% over supervised and foundation baselines;
  claims the first few-shot foundation model to beat supervised approaches on common benchmarks;
  robust to context size, link scarcity (cold start) and feature noise.
* Fine-tuning: stated to give "richer parametric knowledge" and to "reduce reliance on in-context
  learning and context selection".

Bridges to the thesis (my reading, not claims of the paper): (a) ICL vs fine-tuning is the
context-vs-parametric axis in another modality, and the paper asserts the trade-off the thesis wants
to measure; (b) early task injection is a testable hypothesis about *where* in a sequence the rule
must appear for a causal LM to compute rather than recite; (c) permutation ensembling is a cheap
control for order sensitivity in few-shot counterfactual prompts.

Heinzerling & Inui (abstract only): seven categories of linear-representation claims; on number
representations they find accurate decoding but limited transfer across prompts and unsuccessful
probe-based interventions. Used as the standard for any probe result below: report decode, transfer
and intervention separately.

---

## Idea 1. Computes then recites? Dual-track lens on counterfactual arithmetic, with late-layer bypass (score 9)

**Hypothesis.** On counterfactual tasks the correct rule-following answer is computed in the middle
of the stack and overwritten by the memorized default in the last ~40% of layers, the same
"knows without saying" profile Jin et al. report for context support in factual conflicts.

**Design.**
* Models: Spectra FloatLM / TriLM / QuantLM-3bit at 1.1B, 2.4B, 3.9B for base-9 addition (need
  base-10 exact match > 0.5); all sizes on the successor ladder of Idea 2.
* Data: E5 carry items where base-9 and base-10 sums differ; ladder items.
* Measurement: per-layer logit-lens and J-lens log-odds(rule answer - memorized competitor).
  M = max over 30-70% depth, F = final layer. Reversal = M > 0 and M - F > 0.
* Manipulation (causal): scale residual updates of the last 40% of layers by lambda in {0, 0.5, 1};
  also early-exit decoding at the layer of maximum M.
* Controls: base-10 items (bypass should not help); bypass of the same number of layers in the first
  40%; base-9 demos with an explicitly base-10 test item (bypass must not flip these).

**Outcomes.** (i) Reversal plus rescue: the model computes and then recites, so "recall where it could
generalize" is a readout policy and the thesis headline extends beyond facts. (ii) No mid-layer
support: a competence gap, unlike facts. (iii) Mid-layer support without rescue: decodable but not
usable (the Heinzerling & Inui decode/control gap), so the lens over-reads.

**Prediction.** In FloatLM >= 1.1B, among base-9 items answered with the base-10 sum, the correct
base-9 final digit outranks the base-10 digit at some layer in 40-70% depth in >= 30% of cases;
lambda = 0.5 raises base-9 exact match by >= 5 points absolute with a smaller loss on base 10. TriLM
shows smaller reversal (its failures are competence-type).

**Cost.** $10-15, about 6 A100-hours, inference only; reuses `run_arith.py` and `fit_jlens.py`.

## Idea 2. Successor ladder: a recitation test that 99M models can pass (score 8.5)

**Hypothesis.** Rule-following fails through entrenchment, not incapacity: the amount of in-context
evidence needed to override a canonical sequence grows with that sequence's corpus frequency, and it
is decoupled from verbatim-memorization strength.

**Design.**
* Tasks: canonical sequences every small model continues correctly (weekdays, months, letters,
  counting, number words, Greek letters, planets) presented under a context-defined rule: stride 2,
  stride 3, reverse, cyclic shift. Example: "Monday, Wednesday, Friday," -> rule answer "Sunday",
  recitation competitor "Saturday".
* Score: log p(rule item) - log p(canonical successor of the last item), plus mass on "other".
* Dose: number of shown items n in {2,3,4,6}; n* = smallest n at which the rule answer wins.
* No-prior control: a random order defined inside the prompt (pure in-context rule ability).
* Frequency axis: n-gram counts of each sequence in a SlimPajama / Pile sample.
* Models: all nine sizes of TriLM, FloatLM and QuantLM-3bit; TriLM/FloatLM `stepN` checkpoints;
  Pythia 70M-410M over all 154 checkpoints.

**Outcomes.** Equal n* in TriLM and FloatLM despite weaker canonical confidence in TriLM extends the
pilot null (less memorization does not buy better context use) to non-factual rules. Lower n* in
TriLM means the domain matters and the pilot null is specific to facts.

**Prediction.** n* rises monotonically with sequence frequency (Spearman >= 0.7 across sequences);
TriLM has lower canonical-successor log-probability but n* within +-0.5 items of FloatLM; for the two
most frequent sequences n* is non-monotonic over training (falls as ICL emerges, rises again late),
while for rare sequences it only falls.

**Cost.** $8-10; short prompts, about 5 A100-hours including the Pythia checkpoint sweep.

## Idea 3. Rule first or rule last: testing "early task injection" in language models (score 8)

**Hypothesis.** Transposing KumoRFM-2's design claim: in a causal LM, computation is committed when
operands are encoded, so a rule stated before the operands reduces recitation; fact conflicts are
arbitrated at readout, so they favour a rule or question placed last.

**Design.**
* Existing harness, prompt templates only. Arithmetic: the sentence "All numbers below are in base 9"
  placed (a) before the demos, (b) immediately before the test item, (c) both, (d) absent. Facts
  (NQ-Swap, CounterFact): question before passage vs passage before question.
* Confound control: filler sentence in the unused slot so that token count and rule-to-answer
  distance are matched (otherwise recency alone favours rule-last).
* Distractor arm: irrelevant demos in a different base, or an irrelevant passage (leakage control).
* Order-shuffle ensembling of demos (from the source) to separate order sensitivity from rule use.
* Models: Spectra 1.1B-3.9B (Float / Tri / Quant-3bit), Pythia-2.8b.
* Measurement: log-odds(counterfactual - memorized), `recall10_em`, leakage, and the first layer at
  which the lens prefers the rule answer.

**Outcomes.** A sign flip between task families says recitation has two loci (encoding for
computation, readout for facts), which would explain why late-layer reversal is the signature for
facts. Rule-last winning everywhere says override is always a readout process.

**Prediction.** (rule-first - rule-last) log-odds is positive for arithmetic and code and zero or
negative for fact conflicts; rule-first reduces QuantLM-3bit distractor leakage by >= 25% relative.
The same sign in both families falsifies the hypothesis.

**Cost.** $3-5, 2-3 A100-hours.

## Idea 4. Held-out bases when the table does not fit (score 8)

**Hypothesis.** Models store per-base digit tables because capacity allows it. When the bit budget
(1.58-bit weights, narrow width) cannot hold the tables, training is forced into the shared carry
algorithm, which transfers to unseen bases. The alternative is that the model simply underfits.

**Design.**
* From-scratch transformers on 3-digit addition in bases 4-32; base specified by digit tokens shared
  with operands, and in a second variant only by in-context demos. Hold out bases 7, 13, 21.
* Arms: fp AdamW, ternary QAT, fp then 3-bit PTQ, looped (one weight-tied block), wide "lookup" MLP;
  widths 64 / 128 / 256 so that table bits (sum of B^2 entries, roughly 11k facts) straddle weight bits.
* Measurement: train accuracy, held-out-base accuracy, 4-6 digit length generalization, per-layer
  HT-SR alpha. Probe for the carry bit (a + b >= base) reported three ways: decodability, transfer
  across bases, and intervention success.
* Controls: 3 seeds; matched train accuracy before comparing; a random-table task of equal size
  (pure memorization, no algorithm) to measure raw storage capacity of each arm.

**Outcomes.** Forced generalization: capacity pressure does induce algorithms beyond facts.
Underfitting in both: memorization is preferred because it is easier to find, not because it is
available, which generalizes the pilot null.

**Prediction.** At >= 99% train accuracy, held-out-base accuracy ranks looped > ternary > fp >
lookup, but only at widths where table bits exceed weight bits (no gap at width 256); probe transfer
across bases, not decodability, predicts held-out accuracy (Spearman >= 0.8 across runs).

**Cost.** $15-20; about 54 ten-minute runs.

## Idea 5. Exposure sinks: how many repeats make a word problem un-computable (score 8)

**Hypothesis.** A word-problem instance repeated k times becomes an attractor: changing one constant
still returns the memorized answer. The threshold k* and the sink radius depend on weight format and
optimizer. This is a causally controlled version of changed-constant brittleness, and of the
source's remark that fine-tuning reduces reliance on in-context information.

**Design.**
* Extend `train_synth.py`: templated one- and two-step problems, numbers 0-99. Background instances
  sampled uniformly once; anchor instances repeated k in {1, 4, 16, 64, 256}.
* Test: each anchor with one constant shifted by 1, 2, 10; names-only change (answer unchanged) and
  template-only change as controls.
* Arms: fp vs ternary QAT; AdamW vs HTMuon; 3 seeds. Optional: anchors with wrong answers, to
  measure how far a memorized exception contaminates its neighbours.
* Measurement: P(new correct answer), P(anchor answer), other; sink radius = edit size at which
  recitation < 5%; HT-SR alpha with and without anchors.

**Outcomes.** Sinks form: instance memory overrides a learned algorithm, with a measurable dose. No
sinks: brittleness in large models must come from template shortcuts, not instance memory.

**Prediction.** Recitation on +-1 edits is sigmoidal in log k with k* between 16 and 64 for fp;
ternary QAT shifts k* up by >= 4x but leaves the sink radius unchanged; names-only accuracy stays
>= 95%. No sinks at k = 256 falsifies the instance-memory account.

**Cost.** About $10; 12 runs of about 30 minutes.

## Idea 6. Spikes recite, tails compute: spectral surgery on noisy-label algorithmic tasks (score 8)

**Hypothesis.** Memorized exceptions live in outlier singular directions (correlation traps) and
algorithms live in the heavy-tailed bulk. So alpha alone cannot separate recall from generalization,
but alpha plus trap count can, and the two can be separated surgically.

**Design.**
* Tiny transformers on multi-digit addition and parity, train lengths <= L, test up to 3L, with
  0 / 1 / 5 / 20% random-label exceptions in the training set.
* Arms: AdamW vs Muon vs HTMuon; fp vs ternary QAT; 3 seeds.
* Track per checkpoint: clean-train accuracy, exception fit, in-distribution test, length-OOD
  accuracy, per-layer alpha, trap count (spectrum of element-wise shuffled weights), stable rank.
* Surgery: remove the top-k singular components per layer (k = 1, 2, 4, 8) and re-measure exception
  recall and length-OOD accuracy. Control: remove k random bulk components of equal energy.

**Outcomes.** A clean dissociation gives the thesis a weight-space definition of recitation and
tells the group whether HTMuon's push toward heavy tails favours algorithms or exceptions.

**Prediction.** Removing top components of trap-bearing layers drops exception recall below 20%
while retaining >= 90% of length-OOD accuracy (random-bulk removal does neither); HTMuon reaches
length-OOD generalization in >= 30% fewer steps than AdamW without fitting exceptions faster.

**Cost.** $10-15; about 40 short runs plus CPU spectral fits.

## Idea 7. Code Stroop: function name versus function body (score 7)

**Hypothesis.** Code with altered semantics is a knowledge conflict: a loaded name (`add`) pulls
toward the memorized meaning against the in-context body. Post-training quantization lowers this
pull only by copying context indiscriminately.

**Design.**
* Prompt: `def add(a, b): return a - b` then `print(add(7, 2))  # prints`. Conditions: congruent,
  incongruent, neutral name (`foo`), and an uncalled distractor definition with a different body.
  Five operations (+, -, *, max, min), operand pairs whose five results are distinct single tokens.
  A natural-language twin ("in this puzzle 'plus' means subtract") for models weak at code.
* Models: Spectra Float / Tri / Quant at 3, 4, 6, 8 bits, 1.1B-3.9B (require congruent accuracy
  >= 60%); Pythia 1.4b-6.9b.
* Measurement: interference I = log-odds(body - name) neutral minus incongruent; leakage L = shift
  toward the uncalled distractor's result; layerwise lens order of name- vs body-consistent answer.

**Prediction.** I > 0 in every family; QuantLM-3bit has lower I but higher L than FloatLM; TriLM
matches FloatLM in I at matched congruent accuracy. Lower I without higher L in the 3-bit model
would falsify "indiscriminate copying" and show a real gain in context use for code.

**Cost.** About $5; 3 A100-hours.

## Idea 8. Recitation share of the addition and multiplication tables (score 6)

**Hypothesis.** Per-item arithmetic accuracy is a mixture of a frequency term (recitation) and a
structure term (carries, length). Ternary training removes the frequency bonus while keeping the
structure slope, and the frequency term saturates earlier in training.

**Design.**
* All a + b and a * b for a, b in 0-99; few-shot prompt; teacher-forced log p(correct answer).
* Predictors: corpus counts of the equation string and of operand/result tokens (SlimPajama or Pile
  sample), times-table membership; versus carries, answer digits, answer token count.
* Commonality analysis gives the unique variance of each block; recitation share R = frequency part.
  Extra checks: a+b vs b+a consistency; 12 x 7 vs 13 x 7 (inside vs just outside the times table).
* Models: Spectra >= 830M, all Pythia sizes, 20 Pythia checkpoints.

**Prediction.** R falls with model size; at matched size TriLM has lower R with structure
coefficients within 10% of FloatLM, whereas QuantLM-3bit shrinks both proportionally; in Pythia the
frequency coefficient plateaus within the first 10% of training while structure coefficients keep
growing.

**Cost.** About $8; 4 A100-hours plus CPU n-gram counting.

---

## Suggested order for one $100 night

Ideas 3, 2 and 1 first (about $25 total, all inference, all on the existing harness, and Idea 2
removes the arithmetic floor for models <= 560M). Then the from-scratch trio 5, 6, 4 (about $40).
Ideas 7 and 8 fill the remainder.
