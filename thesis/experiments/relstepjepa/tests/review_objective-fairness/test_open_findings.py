"""Review findings as tests. Each of these FAILED on the code as reviewed (11 December); a test passes once
its finding is fixed. If a finding is accepted as it is, delete its test.

    OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 python3 tests/review_objective-fairness/run.py open_findings
"""
import os
import sys
import tempfile

import torch

import evaluate
import relchain as rc
import train
from model import RelModel

TINY = dict(batch=8, log_every=1, eval_every=1000, dev_log_n=4, dev_n=4)
REGISTERED_STEPS = 6000     # SPEC.md 13.4


# ---- one budget for every arm ----

def test_a_changed_configuration_is_not_answered_with_an_old_result():
    """Asking for a step count in a directory that holds a result of the same arm and seed with another
    one must be refused or carried out. Leaving the old result standing in silence lets arms trained
    before and after a change be compared under different budgets (sweep.py skips such runs the same
    way, before train.py is called)."""
    with tempfile.TemporaryDirectory() as out:
        cfg = {**train.DEFAULTS, **TINY, 'arm': 'cot_hard', 'seed': 0, 'out': out}
        train.run({**cfg, 'steps': 2})
        try:
            result = train.run({**cfg, 'steps': 4})
        except (Exception, SystemExit):
            return                                      # refusing is a valid answer
        assert result is not None and result['config']['steps'] == 4, 'the 2-step result was kept for a 4-step request'


def test_one_output_directory_holds_one_budget():
    """The analysis compares the arms of one output directory. A run asked for with another step count
    than the results that directory already holds must be refused, not trained next to them."""
    with tempfile.TemporaryDirectory() as out:
        cfg = {**train.DEFAULTS, **TINY, 'seed': 0, 'out': out}
        train.run({**cfg, 'arm': 'cot_hard', 'steps': 2})
        try:
            train.run({**cfg, 'arm': 'direct', 'steps': 4})
        except (Exception, SystemExit):
            return
        raise AssertionError('direct was trained for 4 steps next to a 2-step cot_hard result')


def test_a_run_started_without_a_step_count_gets_the_registered_one():
    """SPEC.md 13.4 fixes 6,000 steps for every arm. train.py started without --steps, as in the usage
    examples of train.py and sweep.py, must not fall back to another budget."""
    requested = {}
    run, argv = train.run, sys.argv
    train.run, sys.argv = requested.update, ['train.py', '--arm', 'direct']
    try:
        train.main()
    except SystemExit:
        return                                          # demanding the option is a valid answer
    finally:
        train.run, sys.argv = run, argv
    assert requested['steps'] == REGISTERED_STEPS, f"a run without --steps trains for {requested['steps']} steps"


def test_a_retrained_run_does_not_keep_the_test_result_of_the_old_checkpoint():
    """SPEC.md 10.3 (6) reruns and re-evaluates the affected arms after a fix. A test file left from the
    old checkpoint must not stand for the retrained model in silence: the evaluation is refused or redone.
    The test sets are stand-ins from a throwaway stream, and a changed learning rate stands for the fix."""
    def stand_in_test_sets():
        return rc.fixed_sets(9, sum(rc.TEST_DEPTHS.values(), ()), 4)

    test_sets, learning_rate = rc.test_sets, train.learning_rate
    rc.test_sets = stand_in_test_sets
    try:
        with tempfile.TemporaryDirectory() as out:
            cfg = {**train.DEFAULTS, **TINY, 'arm': 'cot_hard', 'seed': 0, 'steps': 2, 'out': out}
            train.run(cfg)
            assert evaluate.evaluate_on_test('cot_hard', 0, out) is not None
            os.remove(os.path.join(out, 'cot_hard_s0.json'))
            train.learning_rate = lambda step, cfg: 0.5 * learning_rate(step, cfg)
            train.run(cfg)
            try:
                again = evaluate.evaluate_on_test('cot_hard', 0, out)
            except (Exception, SystemExit):
                return                                  # refusing is a valid answer
            assert again is not None, 'the test result of the old checkpoint was kept for the retrained model'
    finally:
        rc.test_sets, train.learning_rate = test_sets, learning_rate


# ---- SIGReg directions of the dev log ----

def test_the_logged_sigreg_value_does_not_project_on_the_initial_embeddings():
    """The latent-health SIGReg value uses fixed directions from a generator seeded with 0, and a generator
    seeded with s replays the stream that torch.manual_seed(s) gave to the initialisation. In a seed-0 run
    the first 83 of the 256 directions are therefore the run's own initial embedding rows (sig, val, stop,
    e_row), and its logged value is not comparable with that of the other seeds."""
    seed = 0
    drawn = []
    randn = torch.randn

    def spy(*shape, **kwargs):
        out = randn(*shape, **kwargs)
        if kwargs.get('generator') is not None and not torch.is_grad_enabled():     # the dev log, not training
            drawn.append(out)
        return out

    torch.randn = spy
    try:
        with tempfile.TemporaryDirectory() as out:
            train.run({**train.DEFAULTS, **TINY, 'arm': 'stepjepa', 'seed': seed, 'steps': 2, 'out': out})
    finally:
        torch.randn = randn
    assert drawn

    torch.manual_seed(seed)
    initial = torch.cat([p.detach().reshape(-1, 128) for p in RelModel('stepjepa').parameters()
                         if p.shape[-1] == 128 and p.numel() <= 64 * 128])
    shared = [(u[:, None] == initial).all(-1).any(1).sum().item() for u in drawn]
    assert not any(shared), f'directions equal to initial parameter vectors, per logged value: {shared}'
