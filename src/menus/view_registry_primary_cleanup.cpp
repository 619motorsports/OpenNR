#include "menus/view_registry_dispose.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

__declspec(naked) void __cdecl cleanup_primary_registry_00610a40() {
    __asm {
        push esi
        mov esi, dword ptr [view_registry_00f728a4]
        test esi, esi
        je regdispose_610a65
        mov ecx, esi
        call dispose_registry_00610cf0
        push esi
        call mem_free_005cfccc
        add esp, 0x4
        mov dword ptr [view_registry_00f728a4], 0x0
    regdispose_610a65:
        pop esi
        ret
    }
}

}
