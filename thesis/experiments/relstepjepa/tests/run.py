"""Runs the test suite without pytest:  OMP_NUM_THREADS=1 python tests/run.py [name filter]

Every function called test_* in tests/test_*.py is run; the optional argument keeps only the tests whose
"file::function" name contains it. What a test prints is shown only if the test fails.
"""
import contextlib
import importlib
import io
import pathlib
import sys
import time
import traceback

import conftest  # noqa: F401  (path and thread setup)

name_filter = sys.argv[1] if len(sys.argv) > 1 else ''
failed, count, start = [], 0, time.time()
for path in sorted(pathlib.Path(__file__).parent.glob('test_*.py')):
    module = importlib.import_module(path.stem)
    for name, function in vars(module).items():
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
print(f'{count - len(failed)} passed, {len(failed)} failed in {time.time() - start:.0f} s')
sys.exit(1 if failed else 0)
