"""A naive reference for the backbone and its roles: one database at a time, all tokens of a pass in one
sequence, one explicit boolean mask per head (the role-mask table of SPEC.md section 3). It shares the
parameters with model.py and nothing else."""
import math

import torch
import torch.nn.functional as F

from model import unit_norm


def layer_forward(layer, x, masks):
    """x: (n, d) tokens; masks[h][i, j]: token i may attend to token j in head h."""
    dh = layer.dh
    y = layer.ln1(x)
    q, k, v = layer.q(y), layer.k(y), layer.v(y)
    heads = []
    for h, mask in enumerate(masks):
        assert mask.any(1).all()                        # no attention row is ever empty
        if h == 0:
            assert (mask.sum(1) == 1).all()             # one allowed key, weight 1: no query or key needed
            attention = mask.to(x.dtype)
        else:                                           # layer.q and layer.k hold heads 1-3
            scores = q[:, (h - 1) * dh:h * dh] @ k[:, (h - 1) * dh:h * dh].T / math.sqrt(dh)
            attention = scores.masked_fill(~mask, float('-inf')).softmax(-1)
        heads.append(attention @ v[:, h * dh:(h + 1) * dh])
    x = x + layer.o(torch.cat(heads, -1))
    return x + layer.fc2(F.gelu(layer.fc1(layer.ln2(x))))


def joint_forward(model, x, masks):
    for layer in model.layers:
        x = layer_forward(layer, x, masks)
    return model.ln_f(x)


def role_masks(fk, blocks, sees):
    """Per-head masks for the sequence [rows; blocks...] of one database.

    fk: (N,) foreign keys; blocks: {name: size} of the non-row blocks in order; sees: {name: the blocks,
    possibly 'rows', that its tokens attend to in the global heads}. Rows attend to all rows there."""
    N = len(fk)
    span, n = {'rows': range(N)}, N
    for name, size in blocks.items():
        span[name] = range(n, n + size)
        n += size
    head0 = torch.eye(n, dtype=torch.bool)              # non-row tokens: themselves only
    head1 = torch.eye(n, dtype=torch.bool)
    glob = torch.zeros(n, n, dtype=torch.bool)
    head0[:N] = False
    for i in range(N):
        head0[i, fk[i]] = True                          # head 0: a row -> its foreign-key target
        head1[fk[i], i] = True                          # head 1: a row -> the rows that point at it, and itself
        glob[i, :N] = True
    for name, targets in sees.items():
        for i in span[name]:
            for target in targets:
                glob[i, list(span[target])] = True
    return [head0, head1, glob, glob]


def row_tokens(model, b, i):
    return model.emb_sig(b.sig[i]) + model.emb_val(b.val[i]) + model.emb_stop(b.stop[i]) + model.e_row


def row_logits(model, b, i):
    """direct: answer logits at every row of database i."""
    return model.row_head(joint_forward(model, row_tokens(model, b, i), role_masks(b.fk[i], {}, {})))


def loop_logits(model, b, i, rounds):
    """loop_node: the single layer applied `rounds` times, logits after every round."""
    x, masks, logits = row_tokens(model, b, i), role_masks(b.fk[i], {}, {}), []
    for _ in range(rounds):
        x = layer_forward(model.layers[0], x, masks)
        logits.append(model.row_head(model.ln_f(x)))
    return torch.stack(logits)


def content_tokens(model, state):
    sig, val, acc, stop = state
    tokens = torch.stack([model.emb_sig(sig) + model.f_field[0], model.emb_val(val) + model.f_field[1],
                          model.emb_val(acc) + model.f_field[2], model.emb_stop(stop) + model.f_field[3]])
    return tokens + model.e_step


def encode_step(model, b, i, state):
    """E with the rows of database i in the sequence: content -> the 4 content tokens only."""
    N = b.fk.shape[1]
    masks = role_masks(b.fk[i], {'content': 4}, {'content': ['content']})
    h = joint_forward(model, torch.cat([row_tokens(model, b, i), content_tokens(model, state)]), masks)
    weights = (h[N:] @ model.pool_q.T / math.sqrt(model.d)).softmax(0)
    return unit_norm(weights.T @ h[N:]), h[:N]


def latent_tokens(model, z):
    return model.w_in(z) + model.e_lat + model.e_slot


def predict(model, b, i, z_prev):
    """P: committed -> rows, committed; draft -> rows, committed, draft; M joint passes.
    Returns the next latent, the halting logit and the row states of the last pass."""
    N, K = b.fk.shape[1], model.K
    masks = role_masks(b.fk[i], {'committed': K, 'draft': K},
                       {'committed': ['rows', 'committed'], 'draft': ['rows', 'committed', 'draft']})
    draft = model.u0
    for m in range(model.M):
        if m > 0:
            draft = model.w_in(z) + model.e_draft + model.e_slot
        h = joint_forward(model, torch.cat([row_tokens(model, b, i), latent_tokens(model, z_prev), draft]), masks)
        z = unit_norm(model.w_out(h[N + K:]))
    return z, model.halt(h[N + K:].mean(0)).squeeze(0), h[:N]


def decode(model, b, i, z):
    """D with the rows in the sequence: latent -> latent; canvas -> latent, canvas."""
    N, K = b.fk.shape[1], model.K
    masks = role_masks(b.fk[i], {'latent': K, 'canvas': 4}, {'latent': ['latent'], 'canvas': ['latent', 'canvas']})
    tokens = torch.cat([row_tokens(model, b, i), latent_tokens(model, z), model.e_canv + model.f_field])
    h = joint_forward(model, tokens, masks)[N + K:]
    return [head(h[f]) for f, head in enumerate(model.field_heads)]


def readout(model, b, i, z):
    """R with the rows in the sequence: latent -> latent; answer -> latent, answer."""
    N, K = b.fk.shape[1], model.K
    masks = role_masks(b.fk[i], {'latent': K, 'answer': 1}, {'latent': ['latent'], 'answer': ['latent', 'answer']})
    tokens = torch.cat([row_tokens(model, b, i), latent_tokens(model, z), model.e_ans[None]])
    return model.ans_head(joint_forward(model, tokens, masks)[-1])


def cot_step(model, b, i, state):
    """cot_hard: one state token that attends to the rows and to itself."""
    sig, val, acc, stop = state
    token = model.emb_sig(sig) + model.emb_val(val) + model.emb_acc(acc) + model.emb_stop(stop) + model.e_step
    masks = role_masks(b.fk[i], {'state': 1}, {'state': ['rows', 'state']})
    h = joint_forward(model, torch.cat([row_tokens(model, b, i), token[None]]), masks)[-1]
    return [head(h) for head in model.field_heads]
