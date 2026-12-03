# SIMD issue-port experiment

[Español](README.es.md) | English

**Status:** Preliminary measurements; source/build verification pending.

## Recorded observations

Preliminary SAXPY result: 5 SIMD-related output ports → 4,707 cycles; 1 output port → 5,101 cycles (+8.4%).

## Purpose / next steps

Verify the active scheduler and actual simulated configuration in each run's config.ini. Issue ports are not necessarily physical vector lanes.

## Reproduction checklist

- [ ] Recover and archive the exact benchmark sources (after license review).
- [ ] Record compiler flags, simulator revision, relevant patches and config.ini.
- [ ] Validate outputs and determine the correct ROI statistics block.
- [ ] Re-run the experiment and compare measurements.
