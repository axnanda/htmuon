"""Summarises the result files of one results directory (SPEC.md sections 7 and 8).

    python analyze.py results/main

Reads every <arm>_s<seed>.json (a training run with its dev-set metrics) and <arm>_s<seed>_test.json (its
test evaluation) in the directory and writes, into the same directory:

    summary.md                  the runs; a table per metric by depth (mean ± s.d. over seeds) and every seed
                                by itself, for the test sets and for the dev set; the hypotheses H1-H5 decided
                                by the rules of SPEC.md section 8; the controls of section 7
    summary.csv                 long format: arm, seed, split, depth, metric, value
    fig_accuracy_by_depth.png   answer accuracy by depth (test sets if there is a test evaluation, else dev)

The hypotheses are decided on the test sets only. Arms, seeds and metrics that are missing are left out of
the tables and reported as untested.
"""
import argparse
import csv
import glob
import itertools
import json
import os
import re
from statistics import mean, stdev

import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
import torch

from model import ARMS
from relchain import FIELDS, N_VAL, TEST_DEPTHS, TRAIN_DEPTHS

CHANCE = 1 / N_VAL
SPLITS = {'test': 'test sets', 'dev': 'dev set'}
RATES = ('acc', 'acc_oracle', 'halt_exact')     # shares of examples, pooled over the depth groups
TABLES = {                                      # metric: (title, factor, decimals)
    'acc': ('Primary answer accuracy, % (no oracle information)', 100, 1),
    'acc_oracle': ('Oracle-step answer accuracy, % (the true depth is given)', 100, 1),
    'halt_exact': ('Halting exact-match rate, % (the model stops at step k)', 100, 1),
    'mean_steps': ('Mean halting step', 1, 2),
}

# Decision rules of SPEC.md section 8.
BASELINES = ('direct', 'direct_x2', 'loop_node', 'cot_hard', 'lat_ans')    # only their trained seeds are compared
BEATS_BY, MATCHES_WITHIN, CEILING, WELL_ABOVE_CHANCE, AT_CHANCE = 0.10, 0.05, 0.95, 0.50, 0.10
REGISTERED_SEEDS = 3
EPS = 1e-9      # accuracies are multiples of 1/n, so this only absorbs rounding in sums and means

# Figure: one hue per Priority-1 arm (first five slots of a palette checked for colour-vision deficiency);
# a Priority-2 arm takes the hue of the arm it varies, with a broken line. Every arm has its own marker.
INK, INK_2, GRID, AXIS = '#191919', '#666666', '#e7e7e7', '#c2c2c2'
BLUE, ORANGE, AQUA, YELLOW, MAGENTA = '#257de0', '#f47230', '#00b894', '#f2a600', '#ee7fac'
STYLES = {
    'stepjepa': (BLUE, '-', 'o'), 'stepjepa_nodec': (BLUE, '--', 'X'), 'stepjepa_nosig': (BLUE, ':', 'P'),
    'cot_hard': (ORANGE, '-', 's'),
    'lat_dec': (AQUA, '-', '^'), 'lat_ans': (AQUA, '--', '<'),
    'loop_node': (YELLOW, '-', 'D'),
    'direct': (MAGENTA, '-', 'v'), 'direct_x2': (MAGENTA, '--', '>'),
}


# ---------------------------------------------------------------------------------------------- data

def load(directory):
    """{arm: {seed: {'train': training result, 'test': test result}}}; a part is there if its file is.
    Arms come in the order of SPEC.md section 6."""
    runs = {}
    for path in sorted(glob.glob(os.path.join(directory, '*.json'))):
        match = re.fullmatch(r'(.+)_s(\d+)(_test)?\.json', os.path.basename(path))
        if match:
            with open(path) as f:
                result = json.load(f)
            runs.setdefault(match[1], {}).setdefault(int(match[2]), {})['test' if match[3] else 'train'] = result
    order = [arm for arm in ARMS if arm in runs] + sorted(set(runs) - set(ARMS))
    return {arm: dict(sorted(runs[arm].items())) for arm in order}


def per_depth(run, split):
    """{depth: metrics} of one run on the dev set (kept in its training file) or on the test sets."""
    if split == 'dev':
        return run['train']['dev']['depth'] if 'train' in run else {}
    return run['test']['depth'] if 'test' in run else {}


def pooled(depths, group, metric):
    """A rate pooled over the examples of the depths in group; None if a depth or the metric is missing.
    A rate is hits / n, so round() recovers the hit counts and the result is exact at the thresholds."""
    parts = [depths.get(str(k)) or {} for k in group]
    if any(part.get(metric) is None for part in parts):
        return None
    return sum(round(part[metric] * part['n']) for part in parts) / sum(part['n'] for part in parts)


def records(runs):
    """Rows (arm, seed, split, depth, metric, value): every number stored per depth, and the rates pooled
    over each depth group that the split covers (depth is then the name of the group)."""
    rows = []
    for arm, seeds in runs.items():
        for seed, run in seeds.items():
            for split in SPLITS:
                depths = per_depth(run, split)
                for depth in sorted(depths, key=int):
                    rows += [(arm, seed, split, int(depth), metric, value)
                             for metric, value in depths[depth].items() if isinstance(value, (int, float))]
                for group, ks in TEST_DEPTHS.items():
                    for metric in RATES:
                        value = pooled(depths, ks, metric)
                        if value is not None:
                            rows.append((arm, seed, split, group, metric, value))
    return rows


