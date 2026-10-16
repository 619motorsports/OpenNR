#include "game_server_track_reset_startup.h"

namespace nr2003::core {
// NR2003.exe 005A1D30, 176 bytes.
__declspec(noinline) void __cdecl initialize_track_reset_descriptors_005a1d30() {
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b65c, 16.0F, 1.5707964F, 10, 1);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b6a4, 16.0F, 3.1415927F, 10, 1);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b640, 1024.0F, 25.0F, 9, 0);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b68c, 128.0F,
        track_reset_field<float>(track_reset_range_006f6edc, 0), 17, 1);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b6c0, 16.0F, 32000.0F, 10, 0);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b6dc, 128.0F, 0.5235988F, 6, 1);
    initialize_track_reset_descriptor_005bea40(track_reset_descriptor_00e0b704, 12.0F, 1.0F, 5, 0);
}

// NR2003.exe 005A1A70, 19 bytes.
void __cdecl initialize_track_reset_linear_scale_005a1a70() {
    __asm {
        fld dword ptr [network::tapi_phase_numerator_006e97d4]
        fdiv dword ptr [track_reset_range_006f6edc]
        fstp dword ptr [track_reset_scale_00e0b6f4]
    }
}

// NR2003.exe 005A1AD0, 19 bytes.
void __cdecl initialize_track_reset_angular_scale_005a1ad0() {
    __asm {
        fld dword ptr [network::tapi_frame_numerator_006e97dc]
        fdiv dword ptr [track_reset_range_006f6ee0]
        fstp dword ptr [track_reset_scale_00e0b6bc]
    }
}

// Original five-byte startup glue, not another recovered body.
__declspec(naked) void __cdecl start_track_reset_linear_scale_005a1a60() {
    __asm jmp initialize_track_reset_linear_scale_005a1a70
}
__declspec(naked) void __cdecl start_track_reset_angular_scale_005a1ac0() {
    __asm jmp initialize_track_reset_angular_scale_005a1ad0
}
}
