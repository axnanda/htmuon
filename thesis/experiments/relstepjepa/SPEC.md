# RelStepJEPA: StepJEPA ported to a relational model, and a test of it

Status: design spec, revision 2. Revision 1 was written before any code. Revision 2 answers a design review
by two critics (§11) and is still written before any project code. Hypotheses H1–H5 are those of
revision 1. The decision rules in §8 are new: they were written after the review's inline probes of
baseline-like models (§10.2) and before any latent arm had been built or run.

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

**Step states** (free step supervision, computed by the generator):
`s_t = (sig(r_t), val(r_t), acc_t, stop(r_t))` for `t = 1..k`, and `s_0 = (sig(r_0), val(r_0), val(r_0), 0)`,
which is known from the query. The stop field of `s_0` is 0 by definition (the walk has not stopped yet),
whatever `stop(r_0)` is.

`val(r_t)` is in the state because the accumulator cannot be learned from step labels without it. `acc_t`
is uniform given either of its operands, so its loss carries no usable signal until the fetched operand
`val(r_t)` is represented, and nothing else asks the model to represent it. In a review probe (§10.2) a
discrete one-hop transition model without the field learned `sig` and `stop` and stayed at chance on `acc`
for a full 3,000-step run; with the field all four reached ≥ 99% by step 1,000. It also matches the paper,
where a step is an equation that writes out its operands.

**Row labels** (for the row-level arms `direct`, `direct_x2`, `loop_node`). For every row `i` the generator
also returns the depth `κ(i)` and the answer `a(i)` of the walk started at `i`; `κ(i) = ∞` if that walk never
reaches a stop row (decided by walking `N` hops). The query's start row has `κ(r_0) = k` and `a(r_0) = y`.
In a training database about 22 of the 24 rows have `κ ≤ 4` (shares 50 / 27 / 15 / 8% at depths 1 / 2 / 3 / 4).

**Generator.** Sample depth `k`, sample `k+1` distinct rows as the chain, set `fk` along the chain, set
`stop = 0` on `r_0..r_{k-1}` and `stop = 1` on `r_k`. All other `fk` entries (including `fk(r_k)`) are uniform
random rows other than self; `stop` of non-chain rows is Bernoulli(0.5); all `val` uniform; `sig` a random
size-`N` subset of `0..S-1`; row order shuffled. The generator also returns the chain order `r_0..r_k`.
Chance accuracy is `1/V = 6.25%`.

**Data streams and depth split.** Three independent seed streams:
- *train*: `k ~ Uniform{1..4}`, generated online, fresh databases every batch. The stream depends only on
  the seed index, so every arm sees the same databases and queries for a given seed.
- *dev*: fixed, 500 examples per depth for `k ∈ {1,2,3,4,7,9}`. All debugging and every recipe decision use
  it (§10.3).
- *test*: fixed, 1,000 examples per depth: in-distribution `k ∈ {1,2,3,4}`, near `{5,6}`, far `{8,10,12}`,
  extended `{16,20}`. Shared by all arms and read once per final configuration (§7).

**Why no shortcut exists.** `y` is the sum of `val` over exactly the chain rows; `val` is uniform and
independent of everything else, so `y` is uniform given any strict subset of the chain. The generator test
suite must check this empirically: depth and answer agree with an explicit walk, for the query and for every
row label; the answer distribution is uniform at every depth; the answer cannot be predicted above chance on
held-out data from the start row's `val`, from `stop` counts, from `N` or from depth. The no-shortcut claim
rests on these tests, not on how any arm behaves.

Known nuisance shift: database statistics change with depth. The number of non-chain rows is `N-k-1`
(19–22 in training, 11 at `k=12`, 3 at `k=20`), and the share of `stop = 1` rows falls from 0.50 / 0.44 at
`k = 1 / 4` to 0.35 / 0.27 at `k = 8 / 12` and 0.19 / 0.10 at `k = 16 / 20`. The generator is not changed to
remove this; the re-rooted control in §7 measures whether it matters.

## 3. Backbone (shared by every arm)

