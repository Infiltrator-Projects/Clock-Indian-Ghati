// SPDX-License-Identifier: GPL-3.0-or-later
#include "format.hpp"
#include <infiltratr/temporal_clock_resource.h>

namespace {
using Provider = InfiltratrTemporalClockProvider;
using Metadata = InfiltratrTemporalResourceMetadata;
inline constexpr char id[] = "indian-ghati";

bool render(const Provider *self, const char *, std::int64_t us, std::int32_t,
            bool, bool vertical, double lat, double lon, char *out,
            std::size_t capacity, std::size_t *length) noexcept
{
    if (!self || !out || !capacity || !ghati::valid(us,lat,lon)) return false;
    return ghati::write(ghati::read(us,lat,lon),vertical,{out,capacity},length);
}

bool tick(const Provider *self, std::int64_t us, std::int32_t, bool,
          double lat, double lon, std::uint32_t *ms) noexcept
{
    if (!self || !ms || !ghati::valid(us,lat,lon)) return false;
    return ghati::tick(us,lat,lon,*ms);
}

constexpr Metadata metadata{
    .struct_size = sizeof(Metadata),
    .abi_version = INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    .kind = INFILTRATR_TEMPORAL_RESOURCE_CLOCK,
    .id = id, .name = "Traditional Indian Ghati Clock",
    .supports_seconds = false, .requires_latitude = true, .requires_longitude = true
};
constexpr Provider provider{
    .struct_size = sizeof(Provider),
    .abi_version = INFILTRATR_TEMPORAL_CLOCK_PROVIDER_ABI,
    .clock_id = id, .format = render, .next_tick = tick
};
} // namespace

extern "C" [[gnu::visibility("default")]]
const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1() noexcept
{
    return &metadata;
}

extern "C" [[gnu::visibility("default")]]
const InfiltratrTemporalClockProvider *infiltratr_temporal_clock_provider_v1() noexcept
{
    return &provider;
}
