#!/bin/bash
# One-shot setup on a rented GPU box (Ubuntu + a PyTorch/CUDA image, Python >= 3.10).
#   git clone -b claude/vibrant-tesla-31d3tg https://github.com/axnanda/htmuon && cd htmuon/thesis/experiments
#   bash setup_gpu.sh && source env.sh
# Then follow PLAN.md "Runbook".
set -euo pipefail
cd "$(dirname "$0")"
nvidia-smi --query-gpu=name,driver_version,memory.total --format=csv || true

# Keep the image's CUDA-matched torch. Only if torch is missing or cannot see the GPU,
# install a CUDA 12.8 build (works with NVIDIA drivers >= 570; for a CUDA 13 driver
# (>= 580) the default PyPI wheel is fine). Never `pip install -U torch` blindly: today's
# default wheel needs CUDA 13 and silently falls back to CPU on older drivers.
if ! python -c 'import torch,sys; sys.exit(0 if torch.cuda.is_available() else 1)' 2>/dev/null; then
  pip install -q torch --index-url https://download.pytorch.org/whl/cu128
fi
# transformers pinned to the version the pilot ran on
pip install -q "transformers==5.24.1" accelerate pandas pyarrow scikit-learn scipy matplotlib tabulate huggingface_hub

python -c "import torch,sys; print('torch', torch.__version__, 'cuda', torch.version.cuda, torch.cuda.is_available()); sys.exit(0 if torch.cuda.is_available() else 1)" \
  || { echo 'CUDA not usable: compare `nvidia-smi` driver with the torch CUDA build above'; exit 1; }

export THESIS_DATA=${THESIS_DATA:-$PWD/data}
mkdir -p "$THESIS_DATA"
H=https://huggingface.co/datasets
dl() { [ -s "$THESIS_DATA/$1" ] || curl -sSL --fail -o "$THESIS_DATA/$1" "$2"; }
dl counterfact_train.parquet $H/azhx/counterfact/resolve/main/data/train-00000-of-00001-05d11247db7abce8.parquet
dl nqswap_dev.parquet        $H/pminervini/NQ-Swap/resolve/main/data/dev-00000-of-00001.parquet
dl slimpj6b_test.parquet     $H/DKYoon/SlimPajama-6B/resolve/main/data/test-00000-of-00001-9f769cf7ce219017.parquet
dl slimpj6b_train00.parquet  $H/DKYoon/SlimPajama-6B/resolve/main/data/train-00000-of-00048-ab2b35705f029d94.parquet
ls -la "$THESIS_DATA"
df -h . | tail -1
echo "export THESIS_DATA=$THESIS_DATA HF_HUB_DISABLE_PROGRESS_BARS=1 TOKENIZERS_PARALLELISM=false" > env.sh
echo "setup done; now: source env.sh"
