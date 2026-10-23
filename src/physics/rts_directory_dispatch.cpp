#include "rts_directory_state.h"

namespace nr::physics {
namespace {

struct DirectoryArguments {
    void* volatile first;
    void* volatile second;
    void* volatile third;
    void* volatile fourth;
    volatile std::uint32_t operation;
};
static_assert(sizeof(DirectoryArguments) == 20);
static_assert(offsetof(DirectoryArguments, operation) == 16);

}

// rts.dll 10006140, 101 bytes in two ranges.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_file_get_directory_10006140(char*) {
    // Dispatch publishes the public output word and all six native local words.
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne check_dispatch
        jmp rts_file_get_directory_direct_10005880
    check_dispatch:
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
        mov dword ptr [esp + 0x20], 0xF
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

// rts.dll 100062C0, 101 bytes in two ranges.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_file_get_drive_100062c0(std::uint32_t*) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne dispatch_check
        jmp rts_file_get_drive_direct_10005a40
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
        mov dword ptr [esp + 0x20], 18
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


// rts.dll 10006980, 101 bytes in two ranges.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_file_set_drive_10006980(std::uint32_t) {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne dispatch_check
        jmp rts_file_set_drive_direct_10005b00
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
        mov dword ptr [esp + 0x20], 27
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


// rts.dll 10007F50, 97 bytes in two ranges.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_file_push_directory_10007f50() {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne dispatch_check
        jmp rts_file_push_directory_direct_10007e60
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
        xor eax, eax
        lea ecx, [esp]
        mov [esp + 4], eax
        mov [esp + 8], eax
        mov [esp + 0xc], eax
        mov [esp + 0x10], eax
        lea eax, [esp + 4]
        mov dword ptr [esp + 0x14], 2
        push eax
        push ecx
        push offset rts_directory_operation_10005290
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, [esp + 0xc]
        add esp, 0x24
        ret
    }
}
#pragma runtime_checks("", restore)


// rts.dll 10007FC0, 97 bytes in two ranges.
#pragma runtime_checks("", off)
__declspec(naked) std::uint32_t __cdecl rts_file_pop_directory_10007fc0() {
    __asm {
        call dword ptr [rts_memory_direct_enabled_1002bb9c]
        cmp al, 1
        jne dispatch_check
        jmp rts_file_pop_directory_direct_10007ea0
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
        xor eax, eax
        lea ecx, [esp]
        mov [esp + 4], eax
        mov [esp + 8], eax
        mov [esp + 0xc], eax
        mov [esp + 0x10], eax
        lea eax, [esp + 4]
        mov dword ptr [esp + 0x14], 3
        push eax
        push ecx
        push offset rts_directory_operation_10005290
        call dword ptr [rts_memory_dispatch_1002bba0]
        mov eax, [esp + 0xc]
        add esp, 0x24
        ret
    }
}
#pragma runtime_checks("", restore)


}
