# Código de benchmarks

[English](README.md) | Español

Las carpetas `axpy/` y `saxpy/` separan las versiones **escalar**, **vectorial original** y **vectorial optimizada**. Añadiremos el código fuente real cuando recuperemos las versiones exactas utilizadas y revisemos las licencias de sus repositorios de origen.

No se incluyen ejecutables. GEM5 no compila código C: los binarios RISC-V deben compilarse previamente con una herramienta cruzada compatible.

Rutas originales en Ubuntu VirtualBox:
- AXPY de RiVEC: `~/riscv-vectorized-benchmark-suite/_axpy/src/`
- SAXPY: `~/TFG-GEM5/saxpy/`

No debemos dar por localizado AXPY optimizado hasta encontrar el código que produjo la medición de 41.259 ciclos.
