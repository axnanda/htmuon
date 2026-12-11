"""RelChain: a recursive foreign-key walk with an accumulator (SPEC.md section 2).

One example is a small database (one table whose rows carry sig, val, stop and a self-referencing foreign
key fk) plus a query, the start row r_0. The walk r_t = fk(r_{t-1}) stops at the first t >= 1 with
stop(r_t) = 1; that t is the depth k, and the answer is the sum of val over r_0..r_k modulo N_VAL.
"""
from dataclasses import dataclass, fields

import numpy as np
import torch

N_ROWS, N_SIG, N_VAL = 24, 64, 16
FIELDS = ('sig', 'val', 'acc', 'stop')      # order of the last axis of Batch.states
NEVER = 1 << 20                             # row_depth of a row whose walk reaches no stop row

TRAIN_DEPTHS = (1, 2, 3, 4)
DEV_DEPTHS = (1, 2, 3, 4, 7, 9)
TEST_DEPTHS = {'in': (1, 2, 3, 4), 'near': (5, 6), 'far': (8, 10, 12), 'ext': (16, 20)}

# Independent seed streams: the first entry of the seed sequence names the stream.
TRAIN_STREAM, DEV_STREAM, TEST_STREAM = 0, 1, 2


@dataclass
class Batch:
    sig: torch.Tensor           # (B, N) row features
    val: torch.Tensor
    stop: torch.Tensor
    fk: torch.Tensor            # (B, N) the row each row points at
    start: torch.Tensor         # (B,) r_0
    depth: torch.Tensor         # (B,) k
    chain: torch.Tensor         # (B, kmax+1) r_0..r_k, padded with -1
    states: torch.Tensor        # (B, kmax+1, 4) step states s_0..s_k in FIELDS order, padded with -1
    answer: torch.Tensor        # (B,) acc_k
    row_depth: torch.Tensor     # (B, N) depth of the walk started at each row, NEVER if it does not stop
    row_answer: torch.Tensor    # (B, N) answer of that walk, -1 if it does not stop

    def __len__(self):
        return len(self.depth)

    def take(self, index):
        return Batch(**{f.name: getattr(self, f.name)[index] for f in fields(self)})


def chain_states(sig, val, chain, depths, n_val):
    """Step states along each chain: s_t = (sig(r_t), val(r_t), acc_t, stop(r_t)), with the stop field of
    s_0 equal to 0 by definition. On a chain stop(r_t) is 1 exactly at t = k."""
    on_chain = chain >= 0
    rows = np.where(on_chain, chain, 0)
    s_val = np.where(on_chain, np.take_along_axis(val, rows, 1), 0)
    s_stop = np.arange(chain.shape[1]) == depths[:, None]
    states = np.stack([np.take_along_axis(sig, rows, 1), s_val, np.cumsum(s_val, 1) % n_val, s_stop], -1)
    states[~on_chain] = -1
    return states


def row_labels(val, stop, fk, n_val):
    """Depth and answer of the walk started at every row. A walk that has met no stop row after N hops
    has seen every row it can reach and never stops."""
    B, N = fk.shape
    depth = np.full((B, N), NEVER)
    answer = np.full((B, N), -1)
    row, acc = np.tile(np.arange(N), (B, 1)), val.copy()
    for t in range(1, N + 1):
        row = np.take_along_axis(fk, row, 1)
        acc = (acc + np.take_along_axis(val, row, 1)) % n_val
        first_stop = (depth == NEVER) & (np.take_along_axis(stop, row, 1) == 1)
        depth[first_stop] = t
        answer[first_stop] = acc[first_stop]
    return depth, answer


def _assemble(sig, val, stop, fk, chain, depths, n_val):
    states = chain_states(sig, val, chain, depths, n_val)
    row_depth, row_answer = row_labels(val, stop, fk, n_val)
    arrays = dict(sig=sig, val=val, stop=stop, fk=fk, start=chain[:, 0], depth=depths, chain=chain,
                  states=states, answer=states[np.arange(len(depths)), depths, FIELDS.index('acc')],
                  row_depth=row_depth, row_answer=row_answer)
    return Batch(**{name: torch.from_numpy(np.ascontiguousarray(a, dtype=np.int64)) for name, a in arrays.items()})


def sample(rng, depths, n_rows=N_ROWS, n_sig=N_SIG, n_val=N_VAL):
    """One example per entry of depths. The random draws themselves do not depend on the depths."""
    depths = np.asarray(depths, dtype=np.int64)
    B, kmax = len(depths), int(depths.max())
    assert depths.min() >= 1 and kmax < n_rows

    sig = np.argsort(rng.random((B, n_sig)), axis=1)[:, :n_rows]    # a random size-N subset, in random order
    val = rng.integers(0, n_val, (B, n_rows))
    stop = rng.integers(0, 2, (B, n_rows))
    fk = rng.integers(0, n_rows - 1, (B, n_rows))
    fk += fk >= np.arange(n_rows)                                   # uniform over the other rows
    order = np.argsort(rng.random((B, n_rows)), axis=1)             # a random permutation of the rows

    # The chain r_0..r_k is the first k+1 rows of the permutation, so it sits at random positions.
    t = np.arange(kmax + 1)
    chain = np.where(t <= depths[:, None], order[:, :kmax + 1], -1)
    b, s = np.nonzero(t[:-1] < depths[:, None])                     # links r_s -> r_{s+1} for s < k
    fk[b, chain[b, s]] = chain[b, s + 1]
    stop[b, chain[b, s]] = 0
    stop[np.arange(B), chain[np.arange(B), depths]] = 1
    return _assemble(sig, val, stop, fk, chain, depths, n_val)


def reroot(batch, j, n_val=N_VAL):
    """The same databases queried from r_{k-j}: a walk of depth j. All examples must share one depth k."""
    k = int(batch.depth[0])
    assert (batch.depth == k).all() and 1 <= j <= k
    db = [getattr(batch, name).numpy() for name in ('sig', 'val', 'stop', 'fk')]
    return _assemble(*db, batch.chain.numpy()[:, k - j:], np.full(len(batch), j), n_val)


def train_rng(seed):
    return np.random.default_rng([TRAIN_STREAM, seed])


def sample_train(rng, batch_size):
    """The next training batch of a stream: depths uniform over TRAIN_DEPTHS, fresh databases."""
    return sample(rng, rng.integers(TRAIN_DEPTHS[0], TRAIN_DEPTHS[-1] + 1, batch_size))


def fixed_sets(stream, depths, n):
    """{depth: Batch of n examples}. Every (stream, depth) pair has its own generator."""
    return {k: sample(np.random.default_rng([stream, k]), np.full(n, k)) for k in depths}


def dev_sets():
    return fixed_sets(DEV_STREAM, DEV_DEPTHS, 500)


def test_sets():
    return fixed_sets(TEST_STREAM, sum(TEST_DEPTHS.values(), ()), 1000)
