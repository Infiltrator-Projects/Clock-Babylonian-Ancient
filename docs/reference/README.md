# Ancient Babylonian Beru US Clock · reference edition

[Overview](../../README.md) · [Reconstruction and conformance](REBUILD.md) · [Coverage register](COVERAGE.md)

## Origins and interpretation

Mesopotamian astronomical texts employ the bēru, often rendered double hour, and the UŠ, a time degree. The ideal day has twelve bēru or 360 UŠ. This dial chooses a sunset origin and numbers the current bēru from one. The projection is a specific modern interpretation of these units.

## Construction and inverse conversion

Use the fixed-event calculation for sunset. Apply the noon model to each UTC candidate date, select the latest usable event ≤U and subtract it from U. The base bēru is fixed. Never rescale the elapsed time by the length of the actual day. Never take elapsed hours modulo 24. An inverse reading needs the particular event date and location as well as the printed units.

## Worked example

A sunset at 18:00 gives bēru 01 · UŠ 00. At 19:56 the elapsed 6960 seconds give 29 UŠ. At 20:00 one complete double hour has elapsed and the dial enters bēru 02 · UŠ 00.

## Scope and uncertainty

The earliest and latest three days of the signed timestamp range are excluded to leave room for the search. A previous crossing can stay usable for part of the polar transition. Once the event leaves the five-date window the unavailable result is N/A BAB-A. Runtime civil offset has no role.

## Display conventions

Divide elapsed microseconds by 240000000, dropping fractions. Divide this count by 30. Add one to the quotient for the ordinal bēru. The remainder is completed UŠ, 00–29. Print bēru and UŠ each followed by a space and a two-digit value. Join with a spaced middle dot or newline. The precision switch has no effect.

## Time coordinate and quantisation

Use signed 64-bit POSIX microseconds U from UTC 1 January 1970 and a signed 32-bit civil offset Z in seconds east. D=86400000000 microseconds. Never add Z to an unbounded epoch before reducing the instant. Use floor division and positive remainder. For instance, −1 μs belongs to the last instant of the preceding nominal day. Calendar dates for the solar equations use J=2440588+floor(U/D).

```text
utc_phase   ← U mod D
local_phase ← (utc_phase + 1000000 Z) mod D
mod(a,b)    ← a − b floor(a/b)
```

The remainder lies in [0,D). A local clock uses local_phase for P. An absolute, meridian or astronomical clock uses its specified reference. Computer arithmetic that truncates signed division towards zero must add D when the machine remainder is negative. Avoid negating the smallest signed integer. Time zones and future civil-rule changes belong to the caller.

### Equal subdivisions and the inverse problem

For a uniform N-step day, the completed index i=floor(PN/D) has precise microsecond boundaries. The first represented instant in bucket i is ceil(iD/N). The first instant of the next bucket is ceil((i+1)D/N). Bucket N wraps to the following day. Use integer quotients and a remainder test for ceilings. An inverse timestamp requires the day number as well as the reading. If a phase shift was applied, remove it before choosing the UTC day. For a clock with equal units of u microseconds, the wait is u−(P mod u). Being exactly on the boundary means a full unit remains.

### Scheduling on the millisecond grid

A delay of n milliseconds means evaluate again at U+1000n. For a known positive wait w return ceil(w/1000), with minimum one. A display transition 1 μs away and one 1000 μs away both request 1 ms. At 1001 μs request 2 ms. Check representability before adding a proposed delay. The timer reports a duration, never an absolute timestamp.

For changing solar coordinates recompute the face at each trial. Start with a nearby bracket and keep the earliest candidate, including a change of availability, source-date expiry or crossing of midnight. Within one monotone interval bisect the positive integer grid until the endpoints differ by one millisecond. If a discontinuity can split the interval, split first and test each piece in order. The mathematical fallback is a forward millisecond scan. A retry while unavailable may leave the face unchanged. Trigger a fresh evaluation after a changed user setting or location.

## Solar coordinates

Work on the UTC date, with longitude λ positive east. Number 1 January as n=0. Let L be 365 or 366 from the Gregorian leap predicate and f the UTC fraction since midnight. Define g=2π(n+f−0.5)/L. For short notation Ck=cos(kg), Sk=sin(kg). Use the following compact NOAA harmonics.

```text
E = 229.18 (0.000075 + 0.001868 C1 − 0.032077 S1
             − 0.014615 C2 − 0.040849 S2)                 minutes
δ = 0.006918 − 0.399912 C1 + 0.070257 S1
             − 0.006758 C2 + 0.000907 S2
             − 0.002697 C3 + 0.001480 S3                    radians
A = 86400 f + 240 λ + 60 E                                seconds
```

The quotient floor(A/86400) is a possible day displacement. The positive remainder is the apparent phase. For an apparent clock, a positive E puts it ahead of the uniform meridian clock. Re-evaluate g across 1 January including any change of denominator. Calculate the date using integer days before forming f. The precision of a single floating-point count of all elapsed microseconds deteriorates far from 1970.

### Crossing and visibility

Let φ be geographic latitude in radians and a the selected altitude converted to radians. Compute c=(sin(a)−sin(φ)sin(δ))/(cos(φ)cos(δ)). A denominator of magnitude below 10⁻¹² gives no separable event. A value outside [−1,1] gives no crossing. Never force an out-of-range value to the nearest horizon. For a usable crossing set H=acos(c) in degrees. The usual altitude −0.833° is an idealised combined radius and refraction convention. Elevation, weather and local topography do not enter.

### Event search and expiry

For each of the UTC dates from two days before through two days after the current date, set f=0.5 and use altitude −0.833°. Compute the event in minutes from that UTC midnight as 720−4λ−E−4H for rising or 720−4λ−E+4H for setting. Multiply by 60000000 and round to nearest microsecond with ties away from zero. Allow results outside a civil day. Sort by the resulting instant, keeping each source date. Work with displacements relative to the current midnight to avoid a large absolute intermediate.

