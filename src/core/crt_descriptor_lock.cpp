#include "crt_descriptor_state.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) void __cdecl crt_lock_descriptor_006d7d28(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        push ebx
        mov ecx, eax
        and eax, 0x1f
        sar ecx, 0x5
        push esi
        push edi
        mov esi, dword ptr [4*ecx + crt_descriptor_blocks_00faeb80]
        lea ebx, [4*ecx + crt_descriptor_blocks_00faeb80]
        lea edi, [eax + 8*eax]
        shl edi, 0x2
        add esi, edi
        cmp dword ptr [esi + 0x8], 0x0
        jne crtio_6d7d76
        push 0x11
        call crt_lock_006d0236
        cmp dword ptr [esi + 0x8], 0x0
        pop ecx
        jne crtio_6d7d6e
        lea eax, [esi + 0xc]
        push eax
        call dword ptr [InitializeCriticalSection]
        inc dword ptr [esi + 0x8]
    crtio_6d7d6e:
        push 0x11
        call crt_unlock_006d0297
        pop ecx
    crtio_6d7d76:
        mov eax, dword ptr [ebx]
        lea eax, [eax + edi + 0xc]
        push eax
        call dword ptr [EnterCriticalSection]
        pop edi
        pop esi
        pop ebx
        ret
    }
}

__declspec(naked) void __cdecl crt_unlock_descriptor_006d7d87(std::int32_t) {
    __asm {
        mov eax, dword ptr [esp + 0x4]
        mov ecx, eax
        and eax, 0x1f
        sar ecx, 0x5
        lea eax, [eax + 8*eax]
        mov ecx, dword ptr [4*ecx + crt_descriptor_blocks_00faeb80]
        lea eax, [ecx + 4*eax + 0xc]
        push eax
        call dword ptr [LeaveCriticalSection]
        ret
    }
}

}

