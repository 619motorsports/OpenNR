#include "menus/view_object.h"
#include "menus/view_registry_dispose.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::menus {

__declspec(naked) bool __fastcall activate_view_object_00613620(void*, void*) {
    __asm {
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x20]
        mov al, 0x1
        ret
    }
}

__declspec(naked) void __fastcall deactivate_view_object_00613630(void*, void*) {
    __asm {
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x1c]
    }
}

__declspec(naked) void __fastcall notify_view_object_00613640(void*, void*) {
    __asm {
        push esi
        mov esi, ecx
        mov ecx, dword ptr [esi + 0x4]
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x14]
        mov ecx, dword ptr [esi + 0xa]
        pop esi
        test ecx, ecx
        je viewobject_613658
        mov edx, dword ptr [ecx]
        jmp dword ptr [edx + 0x8]
    viewobject_613658:
        ret
    }
}

__declspec(naked) void __fastcall forward_view_object_00613660(void*, void*) {
    __asm {
        mov ecx, dword ptr [ecx + 0x4]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x18]
    }
}

__declspec(naked) void __fastcall move_view_object_00613670(void*, void*, const std::int32_t*) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        push esi
        mov edx, dword ptr [eax]
        mov esi, dword ptr [eax + 0x4]
        mov dword ptr [ecx + 0xe], edx
        mov edx, dword ptr [eax + 0x4]
        mov eax, dword ptr [eax]
        mov dword ptr [ecx + 0x12], edx
        mov ecx, dword ptr [ecx + 0x4]
        push esi
        push eax
        mov edx, dword ptr [ecx]
        call dword ptr [edx + 0x1c]
        pop esi
        ret 0x4
    }
}

__declspec(naked) void __fastcall enable_view_object_006136b0(void*, void*) {
    __asm {
        mov al, byte ptr [ecx + 0x16]
        mov byte ptr [ecx + 0x9], 0x1
        mov ecx, dword ptr [ecx + 0x4]
        test al, al
        je viewobject_6136c6
        mov eax, dword ptr [ecx]
        push -0xa
        call dword ptr [eax + 0xc]
        ret
    viewobject_6136c6:
        mov edx, dword ptr [ecx]
        push 0x6
        call dword ptr [edx + 0xc]
        ret
    }
}

__declspec(naked) void __fastcall disable_view_object_006136d0(void*, void*) {
    __asm {
        mov al, byte ptr [ecx + 0x16]
        mov byte ptr [ecx + 0x9], 0x0
        mov ecx, dword ptr [ecx + 0x4]
        test al, al
        je viewobject_6136e6
        mov eax, dword ptr [ecx]
        push -0xa
        call dword ptr [eax + 0xc]
        ret
    viewobject_6136e6:
        mov edx, dword ptr [ecx]
        push 0x5
        call dword ptr [edx + 0xc]
        ret
    }
}

}
