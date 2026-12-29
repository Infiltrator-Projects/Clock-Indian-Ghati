# Traditional Indian Ghati Clock

Measure time since the latest calculated sunrise at the supplied coordinates. Each ghaṭī contains 60 pala. One pala lasts 24 ordinary seconds.

An hour after sunrise, the display reads **2 ghaṭī · 30 pala**. The next sunrise resets both fields. The count may pass 59 ghaṭī. With no usable sunrise in the five-date window, the clock displays `N/A GH`. Invalid coordinates are rejected. Seconds and civil time-zone settings do not affect the reading.

[Illustrated guide](docs/GUIDE.pdf) · [How it works](docs/MODEL.md) · [Comparison with 1.0.12](docs/COMPARISON.md) · [Releases](https://github.com/Infiltrator-Projects/Clock-Indian-Ghati/releases)

## Compatibility

| Item | Value |
|---|---|
| Stable ID | `indian-ghati` |
| Interface | Infiltratr temporal clock provider v1, two C entry points |
| Installed module | `/System/Resources/Clocks/Traditional Indian Ghati Clock.so` |
| Installed manual | `/System/Resources/Documentation/Clock-Indian-Ghati.pdf` |
| Runtime dependencies | None |
| Language | C++20 |

## Build and test

Use Linux with Git, GCC and G++, Make, binutils, Bash and Debian packaging tools. Initialise the pinned Common submodule for the ABI, build utilities and independent consumer tests.

```sh
git submodule update --init -- common
make -j4
make check
make audit-authorities
make sanitise
```

The default output is `build/Traditional Indian Ghati Clock.so`. The original 164 fixtures remain unchanged. The [extended tests](docs/VALIDATION.md) compare the installed interface with a separate calculation. A reference comparison checks the documented model, with the [historical and numerical limits](docs/FORENSIC-AUDIT.md) shown separately.

## Packages

`make release` creates a portable amd64 Debian package and an exact-source native installer in an empty `dist/`. The installer builds for the local CPU, trains a two-pass profile and installs through the package manager. To build into a folder without installing, use the following command with the matching installer.

```sh
bash clock-indian-ghati-1.0.13-native-installer.run --profile aggressive --build-only --output ./packages
```

The native version has a `+native1` suffix. Both packages own only the two files listed above and support transfer from `infiltrator-calendar-resources`. [Packaging and ownership tests](docs/PACKAGING.md) cover the system worker, upgrade and removal.

The pinned Common renderer creates the manual from [GUIDE.json](docs/GUIDE.json). The [vector illustration](docs/ILLUSTRATION.svg) shows elapsed minutes and the corresponding ghaṭī and pala from sunrise. Both packages verify the reviewed PDF byte for byte.

[Documentation index](docs/README.md) · [Source and provenance](SOURCE.md) · [GPL-3.0-or-later](LICENSE)
