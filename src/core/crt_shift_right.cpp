#include <cstdint>

namespace nr2003::core {

std::uint64_t __cdecl crt_scan_shift_right(std::uint64_t, std::uint8_t);

// NR2003.exe 006CAF50..006CAF70 (__allshr).
// Evidence: ev_7b184b25f29fe34c3fde283260c4e31bb942ed0636340cbe7fc44144463119cb;
// assembly: ev_32576f131e0fda15e8990c5bc7b5fe15d040cc759fddc4dd4e99f5fcc451a6c.
__declspec(naked) void __cdecl crt_shift_right_006caf50() {
    __asm {
        movzx ecx, cl
        push ecx
        push edx
        push eax
        call crt_scan_shift_right
        add esp, 0xc
        ret
    }
}

std::uint64_t __cdecl crt_scan_shift_right(std::uint64_t value, std::uint8_t count) {
    auto low = static_cast<std::uint32_t>(value);
    auto high = static_cast<std::uint32_t>(value >> 32);
    const auto sign_fill = (high & 0x80000000u) != 0 ? 0xffffffffu : 0u;
    if (count >= 64) return (static_cast<std::uint64_t>(sign_fill) << 32) | sign_fill;

    const auto shift_high = [high, sign_fill](std::uint8_t amount) {
        if (amount == 0) return high;
        return (high >> amount) | (sign_fill << (32 - amount));
    };
    if (count >= 32) {
        low = shift_high(static_cast<std::uint8_t>(count - 32));
        high = sign_fill;
    } else if (count != 0) {
        low = (low >> count) | (high << (32 - count));
        high = shift_high(count);
    }
    return (static_cast<std::uint64_t>(high) << 32) | low;
}

}
