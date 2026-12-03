# AXPY: escalar frente a RVV

[English](README.md) | Español

**Estado:** Mediciones preliminares; falta verificar código y compilación.

## Observaciones registradas

N=8192: escalar 10.689 ciclos, vectorial original 115.658 ciclos. Versión vectorial optimizada preliminar: 41.259 ciclos; faltan código y compilación exactos.

## Objetivo / próximos pasos

Investigar por qué AXPY vectorial necesita muchos más ciclos pese a retirar menos instrucciones. Comparar bloqueos del pipeline, configuración VL, caché y distintos valores de N.

## Lista de verificación

- [ ] Recuperar y archivar el código exacto del benchmark (tras revisar su licencia).
- [ ] Registrar flags del compilador, revisión de GEM5, parches y config.ini.
- [ ] Validar resultados y determinar el bloque correcto de estadísticas de la ROI.
- [ ] Repetir el experimento y comparar las mediciones.
