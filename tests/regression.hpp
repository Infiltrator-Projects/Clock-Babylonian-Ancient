// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, false, nullptr, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, false, nullptr, 123456789},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 08 · UŠ 05", 18},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 08\nUŠ 05", 15},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 02 · UŠ 05", 18},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 02 · UŠ 05", 18},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 02 · UŠ 05", 18},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 02\nUŠ 05", 15},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 02\nUŠ 05", 15},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 02\nUŠ 05", 15},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 02 · UŠ 05", 18},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 02 · UŠ 05", 18},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 02 · UŠ 05", 18},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 02\nUŠ 05", 15},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 02\nUŠ 05", 15},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 02\nUŠ 05", 15},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 02 · UŠ 18", 18},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 02 · UŠ 18", 18},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "bēru 02 · UŠ 18", 18},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 02\nUŠ 18", 15},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 02\nUŠ 18", 15},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "bēru 02\nUŠ 18", 15},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 02 · UŠ 18", 18},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 02 · UŠ 18", 18},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "bēru 02 · UŠ 18", 18},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 02\nUŠ 18", 15},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 02\nUŠ 18", 15},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "bēru 02\nUŠ 18", 15},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "bēru 03 · UŠ 09", 18},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "bēru 03\nUŠ 09", 15},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "bēru 03 · UŠ 09", 18},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "bēru 03\nUŠ 09", 15},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "bēru 08 · UŠ 22", 18},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "bēru 08\nUŠ 22", 15},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "bēru 08 · UŠ 22", 18},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "bēru 08\nUŠ 22", 15},
        {{-1404601749546339LL, 19800, 90, 180, false, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "bēru 12 · UŠ 17", 18},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "bēru 12\nUŠ 17", 15},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "bēru 12 · UŠ 17", 18},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "bēru 12\nUŠ 17", 15},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "bēru 08 · UŠ 12", 18},
        {{13348279834277LL, 50400, 65, 20, false, true}, nullptr, 512, true, "bēru 08\nUŠ 12", 15},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "bēru 08 · UŠ 12", 18},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "bēru 08\nUŠ 12", 15},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{806048594475515LL, 50400, -90, -180, false, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "bēru 10 · UŠ 10", 18},
        {{938781296789123LL, INT32_MAX, 0, 0, false, true}, nullptr, 512, true, "bēru 10\nUŠ 10", 15},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "bēru 10 · UŠ 10", 18},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "bēru 10\nUŠ 10", 15},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "bēru 10 · UŠ 05", 18},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "bēru 10\nUŠ 05", 15},
        {{967811696789123LL, 0, -65, -20, true, false}, nullptr, 512, true, "bēru 10 · UŠ 05", 18},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "bēru 10\nUŠ 05", 15},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "bēru 02 · UŠ 15", 18},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "bēru 02\nUŠ 15", 15},
        {{999002096789123LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "bēru 02 · UŠ 15", 18},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "bēru 02\nUŠ 15", 15},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "bēru 01 · UŠ 19", 18},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "bēru 01\nUŠ 19", 15},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, false}, nullptr, 512, true, "bēru 01 · UŠ 19", 18},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "bēru 01\nUŠ 19", 15},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "bēru 03 · UŠ 03", 18},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "bēru 03\nUŠ 03", 15},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "bēru 03 · UŠ 03", 18},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, true}, nullptr, 512, true, "bēru 03\nUŠ 03", 15},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "bēru 11 · UŠ 12", 18},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "bēru 11\nUŠ 12", 15},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "bēru 11 · UŠ 12", 18},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, true}, nullptr, 512, true, "bēru 11\nUŠ 12", 15},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{1833021296789123LL, 0, -90, -180, true, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "bēru 02 · UŠ 18", 18},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "bēru 02\nUŠ 18", 15},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "bēru 02 · UŠ 18", 18},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "bēru 02\nUŠ 18", 15},
        {{2532083696789123LL, 50400, -65, -20, false, false}, nullptr, 512, true, "bēru 09 · UŠ 20", 18},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "bēru 09\nUŠ 20", 15},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "bēru 09 · UŠ 20", 18},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "bēru 09\nUŠ 20", 15},
        {{2671611918726149LL, 3600, 35, 135, false, false}, nullptr, 512, true, "bēru 01 · UŠ 13", 18},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "bēru 01\nUŠ 13", 15},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "bēru 01 · UŠ 13", 18},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "bēru 01\nUŠ 13", 15},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "bēru 07 · UŠ 25", 18},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "bēru 07\nUŠ 25", 15},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "bēru 07 · UŠ 25", 18},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "bēru 07\nUŠ 25", 15},
        {{4074714011293492LL, 0, 90, 180, false, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "N/A BAB-A", 9},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "N/A\nBAB-A", 9},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "bēru 02 · UŠ 14", 18},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, true}, nullptr, 512, true, "bēru 02\nUŠ 14", 15},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "bēru 02 · UŠ 14", 18},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "bēru 02\nUŠ 14", 15},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, false, 123456789},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, false, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, false, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, false, 123456789},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 182354},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 182354},
        {{0, 39600, -36.4, 145.4, false, false}, true, 182354},
        {{0, 39600, -36.4, 145.4, true, false}, true, 182354},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 193352},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 193352},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 13453},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 13453},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        if(latitude) reject(p,{0,0,x,0,false,false});
        if(longitude) reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    // Two deterministic sweeps include the Gregorian century exceptions,
    // extreme offsets, both poles and fractionally displaced observations.
    for (int run=0;run<=(extended?1:0);++run) {
        uint64_t state=20261230;
        const int zone[]={0,19800,39600,-43200,50400,INT32_MIN,INT32_MAX,1234};
        for(int i=0;i<(run?146097:1827);++i) {
            state=state*6364136223846793005ULL+1442695040888963407ULL;
            Time u=(Time(i)+(run?-62091:18628))*day+Time(state%day);
            double y=i%13 ? (int(state%17801)-8900)*0.01 : 90.;
            double z=i%17 ? (int((state>>20)%36001)-18000)*0.01 : -180.;
            for(bool fine:{false,true}) transition(p,{u,zone[i%8],y,z,fine,false});
        }
    }
    for (Time j:{-25567,-1,0,10957,11016,19723,20089,47482})
        for(int d:{-60000001,-1000000,-1001,-1000,-1,0,1,1000,999999,60000000})
            for(bool fine:{false,true}) transition(p,{j*day+d,39600,-36.4,145.35,fine,false});
    Input before{1768562123021000LL,0,69.65,18.96,true,false};
    REQUIRE(show(p,before).starts_with("N/A"));
    REQUIRE(wait(p,before)==30000);
    auto after=before; after.time+=30000*1000;
    REQUIRE(!show(p,after).starts_with("N/A"));
    before.time=after.time-30000000;
    REQUIRE(wait(p,before)==30000);
    reject(p,{INT64_MIN,0,0,0,false,false});reject(p,{INT64_MAX,0,0,0,true,false});
    for(int j=1;j<=365;++j) for(bool fine:{false,true}) {
        I u=(20454+j)*day-1000;
        transition(p,{u,0,69.65,18.96,fine,false});
        transition(p,{u,0,-70,-60,fine,false});
    }

}
