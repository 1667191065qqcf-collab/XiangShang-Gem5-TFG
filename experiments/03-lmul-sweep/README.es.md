# SAXPY: variación de LMUL

[English](README.md) | Español

**Estado:** Mediciones preliminares; falta verificar código y compilación.

## Observaciones registradas

N=8192; ciclos: LMUL=1 → 20.666; LMUL=2 → 10.437; LMUL=4 → 8.502; LMUL=8 → 4.707.

## Objetivo / próximos pasos

Manteniendo VLEN=128 y SEW=32, LMUL modifica VLMAX y el número de iteraciones. No se debe generalizar este resultado a todos los benchmarks.

## Lista de verificación

- [ ] Recuperar y archivar el código exacto del benchmark (tras revisar su licencia).
- [ ] Registrar flags del compilador, revisión de GEM5, parches y config.ini.
- [ ] Validar resultados y determinar el bloque correcto de estadísticas de la ROI.
- [ ] Repetir el experimento y comparar las mediciones.
