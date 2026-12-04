#include "track_initialization.h"

__declspec(dllimport) void __cdecl _memFree(void*);

namespace {

// Main 00510B00 / Server 00510610 reload the base only after a nonempty chain.
void free_track_segments(std::uint8_t* volatile& base, const volatile std::int32_t& count) {
    auto* segments = base;
    if (!segments) return;
    for (std::int32_t index = 0; index < count; ++index) {
        auto& head = *reinterpret_cast<std::uint8_t* volatile*>(
            segments + static_cast<std::uint32_t>(index) * 0x1550u + 0x1c);
        if (auto* node = head) {
            do {
                head = *reinterpret_cast<std::uint8_t* volatile*>(node + 4);
                ::_memFree(node);
                node = head;
            } while (node);
            segments = base;
        }
    }
    ::_memFree(segments);
    base = nullptr;
}

}
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::int32_t track_segment_count_00bac990;
extern std::uint8_t* track_segments_00bce7a4;

void __cdecl free_track_segments_00510610() {
    free_track_segments(track_segments_00bce7a4, track_segment_count_00bac990);
}
}
#else
namespace nr::physics {
void __cdecl free_track_segments_00510b00() {
    free_track_segments(track_segments_00bcf734, track_segment_count_00bad920);
}
}
#endif
