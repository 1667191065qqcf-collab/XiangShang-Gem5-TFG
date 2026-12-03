# Benchmark sources

[Español](README.es.md) | English

The folders `axpy/` and `saxpy/` separate **scalar**, **original vector**, and **optimized vector** implementations. Actual source files will be added only after recovering the precise versions used in each simulation and checking upstream redistribution rights.

No benchmark binaries are included. GEM5 is not used to compile C; RISC-V binaries must be generated with a compatible cross-compiler.

Known original locations in the Ubuntu VM:
- RiVEC AXPY: `~/riscv-vectorized-benchmark-suite/_axpy/src/`
- SAXPY experiments: `~/TFG-GEM5/saxpy/`

Do not claim that `benchmarks/axpy/optimized` contains a verified source until the code responsible for the recorded 41,259-cycle measurement is found.
