# SAXPY: configuración de VL fuera del bucle

[English](README.md) | Español

**Estado:** Mediciones preliminares; falta verificar código y compilación.

## Observaciones registradas

N=8192, VLEN=128, SEW=32, LMUL=8. Original: VectorConfig=256 y 9.324 ciclos; optimizado: VectorConfig=1 y 4.707 ciclos (49,5 % menos ciclos).

## Objetivo / próximos pasos

Sacar la configuración repetida de longitud vectorial del bucle principal, reutilizar VL en bloques completos y configurar el resto solo cuando sea necesario. Recuperar las dos fuentes exactas antes de atribuir toda la mejora a una sola instrucción.

## Lista de verificación

- [ ] Recuperar y archivar el código exacto del benchmark (tras revisar su licencia).
- [ ] Registrar flags del compilador, revisión de GEM5, parches y config.ini.
- [ ] Validar resultados y determinar el bloque correcto de estadísticas de la ROI.
- [ ] Repetir el experimento y comparar las mediciones.
