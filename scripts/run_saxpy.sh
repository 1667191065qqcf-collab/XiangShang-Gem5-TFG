#!/usr/bin/env bash
set -euo pipefail

# Run in Ubuntu VirtualBox with a previously compiled RISC-V executable.
# Usage: bash scripts/run_saxpy.sh /absolute/path/to/saxpy_binary run-name
GEM5_ROOT="${GEM5_ROOT:-$HOME/GEM5}"

if [[ $# -ne 2 ]]; then
  echo "Usage: $0 /absolute/path/to/saxpy_binary run-name" >&2
  exit 2
fi

BENCHMARK="$(realpath "$1")"
RUN_NAME="$2"
[[ -f "$BENCHMARK" ]] || { echo "Missing benchmark: $BENCHMARK" >&2; exit 1; }
[[ "$RUN_NAME" =~ ^[a-zA-Z0-9._-]+$ ]] || { echo "Invalid run-name" >&2; exit 2; }

cd "$GEM5_ROOT"
./build/RISCV/gem5.opt \
  -d "m5out/$RUN_NAME" \
  configs/example/se.py \
  --cmd="$BENCHMARK" \
  --cpu-type=RiscvO3CPU

echo "Output: $GEM5_ROOT/m5out/$RUN_NAME"
