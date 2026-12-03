## Workflow

[Español](README.md) | English

## ORIGINAL AXPY WITH ROI: AXPY.C

AXPY source code: /home/dani/riscv-vectorized-benchmark-suite/_axpy/src/  
Statistics output: ~/GEM5/m5out/

Define the ROI (Region of Interest) in main.c. (Shared by the original and optimized versions)

```bash
int main() {
  saxpy_golden(N, 55.66, input, output_golden);
  

  m5_reset_stats(0,0);
  
  unsigned long start = read_instret();
  
  saxpy_vec(N,55.66,input,output);
  
  unsigned long stop= read_instret();
  
  m5_dump_stats(0,0);

```

1: Compile scalar and vector AXPY

```bash                       

riscv64-linux-gnu-gcc \
    -march=rv64g -mabi=lp64d -O2 -static \
    -fno-tree-vectorize \
    -I"$HOME/GEM5/include" \
    _axpy/src/main.c \
    _axpy/src/axpy.c \
    _axpy/src/utils.c \
    "$HOME/GEM5/util/m5/build/riscv/out/libm5.a" \
    -lm \
    -o ~/TFG-GEM5/bin/axpy_scalar
```
```bash
riscv64-linux-gnu-gcc \
    -march=rv64gcv -mabi=lp64d -O2 -static \
    -DUSE_RISCV_VECTOR \
    -fno-tree-vectorize \
    -I"$HOME/GEM5/include" \
    _axpy/src/main.c \
    _axpy/src/axpy.c \
    _axpy/src/utils.c \
    "$HOME/GEM5/util/m5/build/riscv/out/libm5.a" \
    -lm \
    -o ~/TFG-GEM5/bin/axpy_vector
```
2: Simulation with different numbers of elements (N = 1024, 2048, 4096, 8192)

```bash
cd ~/GEM5

# Scalar simulation
./build/RISCV/gem5.opt \
    -d m5out/axpy-scalar-recheck-1k \
    configs/example/se.py \
    --cmd=/home/dani/TFG-GEM5/bin/axpy_scalar \
    --options="1" \ # By changing the value from 1 to 8, we analyze different N values. See: main.c
    --cpu-type=RiscvO3CPU

# Vector simulation
./build/RISCV/gem5.opt \
    -d m5out/axpy-vector-recheck-1k \
    configs/example/se.py \
    --cmd=/home/dani/TFG-GEM5/bin/axpy_vector \
    --options="1" \
    --cpu-type=RiscvO3CPU
```
3: Statistics extraction

```bash
cd ~/GEM5

# Compare scalar and vector AXPY statistics
for version in scalar vector; do

    echo "===== AXPY $version (N=1024) ====="

    awk '
    # Count the GEM5 statistics blocks
    /Begin Simulation Statistics/ { bloque++ }

    # Extract the data from the second block (ROI)
    bloque == 2 &&
    $1 ~ /^(simInsts|system.cpu.numCycles|system.cpu.cpi|system.cpu.ipc)$/ {
        print $1, $2
    }
    ' "m5out/axpy-${version}-recheck-1k/stats.txt"

done

```
## OPTIMIZED AXPY WITH ROI: Axpy_optimized.c

1: Compile the optimized vector version

```bash
# Enter the RiVEC repository
cd ~/riscv-vectorized-benchmark-suite

# Create the executable directory if it does not exist
mkdir -p ~/TFG-GEM5/bin

# Compile optimized vector AXPY with ROI support
riscv64-linux-gnu-gcc \
    -march=rv64gcv -mabi=lp64d -O2 -static \
    -DUSE_RISCV_VECTOR \
    -fno-tree-vectorize \
    -I"$HOME/GEM5/include" \
    _axpy/src/main.c \
    _axpy/src/axpy_optimized.c \
    _axpy/src/utils.c \
    "$HOME/GEM5/util/m5/build/riscv/out/libm5.a" \
    -lm \
    -o ~/TFG-GEM5/bin/axpy_vector_optimized
```
2: Simulation with N elements

```bash
# Enter GEM5
cd ~/GEM5

# Run optimized vector AXPY
./build/RISCV/gem5.opt \
    -d m5out/axpy-optimized-1k \
    configs/example/se.py \
    --cmd=/home/dani/TFG-GEM5/bin/axpy_vector_optimized \
    --options="1" \
    --cpu-type=RiscvO3CPU

```
3: Statistics extraction

```bash

cd ~/GEM5

# Extract statistics from the second block (ROI)
awk '
/Begin Simulation Statistics/ {bloque++}

bloque == 2 &&
$1 ~ /^(simInsts|system.cpu.numCycles|system.cpu.cpi|system.cpu.ipc)$/ {
    print $1, $2
}
' m5out/axpy-optimized-1k/stats.txt

```

## Results Comparison Table (ROI)

Results obtained using `RiscvO3CPU` in XiangShan-GEM5.

| N (elements) | Version | Instructions (`simInsts`) | Cycles (`numCycles`) | CPI | IPC |
|---:|---|---:|---:|---:|---:|
| 1,024 | Original scalar | 7,182 | 1,292 | 0.179894 | 5.558824 |
| 1,024 | Original vector | 5,659 | 14,462 | 2.555575 | 0.391301 |
| 1,024 | Optimized vector | 5,154 | 5,187 | 1.006403 | 0.993638 |
| 2,048 | Original scalar | 14,350 | 2,488 | 0.173380 | 5.767685 |
| 2,048 | Original vector | 11,291 | 28,939 | 2.563015 | 0.390166 |
| 2,048 | Optimized vector | 10,274 | 10,307 | 1.003212 | 0.996798 |
| 4,096 | Original scalar | 28,686 | 4,955 | 0.172732 | 5.789304 |
| 4,096 | Original vector | 22,555 | 58,837 | 2.608601 | 0.383347 |
| 4,096 | Optimized vector | 20,514 | 20,787 | 1.013308 | 0.986867 |
| 8,192 | Original scalar | 57,358 | 10,589 | 0.184612 | 5.416753 |
| 8,192 | Original vector | 45,083 | 115,658 | 2.565446 | 0.389796 |
| 8,192 | Optimized vector | 40,994 | 41,175 | 1.004415 | 0.995604 |

**Observations:**  
In the original vector AXPY implementation, the vector length (VL) was configured inside the loop using the `vsetvl` instruction. This means that each time the processor executed an iteration, it recalculated and configured how many elements could be processed simultaneously. We moved this configuration outside the loop, using `vsetvlmax` to establish the maximum vector length (VLMAX) once and reuse it across all full iterations. This avoids unnecessarily repeating the same operation. For N = 8192, we reduced the number of vector configuration instructions (`VectorConfig`) from 4,096 to just 1, which reduced execution cycles from 115,658 to 41,175—a 64.4% reduction. This demonstrates that repeatedly configuring the vector length was significantly degrading AXPY performance in our simulation.

However, the optimized vector version still requires substantially more cycles than the scalar version (approximately four times as many).

<img width="1119" height="769" alt="image" src="https://github.com/user-attachments/assets/add12f18-728c-4433-8ec5-62b4a26f7b82" />

