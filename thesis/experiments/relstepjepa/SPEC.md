# RelStepJEPA: StepJEPA ported to a relational model, and a test of it

Status: design spec (written before any code). Everything under "Hypotheses" was fixed before results existed.

## 1. Question

StepJEPA (arXiv 2611.40377) trains a causal language model to predict the embedding of its next *reasoning
step* and to roll those embeddings out in closed loop. A relational foundation model (KumoRFM-2,
arXiv 2604.12596) is the opposite kind of object: one pass over rows linked by foreign keys, no text, no steps.

Can the StepJEPA recipe be ported to a relational backbone if a "step" is redefined as one hop of a relational
query plan (where the database itself supplies the step targets), and does the port buy anything a relational
model does not already have? Concretely:

1. Does the port train at all on a relational backbone (no collapse)?
2. Does latent rollout answer multi-hop relational queries *beyond the training depth*, where a one-pass
   relational model cannot?
3. Is the JEPA term itself responsible, or is a latent loop / plain step supervision / plain weight-tied
   message passing enough?

## 2. Task: RelChain (recursive foreign-key walk with an accumulator)

One example = one small database plus one query.

**Database.** One entity table with `N` rows (default `N = 24`). Rows are an unordered set. Each row has:

| column | values | role |
|---|---|---|
| `sig` | `0..S-1` (`S = 64`), unique within the database, drawn at random per database | the row's distinguishing content (primary-key-like value) |
| `val` | `0..V-1` (`V = 16`) | the attribute that is accumulated |
| `stop` | `0/1` | terminal flag |
| `fk` | index of another row | one self-referencing foreign key (like `manager_id`) |

**Query.** A start row `r_0`. The answer is defined by a recursive walk (the relational analogue of
`WITH RECURSIVE`): `r_t = fk(r_{t-1})`, stop at the first `t >= 1` with `stop(r_t) = 1`; call that `t = k`
(the depth). Accumulator: `acc_0 = val(r_0)`, `acc_t = (acc_{t-1} + val(r_t)) mod V`. **Answer `y = acc_k`.**

**Step states** (free step supervision, computed by the generator): `s_t = (sig(r_t), acc_t, stop(r_t))`
for `t = 0..k`. `s_0 = (sig(r_0), val(r_0), 0)` is known from the query.

**Generator.** Sample depth `k`, sample `k+1` distinct rows as the chain, set `fk` along the chain, set
`stop = 0` on `r_0..r_{k-1}` and `stop = 1` on `r_k`. All other `fk` entries (including `fk(r_k)`) are uniform
random rows other than self; `stop` of non-chain rows is Bernoulli(0.5); all `val` uniform; `sig` a random
size-`N` subset of `0..S-1`; row order shuffled. Chance accuracy is `1/V = 6.25%`.

**Depth split.** Training depths `k ~ Uniform{1..4}` (data generated online, fresh databases every batch).
Test sets: 1,000 fixed examples per depth for `k ∈ {1,2,3,4}` (in-distribution) and `k ∈ {5,6,8,10,12}`
(beyond training depth), generated from a separate seed stream and shared by all arms.

**Why no shortcut exists.** `y` is the sum of `val` over exactly the chain rows; `val` is uniform and
independent of everything else, so `y` is uniform given any strict subset of the chain. The generator test
suite must check this empirically (answer distribution uniform; answer independent of `N`, of `stop` counts,
of depth).

Known nuisance shift: the number of non-chain rows is `N-k-1`, so it shrinks with depth (19–22 in training,
11 at `k=12`). Report it; do not try to fix it.

## 3. Backbone (shared by every arm)

