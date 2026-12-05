## Preparación del entorno ##

[English](README.md) | Español

Las carpetas `axpy/` y `saxpy/` separan las versiones **escalar**, **vectorial original** y **vectorial optimizada**. 

Rutas originales en Ubuntu VirtualBox:
- AXPY de RiVEC: `~/riscv-vectorized-benchmark-suite/_axpy/src/`
- SAXPY: `~/TFG-GEM5/saxpy/`

## 1.Entorno utilizado ##

Sistema operativo: Ubuntu 24.04.4 LTS

Simulador: OpenXiangShan/GEM5

Commit de GEM5: 9b043af1473606dd14496068c9aa8d3f93a3ebc8

Compilador cruzado RISC-V: GCC 13.3.0

Modelo de CPU: RiscvO3CPU

Modo de simulación: SE (Syscall Emulation)

Configuración vectorial: VLEN = 128 bits, ELEN = 64 bits

## 2.Habilitar RRV en modo SE ##

Se realizaron dos modificaciones en el código fuente original de GEM5.

Modificación 1: configs/example/se.py

Añadir las siguientes líneas inmediatamente después de la creación de system:
```bash
for cpu in system.cpu:
    cpu.enable_riscv_vector = True
```
Modificación 2: src/arch/riscv/isa.cc

Dentro de ISA::*clear()*, sustituir la inicialización de MISCREG_STATUS correspondiente al modo SE por:
``` bash 
// SE assumes process starts with FS and VS on
miscRegFile[MISCREG_STATUS] = (2ULL << UXL_OFFSET) |
                              (2ULL << SXL_OFFSET) |
                              (1ULL << FS_OFFSET) |
                              (3ULL << VS_OFFSET);
```

Esta modificación permitió corregir el error de *vector state is off* que se encontró durante las primeras pruebas.

## 3.Recompilar GEM5 ## 

Después de aplicar las modificaciones:
```bash
cd ~/GEM5

scons build/RISCV/gem5.opt --gold-linker -j2

```
## 4.Compilar la biblioteca m5ops ## 



## 4. Compilar la biblioteca m5ops ##

Los benchmarks utilizan *m5_reset_stats()* y *m5_dump_stats()* para medir la región de interés (ROI, Region of Interest).

Compilar la biblioteca estática para RISC-V:
```bash
cd ~/GEM5/util/m5

scons riscv.CROSS_COMPILE=riscv64-linux-gnu- build/riscv/out/libm5.a
```
La biblioteca generada se encuentra en:
```bash
~/GEM5/util/m5/build/riscv/out/libm5.a
```
## 5.Ejecutar los benchmarks ## 

Una vez preparados GEM5 y la biblioteca m5ops, seguir las instrucciones de cada benchmark:

Benchmark AXPY

Benchmark SAXPY

Ambos benchmarks comparan las implementaciones escalar, vectorial original y vectorial optimizada para N = 1024, 2048, 4096 y 8192 elementos.

Las estadísticas de rendimiento se extraen de la ROI utilizando el archivo *stats.txt* generado por GEM5.
