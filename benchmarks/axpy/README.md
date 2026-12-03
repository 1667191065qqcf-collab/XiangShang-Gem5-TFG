#FLUJO DE TRABAJO AXPY

AXPY ORIGINAL DELIMITADA CON ROI: axpy.c

Código fuente de AXPY: /home/dani/riscv-vectorized-benchmark-suite/_axpy/src/ 
Resultado de las estadísticas: ~/GEM5/m5out/ 

Definir ROI (zona de interest) en main.c. (Común para original y optimizado)

```bash
int main() {
  saxpy_golden(N, 55.66, input, output_golden);
  

  m5_reset_stats(0,0);
  
  unsigned long start = read_instret();
  
  saxpy_vec(N,55.66,input,output);
  
  unsigned long stop= read_instret();
  
  m5_dump_stats(0,0);

```

1: Compilar AXPY Escalar y Vectorial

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
2: Simulación con distintos N elementos (1024-2048-4096-8192)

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
3: Extracción de estadísticas 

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
AXPY vectorial optimizado con ROI: Axpy_optimized.c

1: Compilar versión vectorial optimizado

```bash
# Entrar en el repositorio RiVEC
cd ~/riscv-vectorized-benchmark-suite

# Crear el directorio de ejecutables si no existe
mkdir -p ~/TFG-GEM5/bin

# Compilar AXPY vectorial optimizado con soporte ROI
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
2: Simulación de N elementos 

```bash
# Entrar en GEM5
cd ~/GEM5

# Ejecutar AXPY vectorial optimizado
./build/RISCV/gem5.opt \
    -d m5out/axpy-optimized-1k \
    configs/example/se.py \
    --cmd=/home/dani/TFG-GEM5/bin/axpy_vector_optimized \
    --options="1" \
    --cpu-type=RiscvO3CPU

```
3: Extracción de estadísticas

```bash

cd ~/GEM5

# Extraer las estadísticas del segundo bloque (ROI)
awk '
/Begin Simulation Statistics/ {bloque++}

bloque == 2 &&
$1 ~ /^(simInsts|system.cpu.numCycles|system.cpu.cpi|system.cpu.ipc)$/ {
    print $1, $2
}
' m5out/axpy-optimized-1k/stats.txt

``` 









