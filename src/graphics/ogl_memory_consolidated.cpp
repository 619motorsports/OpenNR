#include "ogl_small_lifetime.h"
#include "ogl_heap_realloc.h"
#include "ogl_text_wrappers.h"

// === src/graphics/ogl_memory_move.cpp ===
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

// === src/graphics/ogl_memory_copy.cpp ===
namespace nr::graphics {
// rend_ogl.dll 10061590; 664 code bytes, 120 table bytes, 37 padding bytes.
void* __cdecl copy_ogl_memory_10061590(void* destination, const void* source, std::uint32_t count) {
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

// === src/graphics/ogl_memory_fill.cpp ===
namespace nr::graphics {

// rend_ogl.dll 1005FFC0..10060017, 88 bytes. Return the public destination word after all writes.
#pragma optimize("g",off)
__declspec(noinline) void* __cdecl zero_ogl_memory_1005ffc0(
    void* volatile destination_home, int volatile value_home, std::uint32_t volatile count_home) {
    using U = std::uint32_t;
    U remaining = count_home;
    U cursor = reinterpret_cast<U>(destination_home);
    if (remaining != 0) {
        const U byte = *reinterpret_cast<const volatile std::uint8_t*>(&value_home);
        if (remaining >= 4) {
            U leading = (0u - cursor) & 3u;
            remaining -= leading;
            while (leading != 0) {
                *reinterpret_cast<volatile std::uint8_t*>(cursor) = static_cast<std::uint8_t>(byte);
                ++cursor;
                --leading;
            }
            const U pair = (byte << 8) + byte;
            const U pattern = (pair << 16) + pair;
            U words = remaining >> 2;
            remaining &= 3u;
            while (words != 0) {
                *reinterpret_cast<volatile U*>(cursor) = pattern;
                cursor += 4;
                --words;
            }
        }
        while (remaining != 0) {
            *reinterpret_cast<volatile std::uint8_t*>(cursor) = static_cast<std::uint8_t>(byte);
            ++cursor;
            --remaining;
        }
    }
    return destination_home;
}
#pragma optimize("",on)

}
#pragma optimize("", on)
