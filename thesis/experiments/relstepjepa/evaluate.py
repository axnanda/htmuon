"""Inference procedures and metrics of every arm (SPEC.md sections 5 to 7), and the test evaluation.

Training imports evaluate() for the dev set. Run as a script, this file reads the test sets for one trained
run, once, and writes <out>/<arm>_s<seed>_test.json:

    python evaluate.py --arm stepjepa --seed 0 --out results/main
"""
import argparse
import json
import os
import time

import torch
import torch.nn.functional as F

import relchain
from model import LATENT_ARMS, NO_DECODER, RelModel
from objectives import sigreg
from relchain import FIELDS, TEST_DEPTHS, TRAIN_DEPTHS

# Inference budgets: latent and cot_hard steps (T_max) and loop_node rounds.
STANDARD = {'t_max': 16, 'rounds': 14}
EXTENDED = {'t_max': 24, 'rounds': 24}

# Per-depth metrics; a field that does not apply to an arm stays None.
METRICS = ('n', 'acc', 'acc_oracle', 'halt_exact', 'mean_steps', 'hop_acc_gold', 'hop_acc_loop',
           'hop_cos_gold', 'hop_cos_loop', 'rank_gold', 'rank_pred', 'acc_by_round')


def first_true(mask):
    """1-based position of the first True in every row of mask (B, T), or T if there is none."""
    T = mask.shape[1]
    return torch.where(mask, torch.arange(1, T + 1), T).min(1).values


def participation_ratio(v):
    """Effective rank (sum of eigenvalues)^2 / (sum of squared eigenvalues) of the covariance of the rows of v."""
    cov = torch.cov(v.double().T)
    return (cov.trace() ** 2 / (cov ** 2).sum()).item()


def infer(model, b, t_max, rounds):
    """Raw outputs of the arm's inference procedure on a chunk b whose examples share one depth k.

    pred is the answer without oracle information (learned halting, or the fixed number of rounds),
    pred_oracle the answer when the true step count is given. The hop_* entries compare step t = 1..k
    with the gold state, predicted either in one step from the gold previous state (gold) or by the
    model's own closed-loop rollout (loop)."""
    arm, B, k = model.arm, len(b), int(b.depth[0])
    db = torch.arange(B)
    rows = (b.sig, b.val, b.stop, b.fk)
    if arm in ('direct', 'direct_x2'):
        return {'pred': model.row_logits(*rows)[db, b.start].argmax(-1)}
    if arm == 'loop_node':
        assert k + 1 <= rounds
        by_round = model.loop_logits(*rows, rounds).argmax(-1).transpose(1, 2)[db, b.start]     # (B, rounds)
        return {'pred': by_round[:, -1], 'pred_oracle': by_round[:, k], 'by_round': by_round}

    assert k <= t_max
    cache = model.encode_rows(*rows)
    pair_db = db.repeat_interleave(k)                   # the transitions t = 1..k of every example
    nxt = b.states[:, 1:]
    if arm == 'cot_hard':
        def step(d, states):
            return torch.stack([lg.argmax(-1) for lg in model.cot_step(cache, d, states)], -1)

        states, rollout = b.states[:, 0], []
        for _ in range(t_max):
            states = step(db, states)
            rollout.append(states)
        rollout = torch.stack(rollout, 1)                                                       # (B, t_max, 4)
        halt = first_true(rollout[:, :, FIELDS.index('stop')] == 1)
        acc = rollout[:, :, FIELDS.index('acc')]
        return {'pred': acc[db, halt - 1], 'pred_oracle': acc[:, k - 1], 'halt': halt,
                'hop_gold': step(pair_db, b.states[:, :-1].flatten(0, 1)).view(B, k, 4) == nxt,
                'hop_loop': rollout[:, :k] == nxt}

    z, rollout, fired = model.encode_steps(b.states[:, 0]), [], []
    for _ in range(t_max):
        z, done_logit = model.predict(cache, db, z)
        rollout.append(z)
        fired.append(done_logit > 0)                    # p_done > 0.5
    rollout = torch.stack(rollout, 1)                   # (B, t_max, K, d)
    halt = first_true(torch.stack(fired, 1))
    out = {'pred': model.readout(rollout[db, halt - 1]).argmax(-1),
           'pred_oracle': model.readout(rollout[:, k - 1]).argmax(-1),
           'halt': halt, 'z_loop': rollout[:, :k]}
    if arm == 'lat_ans':                                # no gold latents beyond z_0
        return out

    def cosine(a, c):
        return F.cosine_similarity(a.flatten(2), c.flatten(2), dim=-1)

    def decoded(latents):
        logits = model.decode(latents.flatten(0, 1))
        return torch.stack([lg.argmax(-1) for lg in logits], -1).view(*latents.shape[:2], 4)

    z_gold = model.encode_steps(b.states.flatten(0, 1)).view(B, k + 1, *z.shape[1:])
    z_one = model.predict(cache, pair_db, z_gold[:, :-1].flatten(0, 1))[0].view(B, k, *z.shape[1:])
    out.update(z_gold=z_gold, cos_gold=cosine(z_one, z_gold[:, 1:]), cos_loop=cosine(rollout[:, :k], z_gold[:, 1:]))
    if arm not in NO_DECODER:
        out.update(hop_gold=decoded(z_one) == nxt, hop_loop=decoded(rollout[:, :k]) == nxt,
                   gold_dec=decoded(z_gold) == b.states)
    return out


