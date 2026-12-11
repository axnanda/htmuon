"""Generator invariants and the empirical no-shortcut checks of SPEC.md section 2."""
import numpy as np
import torch

import relchain as rc
from relchain import FIELDS, N_ROWS, N_SIG, N_VAL, NEVER

CHI2_15_P001 = 37.70      # chi-square quantile, 15 degrees of freedom, p = 0.001


def slow_walk(val, stop, fk, start):
    """Explicit walk from one row: (depth, answer, visited rows, running sums), or None if it never stops."""
    row, acc = start, val[start]
    rows, sums = [row], [acc]
    for t in range(1, len(fk) + 1):
        row = fk[row]
        acc = (acc + val[row]) % N_VAL
        rows.append(row)
        sums.append(acc)
        if stop[row] == 1:
            return t, acc, rows, sums
    return None


def mixed_batch(seed, n, depths=range(1, 21)):
    rng = np.random.default_rng(seed)
    return rc.sample(rng, rng.choice(list(depths), n))


def test_database_and_chain_structure():
    b = mixed_batch(0, 3000)
    B = len(b)
    assert b.sig.shape == b.val.shape == b.stop.shape == b.fk.shape == (B, N_ROWS)
    assert b.sig.min() >= 0 and b.sig.max() < N_SIG
    assert (b.sig.sort(1).values.diff(dim=1) > 0).all()                 # sig unique within a database
    assert b.val.min() == 0 and b.val.max() == N_VAL - 1
    assert set(b.stop.unique().tolist()) == {0, 1}
    assert b.fk.min() >= 0 and b.fk.max() < N_ROWS
    assert (b.fk != torch.arange(N_ROWS)).all()                         # no row points at itself
    for i in range(B):
        k = b.depth[i].item()
        chain = b.chain[i, :k + 1]
        assert (b.chain[i, k + 1:] == -1).all() and (b.states[i, k + 1:] == -1).all()
        assert len(set(chain.tolist())) == k + 1                        # chain rows distinct
        assert (b.fk[i, chain[:-1]] == chain[1:]).all()                 # fk follows the chain
        assert (b.stop[i, chain[:-1]] == 0).all() and b.stop[i, chain[-1]] == 1
        assert b.start[i] == chain[0]


def test_query_agrees_with_an_explicit_walk():
    b = mixed_batch(1, 2000)
    for i in range(len(b)):
        val, stop, fk = b.val[i].tolist(), b.stop[i].tolist(), b.fk[i].tolist()
        depth, answer, rows, sums = slow_walk(val, stop, fk, b.start[i].item())
        k = b.depth[i].item()
        assert depth == k                                               # depth is the first stop of the walk
        assert answer == b.answer[i].item()
        assert rows == b.chain[i, :k + 1].tolist()
        expected = [[b.sig[i, r].item(), val[r], s, stop[r]] for r, s in zip(rows, sums)]
        expected[0][FIELDS.index('stop')] = 0                           # s_0 has stop 0 by definition
        assert b.states[i, :k + 1].tolist() == expected
        assert b.states[i, 0, 1] == b.states[i, 0, 2]                   # acc_0 = val(r_0)


def test_row_labels_agree_with_an_explicit_walk():
    b = mixed_batch(2, 300)
    never = 0
    for i in range(len(b)):
        val, stop, fk = b.val[i].tolist(), b.stop[i].tolist(), b.fk[i].tolist()
        for row in range(N_ROWS):
            walk = slow_walk(val, stop, fk, row)
            if walk is None:
                never += 1
                assert b.row_depth[i, row] == NEVER and b.row_answer[i, row] == -1
            else:
                assert (b.row_depth[i, row].item(), b.row_answer[i, row].item()) == walk[:2]
    assert never > 0                                                    # the never-stopping case was exercised
    rows = torch.arange(len(b))
    assert (b.row_depth[rows, b.start] == b.depth).all() and (b.row_answer[rows, b.start] == b.answer).all()


def test_answer_is_uniform_at_every_depth():
    for k in sorted(set(rc.DEV_DEPTHS) | set(sum(rc.TEST_DEPTHS.values(), ()))):
        b = rc.sample(np.random.default_rng([10, k]), np.full(20000, k))
        counts = torch.bincount(b.answer, minlength=N_VAL).double()
        expected = len(b) / N_VAL
        assert ((counts - expected) ** 2 / expected).sum() < CHI2_15_P001, k


def lookup_accuracy(feature, answer):
    """Held-out accuracy of the best lookup table from a discrete feature to the answer: the table is
    fitted on the first half of the examples and scored on the second half."""
    half = len(answer) // 2
    _, codes = np.unique(feature, axis=0, return_inverse=True)
    codes = codes.reshape(-1)
    table = np.zeros((codes.max() + 1, N_VAL), dtype=np.int64)
    np.add.at(table, (codes[:half], answer[:half]), 1)
    return (table.argmax(1)[codes[half:]] == answer[half:]).mean()


