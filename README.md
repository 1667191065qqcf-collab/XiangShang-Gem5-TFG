# XiangShan-GEM5 RVV Experiments — Undergraduate Thesis

**English** | [Español](README.es.md)

Experiments with the RISC-V Vector Extension (RVV) using the [OpenXiangShan/GEM5](https://github.com/OpenXiangShan/GEM5) fork. This repository documents the simulation environment, benchmark source code, methodology, simulator changes, and preliminary measurements for an undergraduate thesis (TFG).

> **Important scope distinction:** CoreMark was tested with `configs/example/kmhv3.py`. AXPY and SAXPY benchmarks were run with `configs/example/se.py` and `RiscvO3CPU` (syscall-emulation mode). These SE measurements are **not** automatically a validated full-system simulation of the complete XiangShan Kunminghu V3 microarchitecture.

## Current studies

| Experiment | Status | Documentation |
|---|---|---|
| Initial GEM5 and CoreMark validation | Recorded | [Phase 0](docs/phase-0-gem5-validation.md) |
| RVV enablement in SE mode | Recorded; patch pending verification | [Simulator changes](docs/simulator-changes.md) |
| AXPY scalar vs. RVV | Preliminary measurements | [AXPY](experiments/01-axpy-comparison/README.md) |
| SAXPY VL-hoisting optimization | Preliminary measurements | [SAXPY](experiments/02-saxpy-optimization/README.md) |
| SAXPY LMUL sweep | Preliminary measurements | [LMUL](experiments/03-lmul-sweep/README.md) |
| SIMD-related issue-port experiment | Preliminary measurements | [SIMD ports](experiments/04-simd-ports/README.md) |
| Cache misses and varying input size N | Planned | [Cache study](experiments/05-cache-analysis/README.md) |

## Structure

```text
benchmarks/       Workload source code: scalar, vector, optimized
experiments/      Experimental question, setup, results, limitations
results/          Reviewed CSV summaries
scripts/          GEM5 run helpers and statistics extraction
patches/          Changes to the GEM5 source (pending capture from VM)
docs/             Environment, Phase 0, simulator modifications, lab log
```

All explanatory pages have a Spanish version named `*.es.md`. Scripts, sources and measurements are language-independent and are **not** duplicated.

## Reproducing an experiment

1. Obtain and build a compatible **separate** XiangShan-GEM5 checkout.
2. Follow [Environment](docs/environment.md) and [Simulator changes](docs/simulator-changes.md) to identify the exact revision and RVV changes.
3. Build the appropriate RISC-V benchmark with a compatible cross-compiler.
4. Run its executable through `scripts/run_axpy.sh` or `scripts/run_saxpy.sh`.
5. Extract an ROI statistics block with `scripts/extract_stats.py`. Confirm that the selected block actually encloses the workload.

**Reproducibility status:** the exact upstream GEM5 commit, benchmark source snapshots, build commands and some simulator patches still need to be recovered from the original Ubuntu VM. The recorded CSV figures must not be presented as independently reproduced from this repository yet.

## Starting observations

- The inspected source defined `VLEN = 128 bits` and `ELEN = 64 bits`.
- Initial CoreMark validation did **not** execute RVV instructions.
- In the recorded SAXPY experiment at N=8192, reducing repeated VL configurations coincided with a change from **9,324 to 4,707 simulated cycles**.
- AXPY RVV was substantially slower than scalar in the original experiment. Investigating memory/cache behavior and input-size scaling is planned.

See [Experiment log](docs/experiment-log.md), [Results](results/README.md), and [Spanish README](README.es.md).

## Upstream projects

[OpenXiangShan/GEM5](https://github.com/OpenXiangShan/GEM5). Benchmarks derive from external RiVEC and RVV example sources; their exact upstream revisions and redistribution conditions must be verified before copying third-party source files here. No license has been assigned to this repository yet.