def depth_metrics(raw, data):
    def rate(hit):
        return hit.double().mean().item()

    def by_hop_and_field(hit):                          # (B, k, 4) -> {field: [accuracy at hop 1..k]}
        return {name: hit[:, :, f].double().mean(0).tolist() for f, name in enumerate(FIELDS)}

    m = dict.fromkeys(METRICS)
    m['n'] = len(data)
    m['acc'] = rate(raw['pred'] == data.answer)
    if 'pred_oracle' in raw:
        m['acc_oracle'] = rate(raw['pred_oracle'] == data.answer)
    if 'halt' in raw:
        m['halt_exact'] = rate(raw['halt'] == data.depth)
        m['mean_steps'] = raw['halt'].double().mean().item()
    if 'by_round' in raw:
        m['acc_by_round'] = (raw['by_round'] == data.answer[:, None]).double().mean(0).tolist()
    for condition in ('gold', 'loop'):
        if f'hop_{condition}' in raw:
            m[f'hop_acc_{condition}'] = by_hop_and_field(raw[f'hop_{condition}'])
        if f'cos_{condition}' in raw:
            m[f'hop_cos_{condition}'] = raw[f'cos_{condition}'].double().mean(0).tolist()
    if 'z_gold' in raw:
        m['rank_gold'] = participation_ratio(raw['z_gold'].flatten(0, 2))
    if 'z_loop' in raw:
        m['rank_pred'] = participation_ratio(raw['z_loop'].flatten(0, 2))
    return m


def probe_accuracy(x_fit, y_fit, x_score, y_score, n_classes):
    """Held-out accuracy of a linear probe (multinomial logistic regression, L-BFGS) on frozen latents."""
    w = torch.zeros(x_fit.shape[1], n_classes, requires_grad=True)
    bias = torch.zeros(n_classes, requires_grad=True)
    opt = torch.optim.LBFGS([w, bias], max_iter=200, line_search_fn='strong_wolfe')

    def closure():
        opt.zero_grad()
        loss = F.cross_entropy(x_fit @ w + bias, y_fit) + 1e-4 * w.pow(2).sum()
        loss.backward()
        return loss

    with torch.enable_grad():
        opt.step(closure)
    return ((x_score @ w + bias).argmax(1) == y_score).double().mean().item()


def latent_health(arm, raws, sets, probes):
    """Latent health pooled over the evaluated sets (SPEC.md section 7): SIGReg value and participation
    ratio of gold and closed-loop predicted slot vectors, and how well the fields of a gold state can be
    read from its latent: with the decoder, or with linear probes where the arm trains no decoder."""
    def slots(key):
        return torch.cat([raw[key].flatten(0, 2) for raw in raws])

    health = {}
    for kind, key in (('gold', 'z_gold'), ('pred', 'z_loop')):
        if key in raws[0]:
            v = slots(key)
            health[f'rank_{kind}'] = participation_ratio(v)
            health[f'sigreg_{kind}'] = sigreg(v, torch.Generator().manual_seed(0)).item()
            health[f'n_{kind}'] = len(v)
    if arm not in NO_DECODER:
        hit = torch.cat([raw['gold_dec'].flatten(0, 1) for raw in raws]).double().mean(0)
        health['gold_dec'] = dict(zip(FIELDS, hit.tolist()))
    elif probes:
        # Fit on the first half of the examples of every depth, score on the second half. lat_ans has
        # no gold latents beyond z_0, so the latents of its closed-loop rollout are probed.
        key, first = ('z_loop', 1) if arm == 'lat_ans' else ('z_gold', 0)
        fit, score = [], []
        for raw, data in zip(raws, sets):
            cut = len(data) // 2
            for part, examples in ((fit, slice(0, cut)), (score, slice(cut, None))):
                part.append((raw[key][examples].flatten(2).flatten(0, 1), data.states[examples, first:].flatten(0, 1)))
        (x_fit, y_fit), (x_score, y_score) = [map(torch.cat, zip(*part)) for part in (fit, score)]
        sizes = (relchain.N_SIG, relchain.N_VAL, relchain.N_VAL, 2)
        health['probe'] = {field: probe_accuracy(x_fit, y_fit[:, f], x_score, y_score[:, f], sizes[f])
                           for f, field in enumerate(FIELDS)}
    return health


