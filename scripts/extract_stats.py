#!/usr/bin/env python3
"""Extract an explicitly selected GEM5 simulation-statistics block as CSV.

Run from any directory:
  python3 scripts/extract_stats.py ~/GEM5/m5out/RUN/stats.txt --block 2

The user must first verify that the chosen block encloses the workload ROI.
"""
import argparse
import csv
from pathlib import Path
import sys


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("stats_txt", type=Path)
    parser.add_argument("--block", type=int, default=2, help="1-based stats block")
    args = parser.parse_args()

    if args.block < 1:
        parser.error("--block must be >= 1")
    if not args.stats_txt.is_file():
        parser.error(f"not found: {args.stats_txt}")

    blocks = []
    current = None
    with args.stats_txt.open(encoding="utf-8", errors="replace") as stream:
        for line in stream:
            if "Begin Simulation Statistics" in line:
                current = {}
                continue
            if "End Simulation Statistics" in line:
                if current is not None:
                    blocks.append(current)
                current = None
                continue
            if current is None:
                continue
            fields = line.split("#", 1)[0].split()
            if len(fields) >= 2:
                current[fields[0]] = fields[1]
    if current is not None:
        blocks.append(current)

    if args.block > len(blocks):
        parser.error(f"block {args.block} requested, only {len(blocks)} available")

    stats = blocks[args.block - 1]
    def pick(*names):
        return next((stats[name] for name in names if name in stats), "")

    vector_configs = {k: v for k, v in stats.items() if "VectorConfig" in k}
    row = {
        "run": args.stats_txt.parent.name,
        "block": args.block,
        "simInsts": pick("simInsts"),
        "numCycles": pick("system.cpu.numCycles"),
        "ipc": pick("system.cpu.ipc"),
        "vectorConfigCounter": "; ".join(
            f"{k}={v}" for k, v in vector_configs.items()
        ),
    }
    output = csv.DictWriter(sys.stdout, fieldnames=row.keys())
    output.writeheader()
    output.writerow(row)


if __name__ == "__main__":
    main()
