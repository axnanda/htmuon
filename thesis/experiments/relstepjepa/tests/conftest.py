"""Makes the project modules importable from the tests and pins torch to one thread."""
import pathlib
import sys

import torch

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
torch.set_num_threads(1)
