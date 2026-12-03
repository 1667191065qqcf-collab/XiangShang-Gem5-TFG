# Simulation environment

[Español](environment.es.md) | English

The experiments were performed in an Ubuntu virtual machine (VirtualBox on Windows) with the GEM5 source at `~/GEM5`.

| Property | Recorded configuration |
|---|---|
| Simulator origin | [OpenXiangShan/GEM5](https://github.com/OpenXiangShan/GEM5) |
| Branch | Previously `xs-dev`; verify in original VM |
| Exact commit SHA | **Pending** |
| GEM5 executable | `~/GEM5/build/RISCV/gem5.opt` |
| AXPY/SAXPY simulation | `configs/example/se.py --cpu-type=RiscvO3CPU` |
| Initial CoreMark test | `configs/example/kmhv3.py`, raw checkpoint |
| Vector register width | VLEN=128 bits |
| Max element width | ELEN=64 bits |

The above numbers describe the inspected fork checkout, not a generic property of every XiangShan processor.

## Capture the actual local environment

Run in **Ubuntu VirtualBox**:

```bash
cd ~/GEM5

# Revision and local changes
git remote -v
git branch --show-current
git rev-parse HEAD
git status --short

# Vector constants and available build
sed -n '53,65p' src/arch/riscv/types.hh
ls -lh build/RISCV/gem5.opt

# Cross-compiler version
riscv64-linux-gnu-gcc --version | head -1
```

Record CPU frequency, memory configuration, cache parameters, compiler flags, exact benchmark sources, and the final `config.ini` for every independently reproduced experiment. The `RiscvO3CPU` SE runs must not be conflated with `kmhv3.py` full-system configuration.

See [Phase 0](phase-0-gem5-validation.md) and [Simulator changes](simulator-changes.md).
