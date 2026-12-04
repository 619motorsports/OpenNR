#include "track_initialization.h"

__declspec(dllimport) void __cdecl _memFree(void*);

namespace {

// Main 00510A80 / Server 00510590 reload the base and count after a row.
void free_surface_samples(std::uint8_t* volatile& segments, const volatile std::int32_t& count) {
    if (!segments) return;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* const row = segments + static_cast<std::uint32_t>(index) * 0x1550u;
        auto& first = *reinterpret_cast<void* volatile*>(row + 0x1544);
        auto& second = *reinterpret_cast<void* volatile*>(row + 0x154c);
        if (auto* const allocation = first) ::_memFree(allocation);
        auto* const next = second;
        first = nullptr;
        *reinterpret_cast<volatile std::uint32_t*>(row + 0x1540) = 0;
        if (next) ::_memFree(next);
        second = nullptr;
        *reinterpret_cast<volatile std::uint32_t*>(row + 0x1548) = 0;
    }
}

}
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::int32_t track_segment_count_00bac990;
extern std::uint8_t* track_segments_00bce7a4;

void __cdecl free_track_surface_samples_00510590() {
    free_surface_samples(track_segments_00bce7a4, track_segment_count_00bac990);
}
}
#else
namespace nr::physics {
void __cdecl free_track_surface_samples_00510a80() {
    free_surface_samples(track_segments_00bcf734, track_segment_count_00bad920);
}
}
#endif
