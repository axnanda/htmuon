"""The shared relational backbone and the roles the arms build on it (SPEC.md sections 3, 4 and 6.1).

Every pass handles blocks of tokens. Rows never attend to anything but rows, so they are encoded once per
database and only their per-layer keys and values (the row cache) are kept. The same holds for every block
that later tokens attend to but that does not attend back (committed latents in P, latents in D and R):
such a block is run for its keys and values, and the tokens that read it are run against that context.
This is the role-mask table of the spec, expressed without a mask.
"""
import math

import torch
import torch.nn as nn
import torch.nn.functional as F

from relchain import FIELDS, N_SIG, N_VAL

ARMS = ('direct', 'loop_node', 'cot_hard', 'lat_dec', 'stepjepa',               # priority 1
        'direct_x2', 'stepjepa_nodec', 'stepjepa_nosig', 'lat_ans')             # priority 2
ROW_ARMS = ('direct', 'direct_x2', 'loop_node')
LATENT_ARMS = ('lat_dec', 'stepjepa', 'stepjepa_nodec', 'stepjepa_nosig', 'lat_ans')
NO_DECODER = ('stepjepa_nodec', 'lat_ans')


def unit_norm(x):
    """Parameter-free layer norm."""
    return F.layer_norm(x, x.shape[-1:])


def relational_bias(fk, dtype):
    """Additive attention bias of the row pass for heads 1-3, (B, 3, N, N): head 1 lets a row attend to
    the rows that point at it and to itself, heads 2-3 let it attend to every row."""
    B, N = fk.shape
    reverse = (fk[:, None, :] == torch.arange(N)[:, None]) | torch.eye(N, dtype=torch.bool)
    bias = torch.zeros(B, 3, N, N, dtype=dtype)
    bias[:, 0].masked_fill_(~reverse, float('-inf'))
    return bias


class Layer(nn.Module):
    """Pre-LN transformer layer with the four relational heads.

    Head 0 copies the value of a row's foreign-key target (one allowed key, weight 1, so it has no query
    or key projection), head 1 attends over the rows that point at a row plus the row itself, heads 2-3
    are global. self.q and self.k hold heads 1-3. A non-row token attends only to itself in heads 0-1,
    which hands it its own value, and to its context and its own block in the two global heads.
    """

    def __init__(self, d, heads, mlp_ratio):
        super().__init__()
        assert heads == 4 and d % heads == 0
        self.dh = d // heads
        self.ln1 = nn.LayerNorm(d)
        self.q = nn.Linear(d, 3 * self.dh)
        self.k = nn.Linear(d, 3 * self.dh)
        self.v = nn.Linear(d, d)
        self.o = nn.Linear(d, d)
        self.ln2 = nn.LayerNorm(d)
        self.fc1 = nn.Linear(d, mlp_ratio * d)
        self.fc2 = nn.Linear(mlp_ratio * d, d)

    def _heads(self, x):
        """(B, n, h * dh) -> (B, h, n, dh)"""
        return x.view(x.shape[0], x.shape[1], -1, self.dh).transpose(1, 2)

    def _global(self, linear, x):
        """The part of a projection that belongs to the two global heads (its last 2 * dh outputs)."""
        g = 2 * self.dh
        return self._heads(F.linear(x, linear.weight[-g:], linear.bias[-g:]))

    def _finish(self, h, attended):
        h = h + self.o(attended)
        return h + self.fc2(F.gelu(self.fc1(self.ln2(h))))

    def rows(self, h, fk, bias):
        """Row tokens h (B, N, d). Returns their new states and the global-head keys and values, each
        (B, 2, N, dh), that tokens of later passes attend to."""
        x = self.ln1(h)
        q, k, v = self._heads(self.q(x)), self._heads(self.k(x)), self._heads(self.v(x))
        attention = (q @ k.transpose(-1, -2) / math.sqrt(self.dh) + bias).softmax(-1)      # heads 1-3
        mixed = (attention @ v[:, 1:]).transpose(1, 2).flatten(2)
        fk_value = v[:, 0].gather(1, fk[:, :, None].expand(-1, -1, self.dh))                # head 0
        return self._finish(h, torch.cat([fk_value, mixed], -1)), (k[:, 1:], v[:, 2:])

    def global_kv(self, h):
        """Global-head keys and values of a block (rows or tokens) whose new states nobody reads."""
        x = self.ln1(h)
        return self._global(self.k, x), self._global(self.v, x)

    def tokens(self, h, context):
        """Non-row tokens h (T, n, d). In the global heads they attend to the context keys and values
        (T, 2, n_context, dh), if any, and to each other. Returns their new states and their own
        global-head keys and values."""
        x = self.ln1(h)
        q, k, v = self._global(self.q, x), self._global(self.k, x), self.v(x)
        g = 2 * self.dh
        v_global = self._heads(v[..., -g:])
        scores = q @ k.transpose(-1, -2)
        if context is None:
            mixed = (scores / math.sqrt(self.dh)).softmax(-1) @ v_global
        else:
            k_context, v_context = context
            n = k_context.shape[2]
            scores = torch.cat([q @ k_context.transpose(-1, -2), scores], -1)
            attention = (scores / math.sqrt(self.dh)).softmax(-1)
            mixed = attention[..., :n] @ v_context + attention[..., n:] @ v_global
        attended = torch.cat([v[..., :-g], mixed.transpose(1, 2).flatten(2)], -1)
        return self._finish(h, attended), (k, v_global)


