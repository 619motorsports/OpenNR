#include "track_startup.h"

namespace nr::physics {

// NR2003.exe 0x0050F7C0, complete original body.
__declspec(naked) void __cdecl release_track_0050f7c0() {
    __asm {
        CALL free_track_surface_samples_00510a80
        CALL free_track_segments_00510b00
        MOV byte ptr [track_refresh_flag_00bcf730],0x0
        RET
    }
}

}
