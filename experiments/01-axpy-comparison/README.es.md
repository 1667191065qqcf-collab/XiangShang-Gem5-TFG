# AXPY — Comparación escalar y RVV con distintos N

[English](README.md) | Español

**Experimento:** comparar las versiones escalar y vectorial originales de AXPY de RiVEC en modo SE mediante `configs/example/se.py --cpu-type=RiscvO3CPU`. Ambas se compilan desde el mismo `axpy.c`; la opción `-DUSE_RISCV_VECTOR` selecciona la vectorial. El `main.c` instrumentado delimita la región de interés mediante `m5_reset_stats(0,0)` y `m5_dump_stats(0,0)`.

## Simulaciones reproducidas el 03/12/2026

`N = 1024 × argumento_del_programa`. Los datos siguientes se extrajeron del **segundo bloque de estadísticas GEM5** (ROI previamente establecida).

| N | Instrucciones escalar | Instrucciones vectorial | Ciclos escalar | Ciclos vectorial | Ciclos vectorial / escalar |
|---:|---:|---:|---:|---:|---:|
| 1.024 | 7.182 | 5.659 | 1.292 | 14.462 | 11,19× |
| 2.048 | 14.350 | 11.291 | 2.488 | 28.939 | 11,63× |
| 4.096 | 28.686 | 22.555 | 4.955 | 58.837 | 11,87× |
| 8.192 | 57.358 | 45.083 | 10.589 | 115.658 | 10,92× |

Fuente: [results/axpy.csv](../../results/axpy.csv).

**Observación:** la versión vectorial ejecuta menos instrucciones, pero necesita muchos más ciclos simulados. Estos datos no permiten atribuir el problema por sí solos a la caché ni a una etapa concreta del pipeline.

**Diferencia entre ejecuciones:** el diario anterior registró **10.689** ciclos escalares para N=8.192, frente a los **10.589** actuales (diferencia de 100 ciclos). Se conservan ambos en el CSV.

## Estado de reproducibilidad

Ejecutado con los binarios locales de la VM `~/TFG-GEM5/bin/axpy_scalar` y `~/TFG-GEM5/bin/axpy_vector`, con salidas en `~/GEM5/m5out/axpy-{scalar,vector}-{1k,2k,4k,8k}` (la repetición de N=1.024 utilizó nombres terminados en `-recheck-1k`). **Falta archivar los binarios exactos, configuraciones completas, dependencias del código y parche del simulador.**

Para reproducir desde código fuente, debemos registrar versión del compilador, commit de GEM5, instrumentación ROI en `main.c`, cabeceras RiVEC y enlace de `libm5.a`. El análisis de fallos de caché es una línea futura de trabajo.