A small pre-LN transformer encoder `f_θ`: width `d = 128`, `L = 4` layers, `H = 4` heads, MLP ratio 4, GELU,
no dropout (data are unlimited). No positional embeddings anywhere (rows are a set; latent steps carry no
step index, which is StepJEPA's "horizon-free positioning" rule).

**Row token** = `emb_sig[sig] + emb_val[val] + emb_stop[stop] + e_row (+ e_start on the start row)`.

**Relational attention (the RFM-style inductive bias).** Per layer, the 4 heads are:
- head 0: a row attends only to its foreign-key target (`i → fk(i)`);
- head 1: a row attends only to rows that point at it (reverse edges) and to itself;
- heads 2–3: global attention over all tokens the role mask allows.

Non-row tokens attend only to themselves in heads 0–1.

**Block structure (StepJEPA's block-causal mask, ported).** Row tokens never attend to latent, draft, canvas
or answer tokens. So row states depend only on the database and are computed once per database
(`encode_rows`), then reused as cached keys/values by every later pass. This must be implemented as a cache
and unit-tested for equivalence (≤1e-5) against a single joint masked forward.

## 4. The port: four roles on one backbone

Latent state `z_t ∈ R^{K×d}`, `K = 2` slots (StepJEPA default). `LN` is parameter-free layer norm.
Extra parameters, as in the paper: `W_in, W_out ∈ R^{d×d}`, role embeddings
(`e_row, e_start, e_step, e_lat, e_draft, e_canv, e_ans`), `K` pooling queries, `K` draft vectors `u^(0)`,
a linear halting head, plus small output heads.

1. **Step encoder `E(s_t) → z_t`.** Input: three content tokens
   `emb_sig[sig]+f_sig`, `emb_val[acc]+f_acc`, `emb_stop[stop]+f_stop`, each `+ e_step` (embedding tables
   shared with the row features; `f_*` are field embeddings). Run `f_θ` (no rows visible). Pool with `K`
   learned queries: `z_{t,k} = LN(Σ_ℓ α_{k,ℓ} h_ℓ)`, `α_{k,ℓ} = softmax_ℓ(q_k·h_ℓ/√d)`.
2. **Transition predictor `P(db, z_{t-1}) → (ẑ_t, p_done_t)`.** Tokens: cached rows; committed latent
   `W_in z_{t-1} + e_lat` (K tokens); K private draft slots. Draft input is `u^(0)` on pass 1 and
   `W_in ẑ^(m-1)_t + e_draft` on later passes; `M = 2` passes; `ẑ_t = LN(W_out h_draft)`.
   Committed-latent tokens attend to rows and to each other; draft tokens attend to rows, the committed
   latent and each other. `p_done_t = σ(w·mean_k h_draft,k + b)`.
   **Markov history**: the predictor sees only the previous latent, not the whole chain. The state
   `(row, acc)` is Markov, and StepJEPA itself uses Markov/windowed variants on state-tracking tasks.
   This is a stated deviation from the default full-history predictor.
3. **Step decoder `D(z_t) → ŝ_t`.** Tokens: `W_in z_t + e_lat` (K tokens) and three canvas tokens
   `e_canv + f_field`; no rows visible. Heads on the canvas tokens give `sig` (S-way), `acc` (V-way),
   `stop` (2-way). Fields are decoded in parallel rather than autoregressively (a step here is a fixed
   3-field tuple, not text). Stated deviation.
4. **Answer readout `R(ẑ_T) → ŷ`.** Tokens: `W_in ẑ_T + e_lat` and one answer token `e_ans`; V-way head.
   The readout does **not** see rows. Reason: at training depths a 4-layer pass over rows can compute the
   answer directly, which is exactly the prompt-to-answer shortcut StepJEPA removes with readout
   prompt-dropout; here the final state determines the answer, so the dropout is set to 1.

## 5. Objective (unit weights, as in the paper)

`L = λ_J·L_JEPA + SIGReg + w_dec·(L_rec + L_pdec) + L_done + L_ans`

- Targets `z_t = E(s_t)`, `t = 0..k`, one batched pass.
- **Base pass (teacher forced):** `ẑ^base_t = P(db, z_{t-1})` for `t = 1..k`. Context latents keep encoder
  gradients; JEPA targets are `sg(z_t)`.
- **Self-rollouts, `S_ro = 3`:** pass `s` feeds `ẑ^(s-1)_{t-1}` back in (`z_0` is always gold), so step `t`
  carries up to `min(t-1, S_ro-1)` steps of its own compounded error, with gradients end to end.
- `L_JEPA = mean ‖ẑ_{t,k} − sg(z_{t,k})‖² / d` over valid steps and slots, on the base pass and the final
  rollout pass. `λ_J` ramps linearly from 0 to 1 over the first 25% of training (the paper's "let step
  reconstruction warm up first" rule).
- `SIGReg`: Epps–Pulley statistic, `D_u = 256` random unit directions resampled every step, 17-point
  trapezoid grid on `ξ ∈ [−4, 4]`, integrand `|mean_n e^{iξ a_n} − e^{−ξ²/2}|² e^{−ξ²/2}`; applied to the gold
  latents, the base predictions and the final-rollout predictions (each pooled over all valid batch, step and
  slot vectors) and averaged.
- `L_rec = CE(D(z_t), s_t)` for `t = 0..k`; `L_pdec = CE(D(ẑ_t), s_t)` for `t = 1..k` on base and final
  rollout. `w_dec = 1`.
- `L_done`: BCE with target `1[t = k]`, base and final rollout.
- `L_ans = 0.5·CE(R(ẑ^ro_k), y) + 0.5·CE(R(z_k), y)` (gold-readout mixing `α_g = 0.5`, which the paper
  reports as load-bearing for small models).
- Optimizer: AdamW, lr `1e-3`, `β = (0.9, 0.999)`, weight decay 0.01, gradient clip 2.0, 5% linear warmup then
  cosine decay, batch 128.

**Inference (adaptive, sequential).** `z_0 = E(s_0)`; repeat `ẑ_t, p_done_t = P(db, ẑ_{t-1})` until
`p_done_t > 0.5` or `t = T_max = 16`; answer `argmax R(ẑ_t)`.

## 6. Arms (same backbone size, same data, same number of optimizer steps)

Priority 1 (run first, 3 seeds each):

| arm | what it is | supervision |
|---|---|---|
| `direct` | one pass over rows, answer read from the start row | answer only. The RFM-style baseline. |
| `loop_node` | the same 4-layer block applied `n` times with tied weights to all rows (weight-tied message passing) | answer only, at every iteration `n ≥ k`; train `n ~ U{5..8}`; test at `n = 14` and at `n = k+1` |
| `cot_hard` | explicit materialisation: each step outputs discrete `(sig, acc, stop)`; the next step reads those discrete values back in (teacher forced in training, argmax at test) | step labels in output space. The "write the intermediate result down" baseline (explicit chain of thought). |
| `lat_dec` | the full latent loop with decoder losses but `λ_J = 0` | the paper's "w/o JEPA" control |
| `stepjepa` | the full port | everything in §5 |

Priority 2 (run if time allows, 2–3 seeds):

| arm | what it is |
|---|---|
| `lat_ans` | latent loop trained closed-loop with `L_ans + L_done` only (no step content supervision; Coconut-like) |
| `stepjepa_nodec` | full port without `L_rec`, `L_pdec` |
| `stepjepa_nosig` | full port without SIGReg |
| `direct_x2` | one pass with 8 untied layers (depth control for `direct`) |

Fairness rules: identical `d`, `L`, heads, batch size, optimizer and step count for all arms; the latent arms'
extra heads are the only extra parameters; report parameter counts and inference passes per example.

## 7. Evaluation

Per arm, seed and depth: answer accuracy with learned halting; answer accuracy with the true number of
steps given (separates halting errors from state errors); halting exact-match rate; for arms with a decoder,
per-hop decoded accuracy of `sig`, `acc`, `stop`; per-hop cosine between `ẑ_t` and `z_t`; effective rank
(participation ratio) of gold and predicted latents. Aggregate: in-distribution (k=1–4), near (5–6),
far (8–12), mean ± s.d. over seeds, plus every per-seed number in the result files.

Audits: (a) `direct` at `k ≥ 5` must sit at chance, otherwise the task has a shortcut; (b) every latent arm
must be checked for collapse (effective rank, decoder accuracy on gold latents).

## 8. Hypotheses (fixed in advance)

- **H1.** `direct` reaches high in-distribution accuracy and chance beyond training depth.
- **H2.** `stepjepa` stays well above chance at depths 8–12 (the port works and extrapolates).
- **H3.** `stepjepa` beats `lat_dec` beyond training depth (the JEPA term matters).
- **H4.** `stepjepa` beats `stepjepa_nodec` (decoder grounding matters from scratch).
- **H5 (the honest competitors).** If `cot_hard` or `loop_node` matches `stepjepa` beyond training depth,
  the port has no advantage on this task: materialising an intermediate result costs one cell here (not a
  sentence of text), and weight-tied message passing is the relational-native way to add depth. My prior
  before running anything: `cot_hard ≥ stepjepa`; `loop_node` unknown.

## 9. What this test does not cover

- No in-context learning over labelled context rows, which is how an RFM is actually queried.
- Deterministic, noise-free targets; real relational prediction is statistical.
- One compact state per step. Queries whose intermediate result is a *set* of rows (one-to-many joins)
  would stress the fixed `K`-slot latent, which is StepJEPA's own stated capacity limit.
- A from-scratch ~1M-parameter model on CPU, not a pretrained relational foundation model.

## 10. Budget

CPU only (4 cores shared with another experiment). Target ≤ 10 minutes per run on one core: about 6,000
optimizer steps at batch 128 with cached rows. If the full port is slower than that, reduce `S_ro` to 2
before touching anything else, and record the change here.
