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
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "12 ghaṭī · 21 pala", 22},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "12 ghaṭī\n21 pala", 19},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "42 ghaṭī · 21 pala", 22},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "42 ghaṭī · 21 pala", 22},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "42 ghaṭī · 21 pala", 22},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "42 ghaṭī\n21 pala", 19},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "42 ghaṭī\n21 pala", 19},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "42 ghaṭī\n21 pala", 19},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "42 ghaṭī · 21 pala", 22},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "42 ghaṭī · 21 pala", 22},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "42 ghaṭī · 21 pala", 22},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "42 ghaṭī\n21 pala", 19},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "42 ghaṭī\n21 pala", 19},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "42 ghaṭī\n21 pala", 19},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "41 ghaṭī · 39 pala", 22},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "41 ghaṭī · 39 pala", 22},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "41 ghaṭī · 39 pala", 22},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "41 ghaṭī\n39 pala", 19},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "41 ghaṭī\n39 pala", 19},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "41 ghaṭī\n39 pala", 19},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "41 ghaṭī · 39 pala", 22},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "41 ghaṭī · 39 pala", 22},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "41 ghaṭī · 39 pala", 22},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "41 ghaṭī\n39 pala", 19},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "41 ghaṭī\n39 pala", 19},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "41 ghaṭī\n39 pala", 19},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "36 ghaṭī · 8 pala", 21},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "36 ghaṭī\n8 pala", 18},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "36 ghaṭī · 8 pala", 21},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "36 ghaṭī\n8 pala", 18},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "58 ghaṭī · 39 pala", 22},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "58 ghaṭī\n39 pala", 19},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "58 ghaṭī · 39 pala", 22},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "58 ghaṭī\n39 pala", 19},
        {{-1404601749546339LL, 19800, 90, 180, false, false}, nullptr, 512, true, "N/A GH", 6},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "N/A GH", 6},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "32 ghaṭī · 54 pala", 22},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "32 ghaṭī\n54 pala", 19},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "32 ghaṭī · 54 pala", 22},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "32 ghaṭī\n54 pala", 19},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "29 ghaṭī · 10 pala", 22},
        {{13348279834277LL, 50400, 65, 20, false, true}, nullptr, 512, true, "29 ghaṭī\n10 pala", 19},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "29 ghaṭī · 10 pala", 22},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "29 ghaṭī\n10 pala", 19},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "N/A GH", 6},
        {{806048594475515LL, 50400, -90, -180, false, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "N/A GH", 6},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "17 ghaṭī · 1 pala", 21},
        {{938781296789123LL, INT32_MAX, 0, 0, false, true}, nullptr, 512, true, "17 ghaṭī\n1 pala", 18},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "17 ghaṭī · 1 pala", 21},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "17 ghaṭī\n1 pala", 18},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "10 ghaṭī · 21 pala", 22},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "10 ghaṭī\n21 pala", 19},
        {{967811696789123LL, 0, -65, -20, true, false}, nullptr, 512, true, "10 ghaṭī · 21 pala", 22},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "10 ghaṭī\n21 pala", 19},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "40 ghaṭī · 14 pala", 22},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "40 ghaṭī\n14 pala", 19},
        {{999002096789123LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "40 ghaṭī · 14 pala", 22},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "40 ghaṭī\n14 pala", 19},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "25 ghaṭī · 4 pala", 21},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "25 ghaṭī\n4 pala", 18},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, false}, nullptr, 512, true, "25 ghaṭī · 4 pala", 21},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "25 ghaṭī\n4 pala", 18},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "N/A GH", 6},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, false}, nullptr, 512, true, "N/A GH", 6},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "40 ghaṭī · 11 pala", 22},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "40 ghaṭī\n11 pala", 19},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "40 ghaṭī · 11 pala", 22},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, true}, nullptr, 512, true, "40 ghaṭī\n11 pala", 19},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "16 ghaṭī · 34 pala", 22},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "16 ghaṭī\n34 pala", 19},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "16 ghaṭī · 34 pala", 22},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, true}, nullptr, 512, true, "16 ghaṭī\n34 pala", 19},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "N/A GH", 6},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "N/A GH", 6},
        {{1833021296789123LL, 0, -90, -180, true, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "38 ghaṭī · 17 pala", 22},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "38 ghaṭī\n17 pala", 19},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "38 ghaṭī · 17 pala", 22},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "38 ghaṭī\n17 pala", 19},
        {{2532083696789123LL, 50400, -65, -20, false, false}, nullptr, 512, true, "12 ghaṭī · 15 pala", 22},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "12 ghaṭī\n15 pala", 19},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "12 ghaṭī · 15 pala", 22},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "12 ghaṭī\n15 pala", 19},
        {{2671611918726149LL, 3600, 35, 135, false, false}, nullptr, 512, true, "34 ghaṭī · 48 pala", 22},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "34 ghaṭī\n48 pala", 19},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "34 ghaṭī · 48 pala", 22},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "34 ghaṭī\n48 pala", 19},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, false}, nullptr, 512, true, "1 ghaṭī · 10 pala", 21},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "1 ghaṭī\n10 pala", 18},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "1 ghaṭī · 10 pala", 21},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "1 ghaṭī\n10 pala", 18},
        {{4074714011293492LL, 0, 90, 180, false, false}, nullptr, 512, true, "N/A GH", 6},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "N/A GH", 6},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "N/A\nGH", 6},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "42 ghaṭī · 46 pala", 22},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, true}, nullptr, 512, true, "42 ghaṭī\n46 pala", 19},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "42 ghaṭī · 46 pala", 22},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "42 ghaṭī\n46 pala", 19},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, false, 123456789},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, false, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, false, 123456789},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, false, 123456789},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 11149},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 11149},
        {{0, 39600, -36.4, 145.4, false, false}, true, 11149},
        {{0, 39600, -36.4, 145.4, true, false}, true, 11149},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 11149},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 11149},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 13162},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 13162},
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
        reject(p,{0,0,x,0,false,false});
        reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    reject(p,{0,0,-90.01,0,false,false});
    constexpr Time begin=INT64_MIN+3*day, end=INT64_MAX-3*day;
    auto rise=[](Time j,double y,double z) -> Time {
        auto noon=sun(j,0.5L);
        auto c=cosine(y,-0.833L,noon.delta);
        if(std::abs(c)>1) return INT64_MAX;
        return std::llround((720-4.L*z-noon.equation-4*std::acos(c)/rad)*60*second);
    };
    auto sample=[&](I u,double y,double z){
        I prior=INT64_MAX,next=60000000;
        for(int k=-2;k<=2;++k) {
            I r=rise(floor_div(u,day)+k,y,z);
            if(r==INT64_MAX) continue;
            I d=k*day+r-mod(u,day);
            if(d<=0) prior=-d;
            else next=std::min(next,d);
        }
        if(prior!=INT64_MAX) {
            next=std::min(next,24*second-prior%(24*second));
            if(prior==mod(u,day)+2*day-rise(floor_div(u,day)-2,y,z)) next=std::min(next,day-mod(u,day));
        }
        for(bool fine:{false,true}) {
            Input x{u,39600,y,z,fine,false};
            expect(p,x);x.vertical=true;expect(p,x);
            auto wait_ms=(next+999)/1000;
            bool possible=u<=end-1000*wait_ms;
            uint32_t ms=443;
            REQUIRE(p->next_tick(p,u,39600,fine,y,z,&ms)==possible);
            REQUIRE(ms==(possible?wait_ms:443));
            if(possible && prior!=INT64_MAX) transition(p,{u,39600,y,z,fine,false});
        }
        return prior;
    };
    reject(p,{begin-1,0,0,0,false,false});reject(p,{end+1,0,0,0,false,false});
    for(Time t:std::array<Time,6>{begin,begin+1,-1,0,end-1,end}) sample(t,0,0);
    I age=sample(end,0,0);
    REQUIRE(age!=INT64_MAX);
    sample(end-age%(24*second)-1000,0,0);
    for(double lat:{-90.,-89.99999,89.99999,90.}) sample(epoch,lat,0);
    constexpr double places[][2]={{-36.4,145.4},{28.61,77.21},{0,0},{51.5,-0.1},
        {64.15,-21.94},{0,-180},{0,180},{69.65,18.96},{78.22,15.65},{-77.84,166.68},{70,0}};
    int returns=0;
    for(auto [y,z]:places) for(int d=0;d<1096;++d) {
        I midnight=epoch+d*day;
        I r=rise(midnight/day,y,z);
        if(r==INT64_MAX){ if(extended) sample(midnight,y,z); continue; }
        I t=midnight+r;
        if(reading({t-30*second,0,y,z,false,false}).starts_with("N/A")){
            ++returns;
            for(unsigned sec:{60,35,30,26,25,1})
                REQUIRE(wait(p,{t-sec*second,0,y,z,false,false})==sec*1000);
        }
        if(extended || d%19==0) {
            for(int s:{-30,0,23,24,1439,1440,3600,86390}) sample(t+s*second+1234,y,z);
            for(int s:{0,24,1440}) for(int delta:{-1,0,1}) sample(t+s*second+delta,y,z);
        }
    }
    REQUIRE(returns==24);

}
