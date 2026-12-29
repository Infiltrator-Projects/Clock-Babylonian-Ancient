# How the clock works

The [entry points](../src/provider.cpp) expose immutable metadata and two callbacks. The provider validates input before calculating a reading. The [formatter](../src/format.hpp) measures the UTF-8 bytes before committing any output. A buffer needs the entire label plus its final zero byte. Failed calls preserve the previous buffer and length.

[Clock rules](../src/clock.hpp) select the next visible transition from the supplied instant. Timers are positive integral milliseconds. All evaluation state is private to the call. There is no heap, file access, global locale or background polling thread.

Calculate sunsets using the annual equation of time, declination, coordinates and a 0.833-degree horizon correction. Divide elapsed seconds since sunset into two-hour units and four-minute subdivisions. The timer checks the next subdivision, sunset and expiry of the oldest eligible event.

[The ABI check](../tools/check-elf.sh) fails the build on unexpected exports, imports, shared libraries or startup hooks. The final Debian payload is extracted and tested again.
