"""Runs the review tests of this directory:

    OMP_NUM_THREADS=1 MKL_NUM_THREADS=1 python3 tests/review_objective-fairness/run.py [name filter]

What a test prints is shown only if the test fails."""
import contextlib
import importlib
import io
import pathlib
import sys
import time
import traceback

import torch

here = pathlib.Path(__file__).resolve().parent
sys.path[:0] = [str(here), str(here.parent), str(here.parents[1])]
torch.set_num_threads(1)

name_filter = sys.argv[1] if len(sys.argv) > 1 else ''
failed, count = [], 0
for path in sorted(here.glob('test_*.py')):
    module = importlib.import_module(path.stem)
    for name, function in list(vars(module).items()):
        full_name = f'{path.name}::{name}'
        if not name.startswith('test_') or not callable(function) or name_filter not in full_name:
            continue
        count += 1
        tick = time.time()
        printed = io.StringIO()
        try:
            with contextlib.redirect_stdout(printed):
                function()
            print(f'PASS  {full_name}  ({time.time() - tick:.1f} s)', flush=True)
        except Exception:
            failed.append(full_name)
            print(f'FAIL  {full_name}\n{printed.getvalue()}', flush=True)
            traceback.print_exc()
print(f'{count - len(failed)} passed, {len(failed)} failed')
sys.exit(1 if failed else 0)
