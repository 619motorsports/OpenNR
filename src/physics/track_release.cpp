#include "track_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl free_track_surface_samples_00510590();
void __cdecl free_track_segments_00510610();

// Server 0050F2D0 clears the refresh byte after releasing both groups.
void __cdecl release_track_0050f2d0() {
    free_track_surface_samples_00510590();
    free_track_segments_00510610();
    static_cast<volatile std::uint8_t&>(server_zero_state_00760000[0x00bce7a0 - 0x00760000]) = 0;
}
}
#else
namespace nr::physics {

// Main 0050F7C0, 18 bytes. Publish the refresh byte after both release calls.
void __cdecl release_track_0050f7c0() {
    free_track_surface_samples_00510a80();
    free_track_segments_00510b00();
    static_cast<volatile std::uint8_t&>(track_refresh_flag_00bcf730)=0;
}

}
#endif
