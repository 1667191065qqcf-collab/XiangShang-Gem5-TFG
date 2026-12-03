# Phase 0 — Initial GEM5 validation

[Español](phase-0-gem5-validation.es.md) | English

**Goal:** validate the compiled XiangShan-GEM5 executable and inspect its vector-related configuration before attempting real RVV programs.

## CoreMark smoke test (not RVV)

Run in Ubuntu VirtualBox, from the **separate GEM5 checkout**:

```bash
cd ~/GEM5

# Existing non-vector CoreMark image, 2 iterations
./build/RISCV/gem5.opt \
  -d m5out/coremark-test \
  configs/example/kmhv3.py \
  --raw-cpt \
  --generic-rv-cpt=./ready-to-run/coremark-2-iteration.bin \
  --disable-difftest

# Inspect recorded counters
grep -iE 'simInsts|numCycles|vectorInstructions|vecAluAccesses' \
  m5out/coremark-test/stats.txt | head -80
```

## Results transcribed from the thesis diary

| Metric | Value |
|---|---:|
| Simulated instructions | 663,614 |
| CPU cycles | 846,626 |
| Committed vector instructions | 0 |
| Vector ALU accesses | 0 |

CoreMark completed and the simulation exited using `m5_exit`. This was a **functional smoke test**, not validation of RVV performance. The time shown by CoreMark must not be confused with real silicon performance.

## Inspected RVV configuration

`src/arch/riscv/types.hh` defined:

```cpp
constexpr unsigned NumVecElemPerVecReg = 2;
using VecElem = uint64_t;
constexpr size_t VLENB = NumVecElemPerVecReg * sizeof(VecElem);
constexpr size_t VLEN = VLENB * 8;
constexpr uint32_t ELEN = sizeof(VecElem) * 8;
```

This yields `VLENB=16 bytes`, `VLEN=128 bits`, `ELEN=64 bits`. Altering these constants may affect other internal vector register definitions and require a full rebuild; no simple `--vlen` CLI argument was identified for the inspected configuration.

## Conclusion

The simulator and baseline workload operated correctly. The next step was RVV enablement and the execution of `vector_add` in SE mode; see [Simulator changes](simulator-changes.md).
