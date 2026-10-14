#include "track_startup.h"

namespace nr::physics {

// NR2003.exe 0x0050F780, complete original body.
__declspec(naked) std::uint32_t __cdecl allocate_track_0050f780(const void*) {
    __asm {
        PUSH ESI
        MOV ESI,dword ptr [ESP + 0x8]
        PUSH ESI
        CALL initialize_track_segments_00510b70
        ADD ESP,0x4
        TEST EAX,EAX
        JZ L0050f7b2
        PUSH ESI
        MOV byte ptr [track_refresh_flag_00bcf730],0x1
        CALL allocate_track_surface_samples_005108f0
        ADD ESP,0x4
        TEST EAX,EAX
        JZ L0050f7ad
        MOV EAX,0x1
        POP ESI
        RET
    L0050f7ad:
        CALL free_track_segments_00510b00
    L0050f7b2:
        MOV byte ptr [track_refresh_flag_00bcf730],0x0
        XOR EAX,EAX
        POP ESI
        RET
    }
}

}
