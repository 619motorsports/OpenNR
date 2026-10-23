#include "game_server_track_frame.h"
#include "game_server_track_reactions.h"

namespace nr2003::core {

// Main 0051EFF0, 59 bytes. The rounded scale overwrites the first public argument before wrapping.
__declspec(naked) void __cdecl track_frame_spacing_0051eff0(void*, void*) {
    using nr::physics::track_half_006ea44c;
    __asm {
        mov eax,[esp + 4]
        mov ecx,[esp + 8]
        push ecx
        fld dword ptr [eax + 1AC2h]
        fadd dword ptr [ecx + 1AC2h]
        fmul dword ptr [track_half_006ea44c]
        fstp dword ptr [esp + 8]
        fld dword ptr [eax + 186Ah]
        fsub dword ptr [ecx + 186Ah]
        fstp dword ptr [esp]
        call track_position_wrap_0051700a
        fmul dword ptr [esp + 8]
        add esp,4
        ret
    }
}

}
