#include "rts_native_float_binary.h"

namespace nr::physics {

// rts.dll 0x100220a2, 33 bytes.
std::int32_t __cdecl rts_addcarry_100220a2(std::uint32_t left, std::uint32_t right,
                                        std::uint32_t* output) {
    const auto sum = left + right;
    const auto carry = sum < left || sum < right;
    *reinterpret_cast<volatile std::uint32_t*>(output) = sum;
    return carry;
}

// rts.dll 0x1001ed7c, 73 bytes. Signed division and masked x86 shifts are intentional.
std::int32_t __cdecl rts_tailzero_1001ed7c(const RtsWord96* value, std::int32_t bit) {
    auto* words = reinterpret_cast<const volatile std::uint32_t*>(value);
    const auto index = bit / 32;
    const auto shift = static_cast<std::uint32_t>(31 - bit % 32) & 31u;
    if ((words[index] & ~(0xffffffffu << shift)) != 0) return 0;
    for (auto i = index + 1; i < 3; ++i) if (words[i] != 0) return 0;
    return 1;
}

// rts.dll 0x1001edc5, 86 bytes. The final native carry remains in EAX.
std::int32_t __cdecl rts_increment96_1001edc5(RtsWord96* value, std::int32_t bit) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    auto index = bit / 32;
    const auto shift = static_cast<std::uint32_t>(31 - bit % 32) & 31u;
    auto carry = rts_addcarry_100220a2(words[index], 1u << shift,
                                      const_cast<std::uint32_t*>(words + index));
    --index;
    while (index >= 0) {
        if (carry == 0) break;
        carry = rts_addcarry_100220a2(words[index], 1, const_cast<std::uint32_t*>(words + index));
        --index;
    }
    return carry;
}

// rts.dll 0x1001ee1b, 140 bytes.
std::int32_t __cdecl rts_round96_1001ee1b(RtsWord96* value, std::int32_t precision) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    const auto index = precision / 32;
    const auto shift = static_cast<std::uint32_t>(31 - precision % 32) & 31u;
    std::int32_t carry = 0;
    if ((words[index] & (1u << shift)) != 0 &&
        rts_tailzero_1001ed7c(value, rts_float_add(precision, 1)) == 0) {
        carry = rts_increment96_1001edc5(value, rts_float_add(precision, -1));
    }
    words[index] &= 0xffffffffu << shift;
    for (auto i = index + 1; i < 3; ++i) words[i] = 0;
    return carry;
}

// rts.dll 0x1001eea7, 27 bytes. Copy each word forward, including overlapping inputs.
void __cdecl rts_copy96_1001eea7(RtsWord96* output, const RtsWord96* input) {
    auto* destination = reinterpret_cast<volatile std::uint32_t*>(output);
    auto* source = reinterpret_cast<const volatile std::uint32_t*>(input);
    for (std::int32_t i = 0; i != 3; ++i) destination[i] = source[i];
}

// rts.dll 0x1001eec2, 12 bytes.
void __cdecl rts_clear96_1001eec2(RtsWord96* value) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
}

// rts.dll 0x1001eece, 27 bytes.
std::int32_t __cdecl rts_zero96_1001eece(const RtsWord96* value) {
    auto* words = reinterpret_cast<const volatile std::uint32_t*>(value);
    for (std::int32_t i = 0; i != 3; ++i) if (words[i] != 0) return 0;
    return 1;
}

// rts.dll 0x1001eee9, 141 bytes. Retain the two separate shift passes.
void __cdecl rts_shr96_1001eee9(RtsWord96* value, std::int32_t count) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    const auto whole = count / 32;
    const auto fraction = count % 32;
    const auto right = static_cast<std::uint32_t>(fraction) & 31u;
    const auto left = static_cast<std::uint32_t>(32 - fraction) & 31u;
    const auto mask = ~(0xffffffffu << right);
    std::uint32_t carry = 0;
    for (std::int32_t i = 0; i != 3; ++i) {
        const auto current = words[i];
        words[i] = (current >> right) | carry;
        carry = (current & mask) << left;
    }
    for (std::int32_t i = 2; i >= 0; --i) {
        if (i < whole) words[i] &= 0;
        else words[i] = words[i - whole];
    }
}

}
