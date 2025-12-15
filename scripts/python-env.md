# Python environment (Phase 7 + tooling)

We **do not** use the alternate Python 3.14 no-GIL build for tooling, because a
number of ML ecosystem wheels and build backends lag behind.

## Supported versions

- Python **3.13** (preferred)
- Python **3.12** (acceptable)

## Create/recreate the venv (recommended)

This repo expects a virtual environment at `./.venv/`.

- On this machine we created `./.venv/` with **Python 3.13.11**.
- The previous env (Python 3.14) was backed up to `./.venv_py314_backup/`.

## Install deps

Use:
- `scripts/requirements-heuristics.in` (unpinned, latest compatible)
- `scripts/requirements-heuristics.lock.txt` (pinned snapshot)

Example (lockfile):
- `./.venv/bin/pip install -r scripts/requirements-heuristics.lock.txt`

## Train/export the routing model

- `./.venv/bin/python scripts/train_heuristics.py --out converge-core/assets/router`

Outputs:
- `converge-core/assets/router/router.onnx`
- `converge-core/assets/router/router_labels.json`
