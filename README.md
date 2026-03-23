# bunsiken-atom-reconfigure

This repository is for algorithm experiments on atom reconfiguration.
It runs solvers in C++ and uses a Python CLI (`exputil`) for batch execution, configuration generation, and result aggregation.

## Overview

- C++ implementation: core experiment execution (evaluation of each algorithm)
- Python implementation: experiment config generation, batch execution, and visualization
- Existing data: many experiment directories are already included under `experiments/`

## Requirements

- Linux
- `g++` (with C++17 support)
- `make`
- Python 3.12 or later
- `uv` (recommended) or `pip`

You can verify your environment with `g++ --version`, `make --version`, and `python3 --version`.

## Setup

### 1. Install Python dependencies (uv recommended)

```bash
uv sync
```

If you do not use `uv`:

```bash
python3 -m venv .venv
source .venv/bin/activate
pip install -e .
```

### 2. Build the C++ binary

```bash
make build
```

This creates `build/entrypoint`.

## Download Large Files with Git LFS

This repository tracks some large files with Git LFS.

### Fresh clone

```bash
# Install Git LFS if needed (example for Ubuntu/Debian)
sudo apt update
sudo apt install git-lfs

# Enable Git LFS in your Git environment
git lfs install

# Clone repository and download LFS files
git clone https://github.com/kotamanegi/sqrt-time-atom-reconfigure.git
cd sqrt-time-atom-reconfigure
git lfs pull
```

### Existing clone

If you cloned the repository before installing Git LFS, run:

```bash
git lfs install
git lfs pull
```

### Download only a specific LFS file

```bash
git lfs pull --include="pythonsrc/2026-01-13-experiments-data.csv"
```

## How to Run

### Quick single-case run (direct C++ execution)

You can run the solver with an existing configuration file.

```bash
./build/entrypoint experiments/20250730/proposed_grid_reconfiguration_10_10/config.json
```

After execution, results are written to `log_path` and `analysis_path` defined in `config.json`.

### Run with Python CLI (`exputil`)

The CLI is defined in `project.scripts` in `pyproject.toml`.

```bash
uv run exputil --help
```

Main subcommands:

- `build`: build the C++ binary
- `create_configures <path>`: generate experiment configs (`config.json`) in batch
- `run_experiment <path>`: execute `config.json` files under `<path>` in order
- `generate_report <path>`: generate figures from experiment results

Example:

```bash
# 1) Create experiment configurations
uv run exputil create_configures experiments/2026-03-23

# 2) Run experiments
uv run exputil run_experiment experiments/2026-03-23
```

`run_experiment` skips configurations that already have `status.json` in each experiment directory.

## Generated Files

Each experiment directory mainly contains:

- `config.json`: experiment configuration
- `log.json`: execution logs
- `analysis.json`: aggregated results such as average time and scores
- `status.json`: execution marker written by the Python runner

## Analysis and Visualization

- `pythonsrc/generator.ipynb`

This file will generate csv files containing experiment results from specified directory.

- `pythonsrc/final_analysis.ipynb`

These notebooks can load and analyze existing experiment data from `experiments/` and `pythonsrc/*.csv`.

## Directory Guide

- `src/`: C++ implementation
- `pythonsrc/atom_reconfigure/`: Python CLI and analysis logic
- `experiments/`: experiment configs and result data
- `build/`: build artifacts

## License

MIT License (see `LICENSE`)