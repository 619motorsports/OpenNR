#include "rts_native_float_binary.h"

namespace nr::physics {

// rts.dll 0x100220c3, 94 bytes. Reload each input after preceding output writes.
void __cdecl rts_add12_100220c3(RtsWord96* output, const RtsWord96* input) {
    auto* destination = reinterpret_cast<volatile std::uint32_t*>(output);
    auto* source = reinterpret_cast<const volatile std::uint32_t*>(input);
    const auto low_right = source[0];
    const auto low_left = destination[0];
    if (rts_addcarry_100220a2(low_left, low_right, const_cast<std::uint32_t*>(destination)) != 0) {
        if (rts_addcarry_100220a2(destination[1], 1,
                                const_cast<std::uint32_t*>(destination + 1)) != 0) ++destination[2];
    }
    const auto middle_right = source[1];
    const auto middle_left = destination[1];
    if (rts_addcarry_100220a2(middle_left, middle_right,
                            const_cast<std::uint32_t*>(destination + 1)) != 0) ++destination[2];
    const auto high_right = source[2];
    const auto high_left = destination[2];
    rts_addcarry_100220a2(high_left, high_right, const_cast<std::uint32_t*>(destination + 2));
}

// rts.dll 0x10022121, 46 bytes. These decimal helpers use low-first word order.
void __cdecl rts_shl12_10022121(RtsWord96* value) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    const auto low = words[0];
    const auto middle = words[1];
    words[0] = low + low;
    const auto high = words[2];
    words[1] = (middle + middle) | (low >> 31);
    words[2] = (high << 1) | (middle >> 31);
}

// rts.dll 0x1002214f, 45 bytes.
void __cdecl rts_shr12_1002214f(RtsWord96* value) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    const auto high = words[2];
    const auto middle = words[1];
    words[1] = (middle >> 1) | (high << 31);
    const auto low = words[0];
    words[2] = high >> 1;
    words[0] = (low >> 1) | (middle << 31);
}

// rts.dll 0x1002217c, 199 bytes. Zero input retains the original nonterminating normalization.
void __cdecl rts_digits12_1002217c(const std::int8_t* digits, std::uint32_t count, RtsWord96* output) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(output);
    std::uint32_t exponent = 0x404e;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    while (count != 0) {
        RtsWord96 saved{{words[0], words[1], words[2]}};
        rts_shl12_10022121(output);
        rts_shl12_10022121(output);
        rts_add12_100220c3(output, &saved);
        rts_shl12_10022121(output);
        saved.words[1] = 0;
        saved.words[2] = 0;
        saved.words[0] = static_cast<std::uint32_t>(*reinterpret_cast<const volatile std::int8_t*>(digits));
        rts_add12_100220c3(output, &saved);
        ++digits;
        --count;
    }
    while (words[2] == 0) {
        const auto middle = words[1];
        words[2] = middle >> 16;
        const auto low = words[0];
        exponent += 0xfff0u;
        words[1] = (low >> 16) | (middle << 16);
        words[0] = low << 16;
    }
    while ((words[2] & 0x8000) == 0) {
        rts_shl12_10022121(output);
        exponent += 0xffffu;
    }
    reinterpret_cast<volatile std::uint16_t*>(output)[5] = static_cast<std::uint16_t>(exponent);
}

}
