##Preparación del entorno##

[English](README.md) | Español

Las carpetas `axpy/` y `saxpy/` separan las versiones **escalar**, **vectorial original** y **vectorial optimizada**. 

Rutas originales en Ubuntu VirtualBox:
- AXPY de RiVEC: `~/riscv-vectorized-benchmark-suite/_axpy/src/`
- SAXPY: `~/TFG-GEM5/saxpy/`

##1. Entorno utilizado##

Sistema operativo: Ubuntu 24.04.4 LTS

Simulador: OpenXiangShan/GEM5

Commit de GEM5: 9b043af1473606dd14496068c9aa8d3f93a3ebc8

Compilador cruzado RISC-V: GCC 13.3.0

Modelo de CPU: RiscvO3CPU

Modo de simulación: SE (Syscall Emulation)

Configuración vectorial: VLEN = 128 bits, ELEN = 64 bits

## 2. Habilitar RRV en modo SE##




