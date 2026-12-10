# paper-lw-superposition-adversarial-extend

Assigned source: LessWrong, "Confirming claims of superposition and adversarial examples"
(https://www.lesswrong.com/posts/TRe3CxDirbjPC7bQg/confirming-claims-of-superposition-and-adversarial-examples-1)

## 0. Source status: the post itself was NOT read (source_ok = false)

- `www.lesswrong.com` is outside this session's allowed network domains. curl through the proxy returned
  HTTP 403 and WebFetch returned ENOTFOUND. No mirror was tried. To read the post, the host has to be
  allowed in the session's network settings.
- What follows about the post comes only from a web-search result summary (the search tool warned its
  snippets were partly garbled). Treat it as unverified:
  - There are two posts with this title. The first (`rwu73dCE3uWjieijK`) reportedly reproduces "all three
    core claims of Stevinson et al. from their toy classifier setting": PGD attacks agree with the
    theoretically optimal perturbations; toy models without superposition are less vulnerable; robustness
    falls monotonically as superposition increases. Done in the Second Look Summer Fellowship.
  - The assigned post (`TRe3CxDirbjPC7bQg`) is reportedly the follow-up that reproduces the paper's
    vision-transformer experiments: on every dataset, more superposition makes attacks line up more
    closely with class-vector geometry; adversarial training increased robustness, but the authors could
    not measure a change in geometry with the paper's methods.
  - No numbers, code links or caveats from the post are known to me.
- Note for the orchestrator: the URL relayed as the user request, arXiv:2604.12596, is "KumoRFM-2: Scaling
  Foundation Models for Relational Learning" (Hudovernik et al.), a relational-data foundation model. It is
  a different paper from this assigned source; this file covers only the assigned step.

## 1. What I did read (arXiv, fetched 2026-12-10)

### Stevinson, Prieto, Barsbey, Birdal, "Adversarial Attacks Leverage Interference Between Features in Superposition", arXiv:2510.11709 (v2, June 2026). This is the paper the posts replicate.

- Claim: superposition (more features than dimensions, hence non-orthogonal directions) is a sufficient,
  not necessary, cause of adversarial vulnerability. Pathway: input correlations constrain feature
  geometry, geometry fixes interference patterns, interference dictates the optimal perturbation
  `delta ∝ W_e^T (w_k − w_j)`, and shared geometry across models yields transfer.
- Synthetic setting (argmax task, bottleneck m < k classes): PGD perturbations align with the
  theoretical optimum (cosine > 0.92); transfer rises from 5% to 98% as geometry converges across models;
  with m = k there were zero successful adversarial examples in 1000 attempts; with m fixed, robust
  accuracy falls monotonically in k/m; a class vector constrained to be orthogonal is left unperturbed.
- ViT setting: 12-layer ViT (patch 4, 6 heads, d = 384) trained from scratch on CIFAR-10/100, STL-10,
  TinyImageNet, with a linear bottleneck before the classification head, m/k ∈ {0.2, 0.3, 0.5, 1.0},
  5 seeds. Attacks: l_inf and l_2 PGD, step eps/4, 50 steps, 5 restarts.
- Metric: correlation `rho-bar` between the latent attack profile r (latent shift projected on class
  vectors) and the input-space profile a, excluding source and target. At eps = 2/255, from m/k = 0.2 to
  1.0: CIFAR-10 0.89 → 0.16; CIFAR-100 0.61 → 0.34; STL-10 0.83 → 0.18; Tiny-IN 0.52 → 0.33. On CIFAR-10
  mean absolute interference I goes 0.61 → 0.12 and cross-seed consistency kappa 0.99 → 0.80 (clean
  accuracy 58.7% → 89.3%).
- Without a bottleneck: raising weight decay lowers the effective dimension (PCA, 95% variance) and
  raises `rho-bar`. Their reading: "standard regularisation may inadvertently create adversarial
  vulnerabilities."
- Stated limits and future work: mostly simplified models; features with known labels only (intermediate
  layers would need SAEs); "characterising how adversarial training reshapes feature geometry" is listed
  as future work. Code: https://github.com/Stevinson/adversarial-mechinterp

### Gorton and Lewis, "Adversarial Examples Are Not Bugs, They Are Superposition", arXiv:2508.17456 (related; abstract, intro, discussion read)

- Four lines of evidence: theory; in toy models superposition controls robustness; in toy models
  adversarial training controls superposition; in ResNet18 adversarial training controls superposition
  (robust models get better SAE reconstruction; adversarial examples raise L0).
- Their own caveats: proxies for superposition; cannot intervene on superposition in real models; models
  with equal superposition but different structure differ in L2 robustness.

## 2. Bridge to the thesis

A language model stores far more facts than it has dimensions, so facts are in superposition. A
knowledge-conflict context is a naturally occurring perturbation that tries to move one fact. The
Stevinson account says what else must move: everything that interferes with it. That gives the thesis
three things it lacks: (a) a quantitative predictor of *where* context leaks (interference geometry),
(b) a causal knob (facts per dimension, weight decay) with a published dose-response curve, and (c) a
reason to read HT-SR alpha as an effective bottleneck ratio. The pilot result "3-bit PTQ raises
indiscriminate leakage" is exactly a claim about attack-profile structure and can be tested as one.

## 3. Ideas

### Idea 1. Context-influence kernel: is leakage just interference? (score 9)
- Hypothesis: counterfactual context about subject s changes answers about subject s' in proportion to
  their representational overlap. Models differ in the sharpness of this kernel. PTQ leakage is a
  flattened kernel (geometry-blind), not a shifted one.
- Design: Spectra TriLM / FloatLM / QuantLM(3,4,8-bit), 99M–1.1B, existing CounterFact harness with
  neighbour prompts. For each (s, s') pair: cosine of mid-layer subject-token residuals inside the PCA-95%
  subspace; outcome = leak (neighbour answer switches to the counterfactual object). Paraphrases of s
  supply the high-similarity end of the same curve. Logistic fit per model within matched-confidence bins.
  Controls: shuffled pairs; unembedding-similarity of the two answers as a covariate (rules out "similar
  tokens get boosted").
- Outcomes: positive slope everywhere, steeper in the family that "generalizes" = context use is
  proximity in representation, and paraphrase-following and leakage are one phenomenon. Flat kernel in
  QuantLM-3bit = PTQ damage is binding failure, not interference.
- Prediction: slope > 0 (p < 0.01) for FloatLM and TriLM; QuantLM-3bit slope ≤ half of FloatLM's with a
  higher intercept. A flat FloatLM kernel falsifies the interference account for in-context override.
- Cost: inference only, about 2 GPU-hours, under $5.

### Idea 2. Superposition-pressure sweep in the biography trainer (score 9)
- Hypothesis: leakage and adversarial flippability of memorized facts are caused by facts-per-dimension
  pressure; ternary QAT behaves like a multiplicative loss of effective width.
- Design: from-scratch synthetic-biography models, d_model fixed, number of entities N swept so
  N/d ∈ {0.25, 1, 4, 16, 64}; fp vs ternary QAT; 3 seeds. Entity labels are known, so interference is the
  off-diagonal mass of the entity-vector Gram matrix (no SAE needed, as in the paper). Measure recall,
  conflict context-following, neighbour leakage, embedding-space PGD robust accuracy, alpha.
  Control: fix N and vary d (separates superposition from capacity, mirroring the paper).
- Outcomes: a monotone curve transfers the paper's toy result to an LM. The horizontal offset between
  the fp and ternary curves is a number: the "superposition tax" of ternary weights. No offset means
  ternary's lower verbatim recall is not a capacity-for-superposition effect.
- Prediction: leakage and PGD success rise monotonically in N/d and are near zero for N ≤ d; the ternary
  curve equals the fp curve shifted by a constant factor of 2–8x in N/d.
- Cost: about 40 tiny runs, 8–10 GPU-hours, roughly $20.

### Idea 3. Robust radius of a fact vs context-following (score 8)
- Hypothesis: if context overrides memory by exploiting interference, the facts that flip under a small
  embedding-space perturbation are the facts that follow counterfactual context, and the perturbation
  direction matches the linearized optimum `J^T (w_new − w_old)` (the paper's formula with the J-lens
  Jacobian in place of W_e).
- Design: Spectra 99M–560M (three families) and Pythia-160m; 2k CounterFact items. L2 PGD (50 steps,
  5 restarts) on subject-token embeddings toward the counterfactual object; minimal epsilon per item;
  cosine between PGD direction and the Jacobian prediction; AUC of epsilon for predicting
  context-following inside closed-book-confidence bins.
- Outcomes: high alignment + predictive epsilon = context use is interference exploitation. High
  alignment + AUC ≈ 0.5 = context is routed by attention, a separate mechanism from the fact's basin.
- Prediction: median cosine > 0.6; AUC > 0.65 within bins; QuantLM-3bit has the smallest radii.
- Cost: about 5 GPU-hours, $10.

### Idea 4. HT-SR alpha as the effective bottleneck ratio (score 8)
- Hypothesis: alpha measures the self-induced bottleneck the paper obtains with weight decay. Lower
  alpha = lower effective dimension = more interference = more leakage.
- Design: every Spectra size and family plus Pythia sizes. Per layer: alpha, PCA-95% effective dimension
  of answer-position residuals, mean absolute cosine among 2k answer vectors, leakage, verbatim recall.
  Controls: a ternary random-matrix null for alpha; partial correlations controlling parameter count.
- Outcomes: if it holds, the thesis gets a weight-only predictor of leakage. The pilot's TriLM alpha of
  3.7 vs 4.0 then predicts TriLM has the lower effective dimension; if TriLM instead has higher
  effective dimension, alpha is not a superposition proxy for ternary weights and needs its own null.
- Prediction: Spearman(alpha, effective dimension) > 0.5 across models; alpha negatively correlated with
  leakage after matching confidence.
- Cost: inference and SVD, 2 GPU-hours, under $5.

### Idea 5. Superposition onset in Pythia checkpoints (score 8)
- Hypothesis: memorization starts to interfere only once the number of known facts exceeds the
  representation's effective dimension; leakage and the late-layer reversal of context support appear at
  that crossing.
- Design: Pythia-70m and 160m, all 154 checkpoints. Series: closed-book-known CounterFact facts,
  effective dimension, answer-vector interference, conflict-following, neighbour leakage, logit-lens
  reversal depth, alpha. Change-point detection; compare the ordering of change points in both sizes.
- Outcomes: crossing-then-leakage in both sizes = capacity-driven interference. Leakage first = leakage
  is not a capacity phenomenon and the superposition account does not explain it.
- Prediction: the leakage change-point follows the crossing within 10% of training steps in both sizes,
  and the larger model crosses later.
- Cost: about 6 GPU-hours, $12.

### Idea 6. Do leak patterns transfer across weight formats? (score 8)
- Hypothesis: the paper says data correlations fix interference geometry, which is why attacks transfer.
  TriLM and FloatLM share data and tokenizer, so they should leak on the same subject pairs; ternary
  changes how much, not where.
- Design: reuse stored per-pair leak outcomes and answer-vector cosine matrices for TriLM, FloatLM,
  QuantLM at each size; Pythia as the different-data control. Cross-model consistency of interference
  matrices (the paper's kappa) and phi-correlation of leak indicators within confidence bins, against a
  permuted-pair null.
- Outcomes: shared pattern = memorization geometry is a property of the data, and format only sets the
  amount. No sharing between FloatLM and TriLM = ternary training rearranges what interferes with what.
- Prediction: correlation ordering FloatLM–QuantLM > FloatLM–TriLM > FloatLM–Pythia, all above null.
- Cost: mostly reanalysis, under 1 GPU-hour, about $2.

### Idea 7. Does conflict-robust training de-superpose, or reroute? (score 7)
- Hypothesis: Gorton and Lewis say robustness training reduces superposition; the replication reportedly
  saw robustness without a measurable geometry change. In an LM, conflict-robust training buys
  robustness by attention routing and leaves fact geometry untouched.
- Design: biography trainer at N/d = 8. Add a fraction p ∈ {0, 0.1, 0.3} of conflict contexts (context
  must win) plus distractor contexts about other entities (must be ignored). Measure leakage, PGD
  robustness, entity Gram interference, effective dimension, alpha, facts stored, attention to context.
- Outcomes: robustness with unchanged geometry reproduces the reported null with labelled features and
  locates the effect in routing. A joint drop in interference and in facts stored supports the
  capacity-for-robustness trade-off.
- Prediction: leakage falls ≥ 50% while Gram interference changes < 10% and recall is unchanged.
- Cost: about 20 tiny runs, 5 GPU-hours, $10.

### Idea 8. Reversal depth tracks the representational bottleneck (score 7)
- Hypothesis: the late-layer reversal of context support (Jin et al.) happens where the residual
  stream's effective dimension collapses toward the readout, so memory and context answers interfere.
- Design: 12+ Spectra and Pythia models on NQ-Swap and CounterFact. Per layer: J-lens support for
  context vs memory answer, PCA effective dimension, per-layer alpha, and the spread of the context-induced
  shift over bystander answers correlated with answer-vector geometry (the paper's rho-bar).
- Outcomes: aligned depths = "knows but does not say" is a compression effect that width or a lookup
  layer should remove. Unrelated depths = the reversal is a learned prior-reassertion circuit.
- Prediction: Spearman > 0.6 between reversal-onset depth and effective-dimension-collapse depth across
  models, and rho-bar rises after the reversal. Below 0.3 rejects the compression explanation.
- Cost: inference only, 3 GPU-hours, about $6.

## 4. Suggested order

6 and 4 first (near-free reanalysis), then 1, then 2 (the only causal test), then 3, 5, 8, 7.
Total for all eight: about $70 of GPU.
