# lens-measurement: measurement and causal design for "recall vs generalize"

Generated 2026-12-10. Lens: better metrics of memorization, synthetic ground truth, matched controls,
statistics a committee would accept. Budget assumption: about $100 GPU per round.

## Sources actually fetched (abstracts via arxiv.org; KumoRFM-2 also full HTML)

| id | what it is (as fetched) | use for this thesis |
|---|---|---|
| 2604.12596 | **KumoRFM-2: Scaling Foundation Models for Relational Learning** (Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec; Apr 2026). Pre-trained in-context-learning model for relational databases; pre-trained on synthetic + real data over row / column / foreign-key / cross-sample axes; "injects task information as early as possible" for sharper selection of task-relevant columns and noise robustness; context examples built from historical database states "while preventing data leakage"; robustness analysed against context size, feature/link scarcity (cold start) and feature noise; 41 benchmarks; few-shot beats supervised. The text also remarks that some comparison was competitive only where data leakage was possible (e.g. the f1 data), attributed to memorization in large pre-trained models (I did not verify which baseline). | NOT about LM memorization. Used by analogy only: early task injection (idea 7), leakage-free member/non-member construction (ideas 2, 5), cold-start and noise dose-response curves (ideas 1, 4). |
| 2612.06321 | **Linear? Representation? Hypothesis?** (Heinzerling, Inui; Dec 2026). Splits LRH usages into seven claim categories with assessment criteria; evidence supports linear decodability, more variable for geometry, transfer, behavioural control; number-representation experiments: accurate decoding, limited transfer across prompts, unsuccessful probe-based interventions. (Abstract only.) | Directly relevant to whether logit/Jacobian-lens "context support" is a causal variable (idea 6). |
| 2611.11460 | Identifiable alignment of unpaired representations (Syrota et al.): pullback-metric alignment, NGMA. | Only a caution: cross-model lens comparisons need an alignment/fidelity control (idea 6). |
| 2610.12871 | ROSETTA: training-free rotation alignment between encoders in whitened space (sensor modalities). | Same caution; otherwise off-topic. |
| 2612.04288 | PENNe: machine-learned interatomic potential. | Irrelevant to this thesis. |
| LessWrong post | NOT fetched: host blocked by this session's network policy (HTTP 403). | Not described, not used. |

Prior work cited below from memory (verify before writing up): Lesci et al. 2024 "Causal Estimation of
Memorisation Profiles" (Pythia, difference-in-differences); Hayes et al. 2024 probabilistic
(n,p)-discoverable extraction; Zhang et al. counterfactual memorization; Duan et al. 2024 on
temporal-shift confounds in membership inference; Spectra trained on a SlimPajama subset (check PLAN.md).

---

## Idea 1. Signal-detection split of context use: sensitivity d' vs copy bias (score 9)

