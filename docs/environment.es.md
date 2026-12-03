# Entorno de simulación

[English](environment.md) | Español

Los experimentos se realizaron en una máquina virtual Ubuntu (VirtualBox sobre Windows), con GEM5 en `~/GEM5`.

| Propiedad | Configuración registrada |
|---|---|
| Origen | [OpenXiangShan/GEM5](https://github.com/OpenXiangShan/GEM5) |
| Rama | Anteriormente `xs-dev`; verificar en la VM |
| Commit exacto | **Pendiente** |
| Ejecutable GEM5 | `~/GEM5/build/RISCV/gem5.opt` |
| AXPY/SAXPY | `configs/example/se.py --cpu-type=RiscvO3CPU` |
| CoreMark inicial | `configs/example/kmhv3.py`, checkpoint `raw` |
| Ancho del registro vectorial | VLEN=128 bits |
| Ancho máximo de elemento | ELEN=64 bits |

Estos valores describen la versión concreta inspeccionada, no todas las implementaciones XiangShan.

## Registrar el entorno real

Ejecutar en **Ubuntu VirtualBox**:

```bash
cd ~/GEM5

# Revisión y modificaciones locales
git remote -v
git branch --show-current
git rev-parse HEAD
git status --short

# Constantes vectoriales y compilación
sed -n '53,65p' src/arch/riscv/types.hh
ls -lh build/RISCV/gem5.opt

# Versión del compilador cruzado
riscv64-linux-gnu-gcc --version | head -1
```

Falta registrar frecuencia de CPU, jerarquía de memoria, configuración de caché, flags de compilación, fuentes exactas y `config.ini` para cada prueba reproducida. Las simulaciones SE con `RiscvO3CPU` no deben confundirse con la configuración completa `kmhv3.py`.

Consultar [Fase 0](phase-0-gem5-validation.es.md) y [Modificaciones](simulator-changes.es.md).
