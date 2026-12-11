"""Review checks of what a training run reads: the same training stream in every arm whatever the
evaluation schedule, the dev stream for evaluation, and never the test stream."""
import tempfile

import numpy as np
import torch

import evaluate as evaluation
import relchain as rc
import train
from model import ARMS, RelModel

TINY = dict(batch=8, steps=3, log_every=1, dev_log_n=6, dev_n=6)


def test_every_arm_reads_the_same_training_batches_and_never_the_test_sets():
    seen, sample_train, test_sets = {}, rc.sample_train, rc.test_sets

    def spy(rng, batch_size):
        batch = sample_train(rng, batch_size)
        seen[key].append(torch.cat([batch.sig, batch.val, batch.stop, batch.fk, batch.states.flatten(1)], 1))
        return batch

    def forbidden():
        raise AssertionError('training read the test sets')

    rc.sample_train, rc.test_sets = spy, forbidden
    try:
        with tempfile.TemporaryDirectory() as out:
            for arm in ARMS:
                for eval_every in (1, 3):               # evaluating more often must not move the stream
                    key = (arm, eval_every)
                    seen[key] = []
                    train.run({**train.DEFAULTS, **TINY, 'arm': arm, 'seed': 1, 'eval_every': eval_every,
                               'out': f'{out}/{arm}_{eval_every}'})
    finally:
        rc.sample_train, rc.test_sets = sample_train, test_sets
    reference = seen[('direct', 1)]
    assert len(reference) == 3
    for key, batches in seen.items():
        assert len(batches) == 3 and all(torch.equal(a, b) for a, b in zip(batches, reference)), key
    # and it is the stream the generator defines for that seed
    rng = rc.train_rng(1)
    assert all(torch.equal(rc.sample_train(rng, 8).sig, batch[:, :rc.N_ROWS]) for batch in reference)


def test_evaluation_changes_neither_the_model_nor_the_random_state():
    sets = {k: rc.sample(np.random.default_rng([79, k]), np.full(6, k)) for k in (2, 5)}
    for arm in ('direct', 'loop_node', 'cot_hard', 'stepjepa', 'stepjepa_nodec', 'lat_ans'):
        torch.manual_seed(3)
        model = RelModel(arm)
        before = {name: value.clone() for name, value in model.state_dict().items()}
        rng_state = torch.random.get_rng_state()
        evaluation.evaluate(model, sets, **evaluation.STANDARD, probes=True)
        assert torch.equal(torch.random.get_rng_state(), rng_state), arm
        assert all(torch.equal(value, before[name]) for name, value in model.state_dict().items()), arm
        assert all(p.grad is None for p in model.parameters()) and torch.is_grad_enabled()
