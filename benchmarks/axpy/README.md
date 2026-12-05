## Flujo de trabajo 

Español | [English](README.en.md)


## AXPY ORGINA DELIMITADA CON ROI: axpy.c

Código fuente de AXPY: /home/dani/riscv-vectorized-benchmark-suite/_axpy/src/ 
Resultado de las estadísticas: ~/GEM5/m5out/ 

Double 64 bits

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
## AXPY OPTMIZADA CON ROI: axpy_optimized.c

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

## Tabla comparativa de resultados (ROI)

Resultados obtenidos en XiangShan-GEM5 utilizando `RiscvO3CPU`. 

| N (elementos) | Versión | Instrucciones (`simInsts`) | Ciclos (`numCycles`) | CPI | IPC |
|---:|---|---:|---:|---:|---:|
| 1.024 | Escalar original | 7.182 | 1.292 | 0,179894 | 5,558824 |
| 1.024 | Vectorial original | 5.659 | 14.462 | 2,555575 | 0,391301 |
| 1.024 | Vectorial optimizado | 5.154 | 5.187 | 1,006403 | 0,993638 |
| 2.048 | Escalar original | 14.350 | 2.488 | 0,173380 | 5,767685 |
| 2.048 | Vectorial original | 11.291 | 28.939 | 2,563015 | 0,390166 |
| 2.048 | Vectorial optimizado | 10.274 | 10.307 | 1,003212 | 0,996798 |
| 4.096 | Escalar original | 28.686 | 4.955 | 0,172732 | 5,789304 |
| 4.096 | Vectorial original | 22.555 | 58.837 | 2,608601 | 0,383347 |
| 4.096 | Vectorial optimizado | 20.514 | 20.787 | 1,013308 | 0,986867 |
| 8.192 | Escalar original | 57.358 | 10.589 | 0,184612 | 5,416753 |
| 8.192 | Vectorial original | 45.083 | 115.658 | 2,565446 | 0,389796 |
| 8.192 | Vectorial optimizado | 40.994 | 41.175 | 1,004415 | 0,995604 |

**Observaciones:** 
En el AXPY vectorial original, la longitud vectorial (VL) se configuraba dentro del bucle mediante la instrucción vsetvl, es decir, cada vez que el procesador ejecutaba una iteración, volvía a calcular y configurar cuántos elementos podía procesar simultáneamente. Lo que hemos hecho es sacar esa configuración fuera del bucle, utilizando vsetvlmax para establecer una vez la longitud vectorial máxima (VLMAX) y reutilizarla en todas las iteraciones completas. De esta manera, evitamos repetir innecesariamente la misma operación. Para N = 8192, hemos conseguido reducir las instrucciones de configuración vectorial (VectorConfig) de 4096 a solo 1, lo que ha permitido disminuir los ciclos de ejecución de 115.658 a 41.175, una reducción del 64,4 %. Esto demuestra que la configuración repetitiva de la longitud vectorial estaba perjudicando considerablemente el rendimiento de AXPY en nuestra simulación.

Sin embargo, sigue siendo mucho mayor que los ciclos de la versión escalar (Aproximadamente 4 veces).

<img width="1119" height="769" alt="image" src="https://github.com/user-attachments/assets/add12f18-728c-4433-8ec5-62b4a26f7b82" />

## Mejora de rendimiento de AXPY optimizado

| N (elementos) | Reducción de ciclos respecto al vectorial original | Speedup respecto al escalar |
|---:|---:|---:|
| 1024 | 64,13 % | 0,25× |
| 2048 | 64,38 % | 0,24× |
| 4096 | 64,67 % | 0,24× |
| 8192 | 64,40 % | 0,26× |

**Nota:** un speedup inferior a 1× indica que la versión vectorial optimizada sigue siendo más lenta que la escalar.
