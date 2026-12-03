# Experimento de puertos SIMD

[English](README.md) | Español

**Estado:** Mediciones preliminares; falta verificar código y compilación.

## Observaciones registradas

SAXPY preliminar: 5 puertos de salida asociados a SIMD → 4.707 ciclos; 1 puerto → 5.101 ciclos (+8,4 %).

## Objetivo / próximos pasos

Verificar el planificador activo y su configuración real en config.ini. Los puertos de emisión no equivalen necesariamente a lanes vectoriales físicas.

## Lista de verificación

- [ ] Recuperar y archivar el código exacto del benchmark (tras revisar su licencia).
- [ ] Registrar flags del compilador, revisión de GEM5, parches y config.ini.
- [ ] Validar resultados y determinar el bloque correcto de estadísticas de la ROI.
- [ ] Repetir el experimento y comparar las mediciones.
