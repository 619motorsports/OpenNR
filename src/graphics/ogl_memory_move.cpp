#include "ogl_small_lifetime.h"

namespace nr::graphics {
// rend_ogl.dll 10060020; 664 code bytes, 120 table bytes, 37 padding bytes.
void* __cdecl move_ogl_memory_10060020(void* destination, const void* source, std::uint32_t count) {
    auto output = reinterpret_cast<std::uintptr_t>(destination);
    auto input = reinterpret_cast<std::uintptr_t>(source);
    const auto input_end = input + count;
    if (output > input && output < input_end) {
        input += count - 4;
        output += count - 4;
        const auto alignment = output & 3;
        if (alignment && count >= 4) {
            for (std::uint32_t index = 0; index < alignment; ++index) {
                ogl_small_byte(output + 3) = ogl_small_byte(input + 3);
                --output;
                --input;
            }
            count -= alignment;
        } else if (alignment) {
            for (auto index = count; index; --index) {
                ogl_small_byte(output + 3) = ogl_small_byte(input + 3);
                --output;
                --input;
            }
            return destination;
        }
        auto words = count >> 2;
        const auto tail = count & 3;
        const auto word = [&] {
            ogl_small_word(output) = ogl_small_word(input);
            output -= 4;
            input -= 4;
        };
        if (words >= 8) {
            do { word(); } while (--words);
            __asm { cld }
        } else {
            switch (words) {
            case 7: word(); [[fallthrough]];
            case 6: word(); [[fallthrough]];
            case 5: word(); [[fallthrough]];
            case 4: word(); [[fallthrough]];
            case 3: word(); [[fallthrough]];
            case 2: word(); [[fallthrough]];
            case 1: word(); [[fallthrough]];
            case 0: break;
            }
        }
        for (auto index = tail; index; --index) {
            ogl_small_byte(output + 3) = ogl_small_byte(input + 3);
            --output;
            --input;
        }
    } else {
        const auto alignment = output & 3;
        if (alignment && count >= 4) {
            const auto prefix = 4 - alignment;
            for (std::uint32_t index = 0; index < prefix; ++index) {
                ogl_small_byte(output) = ogl_small_byte(input);
                ++output;
                ++input;
            }
            count -= prefix;
        } else if (alignment) {
            for (auto index = count; index; --index) {
                ogl_small_byte(output) = ogl_small_byte(input);
                ++output;
                ++input;
            }
            return destination;
        }
        auto words = count >> 2;
        const auto tail = count & 3;
        const auto word = [&] {
            ogl_small_word(output) = ogl_small_word(input);
            output += 4;
            input += 4;
        };
        if (words >= 8) {
            do { word(); } while (--words);
        } else {
            switch (words) {
            case 7: word(); [[fallthrough]];
            case 6: word(); [[fallthrough]];
            case 5: word(); [[fallthrough]];
            case 4: word(); [[fallthrough]];
            case 3: word(); [[fallthrough]];
            case 2: word(); [[fallthrough]];
            case 1: word(); [[fallthrough]];
            case 0: break;
            }
        }
        for (auto index = tail; index; --index) {
            ogl_small_byte(output) = ogl_small_byte(input);
            ++output;
            ++input;
        }
    }
    return destination;
}
}
