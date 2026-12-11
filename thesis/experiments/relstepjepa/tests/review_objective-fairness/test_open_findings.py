"""Review findings as tests. Each of these FAILED on the code as reviewed (11 December); a test passes once
its finding is fixed. If a finding is accepted as it is, delete its test.

    OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 python3 tests/review_objective-fairness/run.py open_findings
"""
import json
import tempfile

import torch

import train
from model import RelModel

TINY = dict(batch=8, log_every=1, eval_every=1000, dev_log_n=4, dev_n=4)


def test_a_changed_configuration_is_not_answered_with_an_old_result():
    """SPEC.md 10.3 doubles the step count for every arm after a failed gate. Asking for the new step count
    in a directory that holds a result of the old one must not leave the old result standing in silence:
    arms trained before and after the change would then be compared under different budgets."""
    with tempfile.TemporaryDirectory() as out:
        cfg = {**train.DEFAULTS, **TINY, 'arm': 'cot_hard', 'seed': 0, 'out': out}
        train.run({**cfg, 'steps': 2})
        try:
            train.run({**cfg, 'steps': 4})
        except Exception:
            return                                      # refusing is a valid answer
        with open(f'{out}/cot_hard_s0.json') as f:
            assert json.load(f)['config']['steps'] == 4, 'the 2-step result was kept for a 4-step request'


def test_sigreg_directions_are_independent_of_the_initial_parameters():
    """The projection directions of SIGReg are meant to be random. No direction drawn during training may
    be one of the model's own initial vectors (embedding rows, role and field embeddings, pooling queries)."""
    seed, steps = 1, 10
    drawn = []
    randn = torch.randn

    def spy(*shape, **kwargs):
        out = randn(*shape, **kwargs)
        if kwargs.get('generator') is not None and torch.is_grad_enabled():     # training, not the dev log
            drawn.append(out)
        return out

    torch.randn = spy
    try:
        with tempfile.TemporaryDirectory() as out:
            train.run({**train.DEFAULTS, **TINY, 'arm': 'stepjepa', 'seed': seed, 'steps': steps, 'out': out})
    finally:
        torch.randn = randn
    assert len(drawn) == 3 * steps and all(u.shape == (256, 128) for u in drawn)

    torch.manual_seed(seed)
    initial = torch.cat([p.detach().reshape(-1, 128) for p in RelModel('stepjepa').parameters()
                         if p.shape[-1] == 128 and p.numel() <= 64 * 128])
    hits = {}
    for call, u in enumerate(drawn):
        same = (u[:, None] == initial).all(-1).any(1).sum().item()
        if same:
            hits[f'step {call // 3}, trajectory {call % 3}'] = same
    assert not hits, f'directions equal to initial parameter vectors: {hits}'