def index(rows):
    """{(split, metric, arm, depth or group): {seed: value}}"""
    cells = {}
    for arm, seed, split, depth, metric, value in rows:
        cells.setdefault((split, metric, arm, depth), {})[seed] = value
    return cells


def columns(cells, split):
    """The depths of a split in increasing order, then the depth groups it covers."""
    seen = {depth for found, _, _, depth in cells if found == split}
    return sorted(depth for depth in seen if isinstance(depth, int)) + [group for group in TEST_DEPTHS if group in seen]


# -------------------------------------------------------------------------------------------- tables

def table(header, rows):
    lines = ['| ' + ' | '.join(header) + ' |', '|' + '---|' * len(header)]
    return '\n'.join(lines + ['| ' + ' | '.join(row) + ' |' for row in rows])


def column_name(column):
    if isinstance(column, int):
        return str(column)
    return f'{column} {TEST_DEPTHS[column][0]}–{TEST_DEPTHS[column][-1]}'


def mean_sd(values, factor=100, decimals=1):
    """'mean ± s.d.' over seeds (sample standard deviation); the value itself for a single seed."""
    values = list(values)
    text = f'{factor * mean(values):.{decimals}f}'
    return text + f' ± {factor * stdev(values):.{decimals}f}' if len(values) > 1 else text


def yes_no(flag):
    return '–' if flag is None else 'yes' if flag else 'no'


def count(flags):
    """'2/3' for a list of flags; '–' if none applies."""
    flags = [flag for flag in flags if flag is not None]
    return f'{sum(flags)}/{len(flags)}' if flags else '–'


def mean_table(cells, arms, split, metric):
    """Arms by depth: mean ± s.d. over seeds. A cell with fewer seeds than its arm has says so."""
    _, factor, decimals = TABLES[metric]
    cols = [c for c in columns(cells, split) if isinstance(c, int) or metric in RATES]
    rows = []
    for arm in arms:
        by_column = [cells.get((split, metric, arm, c), {}) for c in cols]
        n = max(map(len, by_column), default=0)
        if n:
            rows.append([f'`{arm}`', str(n)] + [
                mean_sd(found.values(), factor, decimals) + (f' (n={len(found)})' if len(found) < n else '')
                if found else '–' for found in by_column])
    return table(['arm', 'seeds'] + [column_name(c) for c in cols], rows) if rows else None


def seed_table(cells, runs, split):
    """Primary answer accuracy of every seed by depth, with its trained gate on this split."""
    cols = columns(cells, split)
    rows = []
    for arm, seeds in runs.items():
        for seed, run in seeds.items():
            part = run.get('train' if split == 'dev' else 'test')
            if part:
                found = [cells.get((split, 'acc', arm, c), {}).get(seed) for c in cols]
                rows.append([f'`{arm}`', str(seed), yes_no(part.get('trained'))]
                            + ['–' if value is None else f'{100 * value:.1f}' for value in found])
    return table(['arm', 'seed', 'trained'] + [column_name(c) for c in cols], rows)


def runs_section(runs):
    """What was run: seeds, configuration, parameter counts, wall-clock, trained gate and collapse flag."""
    rows, notes, configs = [], [], {}
    for arm, seeds in runs.items():
        train = {seed: run['train'] for seed, run in seeds.items() if 'train' in run}
        test = {seed: run['test'] for seed, run in seeds.items() if 'test' in run}
        for seed, run in seeds.items():
            configs[f'{arm} s{seed}'] = (run.get('train') or run['test'])['config']
        minutes = [result['seconds'] / 60 for result in train.values()]
        per_step = [1 / result['steps_per_sec'] for result in train.values() if result.get('steps_per_sec')]
        rows.append([
            f'`{arm}`',
            ', '.join(map(str, seeds)),
            ', '.join(sorted({f'{result["params"]:,}' for result in train.values()})) or '–',
            f'{mean(minutes):.1f} ({min(minutes):.1f}–{max(minutes):.1f})' if minutes else '–',
            f'{mean(per_step):.3f}' if per_step else '–',
            count(result.get('trained') for result in train.values()),
            count(result.get('collapsed') for result in train.values()),
            ', '.join(map(str, test)) or 'none',
            count(result.get('trained') for result in test.values()),
            f'{mean(result["seconds"] for result in test.values()) / 60:.1f}' if test else '–',
        ])
        notes += [f'`{arm}` seed {seed} stopped at step {result["diverged_step"]} with a non-finite loss.'
                  for seed, result in train.items() if result.get('diverged_step') is not None]
        missing = [str(seed) for seed in train if seed not in test]
        if test and missing:
            notes.append(f'`{arm}`: no test evaluation of seed {", ".join(missing)}.')
    text = table(['arm', 'seeds', 'parameters', 'training, minutes per run: mean (range)', 's per step',
                  'trained on dev', 'collapsed on dev', 'seeds with a test evaluation', 'trained on test',
                  'test evaluation, minutes'], rows)

    settings = sorted({key for config in configs.values() for key in config} - {'arm', 'seed', 'out'})
    values = {key: {name: json.dumps(config.get(key)) for name, config in configs.items()} for key in settings}
    shared = [f'{key} = {next(iter(found.values()))}' for key, found in values.items() if len(set(found.values())) == 1]
    text += '\n\nConfiguration shared by all runs: ' + ', '.join(shared) + '.'
    for key, found in values.items():
        if len(set(found.values())) > 1:
            groups = {value: [name for name in found if found[name] == value] for value in sorted(set(found.values()))}
            notes.append(f'**The runs differ in `{key}`**, so they are not one configuration (SPEC.md 6.1, '
                         'fairness rules): ' + '; '.join(f'{value} in {", ".join(names)}' for value, names in groups.items()) + '.')
    return text + ''.join(f'\n\n{note}' for note in notes)


