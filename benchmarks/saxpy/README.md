## FLUJO DE TRABAJO

Español | [English](README.en.md)

Float 32 bits
Para cambiar el número de elemento: #define N 1024

## 1 Simulación saxpy_scalar, vector, fixdevl (N=1024)
```bash
# Entrar en la carpeta de SAXPY
cd ~/TFG-GEM5/saxpy

# Crear una carpeta para los ejecutables
mkdir -p bin

# Compilar las tres versiones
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

# Comprobar que se han generado los tres ejecutables
ls -lh bin/saxpy_*_1k
```
2. Extraer estadísticas
```bash
cd ~/GEM5

# Extraer las estadísticas de la ROI para las tres versiones
for version in scalar vector fixedvl; do

    echo "===== SAXPY $version (N=1024) ====="

    awk '
    # Contar los bloques de estadísticas
    /Begin Simulation Statistics/ {bloque++}

    # Extraer métricas del segundo bloque (ROI)
    bloque == 2 &&
    $1 ~ /^(simInsts|system.cpu.numCycles|system.cpu.cpi|system.cpu.ipc|system.cpu.commit.committedInstType_0::VectorConfig)$/ {
        print $1, $2
    }
    ' "m5out/saxpy-${version}-1k-recheck/stats.txt"

done
```

## Tabla comparativa de resultados (ROI)

Resultados obtenidos en XiangShan-GEM5 utilizando `RiscvO3CPU`. Las tres implementaciones finalizaron correctamente (`pass`).

| N (elementos) | Versión | Instrucciones (`simInsts`) | Ciclos (`numCycles`) | CPI | IPC | `VectorConfig` |
|---:|---|---:|---:|---:|---:|---:|
| 1.024 | Escalar original | 7.179 | 1.299 | 0,180944 | 5,526559 | 0 |
| 1.024 | Vectorial original | 331 | 1.159 | 3,501511 | 0,285591 | 32 |
| 1.024 | Vectorial optimizado (`fixedvl`) | 289 | 601 | 2,079585 | 0,480865 | 1 |
| 2.048 | Escalar original | 14.347 | 2.490 | 0,173555 | 5,761847 | 0 |
| 2.048 | Vectorial original | 651 | 2.284 | 3,508449 | 0,285026 | 64 |
| 2.048 | Vectorial optimizado (`fixedvl`) | 546 | 1.155 | 2,115385 | 0,472727 | 1 |
| 4.096 | Escalar original | 28.683 | 4.878 | 0,170066 | 5,880074 | 0 |
| 4.096 | Vectorial original | 1.291 | 4.538 | 3,515105 | 0,284487 | 128 |
| 4.096 | Vectorial optimizado (`fixedvl`) | 1.057 | 1.951 | 1,845790 | 0,541773 | 1 |
| 8.192 | Escalar original | 57.355 | 9.777 | 0,170465 | 5,866319 | 0 |
| 8.192 | Vectorial original | 2.571 | 9.324 | 3,626604 | 0,275740 | 256 |
| 8.192 | Vectorial optimizado (`fixedvl`) | 2.081 | 4.707 | 2,261893 | 0,442107 | 1 |

## Mejora de rendimiento de SAXPY optimizado

| N (elementos) | Reducción de ciclos respecto al vectorial original | Speedup respecto al escalar |
|---:|---:|---:|
| 1.024 | 48,14 % | 2,16× |
| 2.048 | 49,43 % | 2,16× |
| 4.096 | 57,01 % | 2,50× |
| 8.192 | 49,52 % | 2,08× |

**Observaciones:** 

A diferencia de axpy, la versión vectorial de saxpy sí presenta una mejora significa respecto al escalar en todos los casos. ¿PORQUE?