def test_answer_is_not_predictable_from_shortcut_features():
    n = 80000
    chance = 1 / N_VAL
    bound = chance + 4 * (chance * (1 - chance) / (n / 2)) ** 0.5       # chance plus four standard errors
    sets = {'train depths': rc.sample_train(np.random.default_rng(20), n), 'depths 1-20': mixed_batch(21, n)}
    for name, b in sets.items():
        i = torch.arange(n)
        start_sig, start_val = b.sig[i, b.start], b.val[i, b.start]
        last_row = b.chain[i, b.depth]
        features = {
            'depth': b.depth,
            'start val': start_val,
            'start sig': start_sig,
            'start row features': torch.stack([start_sig, start_val, b.stop[i, b.start]], 1),
            'stop count': b.stop.sum(1),
            'depth and start val': torch.stack([b.depth, start_val], 1),
            'depth and stop count': torch.stack([b.depth, b.stop.sum(1)], 1),
            # strict subsets of the chain: everything but the last row, and the last row alone
            'acc before the last hop': b.states[i, b.depth - 1, FIELDS.index('acc')],
            'val of the last row': b.val[i, last_row],
            'sum of val over all rows': b.val.sum(1) % N_VAL,
        }
        for feature_name, feature in features.items():
            accuracy = lookup_accuracy(feature.numpy(), b.answer.numpy())
            assert accuracy < bound, (name, feature_name, accuracy)
    # the check has teeth: the full chain does determine the answer
    b = sets['train depths']
    full_chain = torch.stack([b.states[i, b.depth - 1, 2], b.val[i, b.chain[i, b.depth]]], 1)
    assert lookup_accuracy(full_chain.numpy(), b.answer.numpy()) == 1.0


def test_statistics_quoted_in_the_spec():
    b = rc.sample_train(np.random.default_rng(30), 20000)
    labelled = b.row_depth <= 4
    assert abs(labelled.sum(1).double().mean().item() - 22) < 0.3       # about 22 of 24 rows have depth <= 4
    shares = [((b.row_depth == k).sum() / labelled.sum()).item() for k in (1, 2, 3, 4)]
    assert np.allclose(shares, [0.50, 0.27, 0.15, 0.08], atol=0.01)
    assert set(b.depth.unique().tolist()) == set(rc.TRAIN_DEPTHS)
    assert np.allclose(torch.bincount(b.depth)[1:].double() / len(b), 0.25, atol=0.01)
    for k, share in {1: 0.50, 4: 0.44, 8: 0.35, 12: 0.27, 16: 0.19, 20: 0.10}.items():
        stops = rc.sample(np.random.default_rng([31, k]), np.full(4000, k)).stop.double().mean().item()
        assert abs(stops - share) < 0.01, (k, stops)


def same(a, b):
    return all(torch.equal(getattr(a, f), getattr(b, f)) for f in a.__dataclass_fields__)


def test_streams_are_seeded_and_separate():
    first = [rc.sample_train(rc.train_rng(0), 64) for _ in range(2)]
    assert same(*first)                                                 # the stream depends on the seed only
    assert not same(first[0], rc.sample_train(rc.train_rng(1), 64))
    rng = rc.train_rng(0)
    a, b = rc.sample_train(rng, 64), rc.sample_train(rng, 64)
    assert not same(a, b)                                               # fresh databases every batch

    dev, test = rc.dev_sets(), rc.test_sets()
    assert tuple(dev) == rc.DEV_DEPTHS and tuple(test) == (1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20)
    assert all(len(d) == 500 and (d.depth == k).all() for k, d in dev.items())
    assert all(len(d) == 1000 and (d.depth == k).all() for k, d in test.items())
    assert all(same(d, rc.test_sets()[k]) for k, d in test.items())     # fixed
    # Same depth, three streams, three different sets of databases.
    for k in rc.TRAIN_DEPTHS:
        train_like = rc.sample(rc.train_rng(0), np.full(500, k))
        assert not torch.equal(dev[k].sig, test[k].sig[:500])
        assert not torch.equal(dev[k].sig, train_like.sig) and not torch.equal(test[k].sig[:500], train_like.sig)


def test_draws_do_not_depend_on_the_depths():
    a = rc.sample(np.random.default_rng(40), np.full(50, 1))
    b = rc.sample(np.random.default_rng(40), np.full(50, 12))
    assert torch.equal(a.sig, b.sig) and torch.equal(a.val, b.val)
    assert torch.equal(a.chain[:, :2], b.chain[:, :2])


def test_reroot():
    b = rc.sample(np.random.default_rng(50), np.full(400, 12))
    for j in (1, 2, 3, 4, 12):
        r = rc.reroot(b, j)
        assert all(torch.equal(getattr(r, f), getattr(b, f)) for f in ('sig', 'val', 'stop', 'fk', 'row_depth', 'row_answer'))
        assert (r.depth == j).all() and torch.equal(r.chain, b.chain[:, 12 - j:])
        assert torch.equal(r.start, b.chain[:, 12 - j])
        i = torch.arange(len(b))
        assert torch.equal(r.answer, b.row_answer[i, r.start]) and (b.row_depth[i, r.start] == j).all()
        for n in range(0, len(b), 40):
            depth, answer, rows, sums = slow_walk(r.val[n].tolist(), r.stop[n].tolist(), r.fk[n].tolist(), r.start[n].item())
            assert (depth, answer) == (j, r.answer[n].item())
            assert r.states[n, :, 2].tolist() == sums and r.states[n, :, 3].tolist() == [0] * j + [1]
    assert same(rc.reroot(b, 12), b)
