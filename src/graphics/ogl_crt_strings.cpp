#include "../platform/msvc_alias.h"
#if defined(NR2003_OGL_CHARACTER_ONLY)
#include "ogl_heap_selector.h"
#if !defined(__clang__) || !defined(_M_IX86)
#error Use Clang i386 for the selected character-search body.
#endif

namespace nr::graphics {

// rend_ogl.dll 1005C640..1005C6FB and shared return 1005C630..1005C634.
// The eleven bytes at 1005C635..1005C63F are unreachable alignment, not a body.
const char* __cdecl find_ogl_character_1005c640(const char* source, int character) {
    NR_ASSERT_LAYOUT_32((sizeof(void*) == 4), "");
    auto cursor = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(source));
    const auto target = static_cast<std::uint8_t>(character);
    while ((cursor & 3u) != 0) {
        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        ++cursor;
        if (byte == target) return reinterpret_cast<const char*>(cursor - 1u);
        if (byte == 0) return nullptr;
    }
    const std::uint32_t pair = target | (std::uint32_t{target} << 8);
    const std::uint32_t repeated = pair | (pair << 16);
    for (;;) {
        const auto word = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        const auto sum = word + 0x7efefeffu;
        const auto different = word ^ repeated;
        const auto match_mask = (~different ^ (different + 0x7efefeffu)) & 0x81010100u;
        const auto zero_mask = (~word ^ sum) & 0x81010100u;
        cursor += 4u;
        if (match_mask != 0) {
            // Native 1005C6B8 rereads the whole word before match-before-NUL tests.
            auto candidates = *reinterpret_cast<const volatile std::uint32_t*>(cursor - 4u);
            for (std::uint32_t byte = 0; byte != 4; ++byte) {
                const auto value = static_cast<std::uint8_t>(candidates);
                if (value == target) return reinterpret_cast<const char*>(cursor - 4u + byte);
                if (value == 0) return nullptr;
                candidates >>= 8;
            }
        } else if (zero_mask != 0) {
            // 1005C6A3..1005C6B0 rejects the high-bit-only false positive.
            if ((zero_mask & 0x01010100u) != 0 || (sum & 0x80000000u) == 0)
                return nullptr;
        }
    }
}

}
#else
#include "ogl_crt_error.h"
#include "ogl_profile_export_leaves.h"
#include "ogl_space_bridge_10059edb.h"
#include <intrin.h>

