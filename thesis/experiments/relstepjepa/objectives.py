"""Training objectives of every arm (SPEC.md sections 5 and 6.1).

Every loss value is a mean over all valid entries of the batch (examples x steps, and slots or fields
where they apply), not a mean of per-example means.
"""
import torch
import torch.nn.functional as F

from model import ROW_ARMS
from relchain import FIELDS

# Loss terms of the arms that share the full latent objective; lat_ans has its own objective below.
LATENT_TERMS = {
    'stepjepa': ('jepa', 'sigreg', 'rec', 'pdec', 'done', 'ans'),
    'lat_dec': ('sigreg', 'rec', 'pdec', 'done', 'ans'),
    'stepjepa_nodec': ('jepa', 'sigreg', 'done', 'ans'),
    'stepjepa_nosig': ('jepa', 'rec', 'pdec', 'done', 'ans'),
}


def sigreg(v, generator, n_dir=256, times_n=False):
    """Epps-Pulley distance between random 1-D projections of the rows of v (n, d) and N(0, 1), in the
    form printed in the paper: no sample-size factor unless times_n is set.

    The integral over [-4, 4] uses the 17-point trapezoid rule. Its integrand is even, so it is evaluated
    on the 9 nodes in [0, 4] and doubled."""
    u = torch.randn(n_dir, v.shape[1], generator=generator, dtype=v.dtype)
    u = u / u.norm(dim=1, keepdim=True)
    xi = torch.linspace(0, 4, 9, dtype=v.dtype)
    cos_sum, sin_sum = 0, 0
    for chunk in v.split(4096):                     # bounds memory on large evaluation samples
        angle = (chunk @ u.T)[:, :, None] * xi      # (n, n_dir, 9)
        cos_sum, sin_sum = cos_sum + angle.cos().sum(0), sin_sum + angle.sin().sum(0)
    gauss = torch.exp(-xi ** 2 / 2)
    integrand = ((cos_sum / len(v) - gauss) ** 2 + (sin_sum / len(v)) ** 2) * gauss
    step = xi[1] - xi[0]
    half = step * (integrand[:, 1:-1].sum(1) + (integrand[:, 0] + integrand[:, -1]) / 2)
    value = 2 * half.mean()
    return value * len(v) if times_n else value


def step_index(depth):
    """Flat example-major layout of the steps of a batch with mixed depths.

    Returns sb, st: example and step of every state (b, t), t = 0..k_b; and tgt: the positions in that
    list of the states with t >= 1. Entry p of tgt is one transition; its previous state is at tgt[p] - 1,
    and the transition into the previous step of the same example, if there is one, is entry p - 1."""
    t = torch.arange(int(depth.max()) + 1)
    sb, st = (t <= depth[:, None]).nonzero(as_tuple=True)
    return sb, st, (st >= 1).nonzero().squeeze(1)


def predictor_passes(model, rows, z, sb, st, tgt, s_ro):
    """The teacher-forced base pass and the self-rollouts of the predictor.

    Pass 1 predicts step t from the gold latent of step t-1. Pass s >= 2 predicts step t >= 2 from the
    prediction that pass s-1 made for step t-1 (step 1 always comes from the gold z_0). Steps t < s of pass
    s repeat pass s-1 exactly, so only the steps t >= s are recomputed.
    Returns (latents, halting logits) of the base pass and of the final rollout, one entry per transition."""
    pb, pt = sb[tgt], st[tgt]
    zhat, done = model.predict(rows, pb, z[tgt - 1])
    base = (zhat, done)
    for s in range(2, s_ro + 1):
        redo = (pt >= s).nonzero().squeeze(1)
        if len(redo) == 0:
            break
        z_new, done_new = model.predict(rows, pb[redo], zhat[redo - 1])
        zhat, done = zhat.index_copy(0, redo, z_new), done.index_copy(0, redo, done_new)
    return base, (zhat, done)


