# Cambios del simulador GEM5 — inventario

[English](simulator-changes.md) | Español

**Estado: inventario, todavía no es un parche validado.** Los cambios proceden del diario del TFG; debemos recuperar el diff real en Ubuntu VirtualBox antes de afirmar que pueden reproducirse.

## 1. RVV en modo syscall-emulation (SE)

Se registraron dos modificaciones:

- `configs/example/se.py`: configurar `cpu.enable_riscv_vector = True` en las CPU.
- Estado inicial de la ISA RISC-V: establecer `mstatus.VS` como habilitado/dirty (`3ULL << VS_OFFSET`), junto al estado de coma flotante, para evitar `Vector state is off`. **Falta confirmar qué archivo concreto se modificó.**

Después de recompilar GEM5, `vector_add` procesó **1.024 elementos**; el diario registra **2.825 instrucciones**. La prueba confirma ejecución, no rendimiento real del hardware.

## 2. Cambios microarquitectónicos posteriores

- En `configs/common/FUScheduler.py`, una cola vectorial activa pasó de cinco puertos de salida asociados a SIMD a uno para un experimento.
- Es necesario comprobar el planificador activo en el `config.ini` de cada ejecución, porque `se.py` y `kmhv3.py` siguen rutas de configuración diferentes.
- Se varió `vectorSplitUnits` sin cambios de ciclos observados en la prueba concreta de AXPY.
- Sacar `vsetvl` del bucle SAXPY fue una modificación del **benchmark C**, no del simulador.

## 3. Recuperar el parche real

Ejecutar en **Ubuntu VirtualBox**:

```bash
cd ~/GEM5

# Revisión exacta y cambios locales
git rev-parse HEAD
git status --short
git diff --stat
git tag --list 'tfg-baseline'
git diff --stat tfg-baseline

# Solo después de comprobar que la etiqueta representa la base correcta:
# git diff --binary tfg-baseline > ~/XiangShang-Gem5-TFG/patches/gem5-changes.patch
```

`git diff` no incluye archivos que Git todavía no sigue. Revisaremos los parches antes de publicarlos y separaremos las configuraciones incompatibles cuando corresponda.

**Pendiente:** SHA inicial, archivo ISA exacto, estado RVV de SE, planificador activo por simulación, parche y reproducción.