namespace nr::graphics {
namespace {

std::uint32_t read_word(const char* source) {
    return *reinterpret_cast<const volatile std::uint32_t*>(source);
}
template<class T> void write_value(char* destination, T value) {
    *reinterpret_cast<volatile T*>(destination) = value;
}
bool aligned(const char* address) {
    return (reinterpret_cast<std::uintptr_t>(address) & 3) == 0;
}
bool possible_zero(std::uint32_t word) {
    return ((~word ^ (word + 0x7efefeffu)) & 0x81010100u) != 0;
}
unsigned first_zero(std::uint32_t word) {
    for (unsigned byte = 0; byte < 4; ++byte)
        if (((word >> (byte * 8)) & 255) == 0) return byte;
    return 4;
}
// Shared original copy tail 1005FF41..1005FFBF, not another recovered body.
void copy_tail(char* destination, const char* source) {
    while (!aligned(source)) {
        const char byte = *reinterpret_cast<const volatile char*>(source++);
        *reinterpret_cast<volatile char*>(destination) = byte;
        if (!byte) return;
        ++destination;
    }
    for (;;) {
        const auto candidate = read_word(source);
        const auto mask = possible_zero(candidate);
        const auto word = read_word(source);
        source += 4;
        const auto zero = mask ? first_zero(word) : 4;
        if (zero == 0) { *reinterpret_cast<volatile char*>(destination) = 0; return; }
        if (zero == 1) { write_value(destination, static_cast<std::uint16_t>(word)); return; }
        if (zero == 2) {
            write_value(destination, static_cast<std::uint16_t>(word));
            *reinterpret_cast<volatile char*>(destination + 2) = 0;
            return;
        }
        write_value(destination, word);
        if (zero == 3) return;
        destination += 4;
    }
}
void zero_tail(char* destination, std::uint32_t count) {
    while (count && !aligned(destination)) { *reinterpret_cast<volatile char*>(destination++) = 0; --count; }
    while (count >= 4) { write_value(destination, std::uint32_t{0}); destination += 4; count -= 4; }
    while (count--) *reinterpret_cast<volatile char*>(destination++) = 0;
}

}

// rend_ogl.dll 1005FED0, 7-byte entry plus the shared 125-byte copy tail.
char* __cdecl ogl_strcpy_1005fed0(char* destination, const char* source) {
    copy_tail(destination, source);
    return destination;
}

// rend_ogl.dll 1005FEE0, 224 bytes including the shared copy tail.
char* __cdecl ogl_strcat_1005fee0(char* destination, const char* source) {
    char* cursor = destination;
    while (!aligned(cursor)) {
        if (!*reinterpret_cast<const volatile char*>(cursor)) { copy_tail(cursor, source); return destination; }
        ++cursor;
    }
    for (;;) {
        const auto word = read_word(cursor);
        const auto zero = possible_zero(word) ? first_zero(read_word(cursor)) : 4;
        if (zero != 4) { copy_tail(cursor + zero, source); return destination; }
        cursor += 4;
    }
}

// rend_ogl.dll 1005D2D0, 123 bytes.
std::uint32_t __cdecl ogl_strlen_1005d2d0(const char* source) {
    const char* cursor = source;
    while (!aligned(cursor)) {
        if (!*reinterpret_cast<const volatile char*>(cursor)) return static_cast<std::uint32_t>(cursor - source);
        ++cursor;
    }
    for (;;) {
        const auto word = read_word(cursor);
        const auto zero = possible_zero(word) ? first_zero(read_word(cursor)) : 4;
        if (zero != 4) return static_cast<std::uint32_t>(cursor + zero - source);
        cursor += 4;
    }
}

// rend_ogl.dll 10059C00, 254 bytes.
// Public arguments remain live; native source and count cursors do not overwrite them.
#pragma optimize("", off)
char* __cdecl ogl_strncpy_10059c00(char* volatile destination, const char* volatile source, std::uint32_t volatile count) {
    auto remaining = count;
    auto* input = source;
    char* cursor = destination;
    while (remaining && !aligned(input)) {
        const char byte = *reinterpret_cast<const volatile char*>(input++);
        *reinterpret_cast<volatile char*>(cursor++) = byte;
        --remaining;
        if (!byte) { zero_tail(cursor, remaining); return destination; }
    }
    while (remaining >= 4) {
        const auto candidate = read_word(input);
        const auto mask = possible_zero(candidate);
        const auto word = read_word(input);
        input += 4;
        const auto zero = mask ? first_zero(word) : 4;
        if (zero != 4) {
            const auto padded = zero == 0 ? 0u : word & ((1u << (zero * 8)) - 1);
            write_value(cursor, padded);
            // Native 10059CDF..10059CF4 keeps word padding even for an unaligned destination.
            cursor += 4;
            remaining -= 4;
            while (remaining >= 4) {
                write_value(cursor, std::uint32_t{0});
                cursor += 4;
                remaining -= 4;
            }
            while (remaining) {
                *reinterpret_cast<volatile char*>(cursor++) = 0;
                --remaining;
            }
            return destination;
        }
        write_value(cursor, word);
        cursor += 4;
        remaining -= 4;
    }
    while (remaining) {
        const char byte = *reinterpret_cast<const volatile char*>(input++);
        *reinterpret_cast<volatile char*>(cursor++) = byte;
        --remaining;
        if (!byte) { zero_tail(cursor, remaining); break; }
    }
    return destination;
}
#pragma optimize("", on)

}

// rend_ogl.dll 10015660..100156D0, 113 bytes. Export ordinal 18, ?ParseString@@YAXPAD0I@Z.
// Ordinary Win32 entry requires clear DF and flat ES. Count zero still writes destination-1.
#pragma optimize("", off)
void __cdecl ParseString(char*, char*, unsigned int) {
    const auto* const homes = static_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1;
    auto input = homes[0];
    if (input == 0) return;
    const auto output = homes[1];
    if (output == 0) return;
    if (*reinterpret_cast<const volatile std::uint8_t*>(input) != 0) {
        for (;;) {
            const auto character = *reinterpret_cast<const volatile std::int8_t*>(input);
            if (nr::graphics::classify_ogl_space_10059edb(character) == 0) break;
            const auto next = *reinterpret_cast<const volatile std::uint8_t*>(input + 1u);
            ++input;
            if (next == 0) break;
        }
    }
    const auto count = homes[2];
    nr::graphics::ogl_strncpy_10059c00(reinterpret_cast<char*>(output),
        reinterpret_cast<const char*>(input), count);
    *reinterpret_cast<volatile std::uint8_t*>(output + count - 1u) = 0;
    auto cursor = output;
    auto remaining = 0xffffffffu;
    while (remaining != 0) {
        --remaining;
        const auto character = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
        ++cursor;
        if (character == 0) break;
    }
    auto index = ~remaining - 2u;
    while ((index & 0x80000000u) == 0) {
        const auto character = *reinterpret_cast<const volatile std::int8_t*>(output + index);
        if (nr::graphics::classify_ogl_space_10059edb(character) == 0) break;
        *reinterpret_cast<volatile std::uint8_t*>(output + index) = 0;
        --index;
    }
}
#pragma optimize("", on)
#endif
