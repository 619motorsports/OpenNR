#include "crt_scan.h"
#include <cstdint>
#include "crt_float_backends.h"
#include "crt_float_producer.h"

// === src/core/crt_shift_left.cpp ===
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

// === src/core/crt_shift_right.cpp ===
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

// === src/core/crt_shift_float_text.cpp ===
namespace nr2003::core {

void __cdecl crt_shift_float_text_006cc06a(char* text, std::int32_t offset) {
    if (offset == 0) {
        return;
    }

    const auto size = crt_strlen_006cbb00(text) + 1u;
    crt_move_006c5390(text + offset, text, size);
}

}

// === src/core/crt_shift_mantissa.cpp ===
namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D6C62..006D6CEE, 141 bytes. Keep the live carry home and late base reloads.
__declspec(noinline) std::uint32_t __cdecl crt_shift_mantissa_006d6c62(
    std::uint32_t* volatile value_home, std::int32_t volatile bit_home) {
    using U = std::uint32_t;
    const auto quotient = bit_home / 32;
    U cursor = reinterpret_cast<U>(value_home);
    const auto remainder = bit_home % 32;
    bit_home = bit_home & 0;
    const U shift = static_cast<U>(remainder) & 31u;
    const U carry_shift = static_cast<U>(32 - remainder) & 31u;
    const U low_mask = ~(0xFFFFFFFFu << shift);
    for (unsigned index = 0; index != 3; ++index) {
        const U word = *reinterpret_cast<const volatile U*>(cursor);
        const U low = word & low_mask;
        const U carry = static_cast<U>(bit_home);
        *reinterpret_cast<volatile U*>(cursor) = (word >> shift) | carry;
        cursor += 4u;
        bit_home = static_cast<std::int32_t>(low << carry_shift);
    }
    U result;
    for (std::int32_t index = 2; index >= 0; --index) {
        const U base = reinterpret_cast<U>(value_home);
        const U offset = static_cast<U>(index) * 4u;
        if (index >= quotient) {
            result = *reinterpret_cast<const volatile U*>(base + offset - static_cast<U>(quotient) * 4u);
            *reinterpret_cast<volatile U*>(base + offset) = result;
        } else {
            result = base;
            auto* output = reinterpret_cast<volatile U*>(base + offset);
            const U previous = *output;
            *output = previous & 0u;
        }
    }
    return result;
}
#pragma optimize("", on)

}
#pragma optimize("", on)

// === src/core/crt_shift_extended_left.cpp ===
namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D85C5..006D85F2, 46 bytes. Read the high word after the low store.
__declspec(noinline) std::uint32_t __cdecl crt_shift_extended_left_006d85c5(std::uint32_t* volatile value_home) {
    auto* value = static_cast<volatile std::uint32_t*>(value_home);
    const auto low = value[0];
    const auto middle = value[1];
    value[0] = low << 1;
    const auto shifted_middle = (middle << 1) | (low >> 31);
    const auto high = value[2];
    value[1] = shifted_middle;
    value[2] = (high << 1) | (middle >> 31);
    return reinterpret_cast<std::uint32_t>(value);
}
#pragma optimize("", on)

}
#pragma optimize("", on)

// === src/core/crt_shift_extended_right.cpp ===
namespace nr2003::core {

#pragma optimize("", off)
// NR2003.exe 006D85F3..006D861F, 45 bytes. Publish the middle word before reading the low word.
__declspec(noinline) std::uint32_t __cdecl crt_shift_extended_right_006d85f3(std::uint32_t* volatile value_home) {
    auto* value = static_cast<volatile std::uint32_t*>(value_home);
    const auto high = value[2];
    const auto middle = value[1];
    value[1] = (middle >> 1) | (high << 31);
    const auto low = value[0];
    value[2] = high >> 1;
    value[0] = (low >> 1) | (middle << 31);
    return reinterpret_cast<std::uint32_t>(value);
}
#pragma optimize("", on)

}
#pragma optimize("", on)
