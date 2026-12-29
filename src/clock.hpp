// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 1993-2026 Shannon Smith
#pragma once
#include "format.hpp"
#include "solar.hpp"

namespace dial {

inline constexpr Time first = INT64_MIN+3*day;
inline constexpr Time last = INT64_MAX-3*day;
inline constexpr Time unit = 240*second;
inline constexpr bool sunrise = false;
constexpr bool valid(Input x) noexcept
{
    return x.us>=first && x.us<=last && x.lat>=-90 && x.lat<=90
        && x.lon>=-180 && x.lon<=180;
}

struct Reading { Time elapsed, wait; bool fine; };

// Resolve each candidate relative to the caller's UTC midnight. No large
// absolute floating-point epoch enters a sunrise or sunset calculation.
[[gnu::noinline]] inline Reading read(Input x) noexcept
{
    const auto utc = sky::split(x.us);
    const sky::Horizon site{x.lat};
    const double noon = 720-4*x.lon;
    Time age = -1, upcoming = 3*day;
    bool oldest = false;
    for (int i=1; i>=-2; --i) {
        // A crossing is within 12 hours of mean noon plus the equation
        // of time (<21 minutes). Day +2 cannot enter the longest deadline.
        const Time start = i*day-utc.phase;
        if (start + static_cast<Time>((noon-(sunrise?741:21))*60*second) > unit)
            continue;
        const auto model = sky::sun(utc.days+i,.5);
        const double cosh = site.cosine(model.declination);
        if (cosh < -1 || cosh > 1) continue;
        const auto half = (720/sky::pi)*sky::hour_angle(cosh);
        const double raw = (noon-model.equation+(sunrise?-half:half))*60*second;
        const auto delta = start + static_cast<Time>(raw+(raw<0?-.5:.5));
        if (delta > 0) {
            if (delta < upcoming) upcoming = delta;
        } else if (age < 0 || -delta < age) {
            age = -delta;
            oldest = (i==-2);
        }
    }
    // A new event and the loss of the oldest source date can both
    // interrupt a visible unit. In polar conditions never sleep past the
    // first usable event, even when seconds are enabled.
    const Time step = unit;
    Time wait = age < 0 ? 60*second : step-age%step;
    if (upcoming<wait) wait=upcoming;
    if (oldest && day-utc.phase<wait) wait=day-utc.phase;
    return {age,wait,x.fine};
}
inline std::uint32_t next(Input x) noexcept
{
    const auto delay = milliseconds(read(x).wait);
    return x.us<=last-static_cast<Time>(delay)*1000 ? delay : 0;
}

inline void write(Text &out, Reading v, bool vertical, const char *) noexcept
{
    if (v.elapsed<0) { out.append("N/A"); out.suffix("BAB-A",vertical); return; }
    const auto age = static_cast<unsigned>(v.elapsed/second);
    out.append("bēru ");
    out.pair(age/7200+1);
    if (vertical) out.put('\n');
    else out.append(" · ");
    out.append("UŠ ");
    out.pair(age%7200/240);
}
} // namespace dial
