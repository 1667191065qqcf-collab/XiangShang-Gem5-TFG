# Pathfinder en XS-GEM5

**29 de diciembre de 2026** · Matriz de 32 × 32 · 100 repeticiones

Al fijar la longitud vectorial (VL), las instrucciones de configuración pasaron de **24.800 a 1** y los ciclos se redujeron un **38,20 %** respecto a la versión vectorial original. La versión escalar fue la más rápida para esta entrada.

## Resultados

Las tres versiones mostraron `Verification passed!` al comparar las 32 columnas de la última fila con el vector de referencia de `input/data_tiny.in`.

| Métrica de la región de interés | Escalar | Vectorial original | Vectorial con VL fijo |
|---|---:|---:|---:|
| Instrucciones (`simInsts`) | 1.929.314 | 695.311 | 627.215 |
| Ciclos (`system.cpu.numCycles`) | 419.357 | 1.026.397 | 634.341 |
| CPI | 0,217361 | 1,476170 | 1,011361 |
| IPC | 4,600648 | 0,677429 | 0,988766 |
| `VectorConfig` en la etapa de commit | 0 | 24.800 | 1 |
| Aceleración respecto al escalar | 1,000× | 0,409× | 0,661× |

La aceleración se calcula dividiendo los ciclos de la versión escalar entre los de cada versión. Con VL fijo se ahorraron **392.056 ciclos** frente a la vectorial original (1,62×). Aun así, se necesitaron **214.984 ciclos más** que en la escalar (+51,27 %).

## 1. Algoritmo y adaptación a GEM5

Pathfinder calcula el coste mínimo acumulado para llegar a cada columna de la última fila. A cada celda se le suma el menor coste de los vecinos válidos de la fila anterior (izquierda, centro y derecha). La primera fila inicializa el resultado.

- Se sustituyeron las macros de la versión vectorial por intrínsecos RVV de `<riscv_vector.h>`.
- Se reservó el búfer auxiliar escalar una sola vez, antes de la medición, y se utilizó `delete[]` para liberar los arrays creados con `new[]`.
- Se corrigió `compare()`, que terminaba tras comprobar la primera columna. Ahora solo devuelve éxito después de comprobarlas todas.
- Se delimitó la región de interés (ROI) con `m5_reset_stats(0, 0)` y `m5_dump_stats(0, 0)`. Incluye las 100 repeticiones y la copia de la primera fila en cada una. La lectura del fichero y la verificación quedan fuera. En la versión optimizada, la configuración inicial de VL y la comprobación de divisibilidad también se miden.

## 2. Optimización de la longitud vectorial

Con VLEN de 128 bits, SEW de 32 bits y LMUL de 1, cada vector admite hasta **4 enteros**. Las 32 columnas se procesan en 8 bloques completos por fila.

En `src/pathfinder_gem5.cpp`, el bucle interno solicita una longitud según las columnas pendientes.

```cpp
// Dentro del bucle de columnas
gvl = __riscv_vsetvl_e32m1(cols - n);
```

Para esta matriz, VL siempre vale 4. Como la primera fila ya se ha copiado, quedan 31 filas por calcular. Las **100 × 31 × 8 = 24.800** iteraciones coinciden con el contador `VectorConfig` de la versión original.

En `src/pathfinder_optimized.cpp`, se solicita VLMAX antes del bucle de repeticiones y se reutiliza el valor en todas las operaciones.

```cpp
const size_t gvl = __riscv_vsetvlmax_e32m1();
if (cols % gvl != 0) {
    fprintf(stderr, "Columns must be divisible by VL\n");
    exit(1);
}
```

**Límite de esta versión**. Si el número de columnas no es múltiplo de VLMAX, el programa termina con error. Para esas entradas se puede usar la versión original, que ajusta VL en el último bloque.

### Comprobación con objdump

| Versión | Dirección en esta compilación | Instrucción en `run_vector()` | Ejecuciones en la ROI |
|---|---|---|---:|
| Original | `0x1080c` | `vsetvli a5,a5,e32,m1,ta,ma` | 24.800 |
| VL fijo | `0x10728` | `vsetvli a4,zero,e32,m1,ta,ma` | 1 |

