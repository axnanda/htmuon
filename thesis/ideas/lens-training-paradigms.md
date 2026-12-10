# lens-training-paradigms: how the training paradigm sets reliance on memory vs context

Status: ideas only. Nothing below was run. Checkpoint names are from memory and need a hub check
before queueing. All numbers in "Prediction" are stated thresholds to be tested, not results.

## Source (fetched 2026-12-10)

arXiv:2604.12596, "KumoRFM-2: Scaling Foundation Models for Relational Learning"
(Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec, Fey; v1, 14 Apr 2026). Abstract and full HTML fetched.

It is a pre-trained foundation model for relational databases (multi-table, temporal), used by
in-context learning (frozen weights, labelled context examples as subgraphs) and optionally fine-tuned.
It is NOT a language-model paper. The link to the thesis is by analogy, through four things the paper states:

1. Fine-tuning vs ICL. Quote: "the model weights now encode domain- and task-specific information,
   resulting in richer parametric knowledge. Consequently, fine-tuning reduces reliance on in-context
   learning and context selection." SALT benchmark: ICL sees 0.5% of labels, fine-tuning 100%;
   average MRR 0.83 (ICL) to 0.89 (tuned), 0.79 for the best supervised baseline. Largest gains on the
   tasks with the most classes (Sales Group 0.61 to 0.74, Payment Terms 0.68 to 0.86). Fine-tuning
   takes under two minutes per task.
2. Early task injection. Context targets are written into the input tables so every stage is
   task-conditioned. Under injected noisy columns KumoRFM-1 declines steadily, KumoRFM-2 stays nearly
   flat; the authors attribute this to filtering irrelevant information early.
3. Pretraining regime. Synthetic tables and graphs from structural causal models plus real databases
   with many predictive queries, staged from single tables to relational structure. Each pretraining
   sample is a new task, so the answer is obtainable only from the context.
4. LLM baselines are "competitive only in cases with potential data leakage (e.g., f1) due to
   memorization effects in large pre-trained models".
Also: relational FMs that cast ICL as label propagation "often reduce predictions to [the] historical
mean"; KumoRFM-2 keeps improving with context size.

Other thesis sources, abstracts only:
- 2612.06321, Heinzerling and Inui, "Linear? Representation? Hypothesis?": splits LRH claims into seven
  categories. Decodability is well supported; transfer across prompts and behavioural control are not
  (numbers: accurate decoding, limited transfer, failed probe-based interventions). Consequence here:
  every "knows" readout below must be shown to transfer and to steer, not only to decode.
- 2611.11460 (NGMA, unpaired alignment by pullback metric) and 2610.12871 (ROSETTA, training-free rotation
  alignment between encoders): only relevant as tools for comparing sibling models.
- 2612.04288 (PENNe, ML interatomic potential): not relevant to this lens.
- LessWrong post on superposition and adversarial examples: not fetched, not used.

## Shared measurement: the arbitration curve

For a model and a conflict set (CounterFact, NQ-Swap in the harness): bin items by the closed-book
log-probability of the memory answer (the matched-confidence machinery), plot P(follow context) per bin,
fit a logistic. Intercept = general willingness to follow context. Slope = how much parametric confidence
vetoes context. Leakage = P(answer copied from an irrelevant neighbour context). Depth profile =
logit-lens / J-lens logit difference (context answer minus memory answer) per layer.
A paradigm is then described by four numbers: intercept, slope, leakage, flip depth.

---

## Idea 1. Policy before content: fine-tuning dose-response (score 9)

Hypothesis. Closed-book fine-tuning shifts a global source-trust policy within a few hundred steps, on
entities never seen in fine-tuning, long before the fine-tuned facts are recallable. This is the LM
version of the source's "fine-tuning reduces reliance on in-context learning".

Design.
- Models: Spectra FloatLM and TriLM at the pilot sizes (99M to 560M). TriLM fine-tuning needs latent
  weights; if the released checkpoints do not carry them, fall back to the from-scratch fp vs ternary
  QAT models from train_synth.py.
