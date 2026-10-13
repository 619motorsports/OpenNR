#include "track_frame.h"

namespace nr::physics {

std::uint8_t track_refresh_flag_00bcf730{};
float track_length_value_00bad918{};

// NR2003.exe 0x0050F7E0 through 0x0050F7E5. Only AL carries the byte result.
__declspec(naked) std::uint8_t __cdecl track_refresh_enabled_0050f7e0() {
    __asm {
        mov al, track_refresh_flag_00bcf730
        ret
    }
}

// NR2003.exe 0x00516E1A through 0x00516E20.
__declspec(naked) float __cdecl track_length_00516e1a() {
    __asm {
        fld dword ptr [track_length_value_00bad918]
        ret
    }
}

}
