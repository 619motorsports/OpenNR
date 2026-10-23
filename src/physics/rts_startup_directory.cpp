#include "rts_startup_providers.h"

namespace nr::physics {

// rts.dll 10008040, 6 bytes. The enclosing directory-buffer extent remains unproven.
const char* __cdecl rts_memory_start_directory_10008040() {
    return rts_start_directory_1003c608;
}

// rts.dll 10007EE0, 101 bytes in two ranges. The callback owns the uninitialized result slot.
#pragma runtime_checks("", off)
__declspec(naked) std::int32_t __cdecl rts_memory_change_directory_10007ee0(const char*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne dispatch_check
        jmp rts_change_directory_direct_10007bb0
    dispatch_check:
        call dword ptr [rts_memory_dispatch_enabled_1002bb98]
        cmp al, 1
        jne unavailable
        jmp dispatch
    unavailable:
        call dword ptr [rts_memory_unavailable_1002bb94]
        xor eax, eax
        ret
    dispatch:
        sub esp, 0x18
        lea eax, [esp + 0x1c]
        lea ecx, [esp + 4]
        lea edx, [esp]
        mov [esp + 4], eax
        push ecx
        xor eax, eax
        push edx
        push offset rts_directory_operation_10005290
        mov dword ptr [esp + 0x20], 1
        mov [esp + 0x14], eax
        mov [esp + 0x18], eax
        mov [esp + 0x1c], eax
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, [esp + 0xC]
        add esp, 0x24
        ret
    }
}
#pragma runtime_checks("", restore)


}
