# lens-mechanistic-lenses: experiment ideas (mechanistic lens)

Thesis: "Saying More, Meaning Less: why language models recall where they could generalize".
Lens: logit / tuned / Jacobian lens, J-space workspace, dual-track knows-vs-says, attention heads vs
MLP memories, activation patching and steering to flip memory <-> context.
Written 2026-12-10. Fast ideation pass (no compute run); every number below is a prediction, not a result.

## 0. Sources: what was actually fetched

| source | fetched? | what it actually is |
|---|---|---|
| arXiv:2604.12596 (the URL in the user request) | yes, abstract + full HTML | **KumoRFM-2: Scaling Foundation Models for Relational Learning** (Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey). A pre-trained foundation model for relational (multi-table) data. Not an interpretability paper. |
| arXiv:2612.06321 | yes, abstract + HTML | **Linear? Representation? Hypothesis?** (Heinzerling, Inui). Splits LRH claims into seven categories with assessment criteria. Evidence broadly supports linear decodability; geometry, transfer and behavioural control are more variable. Their number-representation experiments: accurate decoding, limited transfer across prompts, unsuccessful interventions based on probe predictions. Directly relevant to this lens. |
| arXiv:2610.12871 | abstract only | **ROSETTA** (A. J. Lee). Training-free alignment between independently trained sensor encoders: the relative transformation is a rotation in whitened feature space; cross-covariance has low effective rank, so local alignment is tractable. Robotics/sensing paper; relevant only by analogy (aligning two models' feature spaces). |
| arXiv:2611.11460v1 | abstract only | **Identifiable alignment of unpaired representations** (Syrota, Lopez I Serrano, Franck, Hauberg). Unpaired alignment through the pullback of the data metric; identifiable iff the data distribution breaks every symmetry of the data manifold; method NGMA (Gromov-Monge). Relevant by analogy (cross-model alignment). |
| arXiv:2612.04288v1 | abstract only | **PENNe** (Dick et al., D. E. Shaw Research). A machine-learned interatomic potential. Not relevant to the thesis; not used. |
| LessWrong post TRe3CxDirbjPC7bQg | **NO** (HTTP 403, host not allowed by this session's network policy) | Not read. Nothing below relies on it. |

Note: the task text called these "thesis-relevant sources". Only the LRH paper is on-topic by content.
I describe each as what it is and borrow from the others only where the borrowed claim is in the abstract.

### KumoRFM-2 in five lines (what I can vouch for)
- Supports in-context learning and fine-tuning; operates natively on connected tables with temporal consistency.
- Pre-trains across four axes: row and column (table level), foreign key and cross-sample (database level).
- Design change vs v1: **task information is injected as early as possible**, giving sharper selection of
  task-relevant columns and robustness to noisy data; a hierarchical attention scheme removes noisy data early.
- Claims: up to 8% over supervised and foundation baselines on 41 benchmarks; robust to context size,
  cold start, feature/link scarcity and feature noise; ensembling over column/class-order shuffles reduces
  permutation sensitivity; scales to billion-row data.
- Relevant aside in the LLM-baseline comparison: LLM approaches are competitive "only in cases with potential
  data leakage (e.g., f1) due to memorization effects in large pre-trained models". That is the thesis
  phenomenon (recall where the model could compute from context) observed in a structured-data setting.

Two transferable hooks: (a) *early task injection* as an architectural cure for noisy context, which has a
prompt-order analogue in causal LMs (Idea 1); (b) *memorization masquerading as in-context prediction* (Idea 8).

---

## Idea 1. Ask first, read second: does early task injection prevent the late memory reversal?  (score 8)

**Hypothesis.** In a causal LM, placing the question before a conflicting passage lets the passage tokens be
encoded already conditioned on the query, so context-answer support forms earlier and is robust to the
last-40% reversal (Jin et al.). With the question last, the answer has to be fetched by a late, narrow
attention retrieval at the final token, where it competes with MLP memory and loses.

**Design.**
- Models: Spectra FloatLM / TriLM / QuantLM-3bit at 560M, 1.1B, 3.9B; Pythia-1.4B as an outside check.
- Data: NQ-Swap and CounterFact conflicts from the existing harness (run_conflict.py), matched-confidence pairs.
- Manipulation: three prompt orders, token-count matched: Q-C-"Answer:" (query-first), C-Q (query-last),
  Q-C-Q (query repeated; separates "early injection" from "question is recent").
- Measurement: final-position trajectory of logit(ctx) - logit(mem) under logit lens and the Jacobian lens;
  reversal area over the last 40% of layers; depth of first context-support crossing; behavioural follow rate.
- Controls: neighbour-leakage (irrelevant-context) prompts in each order; shuffle the position of the
  conflicting sentence among distractor sentences (KumoRFM-2-style permutation sensitivity).

**Outcomes.** Query-first helps and leakage does not rise: context use is limited by *when* the task is known,
a routing problem and not a storage problem. Both follow rate and leakage rise: it is indiscriminate copying.
No change: the reversal is a property of the final-token computation, independent of how context was encoded.

**Falsifiable prediction.** Query-first raises matched-confidence context-following by >= 10 points and cuts
reversal area by >= 30%, with neighbour leakage unchanged (within 2 points); Q-C-Q equals Q-C.

**Cost.** $8-10, inference only, about 3 GPU-hours.

---

## Idea 2. Decode is not control: a three-way audit of the context-vs-memory direction, with J-space flip dose  (score 9)

**Hypothesis.** A mid-layer linear direction decodes "this prompt will be answered from context" almost
perfectly, yet (i) does not transfer across datasets/templates and (ii) does not steer behaviour. Only the
component of that direction lying in J-space (Jacobian-lens coordinates, the verbalizable workspace of Gurnee
et al.) flips answers. This applies the Heinzerling-Inui separation of decodability, transfer and behavioural
control to the thesis's central variable, and turns "knows without saying" into a measurable gap.

**Design.**
- Models: FloatLM and TriLM 1.1B, Pythia-1.4B.
- Data: matched-confidence CounterFact items split by outcome (follows context / follows memory); NQ-Swap and
  paraphrased templates for transfer.
- Manipulation: per-layer probes (difference of means, logistic). Steering along four directions at equal norm:
  raw probe, probe projected into J-space (fit_jlens.py), logit-lens direction (unembed difference), random.
- Measurement: (a) decoding AUC by layer; (b) transfer AUC; (c) flip rate; (d) **flip dose** = minimum steering
  norm (binary search) that flips memory -> context; (e) KL damage on neutral prompts at that dose.
- Controls: probes trained on shuffled labels; dose for a random direction; regress log flip dose on subject
  frequency, memory logit, and layer HT-SR alpha.

**Outcomes.** Decode high / control only via J-space: the workspace account earns its keep and flip dose becomes
a per-fact memorization strength metric. Raw probe steers as well as J-space: J-space adds nothing here.
Nothing steers: the arbitration is non-linear or distributed, and the lens tools only read, never write.

**Falsifiable prediction.** AUC > 0.9 from one third of depth; transfer AUC drops by > 0.15; raw-probe steering
flips < 15% of items while the J-space direction flips > 40% at equal norm; flip dose increases with fact
frequency (Spearman > 0.5) and the J-space dose is <= 1/3 of the logit-lens dose in middle layers.

**Cost.** About $10; 4 GPU-hours (forward passes plus Jacobian-vector products).

---

## Idea 3. Who lost the memory? MLP-store vs attention-routing path patching across ternary, float and PTQ  (score 8)

**Hypothesis.** The pilot result (ternary memorizes less verbatim but does not use context better; 3-bit PTQ
raises indiscriminate leakage) has a two-site explanation. Ternary QAT thins the MLP key-value store read at
the subject token but leaves the late arbitration intact, so there is less to recall and the same policy for
choosing. PTQ instead blurs attention key-query matching, so copy heads attend diffusely and copy anything.

**Design.**
- Models: FloatLM, TriLM, QuantLM-3bit at 560M and 1.1B (same data, tokenizer, architecture).
- Data: CounterFact, clean = no-conflict prompt, corrupted = conflict prompt; plus irrelevant-context prompts.
- Manipulation: activation patching at three sites: subject-last-token MLP outputs (early/mid), final-token
  attention-head outputs, late MLPs.
- Measurement: indirect effect on logit(mem) - logit(ctx); share of total effect per site; per-head attention
  entropy over the context span and OV copy score.
- Controls: items restricted to facts all three models know (matched confidence); random-site patching baseline.

**Outcomes.** Site shares differ as predicted: "memorize less" and "use context better" are separable
mechanisms, and quantization method selects which one is hit. Shares identical across formats: the pilot
difference is a global confidence rescaling, not a circuit change.

**Falsifiable prediction.** TriLM's subject-MLP share of the memory effect is >= 25% (relative) below
FloatLM's, with late-arbitration effect within 10%; in QuantLM-3bit, the per-head rise in attention entropy
predicts that head's contribution to neighbour leakage (r > 0.5).

**Cost.** About $15; 6 GPU-hours.

---

## Idea 4. The memory veto: ablate the late components behind the reversal; is PTQ the same lesion?  (score 8)

**Hypothesis.** The last-40% reversal is written by a small set (< 2%) of late heads and MLPs that raise the
memory token and suppress the context token. 3-bit PTQ's leakage is a partial lesion of exactly this set.

**Design.**
- Models: FloatLM 560M and 1.1B, paired QuantLM-3bit/4-bit.
- Manipulation: direct logit attribution of each late component on logit(ctx) - logit(mem) ("veto score");
  mean-ablate the top-k; random-k ablation as control.
- Measurement: context-follow rate, neighbour leakage, loss on neutral text; per-component relative output
  error between FloatLM and QuantLM on identical inputs; rank correlation of veto score with that error.
- Controls: ablate matched-norm non-veto components; repeat on NQ-Swap to check the set is not template-specific.

**Outcomes.** Ablation raises follow *and* leakage, matching QuantLM's profile: the veto is a general
anti-copy brake and PTQ removes the brake. Ablation raises follow without leakage: the veto is selective
(memory-specific) and gives a cheap intervention for context-faithfulness; PTQ damage is elsewhere (Idea 3).

**Falsifiable prediction.** Ablating the top 1% of late components raises context-following by > 20 points at
< 1% neutral-loss increase; Spearman(veto score, quantization error) > 0.4.

**Cost.** About $12; 5 GPU-hours.

---

## Idea 5. Dating the birth of the reversal across Pythia checkpoints and aligning it with HT-SR alpha  (score 9)

**Hypothesis.** Copying from context is learned early. The late-layer reversal is learned later and item by
item: it appears for a fact when that fact becomes memorized, and its onset in aggregate coincides with
heavy-tail onset (alpha drop) in late-layer MLP and OV matrices. "Recall where it could generalize" is then a
dated training event, not a fixed property of the architecture.

**Design.**
- Models: Pythia-160M, 410M, 1.4B; about 40 log-spaced checkpoints of the 154.
- Data: CounterFact conflicts; a novel-entity copy task with no memory competitor (pure context ability).
- Measurement per checkpoint: mid-layer peak of context support, last-40% reversal area, per-item
  memorization step (first checkpoint where the fact is recalled without context), per-layer alpha (run_htsr.py).
- Analysis: changepoint detection on each series; item-level comparison inside a checkpoint (memorized vs not
  yet memorized facts, matched on subject frequency).
- Controls: logit lens is unreliable early in training, so repeat with a per-checkpoint tuned/Jacobian lens on
  a subset of 8 checkpoints.

**Outcomes.** Reversal lags copying and tracks alpha: HT-SR gives a weights-only early warning of the
memory-over-context regime. Reversal present from the start: it is an inductive bias of the final-layer
readout. No relation to alpha: HT-SR does not see this transition, which bounds the thesis's HT-SR claims.

**Falsifiable prediction.** Copy ability emerges >= 2x earlier (in steps) than the reversal; aggregate reversal
onset follows the late-layer alpha drop within 10% of training; within any checkpoint, not-yet-memorized facts
show no reversal (area within noise of zero).

**Cost.** About $20; 8 GPU-hours, checkpoint downloads dominate.

---

## Idea 6. Cross-format lens transplant: is the context signal shared and the memory signal private?  (score 6)

**Hypothesis.** TriLM and FloatLM, trained on identical data, share a low-rank rotation-aligned subspace that
carries the context answer; memorized answers sit in model-specific directions outside it. Motivated by the
ROSETTA abstract's claim (for sensor encoders) that the map between independently trained encoders is a
rotation in whitened space constrained by a low-rank cross-covariance. Whether that holds for two LMs is itself
the first test.

**Design.**
- Models: TriLM and FloatLM at 560M and 1.1B.
- Manipulation: run the same prompts through both; whiten residuals; fit orthogonal Procrustes per relative
  depth; measure cross-covariance effective rank. Then patch the mapped residual of one model into the other at
  the final token of conflict prompts, either the shared-subspace component or its complement.
- Measurement: does the recipient output the donor's context answer / the donor's memory answer.
- Controls: shuffled prompt pairs, random rotation of equal rank; same-family transplant (two FloatLM sizes are
  not available at equal width, so use two checkpoints of one model as the positive control).

**Outcomes.** Context transfers, memory does not: context routing is a format-independent code and memory is
idiosyncratic, which explains why ternarizing after training collapses (the private code is destroyed).
Reverse pattern: memory is the universal code. Nothing transfers: alignment is not a rotation for LMs.

**Falsifiable prediction.** Shared-subspace transplant transfers the context answer in > 50% of prompts and the
memory answer in < 20%; effective rank < 10% of width.

**Cost.** About $10; 4 GPU-hours.

---

## Idea 7. A phase diagram for lookup vs context circuits in from-scratch biography models  (score 7)

**Hypothesis.** Whether a network builds a context-copy circuit or a lookup is set by two data statistics: the
rate p at which training contexts contradict previously seen facts, and the repetition count k per fact. The
boundary is sharp. The attention-path share of the answer logit is the order parameter. Ternary QAT moves the
boundary only when k is small; a large lookup layer moves it toward memory.

**Design.**
- Models: train_synth.py, 4-8 layers, 20-50M parameters, fp vs ternary QAT, plus a wide-MLP "lookup" variant.
- Data: synthetic biographies with in-context restatements; grid p in {0, 0.05, 0.2, 0.5} x k in {1, 4, 16, 64}.
- Measurement: context-follow on held-out conflicts; attention-path vs MLP-path share by path patching;
  per-layer alpha; emergence step of each path from saved checkpoints.
- Controls: two seeds on boundary cells; total tokens equalized across cells.

**Outcomes.** Sharp boundary tracked by attention share: a causal, data-side answer to "when" in the key
question, and a clean testbed for HTMuon. Smooth trade-off: no distinct circuits, memory and context are mixed
continuously. Ternary shifts nothing: confirms the pilot that weight format changes storage, not policy.

**Falsifiable prediction.** Context-following jumps from < 20% to > 80% between p = 0.05 and p = 0.2 at k >= 16;
attention share tracks it (r > 0.9 across cells); ternary shifts the boundary only for k <= 4; the wide MLP
shifts it toward lookup by at least one grid step in p.

**Cost.** About $25; 32+ runs of 10-15 minutes plus evaluation.

---

## Idea 8. Recall disguised as in-context learning: entity-swap conflicts on serialized relational tables  (score 6)

**Hypothesis.** KumoRFM-2 reports LLM baselines competitive only where data leakage is possible (their example:
f1), attributing it to memorization. Mechanistic version: on table tasks about famous entities, the LM answers
from the entity name and not the rows. The prediction is lens-decodable at the name token before any feature
is read, and disappears when names are anonymized.

**Design.**
- Models: OLMo-7B, Spectra FloatLM/TriLM 3.9B, Pythia-6.9B.
- Data: serialized driver-level tasks from the public RelBench rel-f1 database (my assumption that this is the
  "f1" the paper means); few-shot rows as context.
- Manipulation: real names; anonymized names; rows edited to contradict history; shuffled row order.
- Measurement: accuracy per condition; J/logit-lens decodability of the label at the name token vs the final
  token; attention mass on feature rows vs the name.
- Controls: obscure entities (post-cutoff or low-frequency drivers) as a no-memory baseline.

**Outcomes.** Accuracy collapses under anonymization and follows history over edited rows: in-context "learning"
on public tables is recall, and the conflict harness generalizes beyond text QA. Accuracy survives: the model
does compute from rows, and the leakage worry is overstated for these sizes.

**Falsifiable prediction.** Anonymization removes most of the above-chance accuracy; with contradicting rows the
model follows history in > 60% of cases; name-token decodability predicts which items (AUC > 0.75).

**Cost.** About $15; 6 GPU-hours inference.

---

## Suggested order under one $100 night
Idea 2 ($10) and Idea 5 ($20) first: highest information per dollar and both reuse existing harness pieces.
Then Idea 1 ($10), Idea 4 ($12), Idea 3 ($15). Ideas 7, 6, 8 if budget remains. Ideas 3 and 4 share
activations and should be cached together.
