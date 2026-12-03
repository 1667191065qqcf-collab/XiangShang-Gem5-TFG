# GEM5 simulator changes — inventory

[Español](simulator-changes.es.md) | English

**Status: inventory, not yet a validated patch.** These changes are recorded in the thesis diary; the actual current diff must be recovered from Ubuntu VirtualBox before claiming that other researchers can reproduce them.

## 1. RVV in syscall-emulation (SE) mode

Two initial modifications were recorded:

- `configs/example/se.py`: assign `cpu.enable_riscv_vector = True` for the CPU instances.
- RISC-V ISA initial status: set the `mstatus.VS` field to enabled/dirty (`3ULL << VS_OFFSET`), together with the floating-point state, to avoid `Vector state is off`. **The exact source file needs confirmation.**

After rebuilding GEM5, `vector_add` processed **1,024 elements**; the diary records **2,825 instructions**. This demonstrates that the test executed, not hardware performance.

## 2. Subsequent experimental modifications

- `configs/common/FUScheduler.py`: an active vector issue queue was experimentally reduced from five to one SIMD-related output port.
- The active scheduler must be verified via `config.ini` of each individual experiment; `se.py` and `kmhv3.py` have different CPU configuration paths.
- `vectorSplitUnits` was changed in an AXPY experiment with no observed cycle-count difference for that specific workload.
- Moving `vsetvl` outside the SAXPY loop is a **benchmark source** change, not a GEM5 simulator change.

## 3. Capture the real patch

Run in **Ubuntu VirtualBox**:

```bash
cd ~/GEM5

# Exact revision, working-tree changes and baseline tag
git rev-parse HEAD
git status --short
git diff --stat
git tag --list 'tfg-baseline'
git diff --stat tfg-baseline

# Only after confirming the tag is the intended initial revision:
# git diff --binary tfg-baseline > ~/XiangShang-Gem5-TFG/patches/gem5-changes.patch
```

`git diff` does not include untracked files. Review each patch before publishing and separate independent simulator configurations where necessary.

**Pending:** initial SHA, exact RISC-V ISA file, current SE RVV flag, verified scheduler in each run, patch and reproduction.
