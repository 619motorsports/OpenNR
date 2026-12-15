#include "rts_ptr32_compat.h"
#include "rts_profile_heap_backends.h"
#include <cstring>

namespace nr::physics {
namespace {

void copy_byte(std::uint32_t destination, std::uint32_t source) {
    const auto value = *reinterpret_cast<const volatile std::uint8_t*>(source);
    *reinterpret_cast<volatile std::uint8_t*>(destination) = value;
}

void copy_word(std::uint32_t destination, std::uint32_t source) {
    const auto value = *reinterpret_cast<const volatile std::uint32_t*>(source);
    *reinterpret_cast<volatile std::uint32_t*>(destination) = value;
}

}

// rts.dll 0x1001f3a0: 664 instruction bytes, 120 table bytes, and 37 padding bytes.
void* __cdecl rts_profile_move_bytes_1001f3a0(void* destination, const void* source, std::uint32_t count) {
#ifndef _WIN32
    return std::memmove(destination, source, count);
#else
    auto output = nr::physics::rts_ptr_to_u32(destination);
    auto input = nr::physics::rts_ptr_to_u32(source);
    const auto end = input + count;
    if (output > input && output < end) {
        input += count - 4;
        output += count - 4;
        const auto alignment = output & 3;
        if (alignment != 0 && count >= 4) {
            for (std::uint32_t i = 0; i < alignment; ++i) copy_byte(output + 3 - i, input + 3 - i);
            input -= alignment;
            output -= alignment;
            count -= alignment;
        }
        const auto words = count >> 2;
        const auto tail = count & 3;
        if (words >= 8) {
            for (std::uint32_t i = 0; i < words; ++i) {
                copy_word(output, input);
                output -= 4;
                input -= 4;
            }
        } else {
            // NEG indexes -7..0 select the complete backward table, not instruction bytes.
            switch (words) {
            case 7: copy_word(output - words * 4 + 28, input - words * 4 + 28); [[fallthrough]];
            case 6: copy_word(output - words * 4 + 24, input - words * 4 + 24); [[fallthrough]];
            case 5: copy_word(output - words * 4 + 20, input - words * 4 + 20); [[fallthrough]];
            case 4: copy_word(output - words * 4 + 16, input - words * 4 + 16); [[fallthrough]];
            case 3: copy_word(output - words * 4 + 12, input - words * 4 + 12); [[fallthrough]];
            case 2: copy_word(output - words * 4 + 8, input - words * 4 + 8); [[fallthrough]];
            case 1: copy_word(output - words * 4 + 4, input - words * 4 + 4); [[fallthrough]];
            case 0: break;
            }
            output -= words * 4;
            input -= words * 4;
        }
        for (std::uint32_t i = 0; i < tail; ++i) copy_byte(output + 3 - i, input + 3 - i);
    } else {
        const auto alignment = output & 3;
        if (alignment != 0 && count >= 4) {
            const auto leading = 4 - alignment;
            for (std::uint32_t i = 0; i < leading; ++i) copy_byte(output + i, input + i);
            output += leading;
            input += leading;
            count -= leading;
        }
        const auto words = count >> 2;
        const auto tail = count & 3;
        if (words >= 8) {
            for (std::uint32_t i = 0; i < words; ++i) {
                copy_word(output, input);
                output += 4;
                input += 4;
            }
        } else {
            switch (words) {
            case 7: copy_word(output + words * 4 - 28, input + words * 4 - 28); [[fallthrough]];
            case 6: copy_word(output + words * 4 - 24, input + words * 4 - 24); [[fallthrough]];
            case 5: copy_word(output + words * 4 - 20, input + words * 4 - 20); [[fallthrough]];
            case 4: copy_word(output + words * 4 - 16, input + words * 4 - 16); [[fallthrough]];
            case 3: copy_word(output + words * 4 - 12, input + words * 4 - 12); [[fallthrough]];
            case 2: copy_word(output + words * 4 - 8, input + words * 4 - 8); [[fallthrough]];
            case 1: copy_word(output + words * 4 - 4, input + words * 4 - 4); [[fallthrough]];
            case 0: break;
            }
            output += words * 4;
            input += words * 4;
        }
        for (std::uint32_t i = 0; i < tail; ++i) copy_byte(output + i, input + i);
    }
    return destination;
#endif
}

}
