#include "short_model_decode.h"

namespace nr2003::core {
using nr::physics::track_float_00bcf6f0;
// NR2003.exe 00516E0A, 11 bytes. Keep the live extended result.
__declspec(naked) void __cdecl unpack_track_position_00516e0a(std::int32_t) {
    __asm {
        fild dword ptr [esp + 4]
        fmul dword ptr [track_float_00bcf6f0]
        ret
    }
}
// NR2003.exe 005BEAF0, 19 bytes. EAX retains the descriptor pointer.
__declspec(naked) void __cdecl unpack_track_descriptor_005beaf0(const void*, std::int32_t) {
    __asm {
        fild dword ptr [esp + 8]
        mov eax, [esp + 4]
        fmul dword ptr [eax + 8]
        fptan
        fstp st(0)
        fmul dword ptr [eax + 0ch]
        ret
    }
}
}
