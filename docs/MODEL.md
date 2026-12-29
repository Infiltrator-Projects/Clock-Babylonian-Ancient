# Reading the Ancient Babylonian Beru US Clock

A beru is two ordinary hours and contains thirty ush. One ush is four ordinary minutes. The nominal 24-hour day contains twelve beru. The clock numbers the current beru from one and the ush within it from zero.

At computed sunset the reading is beru 01, ush 00. One hour later it is beru 01, ush 15. After two hours it is beru 02, ush 00.

## Calculation

Calculate sunsets using the annual equation of time, declination, coordinates and a 0.833-degree horizon correction. Divide elapsed seconds since sunset into two-hour units and four-minute subdivisions. The timer checks the next subdivision, sunset and expiry of the oldest eligible event.

## Limits

The elapsed units are fixed. Real successive sunsets are not exactly 24 hours apart, so the display is not artificially clamped to twelve beru. Invalid coordinates fail. A missing solar origin produces N/A rather than invented time. The seconds toggle does not add finer subdivisions. Solar events are approximate. The solar model assumes an idealised sea-level horizon and standard depression. Local terrain and weather are not modelled.

## Background

Beru and ush are attested Mesopotamian astronomical time/distance units. The implemented sunset-origin reconstruction is a specified modern model, not a reconstruction of every Babylonian epoch, locality or instrument.

The model is implemented in [clock.hpp](../src/clock.hpp) and checked separately in [reference.hpp](../tests/reference.hpp).