Ambas funciones contienen una sola instrucción estática `vsetvli`. En la original, el procesador la ejecuta en cada bloque. En la optimizada, el registro fuente `zero` y el destino `a4` solicitan VLMAX. El contador de GEM5 confirma que se ejecutó una sola vez.

El desensamblado también muestra dependencias de lectura después de escritura (RAW). Por ejemplo, `vslide1up.vx` escribe en `v25` y el siguiente `vmin.vv` lee ese registro. Además, `aux` conserva el último valor del bloque anterior para calcular el vecino izquierdo. Queda por medir cuánto influyen estas dependencias y las latencias de las instrucciones vectoriales en la diferencia frente al escalar.

## 3. Reproducir el experimento

Se utilizó OpenXiangShan/GEM5 con el modelo `RiscvO3CPU` en modo SE, RVV habilitado y G++ cruzado 13.3.0. Véase la [preparación del entorno](../../README.md) para configurar GEM5 y compilar `libm5.a`.

Los comandos usan las rutas locales de Ubuntu. Se necesitan ambos fuentes en `~/TFG-GEM5/pathfinder/src/` y el fichero `~/TFG-GEM5/pathfinder/input/data_tiny.in`.

### Compilar y desensamblar

Se usó `-O3` y se omitió la extensión C en las opciones de compilación de los fuentes. Las bibliotecas estáticas precompiladas pueden contener instrucciones comprimidas.

```bash
cd ~/TFG-GEM5/pathfinder
mkdir -p bin asm

# Opciones comunes y biblioteca de instrumentación
flags=(-O3 -static -mabi=lp64d -DGEM5 -I"$HOME/GEM5/include")
libm5="$HOME/GEM5/util/m5/build/riscv/out/libm5.a"

# Escalar sin vectorización automática
riscv64-linux-gnu-g++ "${flags[@]}" -march=rv64g -fno-tree-vectorize \
    src/pathfinder_gem5.cpp "$libm5" -o bin/pathfinder_scalar

# Vectorial con VL variable
riscv64-linux-gnu-g++ "${flags[@]}" -march=rv64gv -DUSE_RISCV_VECTOR \
    src/pathfinder_gem5.cpp "$libm5" -o bin/pathfinder_vector

# Vectorial con VL fijo
riscv64-linux-gnu-g++ "${flags[@]}" -march=rv64gv -DUSE_RISCV_VECTOR \
    src/pathfinder_optimized.cpp "$libm5" -o bin/pathfinder_optimized_vector

# Generar los tres desensamblados y localizar la ROI
for version in scalar vector optimized_vector; do
    nombre="pathfinder_$version"
    echo "=== $nombre ==="
    riscv64-linux-gnu-objdump -d -C "bin/$nombre" > "asm/$nombre.asm"
    sed -n -E '/<run(_vector)?\(\)>:/,/^$/p' "asm/$nombre.asm" |
        grep -E 'vset|m5_reset|m5_dump'
done
```

### Simular y verificar

```bash
cd ~/GEM5
base="$HOME/TFG-GEM5/pathfinder"

# Comprobar que cada versión muestra Verification passed!
for version in scalar vector optimized_vector; do
    nombre="pathfinder_$version"
    echo "=== $nombre ==="
    ./build/RISCV/gem5.opt -d "m5out/$nombre" configs/example/se.py \
        --cmd="$base/bin/$nombre" \
        --options="$base/input/data_tiny.in" \
        --cpu-type=RiscvO3CPU
done
```

### Extraer las estadísticas

En estas ejecuciones, la ROI corresponde al **segundo bloque** de `stats.txt`. El primero registró exactamente 100.000 instrucciones en las versiones escalar y vectorial original. El último incluye trabajo posterior a la medición. Si cambia la configuración de los volcados, hay que volver a identificar el bloque de la ROI.

```bash
cd ~/GEM5
for version in scalar vector optimized_vector; do
    nombre="pathfinder_$version"
    echo "=== $nombre ==="
    awk '
    /Begin Simulation Statistics/ {bloque++}
    bloque == 2 && ($1 == "simInsts" ||
        $1 == "system.cpu.numCycles" ||
        $1 == "system.cpu.cpi" ||
        $1 == "system.cpu.ipc" ||
        $1 == "system.cpu.commit.committedInstType_0::VectorConfig") {
        print $1, $2
    }
    ' "m5out/$nombre/stats.txt"
done
```
