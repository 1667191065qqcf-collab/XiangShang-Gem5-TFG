# Cache misses and input-size scaling (planned)

[Español](README.es.md) | English

**Status:** Preliminary measurements; source/build verification pending.

## Recorded observations

No results yet. Suggested N sweep: 256, 512, 1,024, 2,048, 4,096, 8,192, 16,384 (subject to resource constraints).

## Purpose / next steps

Measure cycles, instructions, cache-miss counters and memory stalls in a strictly comparable ROI, recording cache configuration and benchmark version.

## Reproduction checklist

- [ ] Recover and archive the exact benchmark sources (after license review).
- [ ] Record compiler flags, simulator revision, relevant patches and config.ini.
- [ ] Validate outputs and determine the correct ROI statistics block.
- [ ] Re-run the experiment and compare measurements.
