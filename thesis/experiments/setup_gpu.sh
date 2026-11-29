#!/bin/bash
# One-shot setup on a rented GPU box (Ubuntu + CUDA image with Python >= 3.10).
#   git clone -b claude/vibrant-tesla-31d3tg https://github.com/axnanda/htmuon && cd htmuon/thesis/experiments
#   bash setup_gpu.sh
# Then follow PLAN.md "Runbook".
set -euo pipefail
cd "$(dirname "$0")"
pip install -q -U torch transformers accelerate pandas pyarrow scikit-learn matplotlib tabulate huggingface_hub
export THESIS_DATA=${THESIS_DATA:-$PWD/data}
mkdir -p "$THESIS_DATA"
H=https://huggingface.co/datasets
dl() { [ -s "$THESIS_DATA/$1" ] || curl -sSL -o "$THESIS_DATA/$1" "$2"; }
dl counterfact_train.parquet $H/azhx/counterfact/resolve/main/data/train-00000-of-00001-05d11247db7abce8.parquet
dl nqswap_dev.parquet        $H/pminervini/NQ-Swap/resolve/main/data/dev-00000-of-00001.parquet
dl slimpj6b_test.parquet     $H/DKYoon/SlimPajama-6B/resolve/main/data/test-00000-of-00001-9f769cf7ce219017.parquet
dl slimpj6b_train00.parquet  $H/DKYoon/SlimPajama-6B/resolve/main/data/train-00000-of-00048-ab2b35705f029d94.parquet
ls -la "$THESIS_DATA"
python -c "import torch; print('cuda', torch.cuda.is_available(), torch.cuda.get_device_name(0) if torch.cuda.is_available() else '')"
echo "export THESIS_DATA=$THESIS_DATA HF_HUB_DISABLE_PROGRESS_BARS=1 TOKENIZERS_PARALLELISM=false" > env.sh
echo "setup done; now: source env.sh"
