// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Test-only model. Deliberately does not include any provider header.
#include <bitset>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <numbers>
#include <string>

namespace reference {
using namespace std::chrono;
using Time = std::int64_t;
constexpr Time S=1'000'000, D=86'400*S;
struct Case { Time t; int z; bool fine; double lat,lon; };
inline Time wrap(Time x,Time d) { return (x%d+d)%d; }
inline std::string digits(Time x,int width=2)
{
    const auto s=std::to_string(x);
    return std::string(s.size()<static_cast<unsigned>(width) ? width-s.size() : 0,'0')+s;
}
inline std::string hms(Time t,bool fine)
{
    return digits(t/3600)+":"+digits(t/60%60)+(fine?":"+digits(t%60):"");
}

constexpr long double pi = std::numbers::pi_v<long double>;
struct Sky { long double minutes,declination; };

// Calendar decomposition by chrono and long-double system trigonometry
// are independent of the freestanding provider's arithmetic.
inline Sky sky(Time t)
{
    const sys_time<microseconds> epoch{microseconds{t}};
    const auto date = floor<days>(epoch);
    const auto y = year_month_day{date}.year();
    const long double ordinal = (date-sys_days{y/January/1}).count();
    const long double g=2*pi*(ordinal+((epoch-date).count()/static_cast<long double>(D)-.5L))
                         /(y.is_leap()?366:365);
    return {229.18L*(.000075L+.001868L*std::cos(g)-.032077L*std::sin(g)
                   -.014615L*std::cos(2*g)-.040849L*std::sin(2*g)),
            .006918L-.399912L*std::cos(g)+.070257L*std::sin(g)
           -.006758L*std::cos(2*g)+.000907L*std::sin(2*g)
           -.002697L*std::cos(3*g)+.001480L*std::sin(3*g)};
}

inline long double angle(Sky s,double lat)
{
    const auto a = lat*pi/180;
    const auto denom = std::cos(a)*std::cos(s.declination);
    const auto elevation = std::sin(-(.833L)*pi/180);
    const auto num = elevation-std::sin(a)*std::sin(s.declination);
    return std::abs(denom)<1e-12L ? (num<0?-2:2) : num/denom;
}
inline std::string expected_label(Case x)
{
    const auto start=x.t-wrap(x.t,D);
    Time previous=INT64_MIN;
    for (Time i=-2;i<=2;++i) {
        const auto d=start+i*D;
        const auto sun=sky(d+D/2);
        const auto c=angle(sun,x.lat);
        if (std::abs(c)>1) continue;
        const auto seconds_from_noon=43200*std::acos(c)/pi;
        const auto event=d+std::llround((43200-240*x.lon-60*sun.minutes
            +seconds_from_noon)*S);
        if (event<=x.t && event>previous) previous=event;
    }
    if (previous==INT64_MIN) return "N/A BAB-A";
    const auto n=(x.t-previous)/S;
    return "bēru "+digits(n/7200+1)+" · UŠ "+digits(n%7200/240);
}
} // namespace reference
