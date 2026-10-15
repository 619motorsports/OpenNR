#include "rts_native_scan.h"

namespace nr::physics {

// rts.dll 0x1001a340, 52 bytes. The native EDX:EAX result and RET16 require this ABI body.
__declspec(naked) std::uint64_t __stdcall rts_multiply64_1001a340(std::uint64_t, std::uint64_t) {
    __asm {
        mov eax, dword ptr [esp + 8]
        mov ecx, dword ptr [esp + 16]
        or ecx, eax
        mov ecx, dword ptr [esp + 12]
        jnz multiply_high
        mov eax, dword ptr [esp + 4]
        mul ecx
        ret 16
    multiply_high:
        push ebx
        mul ecx
        mov ebx, eax
        mov eax, dword ptr [esp + 8]
        mul dword ptr [esp + 20]
        add ebx, eax
        mov eax, dword ptr [esp + 8]
        mul ecx
        add edx, ebx
        pop ebx
        ret 16
    }
}

// rts.dll 0x1001e990, 31 bytes. The original shift receives EDX:EAX and CL, not stack arguments.
__declspec(naked) void __cdecl rts_shift_left_1001e990() {
    __asm {
        cmp cl, 40h
        jnc shift_zero
        cmp cl, 20h
        jnc shift_high
        shld edx, eax, cl
        shl eax, cl
        ret
    shift_high:
        mov edx, eax
        xor eax, eax
        and cl, 1fh
        shl edx, cl
        ret
    shift_zero:
        xor eax, eax
        xor edx, edx
        ret
    }
}

// Typed ABI bridge, not an additional original body.
std::uint64_t __cdecl rts_scan_shift_left(std::uint64_t value, std::uint8_t count) {
    std::uint64_t result;
    __asm {
        mov eax, dword ptr value
        mov edx, dword ptr value[4]
        mov cl, count
        call rts_shift_left_1001e990
        mov dword ptr result, eax
        mov dword ptr result[4], edx
    }
    return result;
}

}
