// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "clock.hpp"
#include <span>
#include <string_view>

namespace ghati {
constexpr unsigned digits(unsigned n) noexcept
{
    return n >= 100 ? 3 : n >= 10 ? 2 : 1;
}

constexpr char *number(char *p, unsigned n) noexcept
{
    if (n >= 100) *p++ = static_cast<char>('0'+n/100);
    if (n >= 10) *p++ = static_cast<char>('0'+n/10%10);
    *p++ = static_cast<char>('0'+n%10);
    return p;
}

constexpr char *append(char *p, std::string_view s) noexcept
{
    for (char c : s) *p++=c;
    return p;
}

[[nodiscard]] inline bool write(Reading r, bool vertical, std::span<char> out,
                                std::size_t *length) noexcept
{
    using namespace std::literals;
    if (!r.available()) {
        constexpr auto size = "N/A GH"sv.size();
        if (out.size() <= size) return false;
        *append(out.data(),vertical ? "N/A\nGH"sv : "N/A GH"sv) = '\0';
        if (length) *length=size;
        return true;
    }
    // The five-date window bounds elapsed time to fewer than four days.
    // Keep the unrestricted whole count, including 60 during a long day.
    const auto count = static_cast<unsigned>(r.age/pala);
    const unsigned whole=count/60, part=count%60;
    const auto unit = vertical ? " ghaṭī\n"sv : " ghaṭī · "sv;
    constexpr auto tail = " pala"sv;
    const auto size=digits(whole)+unit.size()+digits(part)+tail.size();
    if (out.size() <= size) return false;
    char *p=append(number(out.data(),whole),unit);
    *append(number(p,part),tail)='\0';
    if (length) *length=size;
    return true;
}
} // namespace ghati
