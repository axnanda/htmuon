# lens-htsr-optimizers: do weight spectra or the optimizer control memorize-vs-generalize?

Date: 2026-12-10. Lens: HT-SR weight spectra and optimizers (SGD vs Adam vs Muon / HTMuon).

## Source status

Requested source: https://arxiv.org/abs/2604.12596 (fetched: abstract page and full HTML).

**KumoRFM-2: Scaling Foundation Models for Relational Learning** (Hudovernik, Lopez, Kocijan,
Nitta, Lenssen, Leskovec, ...; v1 14 Apr 2026). A pre-trained foundation model for relational
(multi-table) data that supports in-context learning and fine-tuning. Pre-trained on synthetic plus
real data across four axes (row, column, foreign key, cross-sample) with a hierarchical attention
scheme; task information is injected early to select task-relevant columns and drop noisy ones.
Claims: beats supervised and foundation baselines by up to 8% on 41 benchmarks, robust to cold
start, link/feature scarcity and feature noise, first few-shot model to surpass supervised
approaches on common benchmarks, fine-tuning improves it further, scales to billion-row databases.
The authors remark that LLM baselines are competitive only where data leakage / memorization is
suspected.

Relevance, stated honestly: the paper is **not** about memorization mechanisms, weight spectra or
optimizers (a keyword search of the HTML for "optimizer", "AdamW", "Muon" returned nothing). What it
gives this lens is a framing: two routes to the same prediction, in-context (labels in the context)
versus in-weights (fine-tuning / supervised training), and the claim that the in-context route wins
when pre-training task diversity is high. Idea 4 borrows that framing. All other ideas come from the
thesis context.

Other thesis sources, abstracts only (fetched):
- 2612.06321, Heinzerling and Inui, "Linear? Representation? Hypothesis?": seven distinct LRH claims;
  decoding is well supported, transfer across prompts and behavioural control much less. Used as a
  control requirement in idea 8 (test transfer, not just decodability).
- 2610.12871, ROSETTA: independently trained encoders differ by a rotation in whitened feature
  space; cross-covariance has low effective rank. Motivates idea 8.
- 2611.11460v1, "Identifiable alignment of unpaired representations" (NGMA, pullback metric,
  Gromov-Wasserstein). Possible unpaired fallback for idea 8.
- 2612.04288v1, PENNe (machine-learned interatomic potential): not relevant to this lens.
- The LessWrong post was not fetched (no time); nothing here relies on it.

Assumption to verify before running: HTMuon's update is taken to be U diag(sigma^p) V^T with
p = 0.125 (inferred from the repo README title "Heavy-Tailed Spectral Correction" and the
`--power 0.125` flag; I did not read the optimizer code). Under that reading p = 0 is Muon (all
singular values of the update set to 1) and p = 1 is a normalized SGD-momentum-like update, so p is
a continuous "spectral filter" dial. Prior work cited below (Raventos et al. 2023 on task diversity;
LASER, Sharma et al. 2023; "Muon outperforms Adam in tail-end associative memory learning", 2025;
Pythia / PolyPythias) is from memory and was not re-fetched.

---

## Idea 1. Memorization gain of msign: gradient spectra, no training (score 9)

**Hypothesis.** Gradients produced by one-off facts (to-be-memorized items) are high-rank and lie in
the spectral bulk of the weight matrix; gradients from generic text are low-rank and aligned with
the top singular directions. Muon's orthogonalization therefore gives memorizing directions a larger
share of every step than SGD would, and HTMuon (p = 0.125) gives them less than Muon.

**Design.** Models: Pythia-70m and 160m at about 6 checkpoints (early, middle, final). Data: two
loss-matched, length-matched batch types: (a) never-seen canaries and rare CounterFact facts with
low model probability (a memorized item has near-zero gradient, so use items still to be learned);
(b) fresh generic text. Per 2D weight: gradient stable rank, energy overlap with W's top-k singular
subspace, and the update share r(p) = <U S^p V^T, G_mem> / <U S^p V^T, G_gen> for the mixed-batch
gradient, p in {0, 0.125, 0.5, 1}. Functional check: take one real step per p with matched update
norm and record the loss drop on each batch type. Controls: token-count and loss matching, shuffled
batch labels, random-matrix baseline for stable rank.

