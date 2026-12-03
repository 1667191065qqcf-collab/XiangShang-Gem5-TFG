# Experiment log

[Español](experiment-log.es.md) | English

This is a **high-level index**, not a substitute for raw output and reproducible scripts.

| Stage | Work | Evidence / status |
|---|---|---|
| Phase 0 | Build validation; CoreMark via `kmhv3.py` | 663,614 instructions; 846,626 cycles; no RVV |
| Phase 1 | Enable RVV in SE; `vector_add` | 1,024 elements executed; patch not yet captured |
| AXPY | Scalar vs vector, N=8192 | 10,689 vs 115,658 cycles; original RVV much slower |
| AXPY | Preliminary optimized vector variant | 41,259 cycles; **exact source not yet located** |
| SAXPY | VectorConfig moved out of main loop | 9,324 → 4,707 cycles at N=8192 |
| SAXPY | LMUL 1/2/4/8 | 20,666 / 10,437 / 8,502 / 4,707 cycles |
| SIMD ports | 5 vs 1 vector issue output ports | 4,707 vs 5,101 cycles |
| Next | N sweep, cache misses, RISC-V hardware test | Planned |

**Critical outstanding task:** recover exact binaries, source code, compiler flags, simulator diff, run configurations (`config.ini`), ROI definitions, and logs from Ubuntu VirtualBox. The numerical summaries are historical records and are not independently validated by this repository yet.
