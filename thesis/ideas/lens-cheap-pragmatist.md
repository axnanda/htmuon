# lens-cheap-pragmatist: eight cheap, high-signal experiments for one $100 GPU night

Written 2026-12-10. Nothing below has been run. All GPU-hour figures are estimates (A100 80GB at
about $2/h), not measurements. Flags marked NEW do not exist yet in the harness; every other flag
was read from the current `argparse` definitions in `/home/user/htmuon/thesis/experiments`.

## Sources: what was actually read

Only arXiv abstract pages were fetched (no full texts). Honest verdict: most of the six links are
not about memorization in language models. I use them as hooks, not as evidence.

| source | fetched | what the abstract says | hook used here |
|---|---|---|---|
| arXiv 2604.12596, KumoRFM-2 (Hudovernik, Lopez, Kocijan, Nitta, Lenssen, Leskovec; Apr 2026) | abstract | Pre-trained foundation model for relational (multi-table) data; in-context learning plus fine-tuning; pre-trains over row, column, foreign-key and cross-sample axes; "injects task information as early as possible" for sharper selection of task-relevant columns and robustness to noisy data; claims up to 8% over supervised and foundation baselines on 41 benchmarks, strong under cold start and noise, few-shot beating supervised; scales to billion-scale data. | Idea 6 (question before vs after the evidence = early task injection); Idea 2 (cold start = an entity with no parametric answer forces reading) |
| arXiv 2612.06321, "Linear? Representation? Hypothesis?" (Heinzerling, Inui) | abstract | Seven categories of linear-representation claims; decodability well supported, geometry/transfer/behavioural control variable; number probes decode well, transfer poorly across prompts, probe-based interventions fail. | Idea 5 (audit of the "knows" track) |
| arXiv 2610.12871, ROSETTA (Lee) | abstract | Relative transform between independently trained encoders is a rotation in whitened feature space; cross-covariance has low effective rank; training-free EM calibration; validated on driving sensors. | Idea 5, cross-model rung |
| arXiv 2611.11460, Identifiable alignment of unpaired representations (Syrota et al.) | abstract | Pullback of the data metric gives a distance shared by any two models of one process; alignment identifiable when the data breaks manifold symmetries; NGMA method. | Idea 5 (pullback/J-space metric instead of Euclidean) |
| arXiv 2612.04288, PENNe (Dick et al.) | abstract | Machine-learned interatomic potential: short-range network plus explicit long-range physics terms; generalizes to larger systems than its training data. | none (off topic) |
| LessWrong post on superposition and adversarial examples | NOT fetched (host blocked by this session's network policy) | unknown; not described | none |

## Budget at a glance

| # | experiment | training? | est. GPU-h | est. $ | score |
|---|---|---|---|---|---|
| 1 | Layer-selective quantization double dissociation | no | 1.5 | 3 | 9 |
| 2 | Context-necessity threshold (synthetic bios) | tiny | 8 | 16 | 9 |
| 3 | Onset of the late reversal over Pythia's 154 checkpoints | no | 4 | 8 | 8 |
| 4 | Base vs instruct twins and block transplant | no | 2 | 4 | 8 |
| 5 | Decodable / transferable / usable audit of the "knows" track | no | 1.5 | 3 | 7 |
| 6 | Ask first or read first (query order x distractors) | no | 1.5 | 3 | 7 |
| 7 | Popularity dose-response at matched confidence | no | 1 | 2 | 7 |
| 8 | Spectral surgery: is recall in the tail or the bulk | no | 2 | 4 | 6 |
| | total | | about 21.5 | about 43 | |

Leaves about half the $100 for repeats, a second seed, and the 1.1B/3.9B confirmations.
Suggested order if the night is cut short: 1, 2 (start in background first, it is the long one), 4, 3, 7, 6, 5, 8.

---

## 1. Layer-selective quantization: a double dissociation of recall and leakage

**Hypothesis.** The pilot's "3-bit PTQ raises indiscriminate context leakage" is a late-layer gate
failure, not a memory loss. Low precision in the last ~40% of blocks removes the reversal that
normally suppresses context; low precision in early/middle MLPs removes recall.

**Design.**
- Models: FloatLM 560M and 1.1B (Spectra). Reference end point: QuantLM 3-bit of the same size.
- Manipulation: round-to-nearest 3-bit, per-output-channel scale, applied only to a scope:
  {early third, middle third, last 40%} x {MLP, attention, both}, plus all and none = 11 configs.
- Measurement: existing conflict metrics (context-following, paraphrase-following, neighbour
  leakage, matched-confidence McNemar), logit-lens context-support per layer, verbatim recall.
- Controls: (a) Gaussian noise with the same per-matrix Frobenius error as the quantizer
  (is it rounding structure or just perturbation size?); (b) equal count of quantized parameters
  across scopes by subsampling matrices; (c) each config gets its own closed-book baseline.

**Outcomes.** Dissociation by depth: storage and gating are separable, and trained-ternary
(memorize less, no leakage) versus PTQ (leak more) are two different lesions. No dissociation
(effects scale with number of perturbed parameters, and noise control matches): leakage is generic
degradation, and the pilot finding is uninteresting.

**Falsifiable prediction.** Last-40%-only reproduces at least 70% of the full-RTN leakage increase
with under 25% of its verbatim-recall drop; early+middle-MLP-only shows the mirror image.

**Cost.** 22 configs x about 4 min = 1.5 GPU-h, about $3. About 60 new lines in `common.load`.

```bash
# NEW flags: --rtn_bits, --rtn_scope {early,mid,late40,all}, --rtn_mods {mlp,attn,both}, --noise_match
for S in early mid late40 all; do for M in mlp attn both; do
  python run_conflict.py --family float --size 560M --rtn_bits 3 --rtn_scope $S --rtn_mods $M --out results/rtn
  python run_memgap.py   --family float --size 560M --rtn_bits 3 --rtn_scope $S --rtn_mods $M --out results/rtn
done; done
python run_conflict.py --family quant --size 560M --bits 3 --out results/rtn   # reference
```

## 2. Context-necessity threshold: models read only when reading was required

**Hypothesis.** A model uses context at conflict time only to the extent that context was
*necessary* during training. If every in-context fact is also memorizable, gradient descent solves
the task by recall and the reading circuit is never forced. Weight format is second-order. This
would explain the pilot null (ternary memorizes less but does not read better).

**Design.**
- Model: the existing from-scratch trainer (8 layers, d=512, 20k steps), fp and ternary QAT.
- Manipulation: NEW `--cold_frac` eta in {0, 0.02, 0.05, 0.1, 0.2, 0.4} = share of context
  examples about "cold" people who appear exactly once and only with their biography in context
  (answerable only by reading). `--ctx_frac 0.3` and total tokens held fixed. 2 seeds: 24 runs.
- Measurement every 1k steps: closed-book recall of repeated people; conflict context-following
  for fully memorized people; leakage (context about A, question about B); cold-start reading.
- Controls: existing learning-rate control for ternary; matched closed-book confidence bins;
  a conflict-free held-out set.

**Outcomes.** Common sigmoid threshold for fp and ternary: data necessity, not capacity, decides
recall versus reading. Ternary threshold clearly lower: limited capacity does push toward reading.
High context-following already at eta = 0: redundancy is enough and the hypothesis is wrong.

**Falsifiable prediction.** Conflict context-following for memorized people is under 30% at
eta = 0 and at least 80% by eta = 0.1; fp and ternary thresholds differ by less than one grid step;
at eta = 0 context-following falls after closed-book recall saturates (recall crowds out reading).

**Cost.** 24 runs x about 20 min = 8 GPU-h, about $16; 3 to 4 runs fit concurrently on 80 GB.

```bash
for E in 0 0.02 0.05 0.1 0.2 0.4; do for F in fp tern; do for SEED in 0 1; do
  python train_synth.py --fmt $F --seed $SEED --ctx_frac 0.3 --cold_frac $E --tag eta$E &   # NEW --cold_frac
done; done; wait; done
```

## 3. When does the late reversal switch on? Pythia's 154 checkpoints with an alpha lead-lag

**Hypothesis.** The "knows the context answer mid-stack, says memory at the end" reversal is
absent early in training and switches on fact by fact, after that fact becomes recallable.
Late-layer HT-SR alpha falls shortly before the population onset.

**Design.**
- Models: `EleutherAI/pythia-160m` and `pythia-410m`, all 154 revisions (`step0` ... `step143000`);
  the `-deduped` twins as a duplication control.
- Measurement per checkpoint: CounterFact conflict (n=500) with logit lens per layer; verbatim
  recall; per-layer alpha. Jacobian lens fitted at 8 checkpoints only (too slow for all).
- Event-time analysis per item: t_know = first checkpoint with closed-book p(first token) > 0.5;
  t_rev = first checkpoint where final-layer context support falls below its mid-layer peak.
- Controls: never-known facts and fictitious entities as placebo (no reversal expected);
  detrend alpha by training loss before any correlation.

**Outcomes.** Reversal follows knowing: it is a memory override, the thesis mechanism. Reversal
present before knowing, or in placebo items: it is a generic late-layer prior, not memory.

**Falsifiable prediction.** t_rev >= t_know for over 75% of items; placebo items show reversal in
under 10%; late-layer alpha decline leads the onset by at least one checkpoint; detrended Spearman
rho(alpha_late, reversal strength) below -0.6; deduped twins show later or weaker reversal.

**Cost.** 410m: 154 x about 45 s; 160m: about half that; alpha on CPU in parallel. About 4 GPU-h, $8.

```bash
# NEW: --family pythia in common.load (repo EleutherAI/pythia-<size>, revision step<N>)
for N in 0 1 2 4 8 16 32 64 128 256 512 $(seq 1000 1000 143000); do
  python run_conflict.py --family pythia --size 410m --revision step$N --n_cf 500 --n_nq 0 --purge --out results/pythia
  python run_htsr.py     --family pythia --size 410m --revision step$N --purge --out results/pythia
done
```

## 4. Base versus instruct twins: saying more, meaning the same?

**Hypothesis.** Instruction tuning does not change what the model knows mid-stack; it rewires only
the last ~40% of blocks. The behavioural gain in context use is a readout change.

**Design.**
- Models (verify repo names first): SmolLM2-360M and 1.7B, Qwen2.5-0.5B and 1.5B, OLMo-2 1B,
  each as base and instruct.
- Manipulation: identical raw prompt to both twins; chat template as a separate condition.
  Block transplant: copy instruct's last-40% blocks into base, and the reverse (same shapes).
- Measurement: conflict metrics; per-layer context support; linear CKA between twins per layer.
- Controls: matched closed-book confidence; first-token decisions; random-block transplant of
  equal size as the baseline.

**Outcomes.** Mid-layer curves identical and late transplant carries the gain: the title claim
holds for instruction tuning. Mid-layer curves already differ: tuning changes knowledge routing,
not only speech.

**Falsifiable prediction.** Context-support curves differ by under 0.1 (normalized) through 60%
depth; transplanting only instruct's last 40% recovers at least 80% of the context-following gain.

**Cost.** 5 pairs x about 20 min = about 2 GPU-h, $4.

```bash
# NEW: --hf_repo for arbitrary repos; --transplant_from <repo> --transplant_scope late40
python run_conflict.py --hf_repo HuggingFaceTB/SmolLM2-360M --out results/twins
python run_conflict.py --hf_repo HuggingFaceTB/SmolLM2-360M-Instruct --out results/twins
python run_conflict.py --hf_repo HuggingFaceTB/SmolLM2-360M --transplant_from HuggingFaceTB/SmolLM2-360M-Instruct --transplant_scope late40 --out results/twins
```

## 5. Is the "knows" track decodable, transferable, or actually used?

**Hypothesis.** The mid-layer context-support signal is decodable but not causally used on items
where the model says the memorized answer. (Heinzerling and Inui report exactly this gap for
number probes: good decoding, weak transfer, failed interventions.)

**Design.**
- Models: TriLM and FloatLM 560M (same data and tokenizer), Pythia-1.4b as an outside check.
- Rung 1, decode: per-layer difference-of-means direction (context-following vs memory-following
  CounterFact items); held-out AUROC.
- Rung 2, transfer: same direction on NQ-Swap, on paraphrases, and across models after a whitened
  orthogonal Procrustes rotation (ROSETTA-style), with Euclidean versus Jacobian-lens pullback
  whitening (NGMA-style).
- Rung 3, control: add alpha x direction at layer L on memory-winning items; flip rate versus a
  random direction of equal norm and versus the J-space projection of the direction.

**Outcomes.** Decodes but mid-layer steering fails while late steering works: "knowing without
saying" is readout gating, and lens curves must not be read as causal. Mid-layer steering flips
answers: the knowledge is causally upstream and the reversal is a weak override.

**Falsifiable prediction.** Mid-layer AUROC above 0.9; cross-dataset AUROC below 0.75; mid-layer
steering flips under 15% (random: under 5%) while steering in the last 40% flips over 50%;
pullback whitening beats Euclidean on cross-model transfer.

**Cost.** About 1.5 GPU-h, $3. One new script (`run_steer.py`, about 150 lines on top of
`common.ResidualRecorder`, `common.last_position_residuals`, `common.logit_lens`).

```bash
python fit_jlens.py  --family float --size 560M --n_prompts 150
python run_steer.py  --family float --size 560M --fit cf --test cf,nq,para --layers all --alphas 2,4,8   # NEW script
python run_steer.py  --family tri   --size 560M --direction_from float:560M --align procrustes_whitened # NEW
```

## 6. Ask first or read first? Early task injection in knowledge conflicts

**Hypothesis.** KumoRFM-2 reports that injecting the task early sharpens selection of relevant
inputs and adds noise robustness. In a causal LM, a question placed before the passage lets
attention select while reading. Context use should become selective, and PTQ leakage should
persist if it is a readout failure rather than a selection failure.

**Design.**
- Models: TriLM, FloatLM, QuantLM 3-bit at 560M and 1.1B.
- Manipulation: order {passage-question, question-passage, question-passage-question} x
  distractor passages {0, 2, 4}, NQ-Swap and CounterFact.
- Measurement: context-following, neighbour leakage, late-layer reversal depth.
- Controls: equal token length across orders (pad with neutral text); answer position within the
  passage balanced; matched closed-book confidence.

**Outcomes.** Order helps Float and Tri but not QuantLM: PTQ damage is at readout. Order helps
all equally: leakage is a selection problem. No order effect: selection is not the bottleneck.

**Falsifiable prediction.** With 4 distractors, question-first raises context-following by at least
8 points and cuts leakage by at least 30% relative in Float and Tri, but by under 10% in QuantLM 3-bit.

**Cost.** 6 models x 9 conditions x about 1.5 min = about 1.5 GPU-h, $3.

```bash
# NEW flags: --order {pq,qp,qpq}, --n_distract
for O in pq qp qpq; do for D in 0 2 4; do
  python run_conflict.py --family quant --size 560M --bits 3 --order $O --n_distract $D --out results/order
done; done
```

## 7. Entrenchment beyond confidence: popularity dose-response at matched confidence

**Hypothesis.** How often a fact was seen matters beyond how confident the model is. At equal
closed-book probability, popular facts resist contradicting context more because they are stored
redundantly (decodable at more layers). Trained-ternary weights shrink this effect.

**Design.**
- Data: PopQA (`akariasai/PopQA`, about 14k items with subject page views `s_pop`), with
  counterfactual contexts built by same-relation answer swaps.
- Models: TriLM and FloatLM at 560M, 1.1B, 2.4B.
- Measurement: context-following by popularity decile inside fixed closed-book confidence bins;
  "redundancy" = number of layers where the logit lens already ranks the memory answer first.
- Controls: relation fixed effects; answer token frequency; first-token decisions.

**Outcomes.** Slope survives matching: memorization strength has a second axis (redundancy) that
confidence misses. Slope vanishes: confidence is a sufficient statistic, simplifying the thesis.

**Falsifiable prediction.** Top-decile items follow context at least 10 points less than
bottom-decile items at equal confidence in FloatLM; TriLM slope is at most half of FloatLM's.

**Cost.** 6 models x about 10 min = about 1 GPU-h, $2.

```bash
python run_conflict.py --family float --size 1.1B --dataset popqa --n_cf 14000 --out results/popqa   # NEW --dataset
python run_conflict.py --family tri   --size 1.1B --dataset popqa --n_cf 14000 --out results/popqa
```

## 8. Spectral surgery: is recall in the tail or in the bulk?

**Hypothesis.** Verbatim recall lives in the many small singular directions (bulk) of late MLP
matrices; context use and computation live in the few large (heavy-tail) directions. Rank
truncation should therefore mimic trained-ternary (less recall, no leakage), not PTQ.

**Design.**
- Models: FloatLM 560M and TriLM 560M.
- Manipulation: per layer group {early, middle, last 40%}, keep top-k singular directions for
  k in {5, 10, 20, 50}% of rank; mirror condition removes the top-k and keeps the bulk.
- Measurement: verbatim recall, conflict metrics, base-9 versus base-10 arithmetic, test loss.
- Controls: random-subspace removal of equal Frobenius mass; compare at equal test loss.

**Outcomes.** Truncation cuts recall first: HT-SR's tail is the generalizing part, a causal
link for the alpha story. Truncation cuts context use first: the tail stores memory, the opposite
reading of alpha 3.7 versus 4.0.

**Falsifiable prediction.** Keeping the top 20% in late MLPs cuts verbatim top-1 by over 50% with
test loss up under 5% and no leakage increase; layers with lower alpha lose less from truncation.

**Cost.** 24 configs x 2 models x about 2.5 min = about 2 GPU-h, $4.

```bash
# NEW flags: --svd_keep <pct>, --svd_drop_top <pct>, --svd_scope
for K in 5 10 20 50; do for S in early mid late40; do
  python run_memgap.py   --family float --size 560M --svd_keep $K --svd_scope $S --out results/svd
  python run_conflict.py --family float --size 560M --svd_keep $K --svd_scope $S --out results/svd
  python run_arith.py    --family float --size 560M --svd_keep $K --svd_scope $S --out results/svd
done; done
```
