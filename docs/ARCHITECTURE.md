# Provider design

A single scan finds elapsed time and the next relevant event. Whole-microsecond arithmetic determines the pala boundary, sunrise reset and expiry of the oldest usable date. The compact declination and hour-angle calculations stay private to this provider.

| Source | Responsibility |
|---|---|
| [provider.cpp](../src/provider.cpp) | Validate requests, expose the metadata and v1 C callbacks |
| [solar.hpp](../src/solar.hpp) | Signed UTC day decomposition, Gregorian cycle, trigonometry and solar correction |
| [clock.hpp](../src/clock.hpp) | Apply the clock model and calculate the next wake |
| [format.hpp](../src/format.hpp) | Calculate exact capacity and write the requested layout |
| [reference.hpp](../tests/reference.hpp) | Test-only host calendar and libm reference |

Each request carries its complete state. There is no heap, process-global mutable state, I/O or background worker in the provider. The dynamic symbol table is limited to the two names in [exports.map](../exports.map). The pinned Common archive is a build input. Stripping and packaging repeat the checks for undefined symbols, shared libraries and constructors.
