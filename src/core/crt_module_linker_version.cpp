#include "crt_heap.h"

namespace nr2003::core {

__declspec(naked) void __cdecl crt_module_linker_version_006d0db0(std::uint32_t*) {
    __asm {
        push esi
        mov esi, dword ptr [esp + 8]
        push 0
        and dword ptr [esi], 0
        call dword ptr [GetModuleHandleA]
        cmp word ptr [eax], 0x5a4d
        jne short loc_6d0ddb
        mov ecx, dword ptr [eax + 0x3c]
        test ecx, ecx
        je short loc_6d0ddb
        add eax, ecx
        mov cl, byte ptr [eax + 0x1a]
        mov byte ptr [esi], cl
        mov al, byte ptr [eax + 0x1b]
        mov byte ptr [esi + 1], al
    loc_6d0ddb:
        pop esi
        ret
    }
}

}
