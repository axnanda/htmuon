# lens-superposition-adversarial

Lens: superposition, feature geometry and adversarial examples. Links between superposed features, memorized exceptions and adversarial fragility; cheap toy-model and LM tests.
Written 2026-12-10. Nothing below has been run; every number in a "Prediction" line is a pre-registered guess, not a result.

## Sources: what was and was not fetched

Fetched (arXiv abstract pages only, not full text):

- **2604.12596, KumoRFM-2: Scaling Foundation Models for Relational Learning** (the URL in the user request). Pre-trained foundation model for relational (multi-table) data; supports in-context learning and fine-tuning; pre-trained on synthetic and real data across row, column, foreign-key and cross-sample axes; "injects task information as early as possible, enabling sharper selection of task-relevant columns and improved robustness to noisy data"; 41 benchmarks, up to 8% over supervised and foundation baselines; holds up under cold start and noisy data; few-shot model beats supervised approaches, fine-tuning improves further; scales to billion-scale data. It is not about superposition or adversarial examples. The loose link used here (idea 7) is early task injection and in-context use versus stored knowledge.
- **2612.06321, "Linear? Representation? Hypothesis?"** Organizes uses of the linear representation hypothesis into seven categories with assessment criteria (the abstract does not list the seven, so they are not enumerated here). Evidence broadly supports linear decodability; findings are more variable for geometry, transfer and behavioral control. Their number-representation experiments find accurate decoding, limited transfer across prompts, and unsuccessful interventions based on probe predictions. Directly on-lens; used in idea 5.
- **2611.11460v1, Identifiable alignment of unpaired representations (NGMA).** Argues Euclidean/spherical geometry is an arbitrary choice for aligning two models; under a manifold hypothesis the pullback of the data metric is a distance both models share; alignment is identifiable iff the data distribution breaks every symmetry of the data manifold; coupling is the unique Gromov-Wasserstein optimum; tested on image models and single-cell models. Partly on-lens (feature geometry); used only as motivation in bonus idea 9.
- **2612.04288v1, PENNe** (machine-learned interatomic potential for biomolecules). Off-lens. Not used.
- **2610.12871, ROSETTA** (training-free cross-modal alignment; relative transformation between encoders is a rotation in whitened feature space; low-rank cross-covariance). Off-lens apart from a weak echo in bonus idea 9 (whitened Procrustes). Not otherwise used.

NOT fetched:

- **LessWrong post** `.../confirming-claims-of-superposition-and-adversarial-examples-1`. www.lesswrong.com is outside this session's allowed network domains (WebFetch: host does not resolve; proxy reports the host as not allowed). Nothing about its content is described or assumed below; only the title implied by the URL slug is known. To use it, www.lesswrong.com has to be allowed in the session's network settings.

Background used from memory, not re-fetched this session (check before citing): Elhage et al. 2022, Toy Models of Superposition (ReLU-output toy model, feature dimensionality, the remark that superposition and adversarial vulnerability go together); Henighan et al. 2023, Superposition, Memorization and Double Descent (datapoint features versus generalizing features in finite data); Ilyas et al. 2019 (non-robust features and transfer).

## Working conjecture that ties the pilot together

Memorized content is long-tail features packed in superposition, and recall depends on precise interference cancellation (small weights and bias margins keeping inactive features silent). Context use is a separate, low-interference routing circuit. If that is right, then:

- ternary QAT truncates the tail (less verbatim memory) without touching the routing circuit (no context gain);
- post-training quantization breaks cancellation without retraining, giving false-positive feature firing (indiscriminate context leakage) and, at ternary precision, collapse;
- memorized answers should be adversarially fragile in a specific way: they flip to neighbouring entities' answers.

Ideas 1-3 test the three bullets directly. Ideas 4-8 test what the conjecture implies for alpha, for the "knows" direction, and for training.

---

## Idea 1. Quantization error as a weight-space adversary: does norm-matched noise reproduce PTQ's indiscriminate context leakage?

**Hypothesis.** The pilot's 3-bit PTQ leakage is generic interference unmasking: weight error breaks the cancellation that keeps superposed features silent, so context tokens leak into outputs regardless of relevance. The structure of the quantizer is irrelevant.

**Design.**
- Models: Spectra FloatLM 560M and 1.1B and their QuantLM 3/4/6/8-bit versions.
- Data: existing CounterFact + NQ-Swap conflict sets with the neighbour-leakage control.
- Manipulation, with dW = Q3(W) - W computed per matrix and applied to FloatLM: (a) true PTQ; (b) Gaussian noise with matched per-matrix Frobenius norm; (c) entry-permuted dW (same marginal, structure destroyed); (d) scaled error, lambda in {0.25, 0.5, 0.75, 1, 1.5}; (e) error applied to one family only: MLP-in, MLP-out, attention QK, attention OV, embedding/unembedding; (f) one adversarial step in weight space at the same norm (gradient ascent on leakage).
- Measurement: context-following on conflicts, leakage on neighbour prompts, MLP activation L0 and kurtosis, attention entropy over context tokens, per-layer logit-lens entropy. Three noise seeds.
- Controls: (b) and (c) separate "amount of error" from "rounding structure"; (e) separates feature storage (MLP) from routing (QK).

