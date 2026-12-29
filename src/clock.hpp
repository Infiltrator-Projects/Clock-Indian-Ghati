// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "solar.hpp"

namespace ghati {
using sky::Time;
inline constexpr Time pala = 24 * sky::second;
inline constexpr Time retry = 60 * sky::second;
inline constexpr Time first = INT64_MIN + 3 * sky::day;
inline constexpr Time last = INT64_MAX - 3 * sky::day;

[[nodiscard]] constexpr bool valid(Time t, double lat, double lon) noexcept
{
    return t >= first && t <= last && lat >= -90 && lat <= 90
        && lon >= -180 && lon <= 180;
}

struct Reading {
    Time age = -1;
    Time next = retry;
    [[nodiscard]] constexpr bool available() const noexcept { return age >= 0; }
};

// Scan the original five-date window, latest date first. A daily sunrise
// lies between mean noon minus 12 hours and mean noon, with an equation
// of time correction below 21 minutes. This bounds the dates worth probing.
// Two valid events are ordered even at the limits of the polar seasons.
[[nodiscard]] inline Reading read(Time t, double lat, double lon) noexcept
{
    const auto utc = sky::split(t);
    const sky::Horizon horizon(lat,lon);
    Reading result;
    // At longitude +180 even day +2 cannot enter the next minute.
    for (int i = 1; i >= -2; --i) {
        const Time midnight = i*sky::day - utc.phase;
        if (midnight + static_cast<Time>((horizon.noon - 741)*60'000'000) > retry)
            continue;
        Time rise{};
        if (!horizon.sunrise(utc.days + i, rise)) continue;
        const Time delta = midnight + rise;
        if (delta > 0) {
            if (delta < result.next) result.next = delta;
            continue;
        }
        result.age = -delta;
        const Time step = pala - result.age % pala;
        if (step < result.next) result.next = step;
        // The oldest date falls out of the bounded search at UTC midnight.
        const auto expiry = sky::day - utc.phase;
        if (i == -2 && expiry < result.next) result.next = expiry;
        break;
    }
    return result;
}

[[nodiscard]] inline bool tick(Time t, double lat, double lon, std::uint32_t &ms) noexcept
{
    const auto r = read(t,lat,lon);
    const Time delay = (r.next + 999) / 1000;
    if (t > last - delay*1000) return false;
    ms = static_cast<std::uint32_t>(delay);
    return true;
}
} // namespace ghati
