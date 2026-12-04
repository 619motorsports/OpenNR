#include "ogl_numeric_backends.h"

namespace nr::graphics {

// rend_ogl.dll 0x10063483, 33 bytes.
std::int32_t __cdecl addcarry_ogl_word_10063483(std::uint32_t left, std::uint32_t right,
                                        std::uint32_t* output) {
    const auto sum = left + right;
    const auto carry = sum < left || sum < right;
    *reinterpret_cast<volatile std::uint32_t*>(output) = sum;
    return carry;
}

// rend_ogl.dll 0x1005f954, 73 bytes. Signed division and masked x86 shifts are intentional.
std::int32_t __cdecl tailzero_ogl_words_1005f954(const OglWord96* value, std::int32_t bit) {
    auto* words = reinterpret_cast<const volatile std::uint32_t*>(value);
    const auto index = bit / 32;
    const auto shift = static_cast<std::uint32_t>(31 - bit % 32) & 31u;
    if ((words[index] & ~(0xffffffffu << shift)) != 0) return 0;
    for (auto i = index + 1; i < 3; ++i) if (words[i] != 0) return 0;
    return 1;
}

// rend_ogl.dll 0x1005f99d, 86 bytes. The final native carry remains in EAX.
std::int32_t __cdecl increment_ogl_words_1005f99d(OglWord96* value, std::int32_t bit) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    auto index = bit / 32;
    const auto shift = static_cast<std::uint32_t>(31 - bit % 32) & 31u;
    auto carry = addcarry_ogl_word_10063483(words[index], 1u << shift,
                                      const_cast<std::uint32_t*>(words + index));
    --index;
    while (index >= 0) {
        if (carry == 0) break;
        carry = addcarry_ogl_word_10063483(words[index], 1, const_cast<std::uint32_t*>(words + index));
        --index;
    }
    return carry;
}

// rend_ogl.dll 0x1005f9f3, 140 bytes.
std::int32_t __cdecl round_ogl_words_1005f9f3(OglWord96* value, std::int32_t precision) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    const auto index = precision / 32;
    const auto shift = static_cast<std::uint32_t>(31 - precision % 32) & 31u;
    std::int32_t carry = 0;
    if ((words[index] & (1u << shift)) != 0 &&
        tailzero_ogl_words_1005f954(value, ogl_float_add(precision, 1)) == 0) {
        carry = increment_ogl_words_1005f99d(value, ogl_float_add(precision, -1));
    }
    words[index] &= 0xffffffffu << shift;
    for (auto i = index + 1; i < 3; ++i) words[i] = 0;
    return carry;
}

// rend_ogl.dll 0x1005fa7f, 27 bytes. Copy each word forward, including overlapping inputs.
void __cdecl copy_ogl_words_1005fa7f(OglWord96* output, const OglWord96* input) {
    auto* destination = reinterpret_cast<volatile std::uint32_t*>(output);
    auto* source = reinterpret_cast<const volatile std::uint32_t*>(input);
    for (std::int32_t i = 0; i != 3; ++i) destination[i] = source[i];
}

// rend_ogl.dll 0x1005fa9a, 12 bytes.
void __cdecl clear_ogl_words_1005fa9a(OglWord96* value) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
}

// rend_ogl.dll 0x1005faa6, 27 bytes.
std::int32_t __cdecl zero_ogl_words_1005faa6(const OglWord96* value) {
    auto* words = reinterpret_cast<const volatile std::uint32_t*>(value);
    for (std::int32_t i = 0; i != 3; ++i) if (words[i] != 0) return 0;
    return 1;
}

// rend_ogl.dll 0x1005fac1, 141 bytes. Retain the two separate shift passes.
void __cdecl shift_ogl_words_1005fac1(OglWord96* value, std::int32_t count) {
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
