# Fallos de caché y tamaño de entrada (planificado)

[English](README.md) | Español

**Estado:** Mediciones preliminares; falta verificar código y compilación.

## Observaciones registradas

Todavía no hay resultados. Valores N propuestos: 256, 512, 1.024, 2.048, 4.096, 8.192, 16.384, según recursos.

## Objetivo / próximos pasos

Medir ciclos, instrucciones, contadores de fallos de caché y bloqueos de memoria con ROI comparable, registrando la configuración de caché y versión de programa.

## Lista de verificación

- [ ] Recuperar y archivar el código exacto del benchmark (tras revisar su licencia).
- [ ] Registrar flags del compilador, revisión de GEM5, parches y config.ini.
- [ ] Validar resultados y determinar el bloque correcto de estadísticas de la ROI.
- [ ] Repetir el experimento y comparar las mediciones.
