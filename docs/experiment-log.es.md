# Diario de experimentos

[English](experiment-log.md) | Español

Este documento es un **índice resumido**; no sustituye los ejecutables, los logs ni los scripts necesarios para reproducir los experimentos.

| Etapa | Trabajo | Resultado / estado |
|---|---|---|
| Fase 0 | Comprobación GEM5 y CoreMark con `kmhv3.py` | 663.614 instrucciones; 846.626 ciclos; sin RVV |
| Fase 1 | Habilitación RVV en modo SE; `vector_add` | 1.024 elementos; falta recuperar parche |
| AXPY | Escalar frente a vectorial, N=8192 | 10.689 frente a 115.658 ciclos |
| AXPY | Variante vectorial optimizada preliminar | 41.259 ciclos; **código exacto sin localizar** |
| SAXPY | Configurar VL fuera del bucle | 9.324 → 4.707 ciclos con N=8192 |
| SAXPY | LMUL 1/2/4/8 | 20.666 / 10.437 / 8.502 / 4.707 ciclos |
| Puertos SIMD | 5 frente a 1 puerto de salida vectorial | 4.707 frente a 5.101 ciclos |
| Próximos | Barrido de N, fallos de caché y placa RISC-V | Planificado |

**Tarea pendiente prioritaria:** recuperar fuentes, binarios, flags del compilador, parches de GEM5, `config.ini`, límites de ROI y logs de Ubuntu VirtualBox. Estas cifras proceden de pruebas previas y todavía no se pueden reproducir íntegramente desde GitHub.
