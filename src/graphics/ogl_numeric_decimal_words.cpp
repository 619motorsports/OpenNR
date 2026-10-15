#include "ogl_numeric_backends.h"

namespace nr::graphics {

// rend_ogl.dll 0x100634a4, 94 bytes. Reload each input after preceding output writes.
void __cdecl add_ogl_words_100634a4(OglWord96* output, const OglWord96* input) {
    auto* destination = reinterpret_cast<volatile std::uint32_t*>(output);
    auto* source = reinterpret_cast<const volatile std::uint32_t*>(input);
    const auto low_right = source[0];
    const auto low_left = destination[0];
    if (addcarry_ogl_word_10063483(low_left, low_right, const_cast<std::uint32_t*>(destination)) != 0) {
        if (addcarry_ogl_word_10063483(destination[1], 1,
                                const_cast<std::uint32_t*>(destination + 1)) != 0) ++destination[2];
    }
    const auto middle_right = source[1];
    const auto middle_left = destination[1];
    if (addcarry_ogl_word_10063483(middle_left, middle_right,
                            const_cast<std::uint32_t*>(destination + 1)) != 0) ++destination[2];
    const auto high_right = source[2];
    const auto high_left = destination[2];
    addcarry_ogl_word_10063483(high_left, high_right, const_cast<std::uint32_t*>(destination + 2));
}

// rend_ogl.dll 0x10063502, 46 bytes. These decimal helpers use low-first word order.
void __cdecl shiftleft_ogl_words_10063502(OglWord96* value) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    const auto low = words[0];
    const auto middle = words[1];
    words[0] = low + low;
    const auto high = words[2];
    words[1] = (middle + middle) | (low >> 31);
    words[2] = (high << 1) | (middle >> 31);
}

// rend_ogl.dll 0x10063530, 45 bytes.
void __cdecl shiftright_ogl_words_10063530(OglWord96* value) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(value);
    const auto high = words[2];
    const auto middle = words[1];
    words[1] = (middle >> 1) | (high << 31);
    const auto low = words[0];
    words[2] = high >> 1;
    words[0] = (low >> 1) | (middle << 31);
}

// rend_ogl.dll 0x1006355d, 199 bytes. Zero input retains the original nonterminating normalization.
void __cdecl digits_ogl_words_1006355d(const std::int8_t* digits, std::uint32_t count, OglWord96* output) {
    auto* words = reinterpret_cast<volatile std::uint32_t*>(output);
    std::uint32_t exponent = 0x404e;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    while (count != 0) {
        OglWord96 saved{{words[0], words[1], words[2]}};
        shiftleft_ogl_words_10063502(output);
        shiftleft_ogl_words_10063502(output);
        add_ogl_words_100634a4(output, &saved);
        shiftleft_ogl_words_10063502(output);
        saved.words[1] = 0;
        saved.words[2] = 0;
        saved.words[0] = static_cast<std::uint32_t>(*reinterpret_cast<const volatile std::int8_t*>(digits));
        add_ogl_words_100634a4(output, &saved);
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
        shiftleft_ogl_words_10063502(output);
        exponent += 0xffffu;
    }
    reinterpret_cast<volatile std::uint16_t*>(output)[5] = static_cast<std::uint16_t>(exponent);
}

}
