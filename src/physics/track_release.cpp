#include "track_startup.h"

namespace nr::physics {

// Main 0050F7C0, 18 bytes. Publish the refresh byte after both release calls.
void __cdecl release_track_0050f7c0() {
    free_track_surface_samples_00510a80();
    free_track_segments_00510b00();
    static_cast<volatile std::uint8_t&>(track_refresh_flag_00bcf730)=0;
}

}