**Outcomes.** Ratio well above 1: the spectral filter of the optimizer is a direct, computable
memorization amplifier, and HTMuon's power is a principled knob. Ratio near 1: optimizers differ in
speed only; look elsewhere (data order, weight decay). Ratio below 1: Muon would favour shared
structure, contradicting the tail-end associative memory account.

**Prediction.** r(0)/r(1) > 2 in mid and late MLP layers, with p = 0.125 in between; one Muon-style
step lowers canary loss at least 1.5x more than a norm-matched SGD step.

**Cost.** About 1 GPU-hour, under $5.

## Idea 2. Spectral surgery: verbatim memory in the bulk, context use in the tail? (score 8.5)

**Hypothesis.** Verbatim recall of training sequences is stored in the many small singular
directions, while context copying and shared structure use the few large ones. This would explain
the pilot: ternary models lose verbatim memory without gaining context use.

**Design.** Models: Pythia-160m, FloatLM 99M/190M, the synthetic-biography fp model. Per matrix SVD
with three edits: remove the top 1-5% directions; remove bottom directions carrying the same
Frobenius energy; remove random directions with the same energy (control). Measure verbatim recall,
CounterFact closed-book accuracy, matched-confidence conflict following, neighbour leakage and
held-out perplexity, per layer group (early / middle / last 40%).

**Outcomes.** Dissociation as predicted: memorization has a spectral address, and "memorization"
splits into verbatim (bulk) and relational facts (not bulk, consistent with LASER). Equal
degradation: spectral position is not the organizing axis. Reversed: outliers hold memorized
n-grams, so heavier tails would mean more memorization, which changes how the alpha result is read.

**Prediction.** Bulk removal halves verbatim recall while conflict context-following moves by less
than 5 points and CounterFact accuracy holds; top-direction removal breaks context-following first.

**Cost.** About 2 GPU-hours, under $5, inference only.

## Idea 3. The p-dial: Muon (p=0) to HTMuon (0.125) to SGD-like (p=1) (score 8)

**Hypothesis.** The exponent p is a memorization dial. Flatter updates store rare facts in fewer
exposures and tilt conflicts toward memory; heavier-tailed updates favour the shared
copy-from-context circuit.

**Design.** `train_synth.py` (d = 256, 6 layers) with a new Zipfian exposure option (people with 1,
2, 5, 20 bios). Arms: AdamW and p in {0, 0.125, 0.5, 1}, 3 seeds, learning rate tuned per arm on a
3-point sweep. Compare at matched closed-book training loss and only once `incontext` is about 1.
Readouts: closed-book recall by exposure bucket (exposures needed for 50% recall), extraction for
held-out QA, CF conflict preference, leakage, per-layer alpha and stable rank. Controls: same data
order and init across arms; matched-steps comparison reported alongside matched-loss.

**Outcomes.** Monotone in p: the optimizer's spectral filter chooses the route, not just the speed.
Flat: optimizers only change speed. Non-monotone with a sweet spot near 0.125: direct support for
HTMuon's design from a memorization angle.

**Prediction.** Exposures for 50% recall rise monotonically with p (Muon at least 1.5x fewer than
AdamW); memory preference under conflict and final alpha both rise as p goes to 0.

**Cost.** About 8 GPU-hours with sweeps, about $20.

## Idea 4. Does the optimizer move the memorize-to-generalize boundary K*? (score 7.5)

**Hypothesis.** In in-context regression a model switches from memorizing K pre-training tasks to a
general ridge solution at a task-diversity threshold K*. Muon's flat updates keep the memorizing
solution viable longer, raising K*; alpha drops sharply at the switch. (Framing borrowed from
KumoRFM-2: in-context beats in-weights once pre-training diversity is high enough.)

**Design.** Raventos-style setup, 6-layer d = 128 transformer, K = 2^4 ... 2^16 tasks. Optimizers:
SGD-momentum, AdamW, Muon, HTMuon; weight decay on and off; 2 seeds. Measure distance of predictions
to the discrete-prior (memorizing) predictor and to ridge on unseen tasks, the crossing point K*,
and per-layer alpha as a function of K.

**Outcomes.** K* shifts with optimizer: optimizer choice sets how much data diversity is needed
before generalization pays. K* invariant: the data distribution, not the optimizer, controls the
switch (a clean negative result for this lens). Alpha jump at K*: alpha is an order parameter of
the transition.

