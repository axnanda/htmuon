"""Review checks of the generator and of the fixed dev and test sets themselves (SPEC.md section 2).

Everything here recomputes the task from the raw rows with plain Python walks; nothing from relchain is
reused except the sets under test. No model is involved, so reading the test sets here decides nothing.
"""
import numpy as np
import torch

import relchain as rc
from relchain import N_ROWS, N_SIG, N_VAL

CHI2_P1E4 = {15: 44.3, 22: 55.0, 63: 113.5}     # chi-square quantiles at p = 1e-4


def walk(val, stop, fk, start):
    """(depth, answer, rows r_0..r_k, running sums) of the walk from start, or None if it never stops."""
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


def check_set(b, k, all_rows):
    assert (b.depth == k).all() and b.chain.shape == (len(b), k + 1) and b.states.shape == (len(b), k + 1, 4)
    for i in range(len(b)):
        sig, val, stop, fk = (x[i].tolist() for x in (b.sig, b.val, b.stop, b.fk))
        assert len(set(sig)) == N_ROWS and all(0 <= s < N_SIG for s in sig)
        assert all(0 <= v < N_VAL for v in val) and set(stop) <= {0, 1}
        assert all(0 <= f < N_ROWS and f != r for r, f in enumerate(fk))
        depth, answer, rows, sums = walk(val, stop, fk, b.start[i].item())
        assert depth == k and answer == b.answer[i].item() and rows == b.chain[i].tolist()
        assert len(set(rows)) == k + 1
        gold = [[sig[r], val[r], s, int(t == k)] for t, (r, s) in enumerate(zip(rows, sums))]
        assert b.states[i].tolist() == gold
        assert gold[0][1] == gold[0][2] and gold[0][3] == 0 and stop[rows[0]] == 0
        for row in (range(N_ROWS) if all_rows else ()):
            w = walk(val, stop, fk, row)
            label = (b.row_depth[i, row].item(), b.row_answer[i, row].item())
            assert label == ((rc.NEVER, -1) if w is None else w[:2])


def database_keys(b):
    """One key per database: its sig column. Two independent databases share it with probability ~1e-41,
    and streams that restart the same generator share it even when their later draws differ."""
    return {r.tobytes() for r in b.sig.numpy()}


def test_dev_and_test_sets_are_what_the_spec_says():
    dev, test = rc.dev_sets(), rc.test_sets()
    assert list(dev) == [1, 2, 3, 4, 7, 9] and list(test) == [1, 2, 3, 4, 5, 6, 8, 10, 12, 16, 20]
    for k, b in dev.items():
        assert len(b) == 500
        check_set(b, k, all_rows=True)
    for k, b in test.items():
        assert len(b) == 1000
        check_set(b, k, all_rows=k in (1, 4, 12, 20))


def test_no_database_is_shared_between_streams():
    dev, test = rc.dev_sets(), rc.test_sets()
    keys = {('dev', k): database_keys(b) for k, b in dev.items()}
    keys.update({('test', k): database_keys(b) for k, b in test.items()})
    assert all(len(s) == (500 if name == 'dev' else 1000) for (name, _), s in keys.items())     # no duplicates
    fixed = set().union(*keys.values())
    assert len(fixed) == sum(len(s) for s in keys.values())
    for seed in (0, 1, 2):                              # the first 300 training batches of every seed
        rng = rc.train_rng(seed)
        train = set().union(*(database_keys(rc.sample_train(rng, 64)) for _ in range(300)))
        assert len(train) == 300 * 64 and not (train & fixed)


def test_test_answers_are_uniform():
    test = rc.test_sets()
    for k, b in test.items():
        counts = torch.bincount(b.answer, minlength=N_VAL).double()
        assert ((counts - len(b) / N_VAL) ** 2 / (len(b) / N_VAL)).sum() < CHI2_P1E4[15], k
    pooled = torch.bincount(torch.cat([b.answer for b in test.values()]), minlength=N_VAL).double()
    assert ((pooled - 11000 / N_VAL) ** 2 / (11000 / N_VAL)).sum() < CHI2_P1E4[15]


def chi2(counts):
    counts = np.asarray(counts, dtype=float)
    expected = counts.sum() / len(counts)
    return ((counts - expected) ** 2 / expected).sum()


def test_free_parts_of_a_database_are_uniform():
    """What the generator does not set on purpose is uniform: sig values, val, the foreign keys of the
    non-chain rows and of r_k, the stop flags of non-chain rows, and the position of the chain."""
    n = 40000
    rng = np.random.default_rng([77, 0])
    for depths in (rng.integers(1, 5, n), np.full(n, 12)):
        b = rc.sample(rng, depths)
        i = torch.arange(n)
        on_chain = torch.zeros(n, N_ROWS, dtype=torch.bool)
        on_chain[i[:, None].expand_as(b.chain)[b.chain >= 0], b.chain[b.chain >= 0]] = True
        last = b.chain[i, b.depth]
        free_fk = ~on_chain
        free_fk[i, last] = True

        assert chi2(torch.bincount(b.sig.flatten(), minlength=N_SIG)) < CHI2_P1E4[63]
        assert chi2(torch.bincount(b.val.flatten(), minlength=N_VAL)) < CHI2_P1E4[15]
        assert chi2(torch.bincount(b.val[on_chain], minlength=N_VAL)) < CHI2_P1E4[15]
        assert abs(b.stop[~on_chain].double().mean().item() - 0.5) < 0.005
        # the foreign key of a free row is uniform over the other 23 rows: offset (fk - row) mod N in 1..23
        offset = ((b.fk - torch.arange(N_ROWS)) % N_ROWS)[free_fk]
        assert offset.min() == 1 and chi2(torch.bincount(offset, minlength=N_ROWS)[1:]) < CHI2_P1E4[22]
        target_on_chain = on_chain[i[:, None].expand(-1, N_ROWS)[free_fk], b.fk[free_fk]].double().mean().item()
        own = on_chain[free_fk].double()                # a row never points at itself
        expected = ((on_chain.sum(1, keepdim=True).expand(-1, N_ROWS)[free_fk] - own) / (N_ROWS - 1)).mean().item()
        assert abs(target_on_chain - expected) < 0.005
        assert chi2(torch.bincount(b.start, minlength=N_ROWS)) < 60 and chi2(torch.bincount(last, minlength=N_ROWS)) < 60


def test_chain_vals_do_not_leak_through_the_other_rows():
    """The answer is uniform given everything but one chain row's val: resampling the val of r_j alone
    shifts the answer by the same amount, and all step and row labels stay consistent."""
    b = rc.sample(np.random.default_rng([77, 1]), np.full(200, 6))
    for j in (0, 3, 6):
        val = b.val.clone()
        i = torch.arange(len(b))
        val[i, b.chain[:, j]] = (val[i, b.chain[:, j]] + 5) % N_VAL
        depth, answer = rc.row_labels(val.numpy(), b.stop.numpy(), b.fk.numpy(), N_VAL)
        assert (torch.from_numpy(depth)[i, b.start] == 6).all()
        assert torch.equal(torch.from_numpy(answer)[i, b.start], (b.answer + 5) % N_VAL)


def test_reroot_against_plain_walks():
    for k in (8, 20):
        b = rc.sample(np.random.default_rng([77, k]), np.full(60, k))
        for j in (1, 2, 3, 4):
            r = rc.reroot(b, j)
            assert all(torch.equal(getattr(r, f), getattr(b, f)) for f in ('sig', 'val', 'stop', 'fk'))
            assert torch.equal(r.start, b.chain[:, k - j])
            check_set(r, j, all_rows=True)