**What each outcome means.** (b) and (c) reproduce leakage: generic interference unmasking, and the leakage-versus-lambda curve becomes a readout of the margin distribution. Only true PTQ leaks: rounding structure matters (for example systematic zeroing of small weights). QK-only arm carries it: routing failure (diffuse attention), not superposition.

**Prediction.** (b) and (c) each recover at least 70% of the PTQ leakage increase; leakage is convex in lambda (under 25% of the full effect at lambda = 0.5); MLP-only arms account for more than half; MLP L0 rises by at least 15%; the adversarial step (f) reaches PTQ-level leakage at no more than 0.3 of the norm.

**Cost.** Inference only, about 40 weight variants x 2 sizes x ~3k prompts: 3-5 GPU-hours (~$10).

## Idea 2. Zipf-feature toy under fp, ternary QAT and PTQ: which features die first?

**Hypothesis.** With limited width, frequent features get dedicated near-orthogonal directions and the long tail is packed in superposition. Ternary QAT truncates the tail but keeps head features intact; post-hoc ternarization breaks cancellation for every superposed feature (collapse); 3-bit PTQ produces false positives (leakage). One mechanism covers all four pilot facts.

**Design.**
- Model: ReLU-output toy x_hat = ReLU(W^T W x + b), n = 1024 features, m in {32, 64, 128}; feature probability p_i proportional to i^(-1.1); plus a finite-data variant (T fixed samples) for memorized datapoints.
- Arms: fp; ternary QAT (absmean quantizer, straight-through estimator, learned scale); fp then ternarized post hoc; fp then 3/4-bit PTQ. Five seeds.
- Measurement: number of represented features (norm of W_i above 0.5) by frequency rank; per-feature loss; feature dimensionality D_i; false-positive rate (output above 0.1 for inactive features); adversarial L2 radius per feature (PGD); alpha of the W W^T spectrum.
- Controls: fp with m reduced to match the ternary bit budget (separates "fewer bits" from "ternary geometry"); fp trained with weight noise matched to quantization noise.
- LM follow-up at zero extra compute: in existing harness outputs, bin CounterFact items by subject popularity and verbatim-recall items by n-gram frequency, and check whether the TriLM deficit concentrates in the tail.

**What each outcome means.** Tail truncation only: the pilot is a superposition-capacity effect. Uniform degradation: ternary is just a smaller model. Bits-matched fp behaves identically: nothing is ternary-specific.

**Prediction.** Ternary QAT represents at least 30% fewer tail features than fp at equal m with head-feature loss within 5%; post-hoc ternarization raises loss at least 10x with false-positive rate above 20%; 3-bit PTQ keeps head loss within 10% but at least doubles false positives; in the LMs the TriLM-FloatLM accuracy gap in the bottom popularity tercile is at least 2x the top-tercile gap.

**Cost.** CPU, under an hour; LM part reuses existing outputs. $0-2.

## Idea 3. Recalled versus context-copied answers: adversarial radius and where the flips land

**Hypothesis.** A parametric fact is read out of a crowded superposed entity code, so its nearest decision boundary is a neighbouring entity's attribute. A context-copied answer is routed by attention and breaks differently. At matched confidence, recall is more fragile and its adversarial flips land on neighbours' answers.

**Design.**
- Models: Spectra FloatLM and TriLM, 99M to 1.1B.
- Data: 500 matched-confidence pairs from the harness. M: fact answered from memory with no context. C: answer supplied by context for a fact the model does not know (or a counterfactual). Matched on final logit margin within 0.25 nats.
- Manipulation: PGD on the residual stream at the subject-final token (25/50/75% depth) and on input embeddings; binary search for the minimal L2 norm that flips top-1; random-direction line search as baseline.
- Measurement: relative radius eps_adv / norm(h); anisotropy eps_rand / eps_adv (compared with the sqrt(d) linear baseline); flip-target category: (i) answer of one of the 10 nearest subjects by embedding cosine, (ii) a context token, (iii) other; logit-lens / J-lens readout of the perturbation direction.
- Controls: matched margin, same template, matched answer-token frequency, neighbour sets fixed before running.

**What each outcome means.** M more fragile and flipping to neighbours: memorized facts sit in crowded superposition, and fragility is the price of recall. C more fragile: the routing circuit is the weak link, consistent with late-layer reversal. No difference: fragility is set by readout margin alone.

