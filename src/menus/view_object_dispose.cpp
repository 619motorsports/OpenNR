#include "menus/view_object.h"
#include "menus/view_registry_dispose.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void __fastcall dispose_view_object_006135c0(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        push edi
        mov eax, dword ptr [esi + 0xa]
        mov dword ptr [esi], offset view_object_table_006fa028
        test eax, eax
        je viewobject_6135dd
        cmp dword ptr [eax + 0x47], esi
        jne viewobject_6135dd
        mov dword ptr [eax + 0x47], 0x0
    viewobject_6135dd:
        mov ecx, dword ptr [esi + 0x4]
        test ecx, ecx
        je viewobject_6135f2
        mov eax, dword ptr [ecx]
        push 0x1
        call dword ptr [eax + 0x4]
        mov dword ptr [esi + 0x4], 0x0
    viewobject_6135f2:
        mov edi, dword ptr [esi + 0x17]
        test edi, edi
        je viewobject_61360e
        call get_view_registry_00610890
        push edi
        call remove_child_registry_006109c0
        add esp, 0x4
        mov dword ptr [esi + 0x17], 0x0
    viewobject_61360e:
        pop edi
        pop esi
        ret
    }
}

}