A small pre-LN transformer encoder `f_θ`: width `d = 128`, `L = 4` layers, `H = 4` heads, MLP ratio 4, GELU,
no dropout (data are unlimited), and one learnable LayerNorm after the last layer. Every output head, the
pooling queries, `W_out` and the halting head read the output of that final LayerNorm. No positional
embeddings anywhere (rows are a set; latent steps carry no step index, which is StepJEPA's "horizon-free
positioning" rule).

**Row token** = `emb_sig[sig] + emb_val[val] + emb_stop[stop] + e_row`. No arm marks the start row. The
row-level arms read their answer at the queried row; the step-wise arms receive the query only through `s_0`.
(Revision 1 added a start marker to the start row. That made the cached row states depend on the query, and
it would have let four layers carry distance-from-start, and even a running sum, along the first four hops
of the chain, which is as far as any training query goes.)

**Relational attention (the RFM-style inductive bias).** Per layer, the 4 heads are:
- head 0: a row attends only to its foreign-key target (`i → fk(i)`); that is one allowed key, so its
  attention weight is 1;
- head 1: a row attends only to rows that point at it (reverse edges) and to itself;
- heads 2–3: attention over all tokens the role mask allows.

Non-row tokens attend only to themselves in heads 0–1. No attention row is ever empty.

**Role masks for heads 2–3.** Each pass handles one kind of token set:

| pass | tokens | who may attend to whom |
|---|---|---|
| `encode_rows` | `N` row tokens | row → all rows |
| `E` | 4 content tokens of one state | content → the 4 content tokens |
| `P` | cached rows, `K` committed and `K` draft tokens of one transition | committed → rows, committed; draft → rows, committed, draft |
| `D` | `K` latent tokens, 4 canvas tokens | latent → latent; canvas → latent, canvas |
| `R` | `K` latent tokens, 1 answer token | latent → latent; answer → latent, answer |
| `cot_hard` step | cached rows, 1 state token | state → rows, itself |

**Row cache (StepJEPA's block-causal mask, ported).** Row tokens never attend to non-row tokens, so row
states depend only on the database. `encode_rows(db)` takes no query, runs once per database, and its
per-layer keys and values are reused by every later pass. The cache is not detached: in the step-wise arms
the gradient that reaches the rows through it is the only training signal the row encoder gets. Unit tests:
- the cached route and a single joint masked forward agree to ≤ 1e-5 in outputs, and the parameter gradients
  of one scalar loss pushed through both routes agree to ≤ 1e-5 relative; the test includes `M = 2` draft
  passes and at least two transitions per database;
- the cached row states of a database are identical for two different start rows.

**Initialisation**, the same in every arm: PyTorch defaults for `nn.Linear` and `nn.LayerNorm`; embedding
tables and every learned vector (role, field and slot embeddings, pooling queries, draft vectors) drawn from
`N(0, 1)`; `W_in` and `W_out` are bias-free `nn.Linear`. This is the initialisation under which the
architect's probes of §10.2 trained. For a given seed index the shared modules (row embeddings, layers,
final LayerNorm) are created first and in a fixed order, so they start from identical values in every arm.

## 4. The port: four roles on one backbone

Latent state `z_t ∈ R^{K×d}`, `K = 2` slots (StepJEPA default). `LN` is parameter-free layer norm.
Extra parameters, as in the paper: `W_in, W_out ∈ R^{d×d}`, role embeddings
(`e_row, e_step, e_lat, e_draft, e_canv, e_ans`), `K` pooling queries, `K` draft vectors `u^(0)`,
a linear halting head, plus small output heads. Added here: field embeddings `f_sig, f_val, f_acc, f_stop`,
and `K` slot embeddings `e_slot,k`, which are added to every latent-derived input token and stand in for
the paper's intra-block slot position offsets. There is still no step index.

1. **Step encoder `E(s_t) → z_t`.** Input: four content tokens
   `emb_sig[sig]+f_sig`, `emb_val[val]+f_val`, `emb_val[acc]+f_acc`, `emb_stop[stop]+f_stop`, each
   `+ e_step` (embedding tables shared with the row features). Run `f_θ` (no rows visible). Pool with `K`
   learned queries: `z_{t,k} = LN(Σ_ℓ α_{k,ℓ} h_ℓ)`, `α_{k,ℓ} = softmax_ℓ(q_k·h_ℓ/√d)`.
2. **Transition predictor `P(db, z_{t-1}) → (ẑ_t, p_done_t)`.** Tokens: cached rows; committed latent
   `W_in z_{t-1,k} + e_lat + e_slot,k` (K tokens); K private draft slots. Draft input is `u^(0)_k` on pass 1
   and `W_in ẑ^(m-1)_{t,k} + e_draft + e_slot,k` on later passes; `M = 2` passes;
   `ẑ^(m)_{t,k} = LN(W_out h_draft,k)` and `ẑ_t = ẑ^(M)_t`. `p_done_t = σ(w·mean_k h_draft,k + b)`, read on
   the last pass. Committed tokens do not see draft tokens, so their states are the same on every draft pass
   and may be computed once.
   **Markov history**: the predictor sees only the previous latent, not the whole chain; the state
   `(row, acc)` is Markov. This is a stated deviation. The paper's transition predictor always sees the
   full history `z_{0:t-1}`; its Markov variants concern other parts (a two-chunk readout window on mazes
   and an optional state-based halting predicate). Consequence: nothing this predictor sees depends on
   depth, so extrapolation in depth reduces to closed-loop stability of the one-hop transition (see H2).
3. **Step decoder `D(z_t) → ŝ_t`.** Tokens: `W_in z_{t,k} + e_lat + e_slot,k` (K tokens) and four canvas
   tokens `e_canv + f_field`; no rows visible. Heads on the canvas tokens give `sig` (S-way), `val` (V-way),
   `acc` (V-way), `stop` (2-way). Fields are decoded in parallel rather than autoregressively (a step here
   is a fixed 4-field tuple, not text). Stated deviation.
4. **Answer readout `R(ẑ_T) → ŷ`.** Tokens: `W_in ẑ_{T,k} + e_lat + e_slot,k` and one answer token `e_ans`;
   V-way head on the answer token. The readout does **not** see rows. Reason: a 4-layer pass over rows can
   compute the answer of a training-depth walk directly, which is the prompt-to-answer shortcut StepJEPA
   weakens with readout prompt-dropout; here the final state determines the answer, so the rows are dropped
   completely. This departs from the paper in three ways, listed in §5.

## 5. Objective (unit weights, as in the paper)

`L = λ_J·L_JEPA + SIGReg + w_dec·(L_rec + L_pdec) + L_done + L_ans`

Every loss value below is a mean over all valid entries in the batch (examples × steps, and slots or fields
where they apply), not a mean of per-example means.

- **Targets** `z_t = E(s_t)`, `t = 0..k`, one batched pass.
- **Predictor passes: `S_ro = 3` in total.** Pass 1 is the teacher-forced base pass:
  `ẑ^1_t = P(db, z_{t-1})` for `t = 1..k`; context latents keep encoder gradients. Passes 2 and 3 feed the
  previous pass back in: `ẑ^s_t = P(db, ẑ^{s-1}_{t-1})` for `t ≥ 2` and `ẑ^s_1 = P(db, z_0)` (`z_0` is always
  gold), with gradients end to end. Step `t` of the final rollout `ẑ^ro = ẑ^3` therefore carries
  `min(t-1, 2)` steps of its own compounded error. Because `ẑ^s_t = ẑ^{s-1}_t` for `t < s`, pass `s`
  recomputes only the steps `t ≥ s`; a unit test checks this against three naive full passes.
- `L_JEPA`: `‖ẑ_{t,k} − sg(z_{t,k})‖² / d` over steps `t = 1..k` and slots; the base-pass value plus the
  final-rollout value. `λ_J` ramps linearly from 0 to 1 over the first 25% of training (the paper's "let
  step reconstruction warm up first" rule; checked in the pilot, §10.3).
- `SIGReg`: the Epps–Pulley statistic in the form printed in the paper, without a sample-size factor. For
  `n` pooled vectors `v_i` and `D_u = 256` random unit directions `u_j`, resampled every step:
  `(1/D_u) Σ_j ∫_{−4}^{4} |(1/n) Σ_i e^{iξ u_j·v_i} − e^{−ξ²/2}|² e^{−ξ²/2} dξ`, 17-point trapezoid rule.
  The integrand is even, so it is computed on the 9 nodes in `[0, 4]` and doubled (unit-tested against the
  full grid). It is applied separately to the gold latents, the base predictions and the final-rollout
  predictions (each pooled over all valid batch, step and slot vectors), and the three values are averaged.
  Scale, measured on layer-normed vectors at `d = 128`: about `1/n` for i.i.d. Gaussian vectors (0.0012 at
  `n = 896`, 0.0047 at `n = 224`), 0.037 at rank 8, 0.35 at rank 1, 1.05 when all vectors are identical.
  At unit weight this is a weak term: full rank and rank 8 differ by 0.04, next to a JEPA value near 2 for
  unrelated vectors. LeJEPA's reference code, as the reviewers and the architect recall it (not checked
  here), multiplies the statistic by `n`; the StepJEPA text does not say which was run. The printed form is
  used, and §8 makes the claims about collapse conditional on it.
- `L_rec = CE(D(z_t), s_t)` for `t = 0..k`, averaged over steps and the four fields.
  `L_pdec = CE(D(ẑ_t), s_t)` for `t = 1..k`: the base-pass value plus the final-rollout value. `w_dec = 1`.
- `L_done`: BCE on `p_done_t` with target `1[t = k]`, `t = 1..k`: base-pass value plus final-rollout value.
- `L_ans = 0.5·CE(R(ẑ^ro_k), y) + 0.5·CE(R(z_k), y)` (gold-readout mixing `α_g = 0.5`). `R(z_k)` is not
  detached, so answer gradients reach the encoder, as in the paper. There is no answer term on the
  base-pass predictions.
- Optimizer: AdamW on all parameters, lr `1e-3`, `β = (0.9, 0.999)`, weight decay 0.01, gradient clip 2.0
  (global norm), 5% linear warmup then cosine decay to 0. Batch size and step count are fixed in §10.

**Inference (adaptive, sequential).** `z_0 = E(s_0)`; repeat `ẑ_t, p_done_t = P(db, ẑ_{t-1})` until
`p_done_t > 0.5` or `t = T_max`; answer `argmax R(ẑ_t)`. `T_max = 16`, and 24 on the extended test sets.

**Deviations from the paper's recipe (all declared here).**
1. *Backbone.* A bidirectional relational encoder with per-head relational masks, not a causal language
   model: attention inside a role block is bidirectional where the paper's is causal. There are no positions
   at all, so slot identity comes from learned slot embeddings instead of intra-block position offsets, and
   there is nothing to jitter. No dropout (paper: 0.1).
2. *Markov predictor* (§4, item 2).
3. *Parallel decoder* over a fixed 4-field canvas (§4, item 3).
4. *Readout.* (i) It reads only the last latent, not the whole chain `ẑ_{1:T}`. (ii) Rows are hidden at
   evaluation as well as in training; the paper drops prompt keys in training only. (iii) This equals
   `p_drop = 1`, which the paper says never to use because the query anchor is lost; here `y = acc_k` is a
   field of the final state, so no anchor is needed. Side effect: `L_ans` is a second decoder for `acc` on
   terminal states.
5. *Rollout recipe.* No scheduled-sampling pass (`p_ro = 0`; the paper's depth-extrapolation recipe uses
   0.35) and no auxiliary CoT loss (`w_cot = 0`, as in the paper's Mazes, ProntoQA and CA1D runs).
6. *Gold-readout mixing.* `α_g = 0.5` comes from the paper's depth-extrapolation recipe, where it is
   load-bearing for 124M GPT-2 on iGSM-Small. The paper's from-scratch Mazes, CA1D and ProntoQA runs use 0.
7. *JEPA ramp.* 25% of training (750 steps) instead of the default 3,000 steps. The paper also uses
   fractional ramps (15%, 45%) and reports damage from a short one, hence the check in §10.3.
8. *SIGReg scale.* The printed form, without a sample-size factor (see above).
9. *Batch and pooling.* Batch 64 instead of 128 (§10), and loss means pooled over the batch.

## 6. Arms (same data and the same number of optimizer steps)

Priority 1 (run first, 3 seeds each):

| arm | what it is | supervision |
|---|---|---|
| `direct` | one pass over rows, answer read at the start row | answers only, dense: `a(i)` at every row with `κ(i) ≤ 4`. The RFM-style baseline. |
| `loop_node` | one layer applied `n` times with tied weights to all rows (weight-tied message passing) | answers only, dense, at every round `j ≥ κ(i)`; train `n ~ U{5..8}`; test at `n = 14` and at `n = k+1` |
| `cot_hard` | explicit materialisation: each step outputs a discrete `(sig, val, acc, stop)`; the next step reads those discrete values back in (teacher forced in training, argmax at test) | step labels in output space, one query per database. The "write the intermediate result down" baseline (explicit chain of thought). |
| `lat_dec` | the full latent loop with decoder losses but `λ_J = 0` | as `stepjepa`. The paper's "w/o JEPA" control. |
| `stepjepa` | the full port | everything in §5, one query per database |

Priority 2 (run in this order if time allows, 3 seeds each; with 2 seeds the result is exploratory):

| arm | what it is |
|---|---|
| `direct_x2` | one pass with 8 untied layers (depth control for `direct`), dense labels as `direct` |
| `stepjepa_nodec` | full port without `L_rec`, `L_pdec` |
| `stepjepa_nosig` | full port without SIGReg |
| `lat_ans` | latent loop trained closed-loop with `L_ans + L_done` only (no step content supervision; Coconut-like) |

### 6.1 Arm definitions

**`direct`.** Row tokens → `f_θ` → one linear `V`-way head on every row. Loss: cross-entropy against `a(i)`,
mean over all rows in the batch with `κ(i) ≤ 4`. Prediction for a query: the head's output at the start row.
One answer label per database is not used: a one-pass model trained that way stayed at chance at every
depth in both critics' probes, and a depth curriculum rescued it in one of two runs (§10.2). `direct_x2` is
the same with 8 untied layers.

**`loop_node`.** `h_0` = row tokens; `h_j = layer(h_{j-1})` for `j = 1..n`, where `layer` is one ordinary
pre-LN residual layer of the backbone (same `d`, heads, relational masks and MLP ratio) with the same weights
in every round. After every round the final LayerNorm and one linear `V`-way head (both shared across rounds)
give a prediction at every row. Loss: mean cross-entropy over all (row, round) pairs with `κ(i) ≤ 4` and
`j ≥ κ(i)`. `n` is drawn per batch from `U{5..8}` with its own RNG. Prediction for a query: the output at the
start row after `n` rounds. One layer per round means a depth-`κ` walk needs `κ` rounds, so iteration is
exercised in training. With the 4-layer block of revision 1 a single application already covered every
training depth and nothing required the block to be re-enterable.

**`cot_hard`.** One state token per step: `emb_sig[sig] + emb_val[val] + emb_acc[acc] + emb_stop[stop] +
e_step`. `emb_acc` is a separate `V`-entry table, because `val` and `acc` are summed into one token and
could not be told apart with a shared table. The token attends to the cached rows and to itself; one pass
through `f_θ` per hop; four linear heads on its final state give the next state's `sig`, `val`, `acc` and
`stop`. Training: teacher forced, input gold `s_{t-1}`, target `s_t`, `t = 1..k`; the loss is the sum over
the four fields of the cross-entropy, each a mean over valid steps. Test: start from `s_0`, feed the argmax
state back, halt when the predicted `stop` is 1 or at `T_max`; the answer is the predicted `acc` at the
halting step. (A layout with four separate field tokens, each predicting its own field, had not converged
after 2,500 steps in a review probe; this one had by step 1,000.)

**`lat_dec`.** `stepjepa` with `λ_J = 0` throughout. Nothing else changes: SIGReg on all three trajectories,
`L_rec`, `L_pdec`, `L_done`, `L_ans` with `α_g = 0.5`, `S_ro = 3`, `M = 2`.

**`stepjepa`.** §4 and §5.

**`stepjepa_nodec`.** `stepjepa` with `w_dec = 0`, so `D` is not trained. `α_g` stays 0.5 so that the
ablation changes one factor; the readout therefore still supervises `acc` at terminal steps.

**`stepjepa_nosig`.** `stepjepa` with the SIGReg term removed.

**`lat_ans`.** `z_0 = E(s_0)`; sequential rollout `ẑ_t = P(db, ẑ_{t-1})` for `t = 1..k` with gradients
through all steps; loss `CE(R(ẑ_k), y) + L_done`. No JEPA term, no SIGReg, no decoder and no gold readout
(that would need `E(s_k)`, which is step content). This arm keeps one answer label per database and is
likely to stay on the chance plateau that the single-label `direct` probes showed; the trained gate (§7)
decides whether it can be used.

**Fairness rules.** Identical `d`, heads, MLP ratio, initialisation, optimizer, batch size, step count and
training stream for all arms. `L = 4` untied layers everywhere except `loop_node` (one tied layer) and
`direct_x2` (8 layers). Report parameter counts and backbone passes per example at inference for every arm.
Supervision differs by design and is part of the comparison: the row-level arms see about 22 answer labels
per database and no intermediate state; the step-wise arms see the `k+1` step states of one query.

## 7. Evaluation

**Protocol.** Training scripts read only the train and dev streams, log dev metrics every 250 steps, and
save the final checkpoint. The periodic log uses the first 100 dev examples of each depth, to keep its cost
small; the full dev set is evaluated once, at the end of training. There is no checkpoint selection: the
final checkpoint is the one evaluated. A separate evaluation script reads the test sets, once per arm and
seed, after the configuration is frozen (§10.3). Result files hold every per-seed, per-depth number.

**Answer accuracy**, per arm, seed and depth:
- *Primary (no oracle information).* `direct`: its single pass. `loop_node`: `n = 14` rounds, and `n = 24`
  on the extended sets. Step-wise arms: learned halting with `T_max = 16`, and 24 on the extended sets.
- *Oracle steps.* The true `k` is given: step-wise arms run exactly `k` steps, `loop_node` runs `n = k+1`
  rounds. This separates halting errors from state errors.
- Halting exact-match rate for the step-wise arms.

Aggregates: in-distribution (`k` = 1–4), near (5–6), far (8, 10 and 12 pooled; the primary endpoint of §8)
and extended (16 and 20 pooled).

**Trained gate.** A seed of an arm is *trained* if its primary answer accuracy is at least 90% at each of
`k = 1, 2, 3, 4`. During the pilot the gate is read on the dev set, in the final report on the test set.
§8 says how untrained seeds are treated.

**Per-hop diagnostics** (arms with step states), on the `k = 12` test set, by hop `t = 1..12` and by field:
- *one step from gold*: step `t` is predicted from the gold previous state (`D(P(db, E(s_{t-1})))`; for
  `cot_hard`, from the gold discrete state);
- *closed loop*: step `t` is decoded from the model's own rollout, run for exactly `k` steps;
- for the latent arms, the cosine between `ẑ_t` and `z_t` in both conditions.

A gap between the two conditions that grows with `t` is drift. A drop of the one-step number itself at the
early hops of a deep chain (rows further from a stop row than any row a training query visits) points to
the row encoder or to database statistics instead.

**Latent health** (latent arms; dev set; logged with the dev metrics and at the end of training): the
SIGReg value; the participation ratio `(Σλ)²/Σλ²` of the covariance spectrum of gold latents and of
closed-loop predicted latents (slot vectors pooled); gold-latent decoding accuracy per field. Where there is
no trained decoder (`stepjepa_nodec`, `lat_ans`), a linear probe per field, fitted on frozen latents of one
half of the dev set and scored on the other half, replaces it (`lat_ans` has no gold latents beyond `z_0`,
so its predicted latents are probed). An arm is *collapsed* if gold-latent decoding accuracy is below 99%
for any field, or if the participation ratio of its gold or predicted latents is below 2.

**Controls.**
- *Re-rooted queries (database shift versus depth).* On the far and extended test databases, also evaluate
  the query started at `r_{k-j}` for `j = 1..4`: a walk of training-range depth `j` inside a far-depth
  database. No retraining. If the result matches in-distribution accuracy at depth `j`, a far-depth failure
  is an effect of depth and not of the shifted database statistics (§2).
- *`loop_node` rounds.* In-distribution accuracy as a function of `n = 1..8`. If iteration is doing the
  hops, round `n` solves depth ≤ `n` only.

**Audits.**
- (a) Sanity check: `direct` is expected at chance for `k ≥ 5`. If a trained seed is above 10% there, rerun
  the generator uniformity tests; if they pass, report the result as extra-depth computation by `direct`
  (the two global heads could in principle jump pointers), not as a task shortcut.
- (b) Every latent arm is checked for collapse with the criterion above.

## 8. Hypotheses (fixed in advance) and decision rules

**Decision rules** (added in revision 2; see the status line for what was known at that point).
- *Far accuracy* of a seed: primary answer accuracy (§7) pooled over the 3,000 test examples at
  `k ∈ {8, 10, 12}`. It is the primary endpoint; near, oracle-step and extended accuracies are secondary.
- *Trained seeds.* For the baseline arms (`direct`, `direct_x2`, `loop_node`, `cot_hard`, `lat_ans`) only
  trained seeds (§7) enter a comparison. With fewer than two trained seeds, every hypothesis that needs the
  arm is reported as "untested: baseline not trained under this budget". For `stepjepa` and its one-factor
  ablations (`lat_dec`, `stepjepa_nodec`, `stepjepa_nosig`) every seed counts, and an untrained seed is a
  failed seed.
- *A beats B*: every seed of A has higher far accuracy than every seed of B, and the means differ by at
  least 10 points. With 3 against 3 seeds this complete separation has a one-sided exact permutation p of
  0.05; no weaker pattern can be significant at this sample size.
- *B matches A*: the mean far accuracy of B is at most 5 points below that of A, or above it.
- Any other outcome is "inconclusive at n = 3".
- *Ceiling rule*: if every seed of both arms in a comparison has far accuracy ≥ 95%, the comparison is "not
  discriminated at depths 8–12" and is repeated with the same rules on the extended sets (`k` = 16 and 20
  pooled). If both are again ≥ 95%, the result is "ceiling: no difference detectable on this task".
- A comparison that involves an arm with only two usable seeds is exploratory.
- Every mean is reported with its per-seed values. Where the seeds of an arm split, the counts on each side
  are reported; mean ± s.d. alone supports no claim.
- The same seed index means the same training stream and the same initial values of the shared modules in
  every arm.

**Hypotheses.**

- **H1.** `direct` reaches high in-distribution accuracy and chance beyond training depth.
  *Decision:* holds if every `direct` seed is trained and every trained seed is at or below 10% on both the
  near and the far aggregate. If `direct` is not trained, the second half is untested, not confirmed.
  *Note:* the `fk` head carries information one hop per layer and the maximum training depth equals `L = 4`,
  so chance beyond depth 4 is close to forced for this arm; only the global heads could reach further. The
  informative version of the claim is `direct_x2` at `k` = 5–8, depths its 8 layers can reach but that
  carry no labels in training.
- **H2.** `stepjepa` stays well above chance at depths 8–12 (the port works and extrapolates).
  *Decision:* supported if far accuracy is ≥ 50% in all three seeds; "seed-dependent" if in one or two;
  not supported if in none.
  *Scope:* the predictor is Markov and has no step index, so passing H2 shows that the learned one-hop
  transition stays stable in closed loop well beyond the two self-fed steps seen in training. It is not a
  test of the paper's depth-extrapolation claim, which concerns a full-history predictor.
- **H3.** `stepjepa` beats `lat_dec` beyond training depth (the JEPA term matters).
  *Decision:* the "beats" rule on far accuracy. If `lat_dec` matches `stepjepa`, H3 is not supported. If
  `lat_dec` already fails in distribution, H3 holds, and the report says that the gap is not specific to
  extrapolation. A tie under the ceiling rule means the JEPA term was not needed at this difficulty; it does
  not show that the term is irrelevant.
- **H4.** `stepjepa` beats `stepjepa_nodec` (decoder grounding matters from scratch).
  *Decision:* the "beats" rule. Untested unless `stepjepa_nodec` runs with 3 seeds (exploratory with 2).
  *Note:* `stepjepa_nodec` still receives `acc` supervision at terminal steps through `L_ans` and stop
  supervision through `L_done`, so H4 tests the removal of step-content decoding, not of all grounding.
- **H5 (the honest competitors).** If `cot_hard` or `loop_node` matches `stepjepa` beyond training depth,
  the port has no advantage on this task: materialising an intermediate result costs one cell here (not a
  sentence of text), and weight-tied message passing is the relational-native way to add depth. My prior
  before running anything: `cot_hard ≥ stepjepa`; `loop_node` unknown.
  *Decision:* separately for each of the two baselines. If it matches `stepjepa` (a tie under the ceiling
  rule counts as matching), the port has no advantage over that baseline on this task. If `stepjepa` beats
  it, the port has an advantage over it; a win over `loop_node` (or `direct`) is confounded by supervision,
  because those arms see answers only, while `cot_hard` and `lat_dec` receive the same step labels as
  `stepjepa`.
  *What the review probes add to the prior (§10.2):* a discrete-transition probe reached 100% at depth 12
  and a tied-layer probe reached 88% / 51% at `k` = 5 / 6 and chance from `k = 8`. The expected outcome is
  that `cot_hard` matches or exceeds the port, and that `loop_node` sets the bar the port has to clear at
  depths 8–12.

**Research questions that depend on other arms.**
- Question 1 ("trains at all, no collapse") is answered yes if all three `stepjepa` seeds are trained and
  none is collapsed (§7). Any arm with `L_rec` cannot collapse without failing reconstruction, so the
  collapse half is informative only in `stepjepa_nosig` and `stepjepa_nodec`.
- The clause "is a latent loop enough" of question 3 rests on `lat_ans`. It is untested unless `lat_ans`
  runs with 3 seeds and passes the trained gate.
- Claims about collapse, H4 and `stepjepa_nosig` are conditional on the unscaled SIGReg of §5. If
  `stepjepa_nodec` collapses or `stepjepa_nosig` matches `stepjepa`, say so, and if time allows rerun
  `stepjepa_nodec` and `stepjepa` once each (one seed, exploratory) with the statistic multiplied by `n`.

## 9. What this test does not cover

- No in-context learning over labelled context rows, which is how an RFM is actually queried.
- Deterministic, noise-free targets; real relational prediction is statistical.
- One compact state per step. Queries whose intermediate result is a *set* of rows (one-to-many joins)
  would stress the fixed `K`-slot latent, which is StepJEPA's own stated capacity limit.
- A from-scratch ~1M-parameter model on CPU, not a pretrained relational foundation model.
- The paper's full-history predictor. The Markov predictor makes H2 a test of closed-loop stability.
- A matched supervision budget. Row-level arms get dense answer labels, step-wise arms get the steps of one
  query; the comparisons across the two families say what each kind of supervision buys, not which
  architecture is better at equal labels.
- A strong prior for H3. At from-scratch small scale the paper's own JEPA effect is mixed: large on Mazes,
  absent beyond depth on 19M iGSM-Small (24.4 against 25.1 at 8 steps), and 0% for every method on 8-step
  CA1D. A null on H3 here would not contradict the paper.

## 10. Budget and run protocol

**Compute (unchanged).** CPU only, 4 cores shared with other jobs, no GPU. Every process runs
single-threaded (`OMP_NUM_THREADS=1`, `MKL_NUM_THREADS=1`, `torch.set_num_threads(1)`), at most two at a
time.

**Time per run.** Revision 1 set a target of at most 10 minutes per run on one core. With the configuration
below the three baseline arms keep it. The latent arms do not: they are expected to take about 30 minutes
per run, and no cheaper setting trained all the baselines in the review probes (§10.1, §10.2).

### 10.1 Measured cost and the one configuration

Revision 1 assumed 6,000 steps at batch 128 in those 10 minutes, which is 0.1 s per step.
Measured on this machine with one thread:
- the row pass alone (forward, backward, clip, AdamW; `d = 128`, `L = 4`, 24 rows) takes 56 / 110 / 205 ms
  per step at batch 32 / 64 / 128, so `direct` by itself would need 20 minutes at the old setting;
- a reviewer's mock of the full port took 1.2–1.4 s per step at batch 128 (over two hours per run) and
  0.58 s at batch 64.

One configuration, the same for every arm: **`d = 128`, `L = 4`, `K = 2`, `M = 2`, `S_ro = 3`, batch 64,
3,000 optimizer steps** (150 warmup steps; `λ_J` ramp over 750 steps). Expected cost on a core that is not
shared:

| arm | s per step | minutes per run | basis |
|---|---|---|---|
| `direct` | 0.11 | 5.5 | measured in a review probe |
| `cot_hard` | 0.13 | 6.5 | measured in a review probe |
| `loop_node` | 0.16 | 8 | measured in a review probe |
| `lat_dec`, `stepjepa` | about 0.6 | about 30 each | not built yet: about 5 times the token positions of `direct` per example, plus SIGReg; reviewer mock 0.58 s |

Priority 1 with 3 seeds is about 4 core-hours: about 2 hours of wall-clock with two processes on free
cores, and more on shared ones (a reviewer saw 2–2.6× slowdowns at load average 4–5). Revision 1 implied
2.5 core-hours (15 runs of 10 minutes). The difference is the two latent arms, and this is the smallest
setting the review probes support: on a 2,200-step schedule and at half the width (`d = 64`) the
`loop_node` probe did not train, and batch 32 gave mixed results for the baselines (§10.2). Priority 2
would add about 3.5 core-hours; that figure is an estimate from token counts, and none of its arms was
timed. Report measured wall-clock per arm.

Two exact savings are required, each with a unit test: rollout pass `s` recomputes only steps `t ≥ s`, and
SIGReg uses the half grid (§5). Reusing the committed-token states across draft passes, and the decoder
loss of final-rollout steps that are identical to the base pass (`t = 1`), is allowed for the same reason.

### 10.2 What the review probes showed

These were inline probes by the two critics and the architect, not project code. They used the generator
rules of §2, `d = 128`, `L = 4`, the relational heads of §3 and the optimizer of §5; batch 64 and a complete
3,000-step run unless noted; one seed unless noted. They are the evidence for the choices above and say
what to expect from the baselines. No probe built a latent arm.

| probe | result |
|---|---|
| one-pass model, one answer label per database (both critics; batch 32–128, the batch-128 runs stopped early) | chance at every depth, `k = 1` included |
| same with a depth curriculum (maximum depth 1, 2, 3 for 15% of the steps each) | a critic's run with a start marker: 100% at `k` = 1–4; the architect's run without one: chance at every depth |
| one-pass model, dense row labels | 100 / 100 / 100 / 98% and 100 / 100 / 100 / 100% at `k` = 1–4 (two seeds); 5–8% at `k ≥ 5` |
| one-pass model, dense row labels, batch 32 (a critic's run) | 100 / 100 / 97% at `k` = 1–3 and chance at `k = 4` after 4,000 steps |
| one tied layer, dense labels at rounds ≥ depth, `n ~ U{5..8}`, tested at `n = 14` | 100 / 100 / 99 / 99% at `k` = 1–4; 88% at `k = 5`, 51% at `k = 6`, chance at `k = 8` and 12; round `n` solves depth ≤ `n` only; about the same at `n = 24`. It was at 93 / 85 / 68 / 55% at step 2,000 |
| one tied layer on a 2,200-step schedule | 35 / 25 / 23 / 22% at `k` = 1–4 at the end; it left the chance plateau only after step 1,250 |
| one tied layer at batch 32 | a critic's run: 100% at `k` = 1–4 by step 1,500, then 98 / 74 / 14% at `k` = 5 / 6 / 8; the architect's 6,000-step run: about 50% at `k` = 1–4 when stopped at step 5,938 |
| one tied layer at `d = 64` | chance for the whole run (the dense-label one-pass model still trained at `d = 64`) |
| discrete one-hop transition, one state token, state without `val` | `sig` 100%, `stop` 100%, `acc` 5–7% (chance) throughout |
| same with `val` in the state | all four fields ≥ 99% by step 1,000; closed-loop answer with the true depth 100% at `k` = 4, 8 and 12 |
| discrete transition with four separate field tokens | not converged when stopped after step 2,500 (72–88% per field) |

Training here is plateau-then-jump, and outcomes split across seeds and settings; that is why the trained
gate exists. Whether `stepjepa` and `lat_dec` train in 3,000 steps is not known; the pilot decides.

### 10.3 Run order, pilot and freeze

1. Unit tests: generator (§2), row cache (§3), rollout shortcut and SIGReg grid (§5).
2. Pilot. Its decisions read only dev-set numbers at training depths (`k` = 1–4).
   - *Before it starts*, decide whether the time for one doubling of the step count is available, and write
     the decision into the protocol record below. A doubling brings Priority 1 to about 8 core-hours, plus
     up to 1.5 core-hours of discarded pilot runs. If that time is not available, the step count stays at
     3,000 whatever the pilot shows.
   - *Cheap arms first.* Run all three seeds of `direct`, `cot_hard` and `loop_node` (about one core-hour
     in total) and read the trained gate on dev. If one of these arms has fewer than two trained seeds, the
     step count is doubled, to 6,000, for every arm (warmup and ramp scale with it) and these runs are
     redone.
   - *Then seed 0 of `stepjepa`.* If it fails the gate, the step count is doubled for every arm, unless it
     already was, and all pilot runs are redone.
   - There is at most one doubling; after it, Priority 2 runs only if time remains. No other change follows
     a failed gate: §8 says how untrained seeds are treated.
   - *JEPA ramp check* (`stepjepa` seed 0). Log gold-step reconstruction accuracy on the dev log subset
     when `λ_J` reaches 0.5 and 1.0. If any field is below 99% at `λ_J = 1.0`, the ramp becomes 50% of
     training for every arm with `λ_J > 0` and that run is redone once.
3. Freeze the configuration and write it into the protocol record if it differs from §10.1. Pilot runs
   made with the frozen configuration are kept as final runs.
4. Run the remaining Priority-1 runs in seed order (seed 0 of `lat_dec`, then seed 1 and then seed 2 of
   both latent arms), then the evaluation script on the test sets, then Priority 2 in table order.
5. The dev depths 7 and 9 may be used to find implementation errors in any arm. A recipe change they
   motivate is written into the protocol record and applied to every arm that shares the changed component.
6. After any test evaluation, a change is allowed only to fix an implementation error. It is written into
   the protocol record and applied to every arm that shares the changed component, and all affected arms
   are rerun and re-evaluated.

If time runs short, in this order: (1) drop Priority-2 arms from the end of the list; (2) run only seeds 0
and 1 of the latent arms, which brings Priority 1 to about 3 core-hours and makes every comparison that
involves them exploratory (§8); (3) only then reduce `S_ro` to 2 for every latent arm and write it into the
protocol record. Never change `d`, `L`, batch size or step count for a single arm.

**Protocol record** (every decision and change made after this revision, with its reason): none yet.

## 11. Design review log

Two critics reviewed revision 1. Critic A's issue ids are lower-case, critic B's are upper-case. "Probe"
means the architect's own inline run summarised in §10.2.

| id | verdict | reason |
|---|---|---|
| answer-only-plateau | accepted | One label per database left the one-pass probe at chance in both critics' runs and, even with a depth curriculum, in mine, while dense row labels trained it on 2 of 2 seeds; the row-level arms now use dense labels and §7 adds the trained gate (`lat_ans` keeps one label and is flagged). |
| budget-10x | accepted | I measured 205 ms per step for the row pass alone at batch 128, so §10 is rewritten from measured costs with one configuration for every arm (batch 64 × 3,000 steps, not the suggested batch 32, where the baseline probes gave mixed results); the compute is unchanged, but the latent arms are expected to need about 30 minutes per run against the old 10-minute target. |
| start-marker-leak | accepted | Revision 1 contradicted itself (a start marker on a row, yet "row states depend only on the database"), and with dense row labels no arm needs the marker, so it is removed everywhere and `encode_rows` takes no query. |
| loop-node-need-not-loop | accepted | A 4-layer block covers every training depth in one application, so nothing trained it to be re-entered; with one tied layer the probe shows round `n` solving depth ≤ `n` only, and the accuracy-by-rounds diagnostic is added. |
| baselines-underspecified | accepted | §6.1 now pins every arm with the suggested defaults, except that `cot_hard` is one state token with one pass per hop, the layout that trained in the probe when a four-field-token layout did not. |
| no-decision-rules | partially | §8 adopts a primary endpoint, numeric thresholds, the complete-separation rule, seed-matched streams and the supervision caveat; the optional fourth and fifth seeds are not adopted, because adding seeds after seeing results is not pre-registered and Priority 1 already costs about 4 core-hours. |
| no-dev-split | accepted | The port will need debugging that the baselines will not, so a dev stream (depths 1–4, 7, 9) is added and the test sets are read once by a separate script after the freeze. |
| h1-by-construction | partially | Audit (a) becomes a sanity check and the no-shortcut claim rests on the generator tests, but the depth split and the Priority-1 list stay: the forcing argument covers only the `fk` path, all budget evidence was gathered at depths 1–4, and `direct_x2` becomes the first Priority-2 arm instead. |
| db-shift-control | accepted | I reproduced the shift (share of `stop = 1` rows 0.50 at `k = 1`, 0.27 at `k = 12`, 0.10 at `k = 20`), and the re-rooted control costs only evaluation time. |
| markov-scope | accepted | Appendix A.1 confirms that the paper's transition predictor is always full-history, so the sentence in §4 is corrected and H2 keeps its test but states that it shows closed-loop stability of a Markov port. |
| per-hop-metric-ambiguous | accepted | H3's mechanism is drift, which is the gap between one-step accuracy from gold latents and closed-loop accuracy, so §7 reports both by hop and field. |
| ceiling-contingency | accepted | A ceiling is the expected case (the discrete-transition probe reached 100% at depth 12), so §8 pre-registers the tie rule and §2 adds test depths 16 and 20. |
| p2-dependent-claims | accepted | §8 marks H4 and the latent-loop clause of question 3 as untested unless their Priority-2 arms run with 3 seeds, and H4 states that the readout still grounds `acc` (the gold-readout share is kept so the ablation changes one factor). |
| q1-collapse-criterion | accepted | §7 defines collapse numerically and uses linear probes where there is no decoder, and §8 names the two arms in which question 1 is informative. |
| BUDGET | accepted | Same measurement as budget-10x; the proposed configuration (batch 64 × 3,000 steps), both exact savings and a pilot that reads only training-depth dev accuracy are adopted, but cutting steps is not a fallback, because the `loop_node` probe did not train on a 2,200-step schedule or at half the width. |
| ACC-PLATEAU | accepted | Replicated: without `val` in the state the transition probe stayed at chance on `acc` for a complete 3,000-step run while learning `sig` and `stop`, and with it all four fields reached ≥ 99% by step 1,000. |
| DIRECT-PLATEAU | partially | The plateau and the trained gate are accepted, but the depth curriculum is not: it trained the critic's model, which had a start marker, and did not replicate in my single-label run without one (chance for the full run), so dense row labels are used and training depths stay uniform for every arm. |
| ESTART-LEAK | accepted | Same contradiction as start-marker-leak; the marker is removed from every arm, not only the latent ones, and a unit test checks that cached row states do not depend on the start row. |
| SIGREG-SCALE | partially | I reproduced the values (1.05 for identical vectors, 0.037 at rank 8, 0.0012 for Gaussian vectors), so §5 declares the printed form, §7 logs it with effective rank and §8 makes the collapse claims conditional; the rescaled rerun is an optional one-seed check, because it concerns Priority-2 arms and `stepjepa_nosig` has no SIGReg to rescale. |
| DECISION-RULES | accepted | Merged with no-decision-rules into §7–§8 (trained gate, thresholds, ceiling rule on depths 16 and 20, final checkpoint only); "beats" requires complete separation rather than three paired signs, because only the former reaches p = 0.05 with three seeds. |
| READOUT | accepted | Checked against §2.1, A.1 and A.2 of the paper: the three readout deviations are listed in §5, and H4 notes that `L_ans` grounds the accumulator. |
| SLOT-ID | accepted | The paper keeps intra-block slot offsets, so `K` learned slot embeddings are added to latent-derived tokens; the cost is `K·d` parameters and one ambiguity between implementers is removed. |
| PASS-SUMS | accepted | Algorithm 1 and the pass-summation paragraph settle the reading (the base pass is pass 1 of `S_ro = 3`; base and final-rollout terms are summed), and §5 now states it together with how means are pooled. |
| UNDECLARED | accepted | Table 16 and A.1 confirm all three points, so §5 lists them as deviations and the sentence that called `α_g = 0.5` load-bearing for small models is corrected. |
| JEPA-RAMP | accepted | The paper's default ramp is 3,000 steps and it reports damage from a short one, so the 750-step ramp is kept with a reconstruction check in the pilot and a pre-set switch to 50%. |
| UNDERSPEC | accepted | Each of the eight items is pinned in §3–§6 with the suggested default, except the `cot_hard` layout (see baselines-underspecified). |
| CACHE-TEST | accepted | A detached cache passes a forward-only test and would silently stop training the row encoder of every step-wise arm, so the test now compares gradients as well. |
| AUDIT-A | accepted | Accuracy above chance for `direct` beyond depth 4 could be extra-depth computation through the global heads, so audit (a) no longer infers a task shortcut from it. |

## 12. Implementation notes

(Implementers and fixers record behaviour-changing choices here.)

**First build.** `relchain.py` (generator), `model.py` (backbone and roles), `objectives.py` (the loss of
every arm), `train.py` (one run: training and dev evaluation), `evaluate.py` (inference and metrics; run as
a script it is the test evaluation of §7), `sweep.py` (starts runs in the order of §10.3, skips finished
ones), `tests/`. pytest is not installed on this machine; the tests are plain functions and run with
`OMP_NUM_THREADS=1 python tests/run.py`.

Nothing in §2–§7 turned out to be impossible. Where the text is silent, these readings were taken:

1. *Head 0 has no query or key projection.* With one allowed key its weight is 1 whatever they are, so
   `q` and `k` of a layer cover heads 1–3 only (190,016 parameters per layer). In heads 0–1 a non-row
   token receives its own value.
2. *Role masks are block structure, not mask tensors.* A block that is attended to but does not attend
   back (rows; committed latents in `P`; latents in `D` and `R`) is run once for the per-layer keys and
   values of its two global heads, and the tokens that read it run against that context. The last layer
   of such a block computes keys and values only. `tests/reference.py` holds the plain version (one joint
   forward per database with explicit masks). In double precision the two routes agree to 1e-9 in the
   outputs of every role and in the parameter gradients of the predictor (`M = 2`, several transitions
   per database), and the loss of every arm, with its parameter gradients, is checked against a
   per-example recomputation on the plain version.
3. *Summed terms.* "Base-pass value plus final-rollout value" is taken literally for `L_JEPA`, `L_pdec`
   and `L_done`: each value is a mean over all transitions `t = 1..k`, so step 1, where the final rollout
   equals the base pass, counts in both. SIGReg draws 256 fresh directions for each of the three
   trajectories. `lat_ans` has one rollout, so its `L_done` is a single mean. A term an arm does not use
   is not computed, and `stepjepa_nodec` and `lat_ans` have no decoder modules.
4. *Schedules and seeds.* At optimizer step `i` (from 0): learning rate `1e-3·(i+1)/150` for `i < 150`,
   then cosine to 0; `λ_J = min(1, i/750)`. Both are fractions of the step count and scale with `--steps`.
   Seed streams: training batches `[0, seed]`, dev sets `[1, k]`, test sets `[2, k]`, round counts of
   `loop_node` `[3, seed]`; `torch.manual_seed(seed)` for the initialisation and a separate generator with
   the same seed for the SIGReg directions. For one seed every arm sees the same training batches.
5. *Dev log.* Every 250 steps and at the last step, on the first 100 dev examples of each depth. Arms with
   a JEPA term also log at steps 375 and 750 (`λ_J` = 0.5 and 1.0), for the ramp check of §10.3. A
   non-finite loss stops the run and is recorded (`diverged_step`).
6. *Evaluation.* A rollout always runs `T_max` steps and the halting step is the first with
   `p_done > 0.5`, which gives the same result as stopping there (tested). Per-hop diagnostics and both
   participation ratios are stored for every evaluated depth, not only `k = 12`. Latent health is pooled
   over all evaluated depths; its SIGReg value uses fixed directions and is stored with its sample size,
   on which its scale depends. The linear probes are multinomial logistic regressions (L-BFGS, L2 1e-4) on
   the two concatenated slots, fitted on the first half of the examples of each depth and scored on the
   second half. They run in the final dev evaluation only, so the periodic log of `stepjepa_nodec` and
   `lat_ans` has ranks and SIGReg values but no read-back accuracy. For `lat_ans` the collapse criterion
   uses the probes and the rank of its predicted latents. The re-rooted queries run under the standard
   budget (`T_max = 16`, 14 rounds) on the extended databases as well, because they are compared with
   in-distribution numbers obtained under that budget. `evaluate.py` does not read the test sets again
   for a run whose test file exists.
7. *Resuming.* A run whose result file exists is skipped, whatever configuration is asked for, so a
   changed configuration (the doubled step count, for example) needs its own `--out` directory. An
   interrupted run starts again from step 0; there are no mid-run checkpoints, so stopping a sweep loses
   at most the runs in progress.
8. *Options for the changes §10.3 allows:* `--steps 6000`, `--ramp_frac 0.5`, `--s_ro 2`; and
   `--sigreg_times_n` for the optional rescaled-SIGReg check of §11.

**Backbone passes per example at inference** follow from `mean_steps` (the halting step) in the result
files: `direct` one pass of 4 layers (`direct_x2`: of 8); `loop_node` `n` passes of one layer; `cot_hard`
one row pass and one single-token pass per step; the latent arms one row pass, one encoder pass, three
predictor block passes per step (committed tokens once, drafts `M = 2` times) and one readout pass.

**Measured cost** (one thread, batch 64; seconds per step cover batch generation, forward, backward, clip
and AdamW, with one other single-threaded process running; the last column is a complete 3,000-step run
with its dev logs, where one was made):

| arm | parameters | s per step | complete run |
|---|---|---|---|
| `direct` | 773,008 | 0.098 | 305 s and 309 s |
| `loop_node` | 202,960 | 0.160 | 479 s |
| `cot_hard` | 785,762 | 0.100 | 329 s |
| `lat_dec` | 820,467 | 0.536 | not run |
| `stepjepa` | 820,467 | 0.541 | 1,788 s |
| `direct_x2` | 1,533,072 | 0.197 | not run |
| `stepjepa_nodec` | 807,697 | 0.378 | not run |
| `stepjepa_nosig` | 820,467 | 0.518 | not run |
| `lat_ans` | 807,697 | 0.264 | not run |

At batch 128 `stepjepa` takes 0.96 s per step and `direct` 0.19 s, so the 0.1 s target of the
implementation brief cannot be met, as §10.1 says. In one `stepjepa` step about half of the time is matrix
products of the token passes and 3% is SIGReg. The test evaluation of one run (11 sets of 1,000 examples
and the re-rooted control) took 18 s for `direct`, 48 s for `cot_hard`, 85 s for `loop_node` and 226 s for
`stepjepa`, measured on stand-in sets from a throwaway stream with two other processes running. No model
has been evaluated on the test stream.

The complete runs in the table are the implementer's sanity runs (seed 0, and seed 1 of `direct`), made in
a scratch directory with the dev set only. They are not pilot runs and left no result files in the project;
the delivered code reproduces the logged losses of the `stepjepa` run (checked on its first 100 steps).
`cot_hard` and `loop_node` passed the trained gate on dev. `direct` passed with seed 1 and failed with
seed 0 (100 / 100 / 24 / 7% at `k` = 1–4). `stepjepa` seed 0 failed: chance at every depth after 3,000
steps, with gold reconstruction at 99.5% or more in every field from step 750 on.

## 13. Orchestrator notes (binding; added after the design review, before any project code)

1. **Briefs versus this spec.** The task briefs handed to the implementer, the reviewers and the pilot were
   written against revision 1. Where a brief and this spec disagree, this spec wins. In particular:
   - Training never reads the test sets. A brief that asks `train.py` to "evaluate on the fixed test sets at
     the end" means the dev set; the test sets are read by the separate evaluation script of §7.
   - The pilot follows §10.3 (full step count; all three seeds of the cheap arms first; then seed 0 of
     `stepjepa`), not a reduced-step pilot, and may take up to two hours of wall-clock. Runs longer than
     nine minutes go in the background under `nohup` and are polled.
   - Budget, batch size and step count are those of §10.1.
2. **Session budget.** Priority 1 must finish. Priority 2 runs only while cores are free, in the order of §6.
   The sweep runner must therefore take the arms in §6 order and be safe to stop at any time.
3. **Result files.** One JSON per (arm, seed) for training (config, dev history, wall-clock, parameter
   count) and one per (arm, seed) for the test evaluation, so partial sweeps can be analysed.

4. **Step count: 6,000 for every arm, fixed before the pilot (2026-12-11).** This is the one doubling that
   §10.3 allows, taken before the pilot instead of after a 3,000-step pilot stage. Warmup (300 steps) and the
   `λ_J` ramp (1,500 steps) keep their fractions. Evidence, all of it dev accuracy at training depths on
   seed 0 or 1, from runs into scratch directories with the code as it stood before the review fixes
   (commit `24a4825`):
   - 3,000 steps (the implementer's sanity runs): `stepjepa` seed 0 fails the trained gate
     (8 / 7 / 7 / 7% at `k` = 1–4, chance is 6.25%), and so does `direct` seed 0 (100 / 100 / 24 / 7%);
     `direct` seed 1, `cot_hard` seed 0 and `loop_node` seed 0 pass. A 3,000-step pilot stage would
     therefore end in the doubling that §10.3 prescribes, so it is skipped.
   - 6,000 steps (the orchestrator's exploratory run): `stepjepa` seed 0 passes the trained gate
     (100 / 100 / 100 / 100% at `k` = 1–4 on the full dev set; halting exact at every dev depth). Its dev
     accuracy at training depths stayed at chance until about step 3,300: by then the next row's `sig`,
     `val` and `stop` were decoded correctly from the predicted latents and the accumulator was not. It left
     chance near step 3,500 and was at or above 96% at every training depth from step 5,000 on (log
     subset). Gold-step reconstruction at `λ_J = 1.0` (step 1,500) was 100 / 100 / 99.97 / 100% for
     `sig` / `val` / `acc` / `stop`, so the ramp check of §10.3 would pass. (The log also shows dev depths
     7 and 9, at 97.6% and 94.4%; they played no part in this decision.)
   No further increase of the step count follows, whatever the pilot shows (§10.3: at most one doubling);
   §8 says how untrained seeds are treated. Priority 1 at 6,000 steps costs about 7.5 core-hours.
   Longer runs made after the registered analysis, if any, are exploratory and are reported as such.

5. **Runs started before the end of the code review.** To use processor time that is idle while the review
   runs, the orchestrator starts the Priority-1 runs at the 6,000-step configuration with the code as it
   stands before the review fixes (an exact copy of the code of commit `24a4825`), in the order of §10.3,
   into `results/pre_review_6000/`. The two exploratory seed-0 runs of item 4 (`stepjepa`, `lat_dec`; same
   code, same configuration) are placed there too. This rule is written after the exploratory `stepjepa` run
   had finished and been read (its dev numbers are quoted in item 4), while the exploratory `lat_dec` run
   was still in progress (its dev log had been read up to step 4,250), and before any other 6,000-step run
   was started. A pre-review run becomes a final run only if the reviewed code reproduces it:
   (a) no change made after commit `24a4825` can alter, at any step, the numbers the arm computes in
       training (data stream, initial values, forward pass, loss, optimizer, schedule), judged by reading
       the differences, and confirmed by rerunning the first 500 steps of the arm on seed 0 with the reviewed
       code and finding every logged loss term and both dev log lines (steps 250 and 500) equal to the
       printed precision; and
   (b) if the code of a dev metric reported in the training JSON changed, the final dev metrics, the trained
       gate and the collapse flag are recomputed from the saved checkpoint with the reviewed code (if the dev
       history that the ramp check reads is affected, seed 0 of `stepjepa` is rerun instead).
   The decision is taken per arm. Runs of an arm that fails (a), or about which there is any doubt, are moved
   to `results/discarded_pre_review/` and rerun with the reviewed code. Adopted runs are moved to
   `results/main/` and listed as such in the protocol record of §10.3. Test sets are read only by the
   evaluation script, after the freeze, with the reviewed code, for adopted and new runs alike.