# --------------------------------------------------------------------------------- decision rules

def test_scores(runs, arm, group):
    """{seed: primary answer accuracy on the test sets of a depth group} of the evaluated seeds of an arm."""
    found = {seed: pooled(per_depth(run, 'test'), TEST_DEPTHS[group], 'acc') for seed, run in runs.get(arm, {}).items()}
    return {seed: value for seed, value in found.items() if value is not None}


def test_gate(runs, arm):
    """{seed: trained gate on the test set} of the evaluated seeds of an arm."""
    return {seed: run['test'].get('trained') for seed, run in runs.get(arm, {}).items() if 'test' in run}


def usable(runs, arm):
    """The seeds of an arm that enter a comparison: every evaluated seed of stepjepa and its ablations
    (an untrained seed is a failed seed), only the trained seeds of a baseline arm."""
    return [seed for seed, trained in test_gate(runs, arm).items() if trained or arm not in BASELINES]


def per_seed(values):
    return ', '.join(f's{seed} {100 * value:.1f}' for seed, value in values.items())


def describe(runs, arm, group):
    """The per-seed accuracies of an arm that enter a comparison, their mean, and how the seeds split."""
    gate, scores = test_gate(runs, arm), test_scores(runs, arm, group)
    kept = {seed: scores[seed] for seed in usable(runs, arm) if seed in scores}
    left_out = {seed: scores[seed] for seed in scores if seed not in kept}
    text = f'`{arm}`, {column_name(group)}: {per_seed(kept) or "no usable seed"}'
    if len(kept) > 1:
        text += f'; mean {100 * mean(kept.values()):.1f}'
    above = sum(value >= WELL_ABOVE_CHANCE for value in kept.values())
    if 0 < above < len(kept):
        text += f'; the seeds split: {above} at or above {100 * WELL_ABOVE_CHANCE:.0f}%, {len(kept) - above} below'
    text += f'. Trained gate passed by {count(gate.values())} evaluated seeds'
    if left_out:
        text += f'; untrained seeds are left out ({per_seed(left_out)})'
    elif arm not in BASELINES and not all(gate.values()):
        text += '; untrained seeds count as failed seeds and stay in'
    return text + '.'


def permutation_p(a, b):
    """Exact one-sided two-sample permutation test of mean(a) - mean(b): the share of the ways to relabel
    the pooled values that give a difference at least as large, and the smallest share possible."""
    values, observed = a + b, mean(a) - mean(b)
    splits = list(itertools.combinations(range(len(values)), len(a)))
    as_large = sum(mean(values[i] for i in chosen) - mean(v for i, v in enumerate(values) if i not in chosen)
                   >= observed - EPS for chosen in splits)
    return as_large / len(splits), 1 / len(splits)


def sign_flip_p(differences):
    """Exact one-sided sign-flip test of the mean paired difference, and the smallest p it can give."""
    flips = list(itertools.product((1, -1), repeat=len(differences)))
    as_large = sum(sum(sign * d for sign, d in zip(signs, differences)) >= sum(differences) - EPS for signs in flips)
    return as_large / len(flips), 1 / len(flips)


