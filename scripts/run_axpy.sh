#!/usr/bin/env bash
set -euo pipefail

# Run in Ubuntu VirtualBox. Build the RISC-V executable first.
# Usage: bash scripts/run_axpy.sh /absolute/path/to/axpy_binary run-name 8
# For the RiVEC AXPY program used in the diary, --options=8 selects N=8192.
GEM5_ROOT="${GEM5_ROOT:-$HOME/GEM5}"

if [[ $# -ne 3 ]]; then
  echo "Usage: $0 /absolute/path/to/axpy_binary run-name program-options" >&2
  exit 2
fi

BENCHMARK="$(realpath "$1")"
RUN_NAME="$2"
OPTIONS="$3"

[[ -f "$BENCHMARK" ]] || { echo "Missing benchmark: $BENCHMARK" >&2; exit 1; }
[[ "$RUN_NAME" =~ ^[a-zA-Z0-9._-]+$ ]] || { echo "Invalid run-name" >&2; exit 2; }

cd "$GEM5_ROOT"
./build/RISCV/gem5.opt \
  -d "m5out/$RUN_NAME" \
  configs/example/se.py \
  --cmd="$BENCHMARK" \
  --options="$OPTIONS" \
  --cpu-type=RiscvO3CPU

echo "Output: $GEM5_ROOT/m5out/$RUN_NAME"
