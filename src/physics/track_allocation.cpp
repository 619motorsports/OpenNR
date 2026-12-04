#include "track_startup.h"

namespace {
template<auto InitializeSegments, auto AllocateSamples, auto FreeSegments>
std::uint32_t allocate_track(const void* request, volatile std::uint8_t& refreshed) {
    if (InitializeSegments(request) != 0) {
        refreshed = 1;
        if (AllocateSamples(request) != 0) return 1;
        FreeSegments();
    }
    refreshed = 0;
    return 0;
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl initialize_track_segments_00510680(const void*);
std::uint32_t __cdecl allocate_track_surface_samples_00510400(const void*);
void __cdecl free_track_segments_00510610();

// Server 0050F290.
std::uint32_t __cdecl allocate_track_0050f290(const void* request) {
    return allocate_track<initialize_track_segments_00510680, allocate_track_surface_samples_00510400,
        free_track_segments_00510610>(request, server_zero_state_00760000[0x00bce7a0 - 0x00760000]);
}
}
#else
namespace nr::physics {
// Main 0050F780.
std::uint32_t __cdecl allocate_track_0050f780(const void* request) {
    return allocate_track<initialize_track_segments_00510b70, allocate_track_surface_samples_005108f0,
        free_track_segments_00510b00>(request, track_refresh_flag_00bcf730);
}
}
#endif
