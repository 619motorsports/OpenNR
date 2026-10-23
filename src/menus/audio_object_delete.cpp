#include "audio_backend_two.h"
#include "wave_factory.h"

namespace nr2003::menus {
// Main 00401CF0, 18 bytes; forward the original public free home.
__declspec(naked) void __cdecl delete_no_track_object_00401cf0(void*) {
    __asm {
        mov eax, dword ptr [esp + 4]
        test eax, eax
        jz empty
        mov dword ptr [esp + 4], eax
        jmp mem_free_005cfccc
    empty:
        ret
    }
}
}
