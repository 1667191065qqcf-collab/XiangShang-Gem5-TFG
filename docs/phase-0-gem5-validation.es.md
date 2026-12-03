# Fase 0 — Comprobación inicial de GEM5

[English](phase-0-gem5-validation.md) | Español

**Objetivo:** comprobar el ejecutable XiangShan-GEM5 e inspeccionar su configuración vectorial antes de intentar ejecutar programas RVV.

## CoreMark inicial (sin RVV)

Ejecutar en Ubuntu VirtualBox desde el repositorio **independiente de GEM5**:

```bash
cd ~/GEM5

# CoreMark existente, 2 iteraciones, sin vectorización
./build/RISCV/gem5.opt \
  -d m5out/coremark-test \
  configs/example/kmhv3.py \
  --raw-cpt \
  --generic-rv-cpt=./ready-to-run/coremark-2-iteration.bin \
  --disable-difftest

# Consultar estadísticas
grep -iE 'simInsts|numCycles|vectorInstructions|vecAluAccesses' \
  m5out/coremark-test/stats.txt | head -80
```

## Resultados anotados en el diario

| Métrica | Valor |
|---|---:|
| Instrucciones simuladas | 663.614 |
| Ciclos de CPU | 846.626 |
| Instrucciones vectoriales retiradas | 0 |
| Accesos ALU vectorial | 0 |

CoreMark terminó correctamente y GEM5 salió mediante `m5_exit`. Es una **prueba de funcionamiento**, no una medición de rendimiento vectorial. El tiempo mostrado por CoreMark no representa el rendimiento físico de un chip.

## Inspección RVV

En `src/arch/riscv/types.hh` encontramos:

```cpp
constexpr unsigned NumVecElemPerVecReg = 2;
using VecElem = uint64_t;
constexpr size_t VLENB = NumVecElemPerVecReg * sizeof(VecElem);
constexpr size_t VLEN = VLENB * 8;
constexpr uint32_t ELEN = sizeof(VecElem) * 8;
```

De estas constantes se obtiene `VLENB=16 bytes`, `VLEN=128 bits`, `ELEN=64 bits`. Alterarlas puede afectar otras definiciones internas y requerir recompilar GEM5. No encontramos una opción sencilla `--vlen` en la configuración examinada.

## Conclusión

Se verificó el funcionamiento del simulador y su configuración inicial. El siguiente paso fue habilitar RVV y ejecutar `vector_add` en modo SE; ver [modificaciones del simulador](simulator-changes.es.md).
