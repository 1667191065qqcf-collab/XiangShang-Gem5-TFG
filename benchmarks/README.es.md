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

for cpu in system.cpu:
    cpu.enable_riscv_vector = True

Modificación 2: src/arch/riscv/isa.cc

Dentro de ISA::clear(), sustituir la inicialización de MISCREG_STATUS correspondiente al modo SE por:

// SE assumes process starts with FS and VS on
miscRegFile[MISCREG_STATUS] = (2ULL << UXL_OFFSET) |
                              (2ULL << SXL_OFFSET) |
                              (1ULL << FS_OFFSET) |
                              (3ULL << VS_OFFSET);

Esta modificación permitió corregir el error de *vector state is off* que se encontró durante las primeras pruebas.

## 3. Recompilar GEM5 ## 

Después de aplicar las modificaciones:

cd ~/GEM5

scons build/RISCV/gem5.opt --gold-linker -j2