**Prediction.** FloatLM: median relative radius for M is at most 0.5x that for C at mid-depth; at least 30% of M flips land on a neighbour's answer versus under 5% for C; TriLM narrows the M-C gap by at least a third; fragility of M rises as subject popularity falls (Spearman at most -0.3).

**Cost.** 500 pairs x 4 models x 3 layers x ~200 forward/backward passes: 4-6 GPU-hours (~$12).

## Idea 4. Is HT-SR alpha a superposition-load meter? Calibrate in toys, then read 154 Pythia checkpoints

**Hypothesis.** A layer's alpha is controlled by how many features share each dimension and by whether the layer stores datapoints or features. Datapoint-memorizing solutions give spike-plus-bulk spectra (poor power-law fit); feature solutions give heavy tails with 2 < alpha < 4.

**Design.**
- Toy as in idea 2 with n = 4096, m = 256 (256 eigenvalues per spectrum); sweep sparsity S in {0.7, 0.9, 0.97, 0.99, 0.997} and train-set size T in {300, 1k, 3k, 10k, 100k, infinite} through the double-descent region; fp and ternary QAT; five seeds.
- Measurement: alpha (power-law fit with KS distance reported), stable rank, mean feature dimensionality, features per dimension, train/test loss.
- LM step: per-layer alpha for all 154 Pythia checkpoints (weights only), aligned with onset of verbatim memorization measured with a small probe set at ~20 checkpoints.
- Controls: random-init and shuffled-weight baselines; fits only on matrices with at least 200 eigenvalues; report KS distance so that non-power-law spectra are not silently fitted.

**What each outcome means.** alpha tracks features per dimension: the group's alpha becomes a mechanistic quantity and the pilot's 3.7 versus 4.0 is a statement about packing. alpha tracks only T: alpha is a memorization-regime detector. Neither: alpha and superposition are orthogonal and the thesis should not explain one with the other.

**Prediction.** Spearman(alpha, features per dimension) at most -0.8 across the sparsity sweep; in the small-T regime the power-law fit fails (KS above 0.15) or alpha exceeds 4.5, crossing into 2-4 just after the double-descent peak; ternary QAT lowers alpha by 0.2-0.5 at equal test loss with no increase in features per dimension, which would make the pilot's heavier tail a quantizer effect rather than extra packing.

**Cost.** Toys on CPU or one GPU-hour; Pythia weight SVDs on CPU (~2 h); memorization probes ~2 GPU-hours. $5-8.

## Idea 5. Audit the "knows" direction: decodable, transferable, or causal?

**Hypothesis.** The mid-layer context-support signal in the knows-versus-says analysis is linearly decodable but neither transfers nor steers behaviour, the pattern the LRH paper reports for number representations. If so, the late-layer "reversal" is not the reversal of a causal variable.

**Design.**
- Models: Spectra FloatLM/TriLM 560M and 1.1B.
- Probes: per-layer logistic probes on the final-token residual for "the model will output the context answer".
- Tests: (1) decodability, AUC per layer against a shuffled-label control task; (2) transfer, CounterFact to NQ-Swap, across prompt templates, and FloatLM to TriLM through a Procrustes map fit on unrelated text; (3) control, add alpha x direction (alpha in {1, 2, 4, 8} residual SDs) on items where memory wins and measure flips to the context answer, comparing probe direction, difference-of-means direction, random direction, and the J-lens direction for the context-answer token.

**What each outcome means.** Decodable, transferable and controlling: "knows" is a causal variable and the reversal is a real late computation worth localizing. Decodable only: the dual-track claim has to be stated as a decodability claim. J-lens direction steers where the probe does not: J-space is the right operationalization for the thesis.

**Prediction.** Mid-layer AUC at least 0.90; cross-dataset AUC falls by at least 0.15; probe-direction steering flips under 10% of memory-wins items at alpha up to 4, while the J-lens direction flips at least 3x as many; cross-model probe transfer below 0.6 AUC.

**Cost.** Activation caching, probes and steering sweeps: 3-4 GPU-hours (~$8).

## Idea 6. Does adversarial training turn memory loss into context use? (biography trainer)

**Hypothesis.** Embedding-space adversarial training reduces superposition and therefore memorization of singleton biographies; unlike ternarization it also raises context use, because copying from context is the low-interference way to produce the answer. Alternative, consistent with the pilot: it only deletes memory.

**Design.**
- Existing from-scratch synthetic-biography trainer, fixed architecture and data.
- Arms: fp; ternary QAT; fp + embedding-space PGD (3 steps, epsilon in {0.01, 0.03, 0.1} x mean embedding norm); fp + Gaussian embedding noise at matched norm; fp + weight decay tuned to match the PGD arm's clean loss. Three seeds.
- Measurement: verbatim recall of singleton versus repeated biographies; context-following under conflict; held-out-entity in-context accuracy; participation ratio of entity representations; alpha; adversarial radius (idea 3 metric).

