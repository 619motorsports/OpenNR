#include "crt_scan.h"

namespace nr2003::core {

// NR2003.exe 006D67A0..006D67BE; incoming EDX:EAX value and CL count.
__declspec(naked) void __cdecl crt_shift_left_006d67a0() {
    __asm {
        movzx ecx, cl
        push ecx
        push edx
        push eax
        call crt_scan_shift_left
        add esp, 0xc
        ret
    }
}

// Typed ABI bridge, not an additional original body.
std::uint64_t __cdecl crt_scan_shift_left(std::uint64_t value, std::uint8_t count) {
    if (count >= 64) return 0;

    auto low = static_cast<std::uint32_t>(value);
    auto high = static_cast<std::uint32_t>(value >> 32);
    if (count >= 32) {
        high = low << (count - 32);
        low = 0;
    } else if (count != 0) {
        high = (high << count) | (low >> (32 - count));
        low <<= count;
    }
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

}
