#include "track_startup.h"

// Keep the captured request separate from its public argument home.
#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr::physics {

// Main 0050F780, 61 bytes. The request stays captured across both allocation calls.
std::uint32_t __cdecl allocate_track_0050f780(const void* request) {
    const void* const captured=request;
    if (initialize_track_segments_00510b70(captured)!=0) {
        static_cast<volatile std::uint8_t&>(track_refresh_flag_00bcf730)=1;
        if (allocate_track_surface_samples_005108f0(captured)!=0)return 1;
        free_track_segments_00510b00();
    }
    static_cast<volatile std::uint8_t&>(track_refresh_flag_00bcf730)=0;
    return 0;
}

#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
