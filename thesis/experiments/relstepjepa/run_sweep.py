"""A small job queue for train.py: runs arms and seeds, a few single-threaded processes at a time.

    python run_sweep.py --arms direct,cot_hard,loop_node --seeds 0,1,2 --steps 6000 --out results/main
    nohup python run_sweep.py --arms stepjepa,lat_dec --seeds 0 --steps 6000 --out results/main > sweep.out 2>&1 &

Jobs start in the run order of SPEC.md 10.3, whatever order the arms are given in: all seeds of the cheap
arms, then the Priority-1 latent arms seed by seed, then the Priority-2 arms in table order. Options this
script does not know are passed on to train.py. Every job writes to <out>/<arm>_s<seed>.log. One line is
printed when a job starts and one when it ends; the exit status is 1 if a job failed.

The sweep can be killed and started again at any time. A job is finished when its result file
<out>/<arm>_s<seed>.json exists; train.py writes that file last and in one step. Finished jobs are skipped,
the jobs of a killed sweep stop with it, and they start again from step 0 the next time. Sweeps started by
this script may share a directory: a job that another one is running is left to it.
"""
import argparse
import ctypes
import fcntl
import json
import os
import signal
import subprocess
import sys
import time

# Run order of SPEC.md 10.3.
CHEAP = ('direct', 'cot_hard', 'loop_node')
LATENT = ('stepjepa', 'lat_dec')
PRIORITY_2 = ('direct_x2', 'stepjepa_nodec', 'stepjepa_nosig', 'lat_ans')
ARMS = CHEAP + LATENT + PRIORITY_2

TRAIN = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'train.py')
POLL_SECONDS = 1.0
LIBC = ctypes.CDLL(None)
PR_SET_PDEATHSIG = 1


def job_order(arms, seeds):
    """The (arm, seed) jobs of the given arms and seeds, in the run order of SPEC.md 10.3."""
    order = ([(arm, seed) for arm in CHEAP for seed in seeds]
             + [(arm, seed) for seed in seeds for arm in LATENT]
             + [(arm, seed) for arm in PRIORITY_2 for seed in seeds])
    return [job for job in order if job[0] in arms]


def stem(out, job):
    return os.path.join(out, f'{job[0]}_s{job[1]}')


def other_step_counts(out, jobs, steps):
    """Existing results of these jobs that were made with another step count. A result file is never
    recomputed, so asking for a different step count in the same directory would mix the two."""
    found = []
    for job in jobs:
        path = stem(out, job) + '.json'
        if os.path.exists(path):
            with open(path) as f:
                made_with = json.load(f)['config']['steps']
            if made_with != steps:
                found.append(f'{path} ({made_with} steps)')
    return found


def die_with_parent():
    """Runs in a new job process before train.py starts. The kernel then sends the job SIGTERM when this
    script dies, also when it is killed with SIGKILL and cannot stop its jobs itself."""
    LIBC.prctl(PR_SET_PDEATHSIG, signal.SIGTERM)


def start(out, job, steps, passed_on):
    """Starts train.py for one job. Returns None if another process is running that job."""
    arm, seed = job
    command = [sys.executable, TRAIN, '--arm', arm, '--seed', str(seed), '--steps', str(steps), '--out', out,
               *passed_on]
    env = {**os.environ, 'OMP_NUM_THREADS': '1', 'MKL_NUM_THREADS': '1'}
    with open(stem(out, job) + '.log', 'a') as log:
        try:
            fcntl.flock(log, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            return None
        log.write(f'\n=== {time.strftime("%Y-%m-%d %H:%M:%S")}  {" ".join(command)}\n')
        log.flush()
        # The job inherits the open log and with it the lock, which lasts until the job's process is gone.
        return subprocess.Popen(command, stdout=log, stderr=subprocess.STDOUT, env=env, preexec_fn=die_with_parent)


def stop(processes):
    for process in processes:
        process.terminate()
    for process in processes:
        process.wait()


def say(text):
    print(time.strftime('%Y-%m-%d %H:%M:%S'), text, flush=True)


def clock(seconds):
    return f'{int(seconds) // 60}m{int(seconds) % 60:02d}s'


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter,
                                     allow_abbrev=False)
    parser.add_argument('--arms', required=True, help='comma-separated arms, for example direct,cot_hard')
    parser.add_argument('--seeds', required=True, help='comma-separated seeds, for example 0,1,2')
    parser.add_argument('--steps', required=True, type=int, help='optimizer steps of every run')
    parser.add_argument('--out', required=True, help='results subdirectory, for example results/main')
    parser.add_argument('--workers', type=int, default=2, help='number of jobs that run at the same time')
    args, passed_on = parser.parse_known_args()
    arms = args.arms.split(',')
    unknown = [arm for arm in arms if arm not in ARMS]
    if unknown:
        parser.error(f'unknown arms {unknown}; the arms are {", ".join(ARMS)}')
    if args.workers < 1:
        parser.error('--workers must be at least 1')
    seeds = [int(seed) for seed in args.seeds.split(',')]

    queue = job_order(arms, seeds)
    os.makedirs(args.out, exist_ok=True)
    mixed = other_step_counts(args.out, queue, args.steps)
    if mixed:
        sys.exit(f'--steps {args.steps} was asked for, but these results exist with another step count; '
                 f'use another --out directory:\n  ' + '\n  '.join(mixed))

    running, done, skipped, failed, elsewhere = {}, 0, 0, [], set()
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(143))     # SystemExit runs the finally clause
    try:
        while queue or running:
            for process, (job, started) in list(running.items()):
                code = process.poll()
                if code is None:
                    continue
                del running[process]
                name, elapsed = f'{job[0]} seed {job[1]}', clock(time.time() - started)
                if code == 0 and os.path.exists(stem(args.out, job) + '.json'):
                    done += 1
                    say(f'done    {name}  in {elapsed}')
                else:
                    failed.append(job)
                    how = f'exit code {code}' if code > 0 else f'signal {-code}' if code < 0 else 'no result file'
                    say(f'FAILED  {name}  after {elapsed} ({how}), see {stem(args.out, job)}.log')

            waiting = []
            for job in queue:
                name = f'{job[0]} seed {job[1]}'
                if os.path.exists(stem(args.out, job) + '.json'):
                    skipped += 1
                    say(f'skip    {name}: {stem(args.out, job)}.json exists')
                    continue
                if len(running) < args.workers:
                    process = start(args.out, job, args.steps, passed_on)
                    if process is not None:
                        running[process] = (job, time.time())
                        say(f'start   {name}  (pid {process.pid}, log {stem(args.out, job)}.log)')
                        continue
                    if job not in elsewhere:
                        elsewhere.add(job)
                        say(f'wait    {name}: another process is running it')
                waiting.append(job)
            queue = waiting
            if queue or running:
                time.sleep(POLL_SECONDS)
    except KeyboardInterrupt:
        sys.exit(130)
    finally:
        if running:
            say(f'interrupted: stopping {len(running)} running job(s)')
            stop(running)

    say(f'finished: {done} done, {len(failed)} failed, {skipped} skipped')
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