def compare(runs, a, b):
    """The comparison 'a beats b' of SPEC.md section 8, on far accuracy and under the ceiling rule.

    Returns (outcome, group, exploratory, lines). outcome is 'beats' (a beats b), 'matches' (b matches a),
    'inconclusive', 'ceiling' or 'untested'; group is the depth group that decided it; exploratory says
    that an arm has only two usable seeds; lines are the numbers behind the outcome."""
    for arm in (a, b):
        if not test_gate(runs, arm):
            return 'untested', 'far', False, [f'No test evaluation of `{arm}`.']
    lines = [describe(runs, arm, 'far') for arm in (a, b)]
    seeds = {arm: usable(runs, arm) for arm in (a, b)}
    for arm in (a, b):
        if len(seeds[arm]) < 2:
            reason = ('baseline not trained under this budget' if arm in BASELINES and len(test_gate(runs, arm)) > 1
                      else 'a comparison needs at least two seeds')
            return 'untested', 'far', False, lines + [f'`{arm}` has {len(seeds[arm])} usable seed(s): {reason}.']

    group = 'far'
    scores = {arm: test_scores(runs, arm, group) for arm in (a, b)}
    if min(scores[arm][seed] for arm in (a, b) for seed in seeds[arm]) >= CEILING - EPS:
        group = 'ext'
        scores = {arm: test_scores(runs, arm, group) for arm in (a, b)}
        lines.append(f'Every seed of both arms is at or above {100 * CEILING:.0f}%: not discriminated at depths '
                     f'{TEST_DEPTHS["far"][0]}–{TEST_DEPTHS["far"][-1]}. The comparison is repeated on the extended sets.')
        lines += [describe(runs, arm, group) for arm in (a, b)]
        if min(scores[arm][seed] for arm in (a, b) for seed in seeds[arm]) >= CEILING - EPS:
            lines.append(f'Every seed of both arms is again at or above {100 * CEILING:.0f}%.')
            return 'ceiling', group, min(map(len, seeds.values())) == 2, lines

    xa, xb = ([scores[arm][seed] for seed in seeds[arm]] for arm in (a, b))
    difference = mean(xa) - mean(xb)
    separated = min(xa) > max(xb)
    reverse = max(xa) < min(xb)
    lines.append(f'Difference of the means, `{a}` minus `{b}`: {100 * difference:+.1f} points. '
                 + (f'Complete separation: every seed of `{a}` is above every seed of `{b}`.' if separated else
                    f'Complete separation the other way: every seed of `{b}` is above every seed of `{a}`.' if reverse else
                    'No complete separation: the seeds of the two arms overlap.'))
    p_ab, p_min = permutation_p(xa, xb)
    p_ba, _ = permutation_p(xb, xa)
    lines.append(f'Exact two-sample permutation test over seeds ({len(xa)} against {len(xb)}, {round(1 / p_min)} '
                 f'relabelings): one-sided p = {p_ab:.3f} for `{a}` above `{b}` and {p_ba:.3f} for `{b}` above `{a}`. '
                 f'The smallest p this design can give is {p_min:.3f}'
                 + ('.' if p_min <= 0.05 + EPS else ', so no pattern of these seeds can be significant at 0.05.'))
    shared = [seed for seed in seeds[a] if seed in seeds[b]]
    if len(shared) > 1:
        paired = [scores[a][seed] - scores[b][seed] for seed in shared]
        q_ab, q_min = sign_flip_p(paired)
        q_ba, _ = sign_flip_p([-d for d in paired])
        lines.append('Paired by seed (same training stream and same initial values of the shared modules): differences '
                     + ', '.join(f's{seed} {100 * d:+.1f}' for seed, d in zip(shared, paired))
                     + f'. Exact sign-flip test ({len(shared)} pairs): one-sided p = {q_ab:.3f} and {q_ba:.3f}; its '
                     f'smallest possible p is {q_min:.3f}'
                     + ('.' if q_min <= 0.05 + EPS else f', so it cannot reach 0.05 with {len(shared)} pairs.'))

    if separated and difference >= BEATS_BY - EPS:
        outcome = 'beats'
        lines.append(f'Rule: `{a}` beats `{b}` (complete separation and a difference of at least '
                     f'{100 * BEATS_BY:.0f} points). This is the strongest pattern {len(xa)} against {len(xb)} seeds '
                     'can show; it does not measure how large the difference is beyond these seeds.')
    elif difference <= MATCHES_WITHIN + EPS:
        outcome = 'matches'
        lines.append(f'Rule: `{b}` matches `{a}` (its mean is at most {100 * MATCHES_WITHIN:.0f} points lower, or higher). '
                     f'This is a rule about means: {len(xa)} against {len(xb)} seeds cannot show that two arms are equivalent.')
        if reverse and -difference >= BEATS_BY - EPS:
            lines.append(f'By the same rule read the other way, `{b}` beats `{a}`.')
    else:
        outcome = 'inconclusive'
        lines.append(f'Rule: neither "beats" (complete separation and at least {100 * BEATS_BY:.0f} points) nor "matches" '
                     f'(within {100 * MATCHES_WITHIN:.0f} points) applies. With {len(xa)} against {len(xb)} seeds these '
                     'numbers support no claim in either direction.')
    return outcome, group, min(len(xa), len(xb)) == 2, lines


def verdict(outcome, group, exploratory, wording, n):
    """The verdict of a hypothesis that rests on one comparison; wording maps the outcome to its text."""
    text = wording.get(outcome) or {
        'untested': 'untested',
        'inconclusive': f'inconclusive at n = {n}',
        'ceiling': 'ceiling: no difference detectable on this task',
    }[outcome]
    if group == 'ext' and outcome != 'ceiling':
        text += ' (decided on the extended sets under the ceiling rule)'
    return text + (' (exploratory: an arm has only two usable seeds)' if exploratory else '')


def sample_size(runs, a, b):
    sizes = sorted({len(usable(runs, arm)) for arm in (a, b)})
    return ' against '.join(map(str, sizes))