@torch.no_grad()
def evaluate(model, sets, t_max, rounds, probes=False, chunk=250):
    """Metrics of a model on {depth: Batch}: {'depth': {k: metrics}, 'health': latent health or None}."""
    raws = []
    for data in sets.values():
        parts = [infer(model, data.take(slice(i, i + chunk)), t_max, rounds) for i in range(0, len(data), chunk)]
        raws.append({name: torch.cat([part[name] for part in parts]) for name in parts[0]})
    result = {'depth': {str(k): depth_metrics(raw, data) for (k, data), raw in zip(sets.items(), raws)}}
    result['health'] = latent_health(model.arm, raws, list(sets.values()), probes) if model.arm in LATENT_ARMS else None
    return result


def trained_gate(per_depth):
    """SPEC.md section 7: primary answer accuracy of at least 90% at each training depth."""
    return all(per_depth[str(k)]['acc'] >= 0.9 for k in TRAIN_DEPTHS)


def is_collapsed(health):
    """SPEC.md section 7: a field of the gold latents is read back below 99%, or the participation ratio
    of the gold or of the predicted latents is below 2."""
    readback = health.get('gold_dec') or health['probe']
    ranks = [health[name] for name in ('rank_gold', 'rank_pred') if name in health]
    return min(readback.values()) < 0.99 or min(ranks) < 2


def pooled_accuracy(per_depth, depths, key):
    """Accuracy pooled over the examples of several depths (None if the metric does not apply)."""
    parts = [per_depth[str(k)] for k in depths]
    if any(p[key] is None for p in parts):
        return None
    return sum(p[key] * p['n'] for p in parts) / sum(p['n'] for p in parts)


def evaluate_on_test(arm, seed, out):
    """Reads the test sets for one trained run and writes its test result file."""
    stem = os.path.join(out, f'{arm}_s{seed}')
    if os.path.exists(stem + '_test.json'):
        print(f'{stem}_test.json exists, the test sets are read once per run')
        return
    start = time.time()
    checkpoint = torch.load(stem + '.pt')
    cfg = checkpoint['config']
    model = RelModel(arm, **{name: cfg[name] for name in ('d', 'layers', 'heads', 'mlp_ratio', 'K', 'M')})
    model.load_state_dict(checkpoint['model'])

    tests = relchain.test_sets()
    per_depth, health, rerooted = {}, {}, {}
    for group, depths in TEST_DEPTHS.items():
        budget = EXTENDED if group == 'ext' else STANDARD
        metrics = evaluate(model, {k: tests[k] for k in depths}, **budget)
        per_depth.update(metrics['depth'])
        health[group] = metrics['health']
        if group in ('far', 'ext'):
            # Re-rooted control: walks of training depth j inside the far and extended databases, under
            # the standard budget, as the in-distribution numbers they are compared with.
            for k in depths:
                queries = {j: relchain.reroot(tests[k], j) for j in TRAIN_DEPTHS}
                rerooted[str(k)] = {j: {name: m[name] for name in ('n', 'acc', 'acc_oracle', 'halt_exact')}
                                    for j, m in evaluate(model, queries, **STANDARD)['depth'].items()}

    result = {
        'arm': arm, 'seed': seed, 'config': cfg,
        'depth': per_depth,
        'health': health,
        'aggregate': {group: {key: pooled_accuracy(per_depth, depths, key) for key in ('acc', 'acc_oracle')}
                      for group, depths in TEST_DEPTHS.items()},
        'trained': trained_gate(per_depth),
        'rerooted': rerooted,
        'seconds': time.time() - start,
    }
    with open(stem + '_test.json.tmp', 'w') as f:
        json.dump(result, f, indent=1)
    os.replace(stem + '_test.json.tmp', stem + '_test.json')
    print(f'{arm} seed {seed}: ' + '  '.join(
        f'{group} {100 * agg["acc"]:.1f}' for group, agg in result['aggregate'].items()))
    return result


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--arm', required=True)
    parser.add_argument('--seed', type=int, required=True)
    parser.add_argument('--out', required=True)
    args = parser.parse_args()
    torch.set_num_threads(1)
    evaluate_on_test(args.arm, args.seed, args.out)


if __name__ == '__main__':
    main()
