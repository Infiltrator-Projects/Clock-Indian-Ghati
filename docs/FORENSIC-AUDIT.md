> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Findings for 1.0.13

## Reproduced in 1.0.12

The earlier timer tried a reading 25 seconds ahead. If it still saw an unavailable state, it requested a 60-second retry. A sunrise in between could therefore pass unnoticed. At 69.65° N, 18.96° E on 16 January 2026 the first reading was at 10:30:23.944314 UTC. Starting exactly 30 seconds before that instant, the old delay was 60,000 ms and the new delay is 30,000 ms. The old 25-second probe could also fail near the last supported instant even with a reachable change 1 ms away.

## Resolution

A single scan finds elapsed time and the next relevant event. Whole-microsecond arithmetic determines the pala boundary, sunrise reset and expiry of the oldest usable date. The compact declination and hour-angle calculations stay private to this provider.

The 2024–26 independent sweep compared 79,272 displayed readings at 11 coordinate pairs and found no discrepancies in either implementation. Across 39,636 selected timer probes, the old provider was late in all 24 targeted polar returns about 30 seconds before sunrise. The replacement had zero such errors. The former upper-limit failures also cleared. The extended regression suite checks six lead times per polar return and instants immediately adjacent to the first pala and first whole ghaṭī.

## Limits

A modelled sea-level sunrise is not a measurement at a particular site. Grazing horizons are sensitive to input precision. Retain the five-date expiry and explicit unavailable state in future model changes.

[Previous audit](https://github.com/Infiltrator-Projects/Clock-Indian-Ghati/tree/dcb2b927fb751d51387dd8df1dcb071f569e889b/docs/FORENSIC-AUDIT.md) · [Test method](VALIDATION.md) · [Measurements](COMPARISON.md)