class RelModel(nn.Module):
    def __init__(self, arm, d=128, layers=4, heads=4, mlp_ratio=4, K=2, M=2, n_sig=N_SIG, n_val=N_VAL):
        super().__init__()
        assert arm in ARMS
        self.arm, self.d, self.K, self.M = arm, d, K, M

        def vector(*shape):
            return nn.Parameter(torch.randn(*shape))

        # Shared modules come first and in a fixed order, so that for a given seed they start from the
        # same values in every arm.
        self.emb_sig = nn.Embedding(n_sig, d)
        self.emb_val = nn.Embedding(n_val, d)
        self.emb_stop = nn.Embedding(2, d)
        self.e_row = vector(d)
        n_layers = {'loop_node': 1, 'direct_x2': 2 * layers}.get(arm, layers)
        self.layers = nn.ModuleList(Layer(d, heads, mlp_ratio) for _ in range(n_layers))
        self.ln_f = nn.LayerNorm(d)

        field_sizes = (n_sig, n_val, n_val, 2)
        if arm in ROW_ARMS:
            self.row_head = nn.Linear(d, n_val)
        elif arm == 'cot_hard':
            self.emb_acc = nn.Embedding(n_val, d)
            self.e_step = vector(d)
            self.field_heads = nn.ModuleList(nn.Linear(d, n) for n in field_sizes)
        else:
            self.w_in = nn.Linear(d, d, bias=False)
            self.w_out = nn.Linear(d, d, bias=False)
            self.e_step, self.e_lat, self.e_draft, self.e_ans = vector(d), vector(d), vector(d), vector(d)
            self.f_field = vector(4, d)
            self.e_slot = vector(K, d)
            self.pool_q = vector(K, d)
            self.u0 = vector(K, d)
            self.halt = nn.Linear(d, 1)
            self.ans_head = nn.Linear(d, n_val)
            if arm not in NO_DECODER:
                self.e_canv = vector(d)
                self.field_heads = nn.ModuleList(nn.Linear(d, n) for n in field_sizes)

    # ---- rows ----

    def _row_tokens(self, sig, val, stop):
        return self.emb_sig(sig) + self.emb_val(val) + self.emb_stop(stop) + self.e_row

    def encode_rows(self, sig, val, stop, fk):
        """The row cache: global-head keys and values of the rows at every layer. It depends on the
        database only and is not detached; in the step-wise arms the gradient that comes back through it
        is all the training signal the row encoder gets. Nobody reads the rows' states after the last
        layer, so that layer only computes its keys and values."""
        h = self._row_tokens(sig, val, stop)
        bias = relational_bias(fk, h.dtype)
        cache = []
        for layer in self.layers[:-1]:
            h, kv = layer.rows(h, fk, bias)
            cache.append(kv)
        cache.append(self.layers[-1].global_kv(h))
        return cache

    def row_logits(self, sig, val, stop, fk):
        """direct and direct_x2: one pass over the rows, answer logits (B, N, V) at every row."""
        h = self._row_tokens(sig, val, stop)
        bias = relational_bias(fk, h.dtype)
        for layer in self.layers:
            h, _ = layer.rows(h, fk, bias)
        return self.row_head(self.ln_f(h))

    def loop_logits(self, sig, val, stop, fk, rounds):
        """loop_node: the one layer applied `rounds` times; answer logits (B, rounds, N, V) after every round."""
        h = self._row_tokens(sig, val, stop)
        bias = relational_bias(fk, h.dtype)
        logits = []
        for _ in range(rounds):
            h, _ = self.layers[0].rows(h, fk, bias)
            logits.append(self.row_head(self.ln_f(h)))
        return torch.stack(logits, 1)

    # ---- token blocks ----

    def _context(self, x, context=None):
        """Per-layer global-head keys and values of a block of tokens that later tokens attend to."""
        cache = []
        for i, layer in enumerate(self.layers[:-1]):
            x, kv = layer.tokens(x, context and context[i])
            cache.append(kv)
        cache.append(self.layers[-1].global_kv(x))
        return cache

    def _read(self, x, context=None):
        """Final states of a block of tokens that attend to the context and to each other."""
        for i, layer in enumerate(self.layers):
            x, _ = layer.tokens(x, context and context[i])
        return self.ln_f(x)

    def _latent_context(self, z):
        return self._context(self.w_in(z) + self.e_lat + self.e_slot)

    # ---- the four roles ----

    def encode_steps(self, states):
        """E: step states (n, 4) in FIELDS order -> latents (n, K, d). No rows are visible."""
        sig, val, acc, stop = states.unbind(-1)
        content = torch.stack([self.emb_sig(sig), self.emb_val(val), self.emb_val(acc), self.emb_stop(stop)], 1)
        h = self._read(content + self.f_field + self.e_step)
        weights = (h @ self.pool_q.T / math.sqrt(self.d)).softmax(1)       # (n, 4, K), over the content tokens
        return unit_norm(weights.transpose(1, 2) @ h)

    def predict(self, rows, db, z_prev):
        """P: one transition per entry. rows: the cache of encode_rows; db: (T,) the database of each
        entry; z_prev: (T, K, d). Returns the next latents (T, K, d) and the halting logits (T,)."""
        context = [(k[db], v[db]) for k, v in rows]
        # Committed tokens see the rows and each other but not the drafts: one pass serves all draft passes.
        committed = self._context(self.w_in(z_prev) + self.e_lat + self.e_slot, context)
        context = [(torch.cat([k, kc], 2), torch.cat([v, vc], 2)) for (k, v), (kc, vc) in zip(context, committed)]
        draft = self.u0.expand(len(db), -1, -1)
        for m in range(self.M):
            if m > 0:
                draft = self.w_in(z) + self.e_draft + self.e_slot
            h = self._read(draft, context)
            z = unit_norm(self.w_out(h))
        return z, self.halt(h.mean(1)).squeeze(1)

    def decode(self, z):
        """D: latents (n, K, d) -> logits of the four fields, read on four canvas tokens. No rows are visible."""
        canvas = (self.e_canv + self.f_field).expand(len(z), -1, -1)
        h = self._read(canvas, self._latent_context(z))
        return [head(h[:, i]) for i, head in enumerate(self.field_heads)]

    def readout(self, z):
        """R: latents (n, K, d) -> answer logits, read on one answer token. No rows are visible."""
        h = self._read(self.e_ans.expand(len(z), 1, -1), self._latent_context(z))
        return self.ans_head(h[:, 0])

    # ---- cot_hard ----

    def cot_step(self, rows, db, states):
        """One hop of cot_hard: discrete states (T, 4) -> logits of the four fields of the next state.
        The single state token attends to the rows of its database and to itself."""
        sig, val, acc, stop = states.unbind(-1)
        token = self.emb_sig(sig) + self.emb_val(val) + self.emb_acc(acc) + self.emb_stop(stop) + self.e_step
        h = self._read(token[:, None], [(k[db], v[db]) for k, v in rows])
        return [head(h[:, 0]) for head in self.field_heads]