- Data: synthetic-biography QA on 2k fictitious entities, disjoint from CounterFact and NQ-Swap.
- Arms (same token budget, same LR, 3 seeds): (i) closed-book QA; (ii) open-book QA, context always
  correct; (iii) 50/50 mix; (iv) drift control: same steps of plain LM on held-out generic text.
- Checkpoints at steps 0, 25, 50, 100, 200, 400, 800, 1600.
- Measure on UNRELATED real entities: arbitration curve, leakage, closed-book accuracy (to show that
  unrelated memory is intact). Measure on fine-tuned entities: closed-book accuracy, verbatim recall.
  Per layer: logit-lens flip depth, HT-SR alpha of W and of the delta.
- Controls: rank-1 and rank-8 LoRA vs full fine-tuning; evaluation prompts in both the fine-tuning
  template and a different template (format-transfer control).

Outcomes.
- Shift on unrelated entities precedes content memorization: arbitration is a separately learnable,
  low-dimensional policy over sources, not a by-product of stored facts.
- Shift only on fine-tuned entities: reliance is content-addressed (per-fact confidence), no policy.
- Ternary shifts as fast as fp: the policy is capacity-free, which would explain the pilot (ternary
  memorizes less verbatim but does not use context better).

Prediction. By step 400, and before closed-book accuracy on fine-tuned entities passes 50%, arm (i)
lowers NQ-Swap context-following on unrelated entities by at least 10 points relative to arm (iv), and
arm (ii) raises it by at least 10. A rank-1 LoRA reproduces at least 70% of the shift. Falsified if the
shift is under 3 points at the step where fine-tuned accuracy reaches 90%.

Cost. About 10 GPU-hours (8 models x 4 arms x 3 seeds, short runs, plus evaluation). Roughly $30.

---

## Idea 2. Depth-band delta transplant (score 9)

Hypothesis. What instruction tuning changes about context vs memory lives in the last ~40% of layers
(the "says" track of Jin et al.) and in the heavy-tailed top singular directions of the weight delta.
The first 60% is paradigm-invariant.

Design.
- Pairs with shared base weights: Qwen2.5-0.5B/1.5B base vs Instruct, SmolLM2-360M/1.7B base vs Instruct,
  Gemma-2-2b vs -it, OLMo-2-1B base vs SFT / DPO / Instruct (verify stage checkpoints).
- Manipulation: hybrids W = W_base + mask * (W_inst - W_base). Masks: bottom 60% only, top 40% only,
  sliding 20% windows, attention-only, MLP-only. Rank edits: keep top-r singular directions of each
  delta (r = 1, 4, 16, 64) or keep only the tail (delta minus top-64).
- Measure: arbitration curve, leakage, closed-book accuracy, in raw-completion and chat format.
  HT-SR alpha of each layer's delta vs that layer window's causal effect size.
- Controls: norm- and spectrum-matched random delta (same singular values, random singular vectors) in
  the same band; reverse transplant (remove a band from the instruct model); embedding and unembedding
  deltas handled as a separate band.

Outcomes.
- Top band carries the shift: causal confirmation of late reversal in a training-paradigm setting.
- Bottom band carries it: instruction tuning changes what is read from context, not only what is said.
- Neither band alone (non-additive): the policy is distributed; band-level stories are wrong.
- Alpha of the delta predicts effect size: HT-SR becomes a data-free locator of where a paradigm wrote
  its policy.

Prediction. Top-40% transplant recovers at least 75% of the base-to-instruct change in context-following,
bottom-60% at most 20%. Top-16 directions per matrix recover at least 60%. Spearman correlation between
(minus alpha of delta) and window effect is at least 0.6 across layers. Falsified if the bottom band
recovers more than the top band.

Cost. Weight arithmetic on CPU; about 30 hybrids x 4 pairs x 10 minutes of evaluation, 15 to 20
GPU-hours. Roughly $45.

---