**What each outcome means.** Recall down and context-following up: robustness, not capacity, moves the memorize/generalize balance, which is a training-side lever. Recall down and context flat: two independent superposition-reducing interventions both fail to buy context use, supporting "the context circuit is not capacity-limited; it is set by data statistics".

**Prediction.** At the epsilon that costs under 5% clean loss, singleton verbatim recall falls at least 30% (relative) and conflict context-following rises at least 10 points; matched Gaussian noise produces under a third of either effect.

**Cost.** 15 tiny training runs plus evaluation: 6-10 GPU-hours (~$20).

## Idea 7. Early task injection (motivated by the KumoRFM-2 abstract): question-first versus context-first under knowledge conflict

**Hypothesis.** When the question precedes the context, context tokens can encode only the task-relevant attribute (low-rank, low-interference). Context-first forces all attributes to be held in superposition until the question arrives, so the parametric prior wins more often and the late reversal is larger.

**Design.**
- Models: Spectra FloatLM/TriLM 99M to 3.9B, inference only.
- Data: NQ-Swap and CounterFact conflicts in question-first and context-first orders, each with K in {0, 2, 5} distractor sentences.
- Measurement: context-following; layerwise context support (logit lens / J-lens) and size of the late reversal; participation ratio of the residual at the context-answer token; attention mass from the final token to the answer span.
- Controls: token count equalized with neutral filler; question repeated after the context in the question-first order so recency is matched; same items across orders.

**What each outcome means.** Question-first helps and compresses the answer-token code: the failure is a write-time selection problem, addressable by prompt or architecture. No effect once recency is controlled: the failure is at readout, which strengthens the reversal story.

**Prediction.** Question-first adds at least 8 points of context-following at 99M-560M and at most 3 points at 3.9B; the gain grows with K; participation ratio at the answer token is at least 15% lower; late-layer reversal magnitude shrinks by at least 25%.

**Cost.** Under 1.5 GPU-hours (~$3). Caveat: prompt-order effects in retrieval-augmented prompts are already documented; the new parts are the rank/interference measurement and the size dependence.

## Idea 8. Does ternary QAT move the datapoint-to-feature transition N*?

**Hypothesis.** In finite data a model first stores individual biographies as datapoint features, then switches to attribute features once N exceeds its datapoint capacity, with a double-descent bump at the switch. Ternary QAT lowers datapoint capacity, so the switch N* occurs at smaller N: ternary generalizes earlier in N even though it shows no context advantage at large N.

**Design.**
- Biography trainer; N in {250, 500, 1k, 2k, 4k, 8k, 16k, 32k} biographies; fixed model; arms fp, ternary QAT, fp with width reduced to match bits; three seeds.
- Measurement: train verbatim recall; test loss on held-out biographies (the double-descent curve); held-out-entity in-context accuracy; variance of entity representations explained by attribute labels versus by entity identity (linear R-squared); alpha. N* defined as the test-loss peak / R-squared crossing.

**What each outcome means.** N* shifts: reduced memorization under ternary is a regime change visible only at intermediate data scale, which the Spectra-scale pilot cannot see. No shift and uniformly worse: pure capacity loss. Shift reproduced by bits-matched fp: about bits, not ternary geometry.

**Prediction.** N*(ternary) is at most 0.5 x N*(fp); in the window between them ternary beats fp by at least 10 points on held-out in-context accuracy; bits-matched fp lands within 25% of the ternary N*.

**Cost.** 72 tiny runs: 8-12 GPU-hours (~$25).

## Bonus idea 9 (lower priority). Transfer of adversarial and steering directions between FloatLM and TriLM, Euclidean versus output-pullback geometry

**Hypothesis.** Directions that flip memorized facts exploit model-specific packing and do not transfer between FloatLM and TriLM. The context-support direction is data-determined and does transfer, but only when alignment uses the output-induced (Jacobian pullback) metric instead of Euclidean distance. Motivated by the NGMA abstract's claim that Euclidean geometry is an arbitrary choice for cross-model alignment; pairs exist here (same tokenizer and data), so only the metric idea is borrowed, not the unpaired method.

**Design.** Same tokens through both models; Procrustes fit in (a) raw residual space, (b) whitened space, (c) J-lens coordinates. Transfer idea-3 adversarial directions and idea-5 steering directions; report flip rates relative to within-model.

**Prediction.** Memorized-fact adversarial directions keep under 20% of their flip rate after transfer under any alignment; context-support steering keeps at least 50% under (c) and under 25% under (a).

**Cost.** 2-3 GPU-hours on top of ideas 3 and 5.

## Suggested order for one $100 night

Ideas 2 and 4 first (CPU). Then 1, 3, 5, 7 (inference, about $35 together). Spend the remainder on 6 or 8.
