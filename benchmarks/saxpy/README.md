## FLUJO DE TRABAJO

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

