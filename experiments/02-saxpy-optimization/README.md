# SAXPY: VL configuration hoisting

[Español](README.es.md) | English

**Status:** Preliminary measurements; source/build verification pending.

## Recorded observations

N=8192, VLEN=128, SEW=32, LMUL=8. Original: VectorConfig=256 and 9,324 cycles; optimized: VectorConfig=1 and 4,707 cycles (49.5% fewer cycles).

## Purpose / next steps

Move repeated vector-length configuration outside the main loop, reuse VL for full chunks, and configure the tail only when required. Recover both exact source versions before attributing the improvement entirely to one instruction.

## Reproduction checklist

- [ ] Recover and archive the exact benchmark sources (after license review).
- [ ] Record compiler flags, simulator revision, relevant patches and config.ini.
- [ ] Validate outputs and determine the correct ROI statistics block.
- [ ] Re-run the experiment and compare measurements.
