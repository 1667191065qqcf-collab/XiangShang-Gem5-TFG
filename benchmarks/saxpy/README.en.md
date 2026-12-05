## WORKFLOW

[Español](README.md) | English

32-bit float
To change the number of elements: #define N 1024

## 1 Simulation of saxpy_scalar, vector, fixdevl (N=1024)
```bash
# Enter the SAXPY directory
cd ~/TFG-GEM5/saxpy

# Create a directory for the executables
mkdir -p bin

# Compile the three versions
for version in scalar vector fixedvl; do

    riscv64-linux-gnu-gcc \
        -O2 -static \
        -march=rv64gcv -mabi=lp64d \
        -DINTRINSICS \
        -fno-tree-vectorize \
        -I"$HOME/GEM5/include" \
        "generated/1k/vector_saxpy_${version}_1k.c" \
        "$HOME/GEM5/util/m5/build/riscv/out/libm5.a" \
        -lm \
        -o "bin/saxpy_${version}_1k"

done

# Verify that all three executables have been generated
ls -lh bin/saxpy_*_1k
```
2. Extract statistics
```bash
cd ~/GEM5

# Extract ROI statistics for all three versions
for version in scalar vector fixedvl; do

    echo "===== SAXPY $version (N=1024) ====="

    awk '
    # Count statistics blocks
    /Begin Simulation Statistics/ {bloque++}

    # Extract metrics from the second block (ROI)
    bloque == 2 &&
    $1 ~ /^(simInsts|system.cpu.numCycles|system.cpu.cpi|system.cpu.ipc|system.cpu.commit.committedInstType_0::VectorConfig)$/ {
        print $1, $2
    }
    ' "m5out/saxpy-${version}-1k-recheck/stats.txt"

done
```

## Results Comparison Table (ROI)

Results obtained in XiangShan-GEM5 using `RiscvO3CPU`. All three implementations completed successfully (`pass`).

| N (elements) | Version | Instructions (`simInsts`) | Cycles (`numCycles`) | CPI | IPC | `VectorConfig` |
|---:|---|---:|---:|---:|---:|---:|
| 1,024 | Original scalar | 7,179 | 1,299 | 0.180944 | 5.526559 | 0 |
| 1,024 | Original vector | 331 | 1,159 | 3.501511 | 0.285591 | 32 |
| 1,024 | Optimized vector (`fixedvl`) | 289 | 601 | 2.079585 | 0.480865 | 1 |
| 2,048 | Original scalar | 14,347 | 2,490 | 0.173555 | 5.761847 | 0 |
| 2,048 | Original vector | 651 | 2,284 | 3.508449 | 0.285026 | 64 |
| 2,048 | Optimized vector (`fixedvl`) | 546 | 1,155 | 2.115385 | 0.472727 | 1 |
| 4,096 | Original scalar | 28,683 | 4,878 | 0.170066 | 5.880074 | 0 |
| 4,096 | Original vector | 1,291 | 4,538 | 3.515105 | 0.284487 | 128 |
| 4,096 | Optimized vector (`fixedvl`) | 1,057 | 1,951 | 1.845790 | 0.541773 | 1 |
| 8,192 | Original scalar | 57,355 | 9,777 | 0.170465 | 5.866319 | 0 |
| 8,192 | Original vector | 2,571 | 9,324 | 3.626604 | 0.275740 | 256 |
| 8,192 | Optimized vector (`fixedvl`) | 2,081 | 4,707 | 2.261893 | 0.442107 | 1 |

## Performance improvement of optimized SAXPY

| N (elements) | Cycle reduction relative to the original vector version | Speedup relative to scalar |
|---:|---:|---:|
| 1,024 | 48.14 % | 2.16× |
| 2,048 | 49.43 % | 2.16× |
| 4,096 | 57.01 % | 2.50× |
| 8,192 | 49.52 % | 2.08× |

**Observation**

A difference of axpy, the vectorial version of saxpy presents a clear upspeed agains the escalar version.
