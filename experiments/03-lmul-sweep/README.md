# SAXPY: LMUL sweep

[Español](README.es.md) | English

**Status:** Preliminary measurements; source/build verification pending.

## Recorded observations

N=8192; recorded cycles: LMUL=1 → 20,666; LMUL=2 → 10,437; LMUL=4 → 8,502; LMUL=8 → 4,707.

## Purpose / next steps

Keep VLEN=128 and SEW=32; changing LMUL changes VLMAX and loop iteration count. The ranking is benchmark-specific.

## Reproduction checklist

- [ ] Recover and archive the exact benchmark sources (after license review).
- [ ] Record compiler flags, simulator revision, relevant patches and config.ini.
- [ ] Validate outputs and determine the correct ROI statistics block.
- [ ] Re-run the experiment and compare measurements.
