#include "rts_directory_operation.h"

namespace nr::physics {

// rts.dll 10005870, 9 bytes. Preserve the full virtual result and native tail ABI.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005870(std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 4]
        mov eax, dword ptr [ecx]
        jmp dword ptr [eax + 0x20]
    }
}

// rts.dll 10005A90, 25 bytes. The native call forwards exactly three stack words.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005a90(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        mov edx, dword ptr [esp + 0x10]
        mov ecx, dword ptr [esp + 4]
        push edx
        mov edx, dword ptr [esp + 0x10]
        mov eax, dword ptr [ecx]
        push edx
        mov edx, dword ptr [esp + 0x10]
        push edx
        call dword ptr [eax + 0x0c]
        ret
    }
}

// rts.dll 10005AD0, 15 bytes.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005ad0(std::uint32_t, std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 4]
        mov edx, dword ptr [esp + 8]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x1c]
        ret
    }
}

// rts.dll 10005AE0, 15 bytes.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005ae0(std::uint32_t, std::uint32_t) {
    __asm {
        mov ecx, dword ptr [esp + 4]
        mov edx, dword ptr [esp + 8]
        push edx
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x18]
        ret
    }
}

// rts.dll 10005B30, 20 bytes.
__declspec(naked) std::uint32_t __cdecl rts_directory_raw_10005b30(std::uint32_t, std::uint32_t, std::uint32_t) {
    __asm {
        mov edx, dword ptr [esp + 0x0c]
        mov ecx, dword ptr [esp + 4]
        push edx
        mov edx, dword ptr [esp + 0x0c]
        mov eax, dword ptr [ecx]
        push edx
        call dword ptr [eax + 0x10]
        ret
    }
}

}