def h1(runs):
    gate = test_gate(runs, 'direct')
    if not gate:
        return 'untested', ['No test evaluation of `direct`.']
    scores = {group: test_scores(runs, 'direct', group) for group in ('in', 'near', 'far')}
    lines = ['`direct` per seed (in-distribution / near / far accuracy, trained gate): ' + '; '.join(
        f's{seed} {" / ".join(f"{100 * scores[group][seed]:.1f}" for group in scores)}, {"trained" if trained else "not trained"}'
        for seed, trained in gate.items()) + '.']
    trained = [seed for seed, passed in gate.items() if passed]
    above = [seed for seed in trained if max(scores['near'][seed], scores['far'][seed]) > AT_CHANCE + EPS]
    if not trained:
        result = 'does not hold: no seed is trained; the second half (chance beyond training depth) is untested'
    elif above:
        result = (f'does not hold: trained seed(s) {", ".join(map(str, above))} above {100 * AT_CHANCE:.0f}% '
                  'beyond training depth')
        lines.append('Audit (a) of SPEC.md section 7 applies: rerun the generator uniformity tests; if they pass, this is '
                     'extra-depth computation by `direct`, not a shortcut in the task.')
    elif len(trained) < len(gate):
        result = (f'does not hold as stated: {len(trained)} of {len(gate)} seeds are trained; the trained seeds are at '
                  f'or below {100 * AT_CHANCE:.0f}% beyond training depth')
    else:
        result = 'holds'
    if len(gate) < REGISTERED_SEEDS:
        result += f' ({len(gate)} of {REGISTERED_SEEDS} seeds evaluated)'
    lines.append(f'Rule: holds if every seed is trained and every trained seed is at or below {100 * AT_CHANCE:.0f}% on the '
                 f'near and on the far aggregate (chance is {100 * CHANCE:.2f}%). The `fk` head carries one hop per layer, so '
                 'this outcome is close to forced for a 4-layer pass.')
    wider = {seed: per_depth(run, 'test') for seed, run in runs.get('direct_x2', {}).items() if 'test' in run}
    if wider:
        lines.append('The informative version, `direct_x2` (8 layers) at depths 5, 6 and 8, which its layers can reach but '
                     'which carry no labels in training: ' + '; '.join(
                         f's{seed} ' + ' / '.join('–' if (depths.get(str(k)) or {}).get('acc') is None
                                                   else f'{100 * depths[str(k)]["acc"]:.1f}' for k in (5, 6, 8))
                         for seed, depths in wider.items()) + '.')
    return result, lines


def h2(runs):
    far = test_scores(runs, 'stepjepa', 'far')
    if not far:
        return 'untested', ['No test evaluation of `stepjepa`.']
    passed = sum(value >= WELL_ABOVE_CHANCE - EPS for value in far.values())
    lines = [describe(runs, 'stepjepa', 'far'),
             f'Rule: supported if far accuracy is at least {100 * WELL_ABOVE_CHANCE:.0f}% in all three seeds, '
             f'seed-dependent if in one or two, not supported if in none. Here: {passed} of {len(far)}.']
    if len(far) < REGISTERED_SEEDS:
        result = f'not decided: {len(far)} of {REGISTERED_SEEDS} seeds evaluated ({passed} at or above {100 * WELL_ABOVE_CHANCE:.0f}%)'
    elif passed == len(far):
        result = 'supported'
        lines.append(f'{passed} of {len(far)} seeds is a count, not a rate: the one-sided 95% lower confidence bound on the '
                     f'share of seeds that would reach {100 * WELL_ABOVE_CHANCE:.0f}% is {100 * 0.05 ** (1 / len(far)):.0f}%.')
    else:
        result = 'seed-dependent' if passed else 'not supported'
    lines.append('Scope (SPEC.md section 8): the predictor is Markov and has no step index, so this tests the closed-loop '
                 "stability of the learned one-hop transition, not the paper's depth-extrapolation claim for a "
                 'full-history predictor.')
    return result, lines


def h3(runs):
    outcome, group, exploratory, lines = compare(runs, 'stepjepa', 'lat_dec')
    result = verdict(outcome, group, exploratory, {
        'beats': 'supported', 'matches': 'not supported: `lat_dec` matches `stepjepa`'}, sample_size(runs, 'stepjepa', 'lat_dec'))
    gate = test_gate(runs, 'lat_dec')
    failed = [seed for seed, trained in gate.items() if not trained]
    if failed and outcome != 'untested':
        in_distribution = test_scores(runs, 'lat_dec', 'in')
        lines.append(f'`lat_dec` fails the trained gate in {len(failed)} of {len(gate)} seeds (in-distribution accuracy: '
                     f'{per_seed(in_distribution)}), so a gap to `stepjepa` is not specific to extrapolation.')
    if outcome == 'ceiling':
        lines.append('A tie under the ceiling rule means the JEPA term was not needed at this difficulty; it does not show '
                     'that the term is irrelevant.')
    return result, lines


def h4(runs):
    outcome, group, exploratory, lines = compare(runs, 'stepjepa', 'stepjepa_nodec')
    result = verdict(outcome, group, exploratory, {
        'beats': 'supported', 'matches': 'not supported: `stepjepa_nodec` matches `stepjepa`'},
        sample_size(runs, 'stepjepa', 'stepjepa_nodec'))
    lines.append('Scope (SPEC.md section 8): `stepjepa_nodec` still gets `acc` supervision at terminal steps through the '
                 'readout and stop supervision through the halting loss, so this tests the removal of step-content decoding, '
                 'not of all grounding. Registered as untested unless `stepjepa_nodec` runs with 3 seeds.')
    return result, lines


def h5(runs, baseline):
    outcome, group, exploratory, lines = compare(runs, 'stepjepa', baseline)
    result = verdict(outcome, group, exploratory, {
        'beats': f'the port has an advantage over `{baseline}`',
        'matches': f'no advantage of the port over `{baseline}` on this task (`{baseline}` matches `stepjepa`)',
        'ceiling': f'no advantage of the port over `{baseline}` on this task (tie under the ceiling rule, which counts as matching)',
    }, sample_size(runs, 'stepjepa', baseline))
    if outcome == 'beats' and baseline == 'loop_node':
        lines.append('This win is confounded by supervision: `loop_node` sees answers only, `stepjepa` sees the step states.')
    return result, lines