**Hypothesis.** "Uses context" conflates two things: discriminating relevant evidence (d') and a blanket
tendency to copy whatever is in the prompt (criterion c). The pilot's "3-bit PTQ raises indiscriminate
leakage" is a criterion shift with no d' gain; ternary QAT changes neither at matched perplexity.

**Design.** Models: Spectra TriLM / FloatLM / QuantLM (3,4,6,8 bit), 99M-3.9B. Data: existing CounterFact +
NQ-Swap items. Arms per item: relevant-conflict context, irrelevant-neighbour context (same relation,
different subject), no context. Dose: counter-fact sentence repeated 0/1/2/4 times, plus 0/2/8 distractor
sentences (the "feature noise" axis). Measurement: hit = switches to context answer on relevant arm;
false alarm = emits the neighbour's object on irrelevant arm. Compute d' = z(H) - z(FA), c = -(z(H)+z(FA))/2,
and fit a per-model logistic psychometric curve in dose; its 50% point at matched parametric confidence is
a memory-to-context exchange rate. Controls: matched-confidence caliper already in harness; item bootstrap
(10k) CIs; log-linear correction for 0/1 rates.

**Outcomes.** Criterion-only shift for PTQ => leakage is damage to gating, not better reading. d' gain for
any variant => that variant truly reads context better. Equal d' Tri vs Float => ternary's lower recall
does not buy generalization.

**Prediction (falsifiable).** QuantLM-3bit: c shifts toward copying by > 0.3 with d' not higher than
FloatLM; TriLM d' within +-0.15 of FloatLM at matched perplexity. Falsified if PTQ raises d'.

**Cost.** Inference only, about $15.

## Idea 2. Greedy-extraction threshold artifact: probabilistic extraction and member AUC (score 9)

**Hypothesis.** Ternary's "far less verbatim recall" is partly an argmax artifact: memorized continuations
keep strongly elevated probability but drop below top-1. The model stores it but does not say it.

**Design.** Members = passages from the Spectra training corpus; non-members = held-out split of the same
corpus (IID, so no temporal-shift confound; the same leakage-free logic KumoRFM-2 uses for its context
construction). For each passage and each model, one teacher-forced pass gives the exact probability of
the 50-token suffix under greedy / temperature-1 / top-k sampling, hence (n,p)-discoverable extraction
curves without sampling. Also: per-token rank ECDF, member vs non-member AUC using (a) loss, (b) zlib
ratio, (c) FloatLM-minus-TriLM log-likelihood as a same-data reference ratio. Controls: duplicate count in
corpus, zlib compressibility strata, prefix length 32/50/100.

**Outcomes.** Gap shrinks => "says less, knows the same": a knows-vs-says dissociation at the level of
memorization, tying directly to the thesis title. Gap unchanged => ternary weights truly hold less.

**Prediction.** Tri-vs-Float gap shrinks by more than 50% when moving from greedy exact match to
membership AUC or n-at-p=0.5; if unchanged, storage really differs.

**Cost.** Inference only, about $10.

## Idea 3. Matched-perplexity and matched-bits control for the ternary gap (score 8)

**Hypothesis.** Ternary models memorize less mainly because they are weaker language models with fewer
bits, not because ternary training changes the memorize/generalize trade-off.

**Design.** All nine sizes per family. Outcomes: extraction rate (ideas 2 metrics), context following, d'.
Covariates: held-out log-perplexity, total weight bits (1.58 vs 16 per parameter). ANCOVA / item-level
mixed model with family as factor and model size as random slope; report family offset at matched
perplexity (interpolating along the size ladder) with item-bootstrap CIs. Plot memorization per bit.

**Outcomes.** Offset vanishes => "ternary memorizes less" is a capacity statement and should be reported
that way. Offset persists => a genuine training-procedure effect worth a mechanism chapter.

**Prediction.** At matched held-out perplexity the family offset in extraction is below one third of the
raw gap; an offset above one half supports a genuine QAT effect.

**Cost.** About $25 (includes 3.9B inference); no training.

## Idea 4. Counterfactual memorization by construction: IN/OUT biographies crossed with context (score 8)

**Hypothesis.** Memory strength and context use compete: each doubling of a fact's training exposure
lowers the log-odds of following a contradicting context; ternary QAT shifts the exposures-to-memorize
threshold right without changing that slope.

**Design.** Existing synthetic-biography trainer, fp vs ternary QAT, 8 seeds per arm. Each seed holds out a
random half of entities (so every fact is IN for about 4 models and OUT for about 4) and assigns exposure
counts k in {1,2,4,8,16,32,64}. Per-fact counterfactual memorization = mean log-prob(IN) - mean
log-prob(OUT): an exact causal quantity, no influence-function approximation. Then a 2x3 test on every
entity: trained vs novel ("cold-start") entity x supporting / contradicting / irrelevant context.
Mixed-effects logistic: follow_context ~ log2(k) * context_type * arch + (1|fact) + (1|seed).

**Outcomes.** Negative k x context interaction => memory actively suppresses context (competition).
Zero interaction => additive cue combination; recall and context use are independent knobs, which would
explain the pilot (less memorization, no context gain).

**Prediction.** Interaction negative in both families; ternary's 50%-memorization exposure threshold is
at least 2x float's at equal held-out loss. A zero interaction falsifies competition.

**Cost.** 16 tiny runs, about $20-30.

## Idea 5. Pythia exposure-time discontinuity joined to alpha and context use (score 7)

**Hypothesis.** Persistent (non-decaying) memorization appears at a specific training phase; its onset is
preceded by a drop in HT-SR alpha and followed by declining context following under conflict.

**Design.** Pythia 70M-1.4B, about 30 of the 154 checkpoints; training order is fixed and public. For
passages first seen at step s, compare loss just before vs after s against passages not yet seen
(difference-in-differences; this replicates Lesci et al. 2024, the new part is the join). Extract jump
size and decay half-life per (size, step). Join with per-layer alpha at the same checkpoints and with
CounterFact conflict metrics (and d' from idea 1). Panel regression with size fixed effects; lead-lag by
cross-correlation over checkpoints; placebo: passages from a far-future window must show zero jump.

**Outcomes.** Alpha leads half-life => HT-SR is an early indicator of the memorization regime (useful for
HTMuon). No relation => alpha tracks something other than example-level storage.

**Prediction.** Half-life grows monotonically with size and step; alpha decrease leads half-life growth
by at least one checkpoint interval in 4 of 5 sizes. No lead-lag falsifies the HT-SR link.

**Cost.** Inference only, about $30-40; needs streamed slices of the preshuffled Pile.

## Idea 6. Does the lens measure what the model uses? Decode / transfer / control ladder (score 8)

**Hypothesis.** Mid-layer "context support" read by logit and Jacobian lenses is decodable but only partly
causal; the late-layer reversal is a separable memory-writing component, not loss of the context signal.

**Design.** Using the decodability / transfer / behavioural-control distinctions of Heinzerling & Inui:
(1) fit the context-vs-memory direction on CounterFact, test on NQ-Swap (transfer); (2) interchange
intervention: patch mid-layer residuals from a context-following run into a memory-following run of the
same item, against norm-matched random-direction and wrong-item patches (control); (3) project out the
direction and measure the drop in context following (necessity). Report all three per layer. Control for
lens quality: match or covary lens fidelity (KL of lens output to final logits) between TriLM and FloatLM,
plus a null lens fit on a random-init model.

**Outcomes.** High decode, low control => the dual-track "knows vs says" picture is a readout artifact
and claims must be downgraded to decodability. High control => causal licence for the thesis's central
mechanism figure.

**Prediction.** Decoding AUC above 0.9, cross-dataset transfer drops by more than 20 points, patching
flips under 50% of answers. A flip rate above 80% would validate the dual-track reading causally.

**Cost.** Inference with hooks on 99M-1.1B pairs, about $15.

## Idea 7. Question-first vs context-first: early task injection as a causal lever (score 8)

**Hypothesis.** Borrowed from KumoRFM-2 ("inject task information as early as possible" gives sharper
selection of relevant columns and noise robustness): when the question precedes the passage, a causal LM
can encode the passage with the query in view, so relevant uptake rises and irrelevant leakage falls,
most for post-training-quantized models.

**Design.** Same conflict items in three orders: context-then-question, question-then-context,
question-context-question. Measure relevant-context following, neighbour leakage, d' (idea 1), and the
layer at which lens context support first rises. Paired McNemar tests per model; Spectra families plus
QuantLM bit-widths. Control: token-count-matched filler so position distance is equal.

**Outcomes.** Order effect on d' => leakage is a selection failure upstream of the answer; fixable by
prompt format. No order effect => leakage is a late readout failure (consistent with last-40% reversal).

**Prediction.** Question-first raises d' by at least 0.2 and cuts 3-bit QuantLM leakage by one third; no
order effect means a readout, not a selection, failure.

**Cost.** Inference only, under $10.

## Idea 8. Turn the null into a claim: equivalence bounds and a specification curve (score 9)

**Hypothesis.** "Ternary does not use context better" is currently absence of evidence. With pre-set
equivalence bounds and all defensible metric choices it becomes a positive equivalence result.

**Design.** Pre-register the smallest effect of interest (+-3 points of context following). Item-level
mixed-effects logistic (random item, random size slope); TOST equivalence test on the family effect.
Specification curve over about 48 analysis choices: dataset (CounterFact / NQ-Swap), confidence caliper
width, first-token vs full-answer scoring, prefix length, greedy vs probabilistic scoring, with/without
neighbour-leakage exclusion. Power analysis from pilot variance to set item counts for the 1.1B-3.9B runs.

**Outcomes.** Equivalence holds across specifications => strong negative result: quantization-aware
training reduces recall but does not buy contextual generalization. Fails => report as inconclusive and
buy more items rather than more models.

**Prediction.** The 90% CI of the family effect lies inside +-3 points in at least 80% of specifications;
if under half, the pilot null is analysis-dependent.

**Cost.** About $0-5: reanalysis of existing outputs plus fill-in runs.

---

Suggested one-night bundle (about $60): ideas 8 + 2 + 1 + 7 share the same forward passes on the Spectra
ladder; idea 3 is a regression on their outputs; idea 6 on the three smallest pairs.