**Prediction.** K*(Muon) is at least 2x K*(AdamW) with HTMuon in between; alpha falls by more than
0.5 within one octave of K* for every optimizer.

**Cost.** About 6 GPU-hours, about $15.

## Idea 5. Alpha: cause or thermometer? Imposed vs optimizer-induced spectra (score 7.5)

**Hypothesis.** If heavy-tailedness itself controls memorization, forcing a spectrum by projection
should reproduce what an optimizer with the same alpha does. If only the training path matters,
imposed spectra will not move behaviour.

**Design.** `train_synth.py` with AdamW; every 200 steps reshape singular values s -> c s^q with the
Frobenius norm and singular vectors kept: q = 1.15 (heavier), q = 1 (sham SVD and recompose),
q = 0.87 (lighter); 3 seeds. Compare against p-dial arms that end at the same alpha, at matched
loss: closed-book recall, held-out extraction, CF, leakage.

**Outcomes.** Imposed arms match induced arms: HT-SR is a causal control knob. Imposed arms do
nothing: alpha is a readout of the path, and the thesis should talk about update geometry, not
final spectra.

**Prediction.** Imposed-spectrum arms reproduce less than one third of the behavioural gap between
optimizer arms with the same alpha.

**Cost.** About 3 GPU-hours, about $8 (reuses idea 3 runs).

## Idea 6. Alpha as a clock: lead-lag over Pythia's 154 checkpoints (score 7)

**Hypothesis.** Late-layer spectra become heavy-tailed before verbatim recall and parametric
override of context appear; early layers show no such ordering.

**Design.** Pythia-70m and 160m, all 154 checkpoints, extra seeds where available. Per checkpoint:
per-layer alpha and stable rank; verbatim recall on sequences ordered by the training step they
were seen at; NQ-Swap and CounterFact context-following; logit-lens knows-versus-says gap.
Cross-correlate first differences and compare onset steps. Control: sequences not yet seen at that
checkpoint.

**Outcomes.** Alpha leads: a cheap early-warning signal for memorization onset. Alpha lags: it is a
consequence. No relation: drop alpha as an explanatory variable at this scale.

**Prediction.** Cross-correlation peaks at positive lag (alpha first) in the last 40% of layers in
both models, and at zero or negative lag in early layers.

**Cost.** About 4 GPU-hours, about $10, inference only.

## Idea 7. Alpha-matching FloatLM to TriLM (score 7)

**Hypothesis.** The lower verbatim memorization of ternary models comes from lost weight precision,
not from their heavier tail (alpha 3.7 vs 4.0).

**Design.** FloatLM 99M-560M: per layer, power-transform singular values to match the TriLM alpha
for that layer (vectors and norm kept). Controls: Gaussian noise and 3-bit PTQ with the same
Frobenius perturbation. Measure verbatim recall, conflict following, neighbour leakage, perplexity.

**Outcomes.** Small effect: alpha is a symptom of ternary training. Large effect: spectral shape is
sufficient, and spectral shaping (HTMuon-like) becomes a memorization control without quantization.

**Prediction.** Alpha-matching closes under 25% of the Float-Tri verbatim gap at equal perplexity
cost; norm-matched noise closes more.

**Cost.** About 2 GPU-hours, under $5.

## Idea 8. Twin alignment residual (score 6)

**Hypothesis.** Twins trained with different optimizers agree up to a rotation on generalizing
computation but store memorized items in idiosyncratic directions, so the cross-twin alignment
residual is a label-free memorization detector.

**Design.** Reuse idea 3 twins (AdamW vs Muon, same data order). Whiten residual activations, fit
orthogonal Procrustes per layer on generic text. Score per-example residual on closed-book (memory)
versus novel-person (context) prompts. Then transplant rotated activations from one twin to the
other and check the answer survives (transfer, not just decodability, following Heinzerling and
Inui). Control: same-optimizer different-seed twins.

**Outcomes.** Separation: the memory route is path-dependent, the context route is canonical.
No separation: both routes are equally canonical, and optimizer effects are quantitative only.

**Prediction.** AUROC above 0.8 separating memory-route from context-route prompts; transplants
preserve answers for context prompts (over 80%) but not memory prompts (under 50%).

**Cost.** About 1 GPU-hour beyond idea 3, about $3.

---

Suggested first night (about $35): ideas 1 and 2 (inference only), then idea 3, whose runs feed
ideas 5 and 8.
