# Validation for 1.0.13

The original 84 baseline and 80 accuracy cases are unchanged. Run `make check` for these fixtures, direct callbacks, consumer loading, small buffers, invalid arguments, eight concurrent callers and a focused model comparison. `make audit-authorities` adds the full independent calculation. `make sanitise` exercises a separate AddressSanitizer and UndefinedBehaviorSanitizer build.

The 2024–26 independent sweep compared 79,272 displayed readings at 11 coordinate pairs and found no discrepancies in either implementation. Across 39,636 selected timer probes, the old provider was late in all 24 targeted polar returns about 30 seconds before sunrise. The replacement had zero such errors. The former upper-limit failures also cleared. The extended regression suite checks six lead times per polar return and instants immediately adjacent to the first pala and first whole ghaṭī.

| Extended check | Count |
|---|---:|
| Label checks | 682,444 |
| Timer checks | 341,222 |
| Short buffer checks | 392 |
| Polar return checks | 144 |
| Sunrises | 9,909 |
| Returns | 24 |

Counts describe a single full run. Contract checks use the module through its C entry points and the consumer API. The independent implementation uses host UTC conversion and library trigonometry. It shares no provider implementation headers.

The branch workflow builds both package profiles, runs the exact network installer in build-only mode, checks installed files and exercises package ownership changes in an isolated root. Published release qualification requires a separate successful run on main.

[Machine-readable measurements](../VALIDATION-RESULTS.json) · [Baseline comparison](COMPARISON.md)
