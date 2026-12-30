# Ancient Babylonian Beru US Clock · model

[Reference manual, reconstruction and verification (PDF)](GUIDE.pdf)

Mesopotamian astronomical texts employ the bēru, often rendered double hour, and the UŠ, a time degree. The ideal day has twelve bēru or 360 UŠ. This dial chooses a sunset origin and numbers the current bēru from one. The projection is a specific modern interpretation of these units.

Use the fixed-event calculation for sunset. Apply the noon model to each UTC candidate date, select the latest usable event ≤U and subtract it from U. The base bēru is fixed. Never rescale the elapsed time by the length of the actual day. Never take elapsed hours modulo 24. An inverse reading needs the particular event date and location as well as the printed units.
