#include "track_path_startup_state.h"
#include "track_path_geometry.h"
#include "coefficient_loader.h"
#include "track_frame.h"
#include "core/crt_floor.h"
#include "core/crt_startup.h"
#include "core/task_clock_math.h"

namespace nr::physics {
using namespace nr2003::core;
using nr2003::menus::mem_allocate_005cfce4;

// Main 00526B70, 28 bytes; retain public argument and callback homes.
__declspec(naked) void __thiscall TrackPathSpline::release_00526b70() {
    __asm {
        push esi
        mov esi, ecx
        mov eax, dword ptr [esi + 0x18]
        test eax, eax
        je path_00526b83
        push eax
        call memory_free_005cfccc
        add esp, 0x4
    path_00526b83:
        mov dword ptr [esi + 0x18], 0x0
        pop esi
        ret
    }
}

}
