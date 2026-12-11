"""Review checks of the step indexing of the training targets, with the exact-walk oracle of
test_metrics_with_oracles.py in place of the model.

The oracle answers with a logit of 1 on the true class and 0 elsewhere, so a loss term has one known value
when, and only when, every target it is compared with is the true one: the next state of the walk, the
halting flag at t = k, the answer at the last step, the row answers at the labelled rows and rounds.
"""
import math

import numpy as np
import torch
import torch.nn.functional as F

import relchain as rc
from objectives import cot_loss, lat_ans_loss, latent_loss, row_loss
from relchain import N_SIG, N_VAL
from test_metrics_with_oracles import Oracle, row_walks


def ce(n):
    """Cross-entropy of a logit vector that is 1 on the true one of n classes and 0 elsewhere."""
    return math.log(1 + (n - 1) / math.e)


FIELD_CE = [ce(N_SIG), ce(N_VAL), ce(N_VAL), ce(2)]
DONE = math.log(1 + math.exp(-1))                       # binary cross-entropy of a logit of +-1 with the right sign


def batch(n=48):
    b = rc.sample_train(np.random.default_rng([78, 9]), n)
    assert set(b.depth.tolist()) == {1, 2, 3, 4}
    return b


def generator():
    return torch.Generator().manual_seed(0)


def close(value, expected):
    return abs(value.item() - expected) < 1e-9


def test_latent_targets_are_the_true_walk():
    b = batch()
    for s_ro in (1, 2, 3):
        _, terms = latent_loss(Oracle('stepjepa'), b, 1.0, generator(), s_ro=s_ro)
        assert terms['jepa'].item() == 0.0                              # predictions equal the gold latents
        assert close(terms['rec'], sum(FIELD_CE) / 4) and close(terms['pdec'], 2 * sum(FIELD_CE) / 4)
        assert close(terms['done'], 2 * DONE) and close(terms['ans'], ce(N_VAL))

    # each term moves when its target would be off by one step
    _, terms = latent_loss(Oracle('stepjepa', halt_shift=1), b, 1.0, generator())
    assert terms['done'] > 2 * DONE + 0.1 and close(terms['pdec'], 2 * sum(FIELD_CE) / 4)
    i = torch.arange(len(b))
    fault = b.sig[i, b.chain[i, b.depth - 1]]                           # the last transition of every example
    _, terms = latent_loss(Oracle('stepjepa', acc_fault_sig=fault), b, 1.0, generator())
    assert terms['ans'] > ce(N_VAL) + 0.1 and terms['pdec'] > 2 * sum(FIELD_CE) / 4 and terms['jepa'] > 0
    assert close(terms['rec'], sum(FIELD_CE) / 4) and close(terms['done'], 2 * DONE)


def test_cot_and_lat_ans_targets_are_the_true_walk():
    b = batch()
    _, terms = cot_loss(Oracle('cot_hard'), b)
    assert all(close(terms[name], value) for name, value in zip(rc.FIELDS, FIELD_CE))
    _, terms = cot_loss(Oracle('cot_hard', halt_shift=1), b)
    assert terms['stop'] > ce(2) + 0.1 and close(terms['acc'], ce(N_VAL))

    _, terms = lat_ans_loss(Oracle('lat_ans'), b)
    assert close(terms['ans'], ce(N_VAL)) and close(terms['done'], DONE)
    _, terms = lat_ans_loss(Oracle('lat_ans', halt_shift=-1), b)
    assert terms['done'] > DONE + 0.1 and close(terms['ans'], ce(N_VAL))


class RightUpToDepth(Oracle):
    """direct: right at the rows whose walk has depth <= limit, off by one at every other row."""

    def __init__(self, limit):
        super().__init__('direct')
        self.limit = limit

    def row_logits(self, sig, val, stop, fk):
        depth, answer = row_walks(val, stop, fk)
        return F.one_hot(torch.where(depth <= self.limit, answer, (answer + 1) % N_VAL), N_VAL).double()


def test_row_labels_are_used_at_the_right_rows_and_rounds():
    b = batch()
    assert (b.row_depth > 4).any() and (b.row_depth == rc.NEVER).any()
    # rows with a deeper or never-ending walk carry no label, rows of depth 4 do
    assert close(row_loss(RightUpToDepth(4), b, max_depth=4)[0], ce(N_VAL))
    assert row_loss(RightUpToDepth(3), b, max_depth=4)[0] > ce(N_VAL) + 0.05
    for rounds in (5, 8):
        # right from round depth on: every supervised (row, round) pair has round >= depth ...
        assert close(row_loss(Oracle('loop_node'), b, max_depth=4, rounds=rounds)[0], ce(N_VAL))
        # ... and the pairs with round = depth are among them
        assert row_loss(Oracle('loop_node', round_delay=1), b, max_depth=4, rounds=rounds)[0] > ce(N_VAL) + 0.05