def questions(runs):
    """The research questions of SPEC.md section 8 that rest on the trained gate, the collapse flag and Priority-2 arms."""
    lines = []
    gate = test_gate(runs, 'stepjepa')
    collapsed = {seed: run['train'].get('collapsed') for seed, run in runs.get('stepjepa', {}).items() if 'train' in run}
    if len(gate) < REGISTERED_SEEDS or len(collapsed) < REGISTERED_SEEDS:
        answer = f'not decided: {len(gate)} of {REGISTERED_SEEDS} `stepjepa` seeds have a test evaluation'
    else:
        answer = 'yes' if all(gate.values()) and not any(collapsed.values()) else 'no'
    lines.append(f'**Question 1 (the port trains at all, no collapse): {answer}.** `stepjepa`: trained gate on the test set '
                 f'passed by {count(gate.values())} seeds, collapsed on the dev set {count(collapsed.values())}. With the '
                 'decoder losses a collapse would show as failed reconstruction, so the collapse half is informative only '
                 'for `stepjepa_nosig` and `stepjepa_nodec`.')
    for arm in ('stepjepa_nodec', 'stepjepa_nosig', 'lat_dec', 'lat_ans'):
        flags = [run['train'].get('collapsed') for run in runs.get(arm, {}).values() if 'train' in run]
        if flags:
            lines.append(f'Collapse audit, `{arm}`: collapsed on the dev set {count(flags)}.')
    if 'stepjepa_nosig' in runs:
        outcome, group, exploratory, detail = compare(runs, 'stepjepa', 'stepjepa_nosig')
        lines.append(f'`stepjepa_nosig` against `stepjepa` ({column_name(group)}): {outcome}'
                     + (' (exploratory)' if exploratory else '') + '. ' + ' '.join(detail[:2])
                     + ' Claims about SIGReg are conditional on the unscaled statistic of SPEC.md section 5.')
    gate = test_gate(runs, 'lat_ans')
    lines.append('**Question 3, "is a latent loop enough"** rests on `lat_ans`: '
                 + ('untested (it needs 3 seeds of `lat_ans` that pass the trained gate; here '
                    f'{count(gate.values()) if gate else "no test evaluation"}).'
                    if len(gate) < REGISTERED_SEEDS or not all(gate.values())
                    else f'`lat_ans` ran with {len(gate)} trained seeds; ' + describe(runs, 'lat_ans', 'far')))
    return lines


def hypotheses_section(runs):
    found = [
        ('H1', '`direct` reaches high in-distribution accuracy and chance beyond training depth', h1(runs)),
        ('H2', '`stepjepa` stays well above chance at depths 8–12', h2(runs)),
        ('H3', '`stepjepa` beats `lat_dec` beyond training depth (the JEPA term matters)', h3(runs)),
        ('H4', '`stepjepa` beats `stepjepa_nodec` (decoder grounding matters)', h4(runs)),
        ('H5a', '`cot_hard` matches `stepjepa` beyond training depth', h5(runs, 'cot_hard')),
        ('H5b', '`loop_node` matches `stepjepa` beyond training depth', h5(runs, 'loop_node')),
    ]
    far = TEST_DEPTHS['far']
    text = (f'Decided mechanically by the rules of SPEC.md section 8, on the test sets only. Far accuracy is the primary '
            f'answer accuracy of a seed pooled over the test examples at k = {", ".join(map(str, far))}. A baseline arm '
            f'enters a comparison with its trained seeds only; every seed of `stepjepa` and of its ablations counts.\n\n')
    text += table(['', 'hypothesis', 'verdict'], [[name, claim, result] for name, claim, (result, _) in found])
    for name, claim, (result, lines) in found:
        text += f'\n\n**{name}. {claim}.** Verdict: {result}.\n\n' + '\n'.join(f'- {line}' for line in lines)
    return text + '\n\n**Research questions that rest on other arms**\n\n' + '\n'.join(f'- {line}' for line in questions(runs))


# ------------------------------------------------------------------------- controls of section 7

def health_table(runs):
    """Latent health on the dev set at the end of training, per seed."""
    rows = []
    for arm, seeds in runs.items():
        for seed, run in seeds.items():
            health = run['train']['dev'].get('health') if 'train' in run else None
            if health:
                source = 'gold_dec' if 'gold_dec' in health else 'probe' if 'probe' in health else None
                rows.append([f'`{arm}`', str(seed),
                             ' / '.join(f'{100 * health[source][field]:.1f}' for field in FIELDS) if source else '–',
                             {'gold_dec': 'decoder', 'probe': 'linear probe', None: '–'}[source]]
                            + [f'{health[key]:.{decimals}f}' if key in health else '–' for key, decimals in
                               (('rank_gold', 1), ('rank_pred', 1), ('sigreg_gold', 4), ('sigreg_pred', 4))]
                            + [yes_no(run['train'].get('collapsed'))])
    return table(['arm', 'seed', 'read-back accuracy, % (' + ' / '.join(FIELDS) + ')', 'read back with',
                  'participation ratio, gold', 'participation ratio, predicted', 'SIGReg, gold', 'SIGReg, predicted',
                  'collapsed'], rows) if rows else None


