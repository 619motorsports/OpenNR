#include "layout_control_state.h"

namespace nr2003::menus {
using pump_detail::field;
namespace {
__declspec(noinline) std::uint32_t __fastcall apply_configuration_body(void* control, void*, std::uint32_t incoming) {
    struct Capture {
        void* control; void* child; std::uint32_t result;
        float scalar_87, scalar_8b, scalar_7f, scalar_83;
    }; volatile Capture saved;
    saved.control = control;
    saved.child = field<void*>(control, 0x12);
    saved.result = incoming;
    if (!saved.child) return saved.result;
    __asm {
        mov esi, saved.control
        mov edi, saved.child
        mov ecx, [esi+195h]
        mov eax, [edi]
        push ecx
        mov ecx, edi
        call dword ptr [eax+0Ch]
    }
    // The seventeen words retain the native load, push, table-capture and x87 order.
    __asm {
        mov ecx, [esi+7Bh]
        mov eax, [esi+77h]
        fld dword ptr [esi+87h]
        mov ebx, [esi+73h]
        mov edx, [esi+6Fh]
        push ecx
        push eax
        mov eax, [esi+6Bh]
        push ebx
        fstp saved.scalar_87
        fld dword ptr [esi+8Bh]
        push edx
        push eax
        mov eax, [esi+67h]
        mov edx, [esi+5Bh]
        fstp saved.scalar_8b
        fld dword ptr [esi+7Fh]
        push eax
        mov eax, [esi+63h]
        mov ecx, [esi+53h]
        push eax
        mov eax, [esi+5Fh]
        mov ebx, [edi]
        fstp saved.scalar_7f
        fld dword ptr [esi+83h]
        push eax
        mov eax, [esi+57h]
        push edx
        mov edx, saved.scalar_8b
        fstp saved.scalar_83
        push eax
        mov eax, saved.scalar_87
        push ecx
        mov ecx, saved.scalar_83
        push edx
        mov edx, saved.scalar_7f
        push eax
        mov eax, [esi+4Fh]
        push ecx
        mov ecx, [esi+4Bh]
        push edx
        push eax
        push ecx
        mov ecx, edi
        call dword ptr [ebx+3Ch]
    }
    // The last four words occupy their actual pending argument area.
    __asm {
        mov eax, [esi+3Bh]
        mov ecx, [esi+3Fh]
        sub esp, 10h
        mov edx, [esi+43h]
        mov ebx, [edi]
        mov [esp], eax
        mov eax, [esi+47h]
        mov [esp+4], ecx
        mov ecx, [esi+2Fh]
        mov [esp+8], edx
        mov edx, [esi+37h]
        push edx
        mov edx, [esi+2Bh]
        mov [esp+10h], eax
        mov eax, [esi+33h]
        push eax
        mov eax, [esi+27h]
        push ecx
        push edx
        push eax
        mov ecx, edi
        call dword ptr [ebx+30h]
        mov saved.result, eax
    }
    return saved.result;
}
}

// Main 00609D40..00609E15 retains incoming EAX on the null-child path.
__declspec(naked) std::uint32_t __fastcall apply_control_child_configuration_00609d40(void*, void*) {
    __asm {
        push eax
        call apply_configuration_body
        ret
    }
}
}
