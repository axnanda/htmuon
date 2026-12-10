# Lens: training dynamics (memorize -> generalize across checkpoints)

Key: `lens-training-dynamics`. Generated 2026-12-10. Budget assumption: one 80GB A100/H100 night (~$100) per round.

## Source actually fetched

**arXiv 2604.12596 — "KumoRFM-2: Scaling Foundation Models for Relational Learning"** (abstract + full-text headings fetched from arxiv.org; source_ok = true).

What it is: a pre-trained foundation model for relational (multi-table) data that predicts by in-context learning (labelled examples supplied at prediction time) and can also be fine-tuned. Pre-trained on synthetic + real data across four axes (row, column, foreign key, cross-sample). Claims: beats supervised and foundation baselines by up to 8% on 41 benchmarks; first few-shot foundation model reported to surpass supervised models on common benchmark tasks, improving further with fine-tuning; "injects task information as early as possible", giving sharper selection of task-relevant columns and robustness to noisy/uninformative features; holds up under cold start / link scarcity / feature scarcity; scales to billion-row databases.

Relevance to the thesis is by analogy only (it is not an LM memorization paper). Four transferable threads:
1. In-context prediction beating in-weights (supervised) prediction = the context-vs-memory axis.
2. Cold start = an entity with no history, so the answer must come from context, not recall.
3. Early task injection -> selective reading and noise robustness (the opposite of the pilot's "indiscriminate leakage" under 3-bit PTQ).
4. Fine-tuning on top of an in-context learner = moving context knowledge into weights.

Other URLs listed by the workflow (abstracts fetched): 2612.06321 "Linear? Representation? Hypothesis?" is relevant as a caution (accurate decoding, limited transfer across prompts, failed probe-based interventions -> every lens claim below gets a causal patching check). 2611.11460 (unpaired representation alignment, NGMA) is marginal. 2612.04288 (PENNe, interatomic potential) and 2610.12871 (ROSETTA, cross-sensor alignment) are off-topic. The LessWrong post was NOT fetched (host blocked by network policy); nothing below relies on it.

Unverified assumptions to check before spending GPU (all from memory, not fetched today):
- Pythia-deduped models run ~1.5 epochs over the pre-shuffled deduped Pile (second pass starting near step ~99k of 143k) and the pre-shuffled order is public. Idea 2 verifies this itself in a 10-minute pilot.
- Whether Spectra publishes intermediate TriLM checkpoints. Designs below use Pythia for trajectories and the in-repo from-scratch trainer for ternary trajectories.
- HTMuon is used as implemented in this repo; Jin et al. and Gurnee et al. are used only as described in the thesis brief.

---

## Idea 1 — Fact clock or step clock? Does the psychometric curve of override collapse across 154 checkpoints (score 9)

**Hypothesis.** Parametric override of context is a learned global policy, not just per-fact competition: at matched closed-book memory strength, later checkpoints override context more.

**Design.**
- Models: Pythia-410m, 1b, 1.4b (+ deduped twins); 48 checkpoints each (all log-spaced early ones, then every 4k steps); all 154 for 410m.
- Data: existing CounterFact + NQ-Swap conflict harness, matched-confidence pairing, neighbour-leakage control. Add ~500 fictional-entity conflicts (no memory can exist).
- Per fact f, checkpoint t: m_f(t) = closed-book log-odds of true object vs neighbour objects; c_f(t) = leakage-corrected context-following; acquisition time tau_f = first checkpoint where true object is rank 1 for 3 consecutive checkpoints.
- Analysis: fit c ~ sigmoid(a(t) + b(t) * m_f(t)). Event-study aligned on tau_f. Step fixed effects after controlling m_f(t). Free add-on: layerwise HT-SR alpha per checkpoint, lead/lag against a(t), b(t).
- Controls: frequency deciles; never-learned facts; fictional entities; deduped vs non-deduped twin.

**Outcomes.** Curves collapse for t >= ~10k steps (a, b constant) -> arbitration rule is frozen early, later change is pure content; memorization is local and mitigations are per-fact. Curves shift (b steepens, or fictional/never-learned facts also lose context-following) -> a recall policy emerges at a datable step T*, which becomes the target for alpha and lens analysis.

**Falsifiable prediction.** Collapse fails: at matched m_f, context-following at step 143k is >= 8 points lower than at step 10k at mid confidence, and b(t) grows >= 1.5x. Refuted if a(t), b(t) stay inside bootstrap CIs after 10k steps.

**Cost.** Inference only, I/O dominated. ~4 GPU-hours (~$10-15).

## Idea 2 — The second-pass natural experiment in Pythia-deduped: a conflict test with known exposure count (score 9)

**Hypothesis.** Memorization is exposure-locked and the ability to memorize from one exposure is itself an emergent capability that grows through training; the second exposure, not the first, flips the arbiter from context to memory.

**Design.**
- Models: Pythia-70m to 1b deduped, all 154 checkpoints; non-deduped twins as control.
- Data: from the public pre-shuffled training order, S_early = 2,000 sequences seen at steps 1k-5k (re-seen near steps ~100k-104k if the second pass repeats the order); S_once = 2,000 sequences from positions seen once only (steps 60k-65k).
- Measurements per checkpoint: (a) 32-token prefix -> 32-token greedy exact match and true-continuation NLL; (b) verbatim conflict: edit one recurring entity/number in the prefix, score P(edited token) vs P(original token) at its recurrence = context vs memory with exposure count 0/1/2 known; (c) alpha per layer at exposure time.
- Pilot first (10 min): 500 sequences x 154 checkpoints on pythia-70m-deduped to locate the re-exposure discontinuity.
- Controls: S_once at equal lag; non-deduped twin; unseen-future sequences as a zero-exposure baseline at every checkpoint.

**Outcomes.** A sharp jump at re-exposure gives a dose-response curve of memory strength vs override for natural text at zero training cost. Equal-lag retention rising with training step means "learning to memorize" is a phase of training; if alpha at exposure time predicts trace half-life, HT-SR is a predictor rather than a correlate. No discontinuity -> order assumption wrong or memorization at this scale is not exposure-counted; fall back to twin comparison.

**Falsifiable prediction.** (i) Second-exposure exact-match gain >= 3x the first-exposure trace at equal lag. (ii) Equal-lag (5k steps) retention of once-seen sequences is >= 2x larger for exposure at 60k than at 2k. (iii) Memory-over-context choices at the edited token rise significantly only after the second exposure in models >= 410m. (iv) Across sizes and steps, alpha at exposure correlates with trace half-life, |r| > 0.5.

**Cost.** ~5 GPU-hours plus one or two dataset shards of disk (~$15).

## Idea 3 — Does quantization rewind training? Retrogenesis test (score 8)

**Hypothesis.** Post-training quantization forgets in reverse order of acquisition ("last learned, first lost"), except for context selectivity, which is lost early despite being learned early. That exception is why 3-bit PTQ leaks context indiscriminately.

**Design.**
- Models: Pythia-410m/1b trajectories (per-item acquisition step from Idea 1); round-to-nearest and GPTQ-style PTQ of the final checkpoint at 8/6/4/3 bits; Spectra FloatLM vs QuantLM as replication.
- Per item: bit-width at which it is lost. Per model: fingerprint = [selective context-following, indiscriminate leakage, verbatim recall, closed-book accuracy by frequency decile, layerwise logit-lens curve, layerwise alpha].
- "Developmental age": for each metric, the checkpoint whose value matches the PTQ model.
- Controls: Gaussian weight noise of equal Frobenius norm (is it quantization or just noise?); magnitude pruning at matched loss.

**Outcomes.** One consistent age across metrics -> PTQ is a rewind, and early checkpoints are a free model of quantization damage. Ages disagree -> PTQ is off-trajectory, and the disagreeing metric identifies precision-dependent circuitry. The pilot's FloatLM-ternarized collapse becomes the extreme point of the same curve.

**Falsifiable prediction.** Spearman rho >= 0.5 between item acquisition step and loss bit-width (late items die first); at 3 bits factual/verbatim age >= 50% of training while selectivity age <= 10%. Refuted if rho < 0.2 or all ages agree.

**Cost.** ~3 GPU-hours (~$10).

## Idea 4 — Recall as a fast transferable policy: closed-book vs open-book fine-tuning dynamics (score 8)

Motivated by the source's "in-context learner improves further with fine-tuning".

**Hypothesis.** Fine-tuning installs "answer from memory" as a low-rank policy within tens of steps, long before any new fact is memorized, and it transfers to disjoint facts.

**Design.**
- Models: Spectra FloatLM and TriLM 560M, Pythia-1b. LoRA rank 1 and 8, plus full fine-tuning.
- Data: fact set A (2k unknown or synthetic facts) for training; disjoint set B (known facts) for conflict tests, with neighbour-of-A items excluded.
- Arms: closed-book (Q -> A); open-book (context + Q -> A); counterfactual-context with label following context; same with label following memory.
- Measure every 10 steps: context-following on B, accuracy on A, logit-lens knows/says profile on B, alpha of merged weights. Layer-restricted LoRA: last 40% of layers only vs middle layers only.

**Outcomes.** Policy shift before content -> "recall where they could generalize" is a cheap behavioural prior that instruction tuning or distillation can install or remove; it localizes the "says" track. No shift until A is learned -> override is content competition only. Ternary resisting the shift would explain why TriLM memorizes less yet arbitrates the same.

**Falsifiable prediction.** Closed-book arm drops B context-following by >= 10 points while A accuracy is still < 20%; a rank-1 LoRA on the last 40% of layers reproduces >= 70% of the shift and a middle-layer LoRA < 30%.

**Cost.** ~30 short runs, ~5 GPU-hours (~$15).

## Idea 5 — Diversity threshold N* for the context solution, fp vs ternary QAT, with cold-start entities (score 8)

Cold-start evaluation borrowed from the source.

**Hypothesis.** Memorize-vs-generalize is a race between capacity and data diversity: the entity count N* at which a model stops memorizing and adopts the read-from-context solution is lower under ternary QAT, and above both thresholds the two models behave identically (the pilot's null).

**Design.**
- Existing synthetic-biography trainer. N entities in {2^8 ... 2^17}; documents are closed-book (entity -> attribute) or open-book (context states attribute, then query); training-time context reliability p in {1.0, 0.9, 0.5}.
- Models: 4-8 layers, d = 256-512, fp vs ternary QAT, equal parameter count and an equal-bits control; checkpoint every 500 steps; 3 seeds.
- Measures over time: cold-start accuracy (never-seen entity, attribute only in context), conflict context-following on warm entities, closed-book recall, alpha per layer. N* = smallest N with cold-start accuracy > 90%; also transience of the context solution under continued training.

**Outcomes.** N*(ternary) < N*(fp) -> capacity limits force generalization, and natural-data models sit above both thresholds. Equal N* -> capacity does not set the switch; arbitration is data-determined. Transient context solution in fp but persistent in ternary -> ternary blocks the late in-weights takeover.

**Falsifiable prediction.** N*(ternary) <= N*(fp)/4 at equal parameters; identical behaviour for N >= 4 N*(fp); the alpha drop in the first attention layer precedes the cold-start accuracy jump.

**Cost.** ~120 small runs, ~10 GPU-hours (~$30).

## Idea 6 — Is the heavy tail causal for grokking? HTMuon vs Muon vs AdamW, fp vs ternary (score 7)

**Hypothesis.** The memorization plateau ends when layer spectra enter the heavy-tailed regime; an optimizer that pushes there directly shortens time-to-generalize without shortening time-to-memorize.

**Design.**
- Tasks: modular addition (p = 113, train fraction 0.2-0.6) and a held-out-composition split of the synthetic biographies.
- Grid: optimizer {AdamW, Muon, HTMuon} x precision {fp, ternary QAT} x weight decay {0, 0.1, 1} x 5 seeds.
- Measures: t_mem (train acc 99%), t_grok (test acc 95%), alpha per layer every 100 steps, critical train fraction for grokking.
- Control: match final weight norm (norm-clamped runs) to separate tail shape from norm shrinkage.

**Outcomes.** Ratio t_grok/t_mem falls under HTMuon -> spectrum shape is a lever on the transition, a thesis-level causal claim for HT-SR. Both times fall equally -> HTMuon is just faster optimization. Ternary lowering the critical train fraction links the pilot's heavier tails (3.7 vs 4.0) to generalization.

**Falsifiable prediction.** t_grok/t_mem under HTMuon <= 0.5x the AdamW ratio at equal weight decay; alpha drop leads the test-accuracy jump by >= 10% of t_grok; the effect survives norm clamping.

**Cost.** ~180 runs of minutes each, ~7 GPU-hours (~$20).

## Idea 7 — When is the knows/says reversal born? Lens trajectories across checkpoints (score 7)

**Hypothesis.** Early checkpoints say what they know: context support rises monotonically with depth. The late-layer reversal (as described by Jin et al.) is acquired at a datable point in training, preceded by a spectral change in the last 40% of layers.

**Design.**
- Models: Pythia-410m and 1b, 24 log-spaced checkpoints; FloatLM/TriLM finals for comparison.
- Fit Jacobian lens (existing fitter) and logit lens per checkpoint; on conflict prompts compute per-layer context vs memory support. R(t) = peak mid-layer context support minus final-layer support; reversal depth.
- Controls: lens fidelity (KL to output) reported per checkpoint; lens-free causal check by patching mid-layer residuals from the conflict run into a no-context run (required given the LRH paper's decoding-without-control result).

**Outcomes.** R(t) switches on late -> the reversal is a learned policy with an onset to explain (ties to Idea 1's T*). Present as soon as copying exists -> structural consequence of unembedding alignment, not learned arbitration.

**Falsifiable prediction.** R(t) is indistinguishable from 0 before 10-20% of training, then grows roughly log-linearly; onset precedes the behavioural override increase; late-layer alpha decline leads onset by at least one checkpoint.

**Cost.** ~8 GPU-hours (~$25).

## Idea 8 — Early task injection: does question-first reading emerge after copying, and is it what PTQ destroys? (score 6)

Direct port of the source's design claim.

**Hypothesis.** Putting the query before the context lets a causal LM read selectively, cutting distractor leakage; this ability appears later in training than plain copying and is fragile to low-bit PTQ.

**Design.**
- Prompts: [Q, C, answer cue] vs [C, Q, answer cue]; k in {0, 1, 3, 7} irrelevant passages (the "noisy columns" analogue).
- Models: Pythia-410m/1b at 24 checkpoints; Spectra TriLM, FloatLM, QuantLM 3-bit finals.
- Measures: leakage-corrected context-following, distractor adoption, degradation slope vs k, lens layer at which the relevant answer becomes decodable at the answer position.
- Controls: repeat-question baseline [Q, C, Q]; passage order randomized; length-matched fillers.

**Outcomes.** Order advantage emerging after copying saturates -> selectivity is a second, later circuit, a concrete candidate for what quantization removes. No order effect -> the principle does not transfer to causal LMs at this scale; drop it.

**Falsifiable prediction.** Question-first cuts distractor adoption >= 30% relative in final fp models; advantage ~0 until copying saturates; 3-bit QuantLM loses at least half of the advantage while TriLM keeps it.

**Cost.** ~3 GPU-hours (~$10).

---

## Suggested first night (~$100)

Idea 2 pilot (10 min) -> Idea 1 and Idea 2 in full on shared checkpoint downloads (alpha computed on the same weights) -> Idea 3 reusing Idea 1's per-item acquisition steps -> Idea 4 if time remains. Ideas 5 and 6 share the from-scratch trainer and fit a second night.
