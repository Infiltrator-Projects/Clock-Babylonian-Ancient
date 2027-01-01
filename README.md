# Ancient Babylonian Beru US Clock

Mesopotamian astronomical texts employ the bēru, often rendered double hour, and the UŠ, a time degree. The ideal day has twelve bēru or 360 UŠ. This dial chooses a sunset origin and numbers the current bēru from one. The projection is a specific modern interpretation of these units.

The InfiltratorOS clock resource `babylonian-ancient` implements the rules in the [Ancient Babylonian Beru US Clock manual](docs/GUIDE.pdf). The PDF includes the historical convention, calculations, numerical limits, worked examples, vocabulary, public interface, reconstruction procedure and tests.

- [History, cultural use and regional variants](docs/HISTORY.md) · also in the [manual](docs/GUIDE.pdf#page=14) from page 14
- [Source history](SOURCE.md)

## Build and verify

Use a native GNU/Linux C++20 toolchain with Make, Bash and binutils. The public declarations are included. No Common source checkout or third-party development library is required for a normal build or test.

```sh
make -j2
make check
make audit-authorities
make sanitise
```

The portable resource is `build/Ancient Babylonian Beru US Clock.so`. Use `make deb` in a clean Git checkout for the portable Debian package or `make native-deb` for profile-guided compilation. The existing release workflow retains its source and Common revision identities.

## Model boundary

The earliest and latest three days of the signed timestamp range are excluded to leave room for the search. A previous crossing can stay usable for part of the polar transition. Once the event leaves the five-date window the unavailable result is N/A BAB-A. Runtime civil offset has no role.

## Installed files

The portable and native packages install `/System/Libraries/Clocks/Ancient Babylonian Beru US.so` and `/System/Resources/Manuals/Clocks/Ancient Babylonian Beru US.pdf`. The package identifier remains `clock-babylonian-ancient`.