The most recent event at or before the input is the origin. The next boundary is the earliest of the next elapsed-unit step, a later event and the following UTC midnight if the selected event came from the oldest candidate date. With no origin, return the unavailable label and retry within 60000 ms, earlier if a new event intervenes. A retry can legitimately display the same unavailable text. Reject a wake outside the permitted timestamp range. This last rule matters near the signed time limit.

### Numerical construction without a maths library

Use radians for trigonometric arguments unless an angle is explicitly given in degrees. Let r=π/180, with π≈3.14159265358979323846. Keep at least binary64 precision, reduce angles before conversion to radians and disable automatic contraction when matching the published arithmetic. Retain extra precision for phase offsets. Round only at the stated boundaries.

For sine and cosine in degrees, subtract the nearest multiple of 90°. If the reduced radian angle is x, start with sin term x and cos term 1. For n=1…9 multiply the preceding terms respectively by −x²/((2n)(2n+1)) and −x²/((2n−1)(2n)). Sum each series. Restore the quadrant by repeatedly replacing (sin,cos) with (cos,−sin) for each quarter turn modulo four. Magnitude is at most π/4 before summing.

For atan2(y,x), divide the smaller absolute component by the larger. If that ratio t exceeds √2−1, substitute (t−1)/(t+1) and add π/4 to the arctangent afterwards. Evaluate the alternating odd series t−t³/3+t⁵/5… through degree 41. Undo a swapped axis with π/2 minus the angle and use the original signs for the quadrant. Reject a zero vector. For acos(c) use atan2(√((1−c)(1+c)),c). For nonnegative square roots scale by powers of four into [1,4), iterate u←(u+x/u)/2 from 2 until stable, then restore the corresponding powers of two. Return zero directly at zero.

The chosen approximations define reproducible software readings. Numerical agreement to an output unit does not establish equal accuracy against a measured sky. Compare the displayed unit exactly for the selected model. Track observed or tabulated errors separately, especially at a calendar midnight or a grazing horizon.

## Provider interface

The module is `Ancient Babylonian Beru US Clock.so`. Its stable identifier is `babylonian-ancient`. The precise C declarations are included in [the interface snapshot](../../interface/infiltratr/temporal_clock_resource.h) and the [resource metadata header](../../interface/infiltratr/temporal_resource.h), taken from Common commit `d86d4861c71677421f9e2ce2eb9899d02f3164ed`. Common supplies declarations. The published temporal provider ABI is version 1. Common’s filesystem version number is independent of this contract.

Export exactly `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_clock_provider_v1` with C linkage. Both functions take no arguments and return pointers to immutable, process-lifetime tables. Use the native structure sizes including padding and ABI number 1. The metadata kind is 2. Set ID, exact display name `Ancient Babylonian Beru US Clock` and the flags below. Use the same ID in the callback table. Apply the CLOCK_RESOURCE_1 symbol version.

The metadata flags in order are supports_seconds=false, requires_latitude=true and requires_longitude=true. A fine setting can mean an extra subdivision rather than an SI second. Pass finite coordinate placeholders even for unused fields. For required coordinates enforce −90…90 degrees latitude and −180…180 degrees longitude, inclusive. Refuse missing required coordinates. A valid location with no crossing follows the unavailable rule. An invalid input reports failure.

The clock table stores size, version, clock ID, format and next_tick. Format takes self, locale, U, Z, fine, vertical, latitude, longitude, destination, capacity and optional length. Next_tick takes self, U, Z, fine, latitude, longitude and the output address of an unsigned 32-bit millisecond delay. Layout does not affect the timer. Keep computations re-entrant.

### Buffer and failure contract

A successful text return writes UTF-8, one NUL terminator and, if requested, the byte count excluding that terminator. Compute the entire length before writing. For a label requiring n bytes, n bytes of storage must fail and n+1 must succeed. Leave all outputs, lengths and guard bytes untouched on failure. Use caller-owned storage and avoid exceptions across the C boundary. Reject missing mandatory output pointers and guard arithmetic before committing results.

## Evidence and reproducibility

A test-only calculation in [reference.hpp](../../tests/reference.hpp) produces the expected face. The input sequence runs through 146097 UTC dates beginning on 1 January 2000 at two requested precisions. Locations, offsets and phases vary. This covers one Gregorian repeat of the civil input calendar. Solar geometry, rotation and geography have separate uncertainty. The samples do not cover every instant in each day.

Separate timer cases exercise both layouts, dates before the epoch, microsecond offsets on each side of boundaries, extreme civil offsets and the 2038 signed-second boundary. For every returned wait the suite compares readings on an interior grid, on the preceding millisecond and at the proposed wake. A valid retry can leave an unavailable reading unchanged. The extended run also compares 80000 readings across eight threads.

## Sources and editions

The historical references record conventions and provide checks on interpretation. The exact epoch, boundaries, vocabulary and representation above define this software edition. A published observation, an extended calculation and a product display decision have distinct evidentiary value. External links supply provenance. The reconstruction procedure uses local files.

- [Babylonian astronomical time units](<https://www.topoi.org/wp-content/uploads/2017/01/eTopoi_Sp6_Gra%C3%9Fhoff-et-al.pdf#page=9>)
- [Babylonian astronomical time units · further reading](<https://sepoa.fr/wp/wp-content/uploads/2022/07/NABU-2022-2-def-indexe.pdf#page=60>)
- [NOAA Global Monitoring Laboratory · compact solar equations](<https://www.gml.noaa.gov/grad/solcalc/solareqns.PDF#page=1>)
