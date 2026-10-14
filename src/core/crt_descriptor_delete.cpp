#include "crt_descriptor_startup.h"

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error These recovered functions require MSVC x86 inline assembly.
#endif

namespace nr2003::core {

__declspec(naked) void __cdecl delete_crt_descriptors_006d0d5c() {
    __asm {
        push ebx
        push esi
        push edi
        mov esi, offset crt_descriptor_blocks_00faeb80
    crtinit_6d0d64:
        mov eax, dword ptr [esi]
        test eax, eax
        je crtinit_6d0da1
        mov edi, eax
        add eax, 0x480
        cmp edi, eax
        jae crtinit_6d0d96
        lea ebx, [edi + 0xc]
    crtinit_6d0d78:
        cmp dword ptr [ebx - 0x4], 0x0
        je crtinit_6d0d85
        push ebx
        call dword ptr [DeleteCriticalSection]
    crtinit_6d0d85:
        mov eax, dword ptr [esi]
        add edi, 0x24
        add eax, 0x480
        add ebx, 0x24
        cmp edi, eax
        jb crtinit_6d0d78
    crtinit_6d0d96:
        push dword ptr [esi]
        call crt_free_006c6751
        and dword ptr [esi], 0x0
        pop ecx
    crtinit_6d0da1:
        add esi, 0x4
        cmp esi, offset crt_descriptor_blocks_00faeb80 + 0x100
        jl crtinit_6d0d64
        pop edi
        pop esi
        pop ebx
        ret
    }
}

}

