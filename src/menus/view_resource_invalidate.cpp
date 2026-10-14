#include "menus/view_object_initialize.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) void __fastcall invalidate_view_resource_006150b0(void*, void*) {
    __asm {
        mov eax,ecx
        mov cl,byte ptr [eax + 0x18]
        test cl,cl
        jz construct_006150c9
        mov ecx,dword ptr [eax + 0x3f]
        test ecx,ecx
        jz construct_006150c9
        add eax,0x8
        push eax
        call invalidate_registry_rectangle_00611940
    construct_006150c9:
        ret
    }
}

__declspec(naked) void __fastcall view_object_noop_006136f0(void*, void*) {
    __asm {
        // MSVC otherwise emits RET 0 instead of the original one-byte RET.
        _emit 0xc3
    }
}

__declspec(naked) void __fastcall invalidate_registry_rectangle_00611940(ViewRegistry*, void*, const std::int32_t*) {
    __asm {
        call invalidate_primary_registry_00611930
        ret 4
    }
}

__declspec(naked) void __fastcall invalidate_primary_registry_00611930() {
    __asm {
        call get_view_registry_00610890
        mov byte ptr [eax + 0x241e], 0
        ret
    }
}

}
