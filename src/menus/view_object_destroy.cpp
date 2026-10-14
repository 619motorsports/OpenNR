#include "menus/view_object.h"
#include "menus/view_registry_dispose.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

void __cdecl mem_free_005cfccc(void*);

__declspec(naked) void* __fastcall destroy_view_object_00613900(void*, void*, std::uint32_t) {
    __asm {
        push esi
        mov esi, ecx
        call dispose_view_object_006135c0
        test byte ptr [esp + 0x8], 0x1
        je viewobject_61391c
        test esi, esi
        je viewobject_61391c
        push esi
        call mem_free_005cfccc
        add esp, 0x4
    viewobject_61391c:
        mov eax, esi
        pop esi
        ret 0x4
    }
}

}
