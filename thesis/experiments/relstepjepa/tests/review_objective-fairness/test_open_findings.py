"""Review findings as tests. Each of these FAILED on the code as reviewed (11 December); a test passes once
its finding is fixed. If a finding is accepted as it is, delete its test.

    OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 python3 tests/review_objective-fairness/run.py open_findings
"""
import tempfile

import torch

import train
from model import RelModel

TINY = dict(batch=8, log_every=1, eval_every=1000, dev_log_n=4, dev_n=4)


def test_a_changed_configuration_is_not_answered_with_an_old_result():
    """SPEC.md 10.3 doubles the step count for every arm after a failed gate. Asking for the new step count
    in a directory that holds a result of the old one must be refused or carried out. Leaving the old
    result standing in silence lets arms trained before and after the change be compared under different
    budgets (sweep.py skips such runs the same way, before train.py is called)."""
    with tempfile.TemporaryDirectory() as out:
        cfg = {**train.DEFAULTS, **TINY, 'arm': 'cot_hard', 'seed': 0, 'out': out}
        train.run({**cfg, 'steps': 2})
        try:
            result = train.run({**cfg, 'steps': 4})
        except (Exception, SystemExit):
            return                                      # refusing is a valid answer
        assert result is not None and result['config']['steps'] == 4, 'the 2-step result was kept for a 4-step request'


def test_sigreg_directions_are_independent_of_the_initial_parameters():
    """The projection directions of SIGReg are meant to be random. No direction drawn in training or for the
    latent-health value of the dev log may be one of the model's own initial vectors (embedding rows, role
    and field embeddings, pooling queries). Seed 0, because the dev log seeds its directions with 0."""
    seed, steps = 0, 10
    drawn = {True: [], False: []}                       # in training (gradients on), in evaluation
    randn = torch.randn

    def spy(*shape, **kwargs):
        out = randn(*shape, **kwargs)
        if kwargs.get('generator') is not None:
            drawn[torch.is_grad_enabled()].append(out)
        return out

    torch.randn = spy
    try:
        with tempfile.TemporaryDirectory() as out:
            train.run({**train.DEFAULTS, **TINY, 'arm': 'stepjepa', 'seed': seed, 'steps': steps, 'out': out})
    finally:
        torch.randn = randn
    assert len(drawn[True]) == 3 * steps and drawn[False]

    torch.manual_seed(seed)
    initial = torch.cat([p.detach().reshape(-1, 128) for p in RelModel('stepjepa').parameters()
                         if p.shape[-1] == 128 and p.numel() <= 64 * 128])
    hits = {}
    for training, matrices in drawn.items():
        for call, u in enumerate(matrices):
            same = (u[:, None] == initial).all(-1).any(1).sum().item()
            if same:
                hits[f'step {call // 3}, trajectory {call % 3}' if training else f'evaluation call {call}'] = same
    assert not hits, f'directions equal to initial parameter vectors: {hits}'
