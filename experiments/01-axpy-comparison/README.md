# AXPY: scalar vs RVV

[Español](README.es.md) | English

**Status:** Preliminary measurements; source/build verification pending.

## Recorded observations

N=8192: scalar 10,689 cycles, original vector 115,658 cycles. Preliminary optimized vector: 41,259 cycles; exact source and build not yet recovered.

## Purpose / next steps

Study why vector AXPY runs much slower despite retiring fewer instructions. Compare pipeline stalls, repeated VL configuration, cache behaviour, and varying N.

## Reproduction checklist

- [ ] Recover and archive the exact benchmark sources (after license review).
- [ ] Record compiler flags, simulator revision, relevant patches and config.ini.
- [ ] Validate outputs and determine the correct ROI statistics block.
- [ ] Re-run the experiment and compare measurements.
