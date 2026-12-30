> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# Traditional Indian Ghati Clock comparison

The original was the [published portable 1.0.12 package](https://github.com/Infiltrator-Projects/Clock-Indian-Ghati/releases/tag/v1.0.12). The comparison used the stripped module from a local portable 1.0.13 package. The original archive matched its GitHub release digest.

## Timings

| Operation | C 1.0.12 (ns) | C++20 1.0.13 (ns) | Speedup |
|---|---:|---:|---:|
| format-ghati | 2206.80 | 499.85 | 4.41× |
| timer-ghati | 25201.37 | 230.47 | 109.35× |

The [benchmark](../tests/benchmark.cpp) uses the same consumer interface for both modules, compares each output and timer before measuring, then alternates the order over nine 18,000-call batches. Entries are the median batch averages. The timing window begins at Unix microsecond 1718400123123456 with increments of 17,000,003 microseconds and coordinates 36.4° S, 145.4° E. It avoids deliberately changed behaviour. The separate correctness checks cover that behaviour.

Local x86-64 virtual host, Intel Xeon Platinum 8573C, GCC 14.2.0 for the candidate and harness. Wall-clock times vary with hardware and host load. These measurements cover callback cost. They do not predict desktop CPU or battery savings. The release runner can use a different compiler. [Raw ranges and hashes](../VALIDATION-RESULTS.json).

## Installed bytes

| Component | Original | Candidate |
|---|---:|---:|
| Clock module | 14,472 | 13,504 |
| Illustrated PDF | 4,972 | 9,045 |
| Total | 19,444 | 22,549 |

The portable module shrank by 968 bytes. The embedded illustration and font increase the total by 3,105 bytes. The old module imported libc and libm. The new one has no imported symbols or shared-library requirements.

## Behaviour

The 2024–26 independent sweep compared 79,272 displayed readings at 11 coordinate pairs and found no discrepancies in either implementation. Across 39,636 selected timer probes, the old provider was late in all 24 targeted polar returns about 30 seconds before sunrise. The replacement had zero such errors. The former upper-limit failures also cleared. The extended regression suite checks six lead times per polar return and instants immediately adjacent to the first pala and first whole ghaṭī.

## Reproduce

Extract the original Debian package with `dpkg-deb -x`. From the candidate source root, run `make benchmark BASELINE="/absolute/path/to/Traditional Indian Ghati Clock.so"`. The build target tests the new module before packaging. The timed calls use the same code after stripping. For direct packaged comparisons, run `build/benchmark` with the two extracted absolute module paths as arguments.