def rerooted_table(runs):
    """Re-rooted control: walks of training depth j inside the far and the extended test databases, next to
    the in-distribution accuracy at depth j. Mean ± s.d. over seeds of the accuracy pooled over the group."""
    rows = []
    for arm, seeds in runs.items():
        tests = [run['test'] for run in seeds.values() if run.get('test', {}).get('rerooted')]
        if tests:
            row = [f'`{arm}`', str(len(tests))]
            for j in TRAIN_DEPTHS:
                cell = [mean_sd(test['depth'][str(j)]['acc'] for test in tests)]
                for group in ('far', 'ext'):
                    found = [pooled({k: test['rerooted'].get(str(k), {}).get(str(j)) for k in map(str, TEST_DEPTHS[group])},
                                    TEST_DEPTHS[group], 'acc') for test in tests]
                    cell.append(mean_sd(found) if None not in found else '–')
                row.append(' / '.join(cell))
            rows.append(row)
    return table(['arm', 'seeds'] + [f'depth {j}: in distribution / in far databases / in extended databases'
                                     for j in TRAIN_DEPTHS], rows) if rows else None


def hop_table(runs, depth):
    """Per-hop diagnostics on the test set of one depth: 'one step from gold / closed loop', mean over seeds."""
    def pair(values_gold, values_loop, factor, decimals):
        return [f'{factor * mean(g):.{decimals}f} / {factor * mean(c):.{decimals}f}' for g, c in zip(zip(*values_gold), zip(*values_loop))]

    rows = []
    for arm, seeds in runs.items():
        found = [(run.get('test', {}).get('depth', {}).get(str(depth)) or {}) for run in seeds.values()]
        accuracy = [m for m in found if m.get('hop_acc_gold') and m.get('hop_acc_loop')]
        cosine = [m for m in found if m.get('hop_cos_gold') and m.get('hop_cos_loop')]
        for field in FIELDS if accuracy else ():
            rows.append([f'`{arm}`', str(len(accuracy)), f'`{field}` accuracy, %'] + pair(
                [m['hop_acc_gold'][field] for m in accuracy], [m['hop_acc_loop'][field] for m in accuracy], 100, 1))
        if cosine:
            rows.append([f'`{arm}`', str(len(cosine)), 'cosine to the gold latent'] + pair(
                [m['hop_cos_gold'] for m in cosine], [m['hop_cos_loop'] for m in cosine], 1, 3))
    return table(['arm', 'seeds', 'quantity'] + [f't={t}' for t in range(1, depth + 1)], rows) if rows else None


def rounds_table(runs, split):
    """loop_node: accuracy at training depths after n = 1..8 rounds, mean over seeds."""
    found = [per_depth(run, split) for run in runs.get('loop_node', {}).values()]
    found = [depths for depths in found if all((depths.get(str(k)) or {}).get('acc_by_round') for k in TRAIN_DEPTHS)]
    if not found:
        return None
    rows = [[str(k), str(len(found))] + [f'{100 * mean(v):.1f}' for v in list(zip(*(d[str(k)]['acc_by_round'] for d in found)))[:8]]
            for k in TRAIN_DEPTHS]
    return table(['depth', 'seeds'] + [f'n={n}' for n in range(1, 9)], rows)


def controls_section(runs):
    parts = []
    for title, body in (
        ('Latent health on the dev set (final evaluation). An arm is collapsed if a field of its gold latents is read '
         'back below 99% or a participation ratio is below 2.', health_table(runs)),
        ('Re-rooted queries on the test sets: a walk of training depth j started inside a far-depth or an extended '
         'database, next to the in-distribution accuracy at depth j (primary accuracy, %, mean ± s.d. over seeds). '
         'Equal numbers mean that a far-depth failure is an effect of depth, not of the shifted database statistics.',
         rerooted_table(runs)),
        (f'Per-hop diagnostics on the test set at k = {TEST_DEPTHS["far"][-1]}: one step from the gold previous state / the '
         'model\'s own closed-loop rollout, mean over seeds. A gap that grows with t is drift; a low one-step number at '
         'the early hops points to the row encoder or to the database statistics.', hop_table(runs, TEST_DEPTHS['far'][-1])),
        ('`loop_node` on the test sets: answer accuracy (%) at the training depths after n rounds, mean over seeds. If '
         'iteration does the hops, round n solves depths up to n only.', rounds_table(runs, 'test')),
    ):
        if body:
            parts.append(f'{title}\n\n{body}')
    return '\n\n'.join(parts)


# -------------------------------------------------------------------------------------------- figure

