#include "tapi_static_startup.h"
#include "physics/track_coordinates.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered initializers require x86 x87 arithmetic.
#endif

namespace nr2003::network {

using nr::physics::track_one_006e97d8;

__declspec(naked) void __cdecl initialize_tapi_phase_scale_005c8590() {
    __asm {
        fld dword ptr tapi_phase_numerator_006e97d4
        fdiv dword ptr tapi_phase_denominator_006f7964
        fstp dword ptr tapi_phase_scale_00f57514
        ret
    }
}

__declspec(naked) void __cdecl initialize_tapi_phase_inverse_005c85c0() {
    __asm {
        fld dword ptr track_one_006e97d8
        fdiv dword ptr tapi_phase_scale_00f57514
        fstp dword ptr tapi_phase_inverse_00f542f8
        ret
    }
}

__declspec(naked) void __cdecl initialize_tapi_frame_scale_005c85f0() {
    __asm {
        fld dword ptr tapi_frame_numerator_006e97dc
        fdiv dword ptr tapi_frame_denominator_006f7968
        fstp dword ptr tapi_frame_scale_00f57510
        ret
    }
}

__declspec(naked) void __cdecl initialize_tapi_frame_inverse_005c8620() {
    __asm {
        fld dword ptr track_one_006e97d8
        fdiv dword ptr tapi_frame_scale_00f57510
        fstp dword ptr tapi_frame_inverse_00f54900
        ret
    }
}

void __cdecl start_tapi_phase_scale_005c8580() { initialize_tapi_phase_scale_005c8590(); }
void __cdecl start_tapi_phase_inverse_005c85b0() { initialize_tapi_phase_inverse_005c85c0(); }
void __cdecl start_tapi_frame_scale_005c85e0() { initialize_tapi_frame_scale_005c85f0(); }
void __cdecl start_tapi_frame_inverse_005c8610() { initialize_tapi_frame_inverse_005c8620(); }

}
