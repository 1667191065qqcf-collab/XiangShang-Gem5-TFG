# Experimentos RVV con XiangShan-GEM5 — Trabajo de Fin de Grado

**Español** | [English](README.md)

Proyecto experimental sobre la extensión vectorial de RISC-V (RVV) con el repositorio [OpenXiangShan/GEM5](https://github.com/OpenXiangShan/GEM5). Este repositorio reúne la documentación del entorno, los programas de prueba, las modificaciones realizadas, el procedimiento de simulación y los resultados preliminares.

> **Distinción importante:** la prueba inicial CoreMark se realizó con `configs/example/kmhv3.py`. AXPY y SAXPY se ejecutaron con `configs/example/se.py` y `RiscvO3CPU` (modo SE). Estos experimentos no equivalen automáticamente a simular en modo *full-system* toda la microarquitectura Kunminghu V3.

## Estado de los experimentos

| Experimento | Estado | Detalle |
|---|---|---|
| Validación de GEM5 y CoreMark | Registrado | [Fase 0](docs/phase-0-gem5-validation.es.md) |
| Activación de RVV en modo SE | Registrado; falta recuperar parche | [Modificaciones GEM5](docs/simulator-changes.es.md) |
| AXPY escalar frente a vectorial | Datos preliminares | [AXPY](experiments/01-axpy-comparison/README.es.md) |
| Optimización de SAXPY (VL fuera del bucle) | Datos preliminares | [SAXPY](experiments/02-saxpy-optimization/README.es.md) |
| Variación de LMUL | Datos preliminares | [LMUL](experiments/03-lmul-sweep/README.es.md) |
| Variación de puertos SIMD | Datos preliminares | [Puertos SIMD](experiments/04-simd-ports/README.es.md) |
| Fallos de caché y tamaños N | Planificado | [Caché](experiments/05-cache-analysis/README.es.md) |

## Organización del repositorio

```text
benchmarks/       Código fuente: escalar, vectorial y optimizado
experiments/      Objetivo, procedimiento, resultados y limitaciones
results/          Tablas CSV de resultados
scripts/          Ejecución de GEM5 y extracción de estadísticas
patches/          Cambios sobre GEM5 pendientes de recuperar
docs/             Entorno, Fase 0, modificaciones y diario de experimentos
```

Cada documento tiene su versión en inglés y español. El código y los datos se comparten entre ambos idiomas.

## Reproducción

1. Instalar y compilar una copia **separada** de XiangShan-GEM5.
2. Consultar el [entorno](docs/environment.es.md) y las [modificaciones](docs/simulator-changes.es.md) para identificar la revisión exacta y los cambios RVV.
3. Compilar el benchmark para RISC-V con la herramienta de compilación adecuada.
4. Ejecutar mediante `scripts/run_axpy.sh` o `scripts/run_saxpy.sh`.
5. Extraer el bloque de estadísticas correspondiente a la ROI usando `scripts/extract_stats.py`.

**Estado de reproducibilidad:** faltan los archivos fuente exactos de algunas variantes, la revisión Git de GEM5 y los parches reales. Los resultados publicados son mediciones registradas en el diario, pendientes de reproducir a partir de este repositorio.

## Primeros hallazgos

- En el código consultado: `VLEN = 128 bits` y `ELEN = 64 bits`.
- CoreMark no ejecutó instrucciones vectoriales.
- SAXPY, para N=8192, pasó de 9.324 a 4.707 ciclos tras reducir las configuraciones repetidas de VL.
- AXPY vectorial fue mucho más lento que su versión escalar; investigaremos accesos a memoria/caché y distintos tamaños de entrada.

Consulta el [registro de experimentos](docs/experiment-log.es.md), las [tablas de resultados](results/README.es.md) y la [versión inglesa](README.md).

## Referencias

[OpenXiangShan/GEM5](https://github.com/OpenXiangShan/GEM5). Los benchmarks proceden de proyectos externos RiVEC y ejemplos RVV; antes de incorporar código de terceros, verificaremos su licencia y versión exacta. Este repositorio aún no tiene licencia asignada.