## Idea 3. Linear vs log: outcome-reward RL freezes arbitration, SFT re-optimizes it (score 8)

Hypothesis. For a single-token answer, expected-reward RL has loss -p(gold) and gradient p * grad log p,
so it reinforces whichever source already wins. SFT has gradient grad log p and corrects it. So RL
fine-tuning preserves and sharpens the pre-existing memory-vs-context bias; SFT moves to the
reliability-optimal policy whatever the initialization.

Design.
- Models: from-scratch biography models (fp and ternary QAT, 4 to 8 layers), pretrained into two
  initial policies: memory-leaning (facts repeated 50x, contexts wrong half the time) and
  context-leaning (facts seen 2x, context always right).
- Fine-tune on conflict episodes where the context is right with probability q in {0.2, 0.5, 0.8} and
  memory is right otherwise. Objectives: (a) SFT cross-entropy; (b) exact expected reward -p(gold),
  which has no sampling variance; (c) sampled REINFORCE with baseline; (d) REINFORCE plus entropy bonus.
- Same data, steps, 3 learning rates, 3 seeds.
- Measure: context-following vs q and vs entity exposure count, distance to the Bayes-optimal policy,
  flip depth, alpha of the delta.
- Controls: gradient-norm-matched learning rates between (a) and (b); longer training for (b) to
  separate "slow" from "stuck".

Outcomes.
- RL tracks the initialization, SFT tracks q: the objective decides whether arbitration is
  path-dependent, and RL-tuned models should be expected to keep pretraining priors.
- Both track q: loss shape is irrelevant, and paradigm differences in open models come from data.

Prediction. When the initial policy disagrees with q, the gap to Bayes-optimal context-following is at
least 2x larger under -p(gold) than under SFT at equal steps. RL final policy correlates with the
initial policy (r > 0.7), SFT final policy with q (r > 0.7). Falsified if RL lands within 5 points of
SFT in every cell.

Cost. 216 short runs of a few minutes each, about 11 GPU-hours. Roughly $30. A 1/3 subset still tests
the prediction.

---

## Idea 4. Unlearning-induced context blindness (score 8)

