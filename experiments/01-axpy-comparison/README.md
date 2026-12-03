# AXPY — scalar vs. RVV, varying N

[Español](README.es.md) | English

**Experiment:** compare the original RiVEC AXPY scalar and RVV variants in GEM5 SE mode using `configs/example/se.py --cpu-type=RiscvO3CPU`. Both variants are compiled from the same `axpy.c`, selected by `-DUSE_RISCV_VECTOR`. The instrumented `main.c` surrounds the kernel with `m5_reset_stats(0,0)` and `m5_dump_stats(0,0)`.

## Reproduced on 2026-12-03

`N = 1024 × program_argument`. Metrics below were extracted from the **second GEM5 statistics block** (the previously established ROI).

| N | Scalar instructions | Vector instructions | Scalar cycles | Vector cycles | Vector / scalar cycles |
|---:|---:|---:|---:|---:|---:|
| 1,024 | 7,182 | 5,659 | 1,292 | 14,462 | 11.19× |
| 2,048 | 14,350 | 11,291 | 2,488 | 28,939 | 11.63× |
| 4,096 | 28,686 | 22,555 | 4,955 | 58,837 | 11.87× |
| 8,192 | 57,358 | 45,083 | 10,589 | 115,658 | 10.92× |

Source: [results/axpy.csv](../../results/axpy.csv).

**Observation:** RVV retires fewer instructions but requires much more simulated CPU time in this configuration. No particular cache or pipeline cause has been established by these measurements alone.

**Note:** the earlier thesis diary reported **10,689** scalar cycles at N=8,192; the new run gave **10,589** (100-cycle difference). Both results are preserved in the CSV.

## Reproduction status

Executed using local VM binaries `~/TFG-GEM5/bin/axpy_scalar` and `~/TFG-GEM5/bin/axpy_vector`, with output under `~/GEM5/m5out/axpy-{scalar,vector}-{1k,2k,4k,8k}` (the N=1,024 recheck used names ending in `-recheck-1k`). The **exact compiled binaries, full run configurations, source dependencies and simulator patch remain to be archived**.

To reproduce from source, preserve the cross-compiler version, GEM5 commit, `main.c` ROI instrumentation, required RiVEC headers and `libm5.a` linking. Cache-miss analysis and comparison with other N values are future work.
