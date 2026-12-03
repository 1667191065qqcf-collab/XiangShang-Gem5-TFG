#FLUJO DE TRABAJO AXPY

AXPY ORIGINAL DELIMITADA CON ROI 

1: Código fuente de AXPY: /home/dani/riscv-vectorized-benchmark-suite/_axpy/src/ 

2: Definir ROI (zona de interest) en main.c

```bash
int main() {
  saxpy_golden(N, 55.66, input, output_golden);
  

  m5_reset_stats(0,0);
  
  unsigned long start = read_instret();
  
  saxpy_vec(N,55.66,input,output);
  
  unsigned long stop= read_instret();
  
  m5_dump_stats(0,0);

```

3: Compilar AXPY Escalar y Vectorial:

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
4: Simulación con distintos N elementos (1024-2048-4096-8192)

```bash
cd ~/GEM5

# Simulación escalar
./build/RISCV/gem5.opt \
    -d m5out/axpy-scalar-recheck-1k \
    configs/example/se.py \
    --cmd=/home/dani/TFG-GEM5/bin/axpy_scalar \
    --options="1" \ # Cambiando el valor 1 a 8, analizamos los distintos N. Ver:main.c
    --cpu-type=RiscvO3CPU

# Simulación vectorial
./build/RISCV/gem5.opt \
    -d m5out/axpy-vector-recheck-1k \
    configs/example/se.py \
    --cmd=/home/dani/TFG-GEM5/bin/axpy_vector \
    --options="1" \
    --cpu-type=RiscvO3CPU
```
5: Extracción de estadísticas 

```bash
cd ~/GEM5

# Comparar las estadísticas de AXPY escalar y vectorial
for version in scalar vector; do

    echo "===== AXPY $version (N=1024) ====="

    awk '
    # Contar los bloques de estadísticas de GEM5
    /Begin Simulation Statistics/ { bloque++ }

    # Extraer los datos del segundo bloque (ROI)
    bloque == 2 &&
    $1 ~ /^(simInsts|system.cpu.numCycles|system.cpu.cpi|system.cpu.ipc)$/ {
        print $1, $2
    }
    ' "m5out/axpy-${version}-recheck-1k/stats.txt"

done

```








