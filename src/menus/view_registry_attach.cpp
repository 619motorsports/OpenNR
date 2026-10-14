#include "view_registry_registration.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) bool __fastcall attach_registry_resource_00613710(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        call get_view_registry_00610890
        test eax, eax
        je registry_61372f
        mov eax, dword ptr [esi + 0x4]
        push esi
        push eax
        call get_view_registry_00610890
        mov ecx, eax
        call bind_registry_resource_00610e20
        pop esi
        ret
    registry_61372f:
        xor al, al
        pop esi
        ret
    }
}

}

