#include "crt_scan.h"

namespace nr2003::core {

// NR2003.exe 006D67A0..006D67BE; incoming EDX:EAX value and CL count.
__declspec(naked) void __cdecl crt_shift_left_006d67a0() {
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
std::uint64_t __cdecl crt_scan_shift_left(std::uint64_t value, std::uint8_t count) {
    std::uint64_t result;
    __asm {
        mov eax, dword ptr value
        mov edx, dword ptr value[4]
        mov cl, count
        call crt_shift_left_006d67a0
        mov dword ptr result, eax
        mov dword ptr result[4], edx
    }
    return result;
}

}
