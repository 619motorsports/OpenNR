#include "session_transition.h"
#include "physics/track_coordinates.h"

namespace nr2003::network {
using nr::physics::track_one_006e97d8;

// NR2003.exe 00569210..00569224. Retain the live extended ST0 result.
__declspec(naked) float __cdecl session_square_complement_00569210(float) {
    __asm {
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [esp + 4]
        fld st(0)
        fmulp st(1), st(0)
        fsubr dword ptr [track_one_006e97d8]
        ret
    }
}

// NR2003.exe 00569230..00569242.
__declspec(naked) float __cdecl session_root_complement_00569230(float) {
    __asm {
        fld dword ptr [track_one_006e97d8]
        fsub dword ptr [esp + 4]
        fsqrt
        fsubr dword ptr [track_one_006e97d8]
        ret
    }
}

// NR2003.exe 00569250..00569258.
__declspec(naked) float __cdecl session_square_00569250(float) {
    __asm {
        fld dword ptr [esp + 4]
        fmul dword ptr [esp + 4]
        ret
    }
}

// NR2003.exe 00569260..00569266.
__declspec(naked) float __cdecl session_root_00569260(float) {
    __asm {
        fld dword ptr [esp + 4]
        fsqrt
        ret
    }
}

}
