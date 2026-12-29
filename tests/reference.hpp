// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Independent oracle. Gregorian conversions and trigonometry use the
// host's standard library in the test executable only.
#include <cmath>
#include <ctime>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numbers>
#include <string>
#include <optional>

namespace ref {
using Time = std::int64_t;
inline constexpr Time day = 86'400'000'000;
inline constexpr Time second = 1'000'000;
inline constexpr Time epoch = 1704067200000000LL; // 1 January 2024
inline constexpr double pi = std::numbers::pi;

struct Solar {
    std::tm date{};
    double gamma;
    double minutes;
    double utc;
    explicit Solar(Time t)
    {
        const std::time_t s = t/second - (t%second < 0);
        if (!gmtime_r(&s,&date)) std::abort();
        const int y = date.tm_year+1900;
        const int days = 365 + (y%4==0 && (y%100!=0 || y%400==0));
        const auto f = (t%second + second)%second;
        utc = date.tm_hour*3600 + date.tm_min*60 + date.tm_sec + f/1e6;
        gamma = 2*pi*(date.tm_yday + (utc-43200)/86400) / days;
        minutes = 229.18*(0.000075+0.001868*std::cos(gamma)-0.032077*std::sin(gamma)
                         -0.014615*std::cos(2*gamma)-0.040849*std::sin(2*gamma));
    }
};
inline constexpr auto id = "indian-ghati";
inline constexpr auto name = "Traditional Indian Ghati Clock";
inline constexpr bool location = true;
inline constexpr Time first = INT64_MIN + day*3, last = INT64_MAX-day*3;
inline constexpr Time step = 24*second;

// Return the event relative to the nominated UTC date, avoiding
// absolute timestamp addition outside the supported range.
inline std::optional<Time> rise(Time midnight, double latitude, double longitude)
{
    const Solar s(midnight+day/2);
    const double g = s.gamma;
    const double dec = 0.006918-0.399912*std::cos(g)+0.070257*std::sin(g)
        -0.006758*std::cos(2*g)+0.000907*std::sin(2*g)
        -0.002697*std::cos(3*g)+0.00148*std::sin(3*g);
    const double a = latitude*(pi/180);
    const double divisor = std::cos(a)*std::cos(dec);
    if (std::abs(divisor)<1e-12) return {};
    const double cosine = std::sin(-0.833*pi/180)/divisor-std::tan(a)*std::tan(dec);
    if (std::abs(cosine)>1) return {};
    return std::llround((43200-240*longitude-60*s.minutes-43200*std::acos(cosine)/pi)*1e6);
}

struct Value {
    Time age = -1, change = 60*second;
    Value(Time t, double lat, double lon)
    {
        const Time part = (t%day+day)%day;
        bool oldest=false;
        for (int i=-2; i<=2; ++i) {
            const Time offset = day*i-part;
            const auto r = rise(t+offset,lat,lon);
            if (!r) continue;
            const auto delta = offset+*r;
            if (delta>0) change=std::min(change,delta);
            else {
                age=-delta;
                oldest=(i==-2);
            }
        }
        if (oldest) change=std::min(change,day-part);
        if (age>=0) change=std::min(change,step-age%step);
    }

    std::string display(bool, bool vertical) const
    {
        if (age<0) return vertical?"N/A\nGH":"N/A GH";
        const auto whole = age/second;
        return std::to_string(whole/1440) + (vertical?" ghaṭī\n":" ghaṭī · ")
             + std::to_string(whole/24%60) + " pala";
    }
};
} // namespace ref