def figure(cells, arms, split, path):
    """Primary answer accuracy by depth: the mean over seeds as a line, lowest to highest seed as a band."""
    depths = [c for c in columns(cells, split) if isinstance(c, int)]
    fig, ax = plt.subplots(figsize=(9.5, 5.0))
    for arm in arms:
        points = [(d, list(cells[split, 'acc', arm, d].values())) for d in depths if (split, 'acc', arm, d) in cells]
        if points:
            x = [d for d, _ in points]
            color, dash, marker = STYLES.get(arm, (INK_2, '-', 'o'))
            ax.fill_between(x, [100 * min(v) for _, v in points], [100 * max(v) for _, v in points],
                            color=color, alpha=0.12, linewidth=0)
            ax.plot(x, [100 * mean(v) for _, v in points], color=color, linestyle=dash, linewidth=2, marker=marker,
                    markersize=7.5, markeredgecolor='white', markeredgewidth=1.2,
                    label=f'{arm} (n={max(len(v) for _, v in points)})')

    limit = TRAIN_DEPTHS[-1] + 0.5
    reference = dict(color=INK_2, linewidth=1.5, linestyle=(0, (4, 3)), zorder=1)
    ax.axhline(100 * CHANCE, **reference)
    ax.axvline(limit, **reference)
    ax.annotate(f'chance {100 * CHANCE:.2f}%', (1, 100 * CHANCE), xycoords=('axes fraction', 'data'), xytext=(-4, 4),
                textcoords='offset points', ha='right', va='bottom', color=INK_2, fontsize=9)
    ax.annotate(f'training depths {TRAIN_DEPTHS[0]}–{TRAIN_DEPTHS[-1]}  |  deeper than any training query',
                (limit, 1), xycoords=('data', 'axes fraction'), xytext=(0, 4), textcoords='offset points',
                ha='center', va='bottom', color=INK_2, fontsize=9)

    ax.set_title(f'Answer accuracy by depth, {SPLITS[split]}', loc='left', color=INK, fontsize=13, pad=38)
    ax.text(0, 1.085, 'Line: mean over seeds. Band: lowest to highest seed. Primary accuracy (no oracle information).',
            transform=ax.transAxes, color=INK_2, fontsize=9, va='bottom')
    ax.set_xlabel('depth k (hops of the foreign-key walk)', color=INK_2)
    ax.set_ylabel('answer accuracy, %', color=INK_2)
    ax.set_xticks(depths)
    ax.set_yticks(range(0, 101, 20))
    ax.set_ylim(-3, 103)
    ax.grid(axis='y', color=GRID, linewidth=0.8)
    ax.set_axisbelow(True)
    ax.tick_params(color=AXIS, labelcolor=INK_2)
    for side in ('top', 'right'):
        ax.spines[side].set_visible(False)
    for side in ('left', 'bottom'):
        ax.spines[side].set_color(AXIS)
    ax.legend(loc='center left', bbox_to_anchor=(1.01, 0.5), frameon=False, fontsize=9, labelcolor=INK, handlelength=3.4)
    fig.savefig(path, dpi=160, bbox_inches='tight', facecolor='white')
    plt.close(fig)


# ---------------------------------------------------------------------------------------------- main

def analyze(directory):
    runs = load(directory)
    rows = records(runs)
    cells = index(rows)
    with open(os.path.join(directory, 'summary.csv'), 'w', newline='') as f:
        writer = csv.writer(f)
        writer.writerow(('arm', 'seed', 'split', 'depth', 'metric', 'value'))
        writer.writerows(rows)

    n_train = sum('train' in run for seeds in runs.values() for run in seeds.values())
    n_test = sum('test' in run for seeds in runs.values() for run in seeds.values())
    parts = [f'# RelStepJEPA results: `{os.path.basename(os.path.normpath(directory))}`',
             f'Written by `analyze.py` from {n_train} training result files and {n_test} test result files. Accuracies are '
             f'in percent; chance is {100 * CHANCE:.2f}%. "± " is the sample standard deviation over seeds; with three seeds '
             'it supports no claim by itself, so every seed is listed further down and in `summary.csv`.']
    if not runs:
        parts.append('No result files found.')
    else:
        parts.append('## Runs\n\n' + runs_section(runs))
        split = 'test' if n_test else 'dev'
        figure(cells, runs, split, os.path.join(directory, 'fig_accuracy_by_depth.png'))
        parts.append(f'![Answer accuracy by depth, {SPLITS[split]}](fig_accuracy_by_depth.png)')
        for split, name in SPLITS.items():
            if columns(cells, split):
                text = f'## Results on the {name}\n\nColumns are depths k, then depth groups pooled over their examples.'
                if split == 'dev':
                    text += (' The dev set serves the pilot and debugging (SPEC.md 10.3); no hypothesis is decided on it. '
                             'Each depth has 500 examples.')
                for metric, (title, _, _) in TABLES.items():
                    body = mean_table(cells, runs, split, metric)
                    if body:
                        text += f'\n\n**{title}**, mean ± s.d. over seeds\n\n{body}'
                text += f'\n\n**Every seed**: primary answer accuracy, %, and the trained gate on the {name}\n\n'
                parts.append(text + seed_table(cells, runs, split))
        parts.append('## Hypotheses\n\n' + hypotheses_section(runs))
        controls = controls_section(runs)
        if controls:
            parts.append('## Controls and diagnostics (SPEC.md section 7)\n\n' + controls)
    with open(os.path.join(directory, 'summary.md'), 'w') as f:
        f.write('\n\n'.join(parts) + '\n')
    return runs


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('directory', help='results subdirectory, for example results/main')
    args = parser.parse_args()
    torch.set_num_threads(1)
    analyze(args.directory)
    print(f'wrote summary.md, summary.csv and fig_accuracy_by_depth.png in {args.directory}')


if __name__ == '__main__':
    main()