def latent_loss(model, batch, lam_j, generator, s_ro=3, sigreg_times_n=False):
    """stepjepa and its one-factor ablations. Returns the weighted total and the unweighted terms."""
    active = LATENT_TERMS[model.arm]
    rows = model.encode_rows(batch.sig, batch.val, batch.stop, batch.fk)
    sb, st, tgt = step_index(batch.depth)
    gold = batch.states[sb, st]
    z = model.encode_steps(gold)
    (z_base, done_base), (z_ro, done_ro) = predictor_passes(model, rows, z, sb, st, tgt, s_ro)
    pb, pt = sb[tgt], st[tgt]
    last = pt == batch.depth[pb]                    # the final transition of every example, in example order

    terms = {}
    if 'jepa' in active:
        target = z[tgt].detach()
        terms['jepa'] = F.mse_loss(z_base, target) + F.mse_loss(z_ro, target)
    if 'sigreg' in active:
        terms['sigreg'] = sum(sigreg(x.flatten(0, 1), generator, times_n=sigreg_times_n)
                              for x in (z, z_base, z_ro)) / 3
    if 'rec' in active:
        # Final-rollout predictions of step 1 are the base predictions, so only steps >= 2 are decoded again.
        redone = (pt >= 2).nonzero().squeeze(1)
        logits = model.decode(torch.cat([z, z_base, z_ro[redone]]))
        target = torch.cat([gold, gold[tgt], gold[tgt[redone]]])
        ce = torch.stack([F.cross_entropy(lg, target[:, f], reduction='none') for f, lg in enumerate(logits)], 1)
        ce_gold, ce_base, ce_redone = ce.mean(1).split([len(z), len(tgt), len(redone)])
        terms['rec'] = ce_gold.mean()
        terms['pdec'] = ce_base.mean() + ce_base.index_copy(0, redone, ce_redone).mean()
    is_last = last.to(done_base.dtype)
    terms['done'] = (F.binary_cross_entropy_with_logits(done_base, is_last)
                     + F.binary_cross_entropy_with_logits(done_ro, is_last))
    # Gold-readout mixing with alpha_g = 0.5; the gold latent is not detached.
    answer = model.readout(torch.cat([z_ro[last], z[tgt[last]]]))
    from_rollout, from_gold = answer.split(len(batch))
    terms['ans'] = 0.5 * F.cross_entropy(from_rollout, batch.answer) + 0.5 * F.cross_entropy(from_gold, batch.answer)

    total = sum(lam_j * value if name == 'jepa' else value for name, value in terms.items())
    return total, terms


def lat_ans_loss(model, batch):
    """lat_ans: a closed-loop rollout from z_0 for k steps, trained on the answer and on halting only."""
    rows = model.encode_rows(batch.sig, batch.val, batch.stop, batch.fk)
    sb, st, tgt = step_index(batch.depth)
    pb, pt = sb[tgt], st[tgt]
    z0 = model.encode_steps(batch.states[:, 0])
    zhat = z0.new_zeros(len(tgt), *z0.shape[1:])
    done = z0.new_zeros(len(tgt))
    for t in range(1, int(batch.depth.max()) + 1):
        now = (pt == t).nonzero().squeeze(1)
        z_new, done_new = model.predict(rows, pb[now], z0[pb[now]] if t == 1 else zhat[now - 1])
        zhat, done = zhat.index_copy(0, now, z_new), done.index_copy(0, now, done_new)
    last = pt == batch.depth[pb]
    terms = {'ans': F.cross_entropy(model.readout(zhat[last]), batch.answer),
             'done': F.binary_cross_entropy_with_logits(done, last.to(done.dtype))}
    return terms['ans'] + terms['done'], terms


def row_loss(model, batch, max_depth, rounds=None):
    """direct, direct_x2 and loop_node: answers at every row whose own walk has depth <= max_depth.
    loop_node is supervised after every round j >= the depth of the row's walk."""
    rows = (batch.sig, batch.val, batch.stop, batch.fk)
    labelled = batch.row_depth <= max_depth
    if model.arm != 'loop_node':
        loss = F.cross_entropy(model.row_logits(*rows)[labelled], batch.row_answer[labelled])
    else:
        logits = model.loop_logits(*rows, rounds)                                   # (B, rounds, N, V)
        round_no = torch.arange(1, rounds + 1)[:, None]
        labelled = labelled[:, None] & (round_no >= batch.row_depth[:, None])       # (B, rounds, N)
        loss = F.cross_entropy(logits[labelled], batch.row_answer[:, None].expand_as(labelled)[labelled])
    return loss, {'ans': loss}


def cot_loss(model, batch):
    """cot_hard, teacher forced: gold s_{t-1} in, s_t out; the sum over the four fields of the
    cross-entropy, each a mean over the valid steps."""
    rows = model.encode_rows(batch.sig, batch.val, batch.stop, batch.fk)
    sb, st, tgt = step_index(batch.depth)
    gold = batch.states[sb, st]
    logits = model.cot_step(rows, sb[tgt], gold[tgt - 1])
    terms = {name: F.cross_entropy(lg, gold[tgt, f]) for f, (name, lg) in enumerate(zip(FIELDS, logits))}
    return sum(terms.values()), terms


def compute_loss(model, batch, *, lam_j, generator, max_depth, rounds=None, s_ro=3, sigreg_times_n=False):
    """The training objective of model.arm on one batch: (total, {term: unweighted value})."""
    if model.arm in ROW_ARMS:
        return row_loss(model, batch, max_depth, rounds)
    if model.arm == 'cot_hard':
        return cot_loss(model, batch)
    if model.arm == 'lat_ans':
        return lat_ans_loss(model, batch)
    return latent_loss(model, batch, lam_j, generator, s_ro, sigreg_times_n)