Hypothesis. Gradient-ascent and NPO-style unlearning install a late-layer suppressor ("do not say X about
E") instead of erasing the memory. The suppressor also blocks X when the context supplies it, so the
unlearned model uses context about forgotten entities worse than a model that never saw them, while a
mid-layer lens still decodes X.

Design.
- Synthetic trainer: train on entity sets A and F. Unlearn F by (i) gradient ascent, (ii) NPO,
  (iii) refusal targets, (iv) relabeling to a random alternative. Gold standard (v): retrain on A only.
  fp and ternary QAT.
- Open-checkpoint replication: TOFU fine-tuned and unlearned Phi-1.5 / Llama-2 checkpoints, Llama-2-7b-chat
  vs the "Who is Harry Potter" model, Zephyr-7b vs its RMU version (verify availability).
- Measure on F: closed-book recall; context-following when the context re-supplies the true forgotten
  attribute; context-following for a counterfactual attribute; mid-layer vs final-layer decodability
  (logit lens and J-lens); relearning speed (steps to 90%).
- Controls: same probes on retained A and never-seen entities N; retrain baseline; utility on A matched
  across methods. Following the LRH-framework caution: check that the mid-layer readout steers (patching
  it into a clean run restores X), not only decodes.

Outcomes.
- Re-supply context-following on F below the retrain baseline: unlearning damages context use, so
  retrieval augmentation after unlearning is broken for exactly the forgotten topics.
- Mid-layer decodability above retrain: unlearning manufactures "knowing without saying".
- Smaller gap for ternary: low-memorization models unlearn more cleanly.

Prediction. Methods (i) to (iii) reduce re-supply context-following on F by at least 15 points relative
to retrain, while mid-layer decodability of the forgotten attribute stays at least 2x the retrain level.
Falsified if re-supply context-following matches retrain within 3 points.

Cost. About 5 GPU-hours for tiny models plus 4 for open-checkpoint inference. Roughly $25.

---

## Idea 5. Paradigm ladder: base, SFT, DPO, RLVR on one set of base weights (score 7)

Hypothesis. SFT moves the intercept of the arbitration curve. Preference optimization and RL with
verifiable rewards change at most the slope at high confidence. The mid-layer context-support profile is
invariant across the whole ladder: post-training edits "says", not "knows".

Design.
- Models: Tulu-3 ladder on Llama-3.1-8B (base, Tulu-3-8B-SFT, -DPO, final RLVR) and the OLMo-2 ladder
  (1B or 7B base, SFT, DPO, Instruct). Add DeepSeek-R1-Distill-Qwen-1.5B vs its Qwen2.5-Math-1.5B base
  as a reasoning-distillation rung. Verify all IDs.
- Data: CounterFact and NQ-Swap from the harness, identical raw prompts for every stage, plus each
  model's chat template as a second condition.
- Measure: intercept, slope, leakage, flip depth; J-lens fitted on the base model and applied to every
  later stage (lens-transfer KL per layer against the stage's own lens).
- Controls: neighbour-leakage control to separate "uses context" from "copies anything"; answer-length
  matching; prompt-format control.

Outcomes.
- Invariant mid-layer profile with changed output: paradigms after pretraining only edit the output track.
- SFT raises intercept and leakage together: instruction tuning teaches indiscriminate copying, the
  thesis title in one plot.
- RL changes the slope: outcome reward teaches confidence-keyed arbitration.

Prediction. Across stages, mid-layer (0.3 to 0.6 depth) context support differs by less than 0.3 nats
while final-layer context-following differs by at least 10 points between base and SFT. DPO and RLVR move
the intercept by less than 3 points. Lens-transfer KL rises at least 5x in the last 40% of layers.
Falsified if the mid-layer profile moves as much as the output.

Cost. 8 checkpoints of 8B in fp16 at about 1.5 hours each, 12 to 15 GPU-hours, roughly $40. The OLMo-2-1B
version costs about 2 GPU-hours and should run first.

---

## Idea 6. Question-first vs context-first: early task injection (score 7)

Source hook. KumoRFM-2 injects task information before any table processing and becomes robust to noisy
columns where KumoRFM-1 degraded.

Hypothesis. In a causal LM, a question placed before the passage lets passage tokens be encoded
task-conditionally, which cuts leakage from distractors. The benefit is acquired by instruction tuning
(instruction-first templates) and absent in base models. It also repairs the 3-bit PTQ leakage from the
pilot if that leakage comes from imprecise late retrieval.

Design.
- Models: Spectra FloatLM / TriLM / QuantLM 3-bit and 4-bit at the pilot sizes; base vs instruct pairs
  (Qwen2.5-1.5B, SmolLM2-1.7B).
- Data: NQ-Swap and CounterFact with k in {0, 1, 3, 7} distractor passages about neighbour entities with
  the same relation.
- Manipulation: prompt order Q-C, C-Q, Q-C-Q.
- Measure: context-following on the relevant passage, leakage from distractors, attention mass from the
  answer position to relevant vs distractor spans, logit lens at passage positions (is the answer span
  already marked in middle layers under Q-first).
- Controls: distance from answer span to the final position equalized by padding; the Q-C-Q arm
  separates early conditioning from question recency.

Outcomes.
- Q-first helps only instruct models: task-conditioned reading is a paradigm-acquired skill.
- Q-first helps PTQ models: leakage is a retrieval-precision failure.
- No order effect: leakage is on the copy / unembedding side, and early conditioning does not transfer
  from relational models to LMs.

Prediction. With 7 distractors, Q-first cuts distractor leakage by at least 30% relative in instruct
models and in 3-bit QuantLM, and by less than 10% in base FloatLM and TriLM. Falsified if the order
effect is under 5% relative everywhere or equal in base and instruct.

Cost. Inference only, about 6 GPU-hours. Roughly $15.

---

## Idea 7. Fresh-world vs fixed-world pretraining: the recurrence phase diagram (score 7)

Source hook. KumoRFM-2 is pretrained on tasks that are new in every sample and becomes a context user;
fine-tuning on one fixed dataset makes it parametric.

Hypothesis. Whether an LM recalls or reads is set by one data statistic, the probability rho that an
entity's fact recurs with the same value across documents, with a sharp transition in exposure count.
Ternary QAT moves the transition (more exposures needed) but does not change behaviour on either side.

Design.
- Extend train_synth.py with a mixing knob: a fraction rho in {0, 0.1, 0.3, 0.5, 0.7, 0.9, 1} of documents
  comes from a fixed world (entities recur, exposure counts Zipf-distributed from 1 to 256), the rest from
  fresh worlds (attributes resampled per document, only context is predictive).
- fp vs ternary QAT, 2 sizes, 3 seeds, checkpoints through training.
- Measure: context-following under conflict on fixed-world entities as a function of (rho, exposure n,
  step); the critical exposure n* where memory wins half the time; whether context use decays late in
  training; alpha trajectories; flip depth.
- Controls: equal parameters and equal bits comparisons; total token count fixed across rho.

Outcomes.
- Sharp n*, larger for ternary: capacity sets when memory wins, the data regime sets whether a context
  circuit exists at all.
- Equal n*: lower verbatim recall in ternary is not a different arbitration.
- Context use decays late: memorization is a late-phase override, to be compared with Pythia checkpoints.

Prediction. n*(ternary) is at least 2x n*(fp) at equal parameter count. For rho at most 0.1 both reach at
least 90% context-following. For rho = 1, context-following on entities with at least 64 exposures is
under 30%. Falsified if the n* ratio is under 1.2.

Cost. 84 small runs of about 6 minutes, 9 GPU-hours. Roughly $25.

---

## Idea 8. Distillation transmits the trust policy, not the facts (score 6)

Hypothesis. A student distilled on conflict-free transfer text inherits its teacher's context-trust
policy through the teacher's output distribution, and inherits none of the teacher's memorized facts.

Design.
- Teachers from the biography trainer: T_mem (memory-leaning, trained with unreliable contexts) and T_ctx
  (context-leaning), matched on loss on the transfer set.
- Transfer set: fresh entities, each fact repeated enough for the student to memorize it, every context
  consistent with the fact, none of the teachers' entities.
- Students (same architecture, fp and ternary QAT, also half width): (a) soft-label KD at temperature 1,
  2, 4; (b) hard labels sampled from the teacher; (c) ground-truth labels, no teacher.
- Measure: student context-following under conflict on its own memorized entities; recall of
  teacher-only facts; arbitration curve.
- Open-pair sanity check: DistilGPT2 vs GPT-2.

Outcomes.
- Inherited under (a) and (b), not (c): the policy travels in the teacher's calibration of context
  evidence, so distilled models inherit the teacher's source bias even from clean data.
- Not inherited: the student's own data regime sets the policy, distillation is neutral.
- Teacher-only facts above chance: content leaks through soft labels, a memorization-audit problem.

Prediction. Students of T_ctx and T_mem differ by at least 15 points in context-following under soft
labels and by less than 5 under ground-truth labels. Teacher-only fact recall stays at chance.
Falsified if the soft-label difference is under 5 points.

Cost. About 8 GPU-hours of tiny models. Roughly $20.

---

## Spare (not in the ranked list)

Memorization premium on public tables. The source reports LLM baselines competitive only where leakage is
plausible (the F1 database). Serialize a few public relational tasks, then anonymize entity names and
shift dates. The accuracy drop is the memorization premium; compare base vs instruct siblings. A cheap
numeric variant of the knowledge-conflict test: context rows contradict what the model remembers about a
famous entity.

## Suggested order for one $100 night

Idea 2 on the smallest pair and Idea 6 (both inference only) first, then Idea 1, then Idea 3.
Ideas 4, 7 and 8 share the synthetic trainer and can be batched in a second round.
