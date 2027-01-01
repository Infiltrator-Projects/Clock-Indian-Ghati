# Traditional Indian Ghati Clock

Ghaṭī, also called ghaṭikā, belongs to a family of Indian time measures associated with water clocks. Sixty ghaṭī divide a nominal day. A pala is one sixtieth of a ghaṭī. The origin here is the most recent local sunrise. The arithmetic measures elapsed uniform time.

The InfiltratorOS clock resource `indian-ghati` implements the rules in the [Traditional Indian Ghati Clock manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=13) from page 13
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Traditional Indian Ghati Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

The earliest and latest three days of the signed timestamp range are excluded to leave room for the search. A previous crossing can stay usable for part of the polar transition. Once the event leaves the five-date window the unavailable result is N/A GH. Runtime civil offset has no role.

## Installed files

The portable and native packages install `/System/Libraries/Clocks/Traditional Indian Ghati.so` and `/System/Resources/Manuals/Clocks/Traditional Indian Ghati.pdf`. The package identifier remains `clock-indian-ghati`.
