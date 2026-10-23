#include "track_path_sample_density.h"
#include "track_path_geometry_dependencies.h"

namespace nr::physics {

// Main 00525FC0, 5 bytes. CRT entry retains the worker frame.
__declspec(naked) void __cdecl initialize_track_path_sample_density_00525fc0() {
    __asm jmp initialize_track_path_sample_density_00525fd0
}

// Main 00525FD0, 19 bytes. Preserve x87 division, store rounding and status.
__declspec(naked) void __cdecl initialize_track_path_sample_density_00525fd0() {
    __asm {
        fld dword ptr [track_one_006e97d8]
        fdiv dword ptr [track_path_constant_006f4a98]
        fstp dword ptr [track_path_field_00bd7914]
        ret
    }
}

}
