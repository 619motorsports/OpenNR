#include "crt_error_text.h"

#include <cstring>

namespace nr2003::core {
namespace {

bool word_aligned(const char* text) {
    return !(reinterpret_cast<std::uintptr_t>(text) & 3u);
}

std::uint32_t read_word(const char* text) {
    std::uint32_t word;
    std::memcpy(&word, text, sizeof(word));
    return word;
}

unsigned first_zero_byte(std::uint32_t word) {
    if (!((~word ^ (word + 0x7efefeffu)) & 0x81010100u)) return 4;
    if (!(word & 0x000000ffu)) return 0;
    if (!(word & 0x0000ff00u)) return 1;
    if (!(word & 0x00ff0000u)) return 2;
    return (word & 0xff000000u) ? 4 : 3;
}

const char* find_string_end(const char* text) {
    while (!word_aligned(text)) {
        if (!*text) return text;
        ++text;
    }
    for (;; text += 4) {
        const auto index = first_zero_byte(read_word(text));
        if (index < 4) return text + index;
    }
}

// 006D3A91. Word loads start aligned; the last store stops at the terminator.
void copy_string(char* output, const char* input) {
    while (!word_aligned(input)) {
        if (!(*output++ = *input++)) return;
    }
    for (;; input += 4, output += 4) {
        const auto word = read_word(input);
        const auto index = first_zero_byte(word);
        switch (index) {
        case 0: *output = '\0'; return;
        case 1:
        case 2: {
            const auto prefix = static_cast<std::uint16_t>(word);
            std::memcpy(output, &prefix, sizeof(prefix));
            if (index == 2) output[2] = '\0';
            return;
        }
        case 3: std::memcpy(output, &word, sizeof(word)); return;
        default: std::memcpy(output, &word, sizeof(word)); break;
        }
    }
}

} // namespace

// 006CBB00.
std::uint32_t __cdecl crt_strlen_006cbb00(const char* text) {
    return static_cast<std::uint32_t>(find_string_end(text) - text);
}

// 006D3A20 and 006D3A30 share the same copy loop.
extern "C" char* __cdecl crt_strcpy_006d3a20(char* output, const char* input) {
    copy_string(output, input);
    return output;
}

extern "C" char* __cdecl crt_strcat_006d3a30(char* output, const char* input) {
    copy_string(const_cast<char*>(find_string_end(output)), input);
    return output;
}

} // namespace nr2003::core
