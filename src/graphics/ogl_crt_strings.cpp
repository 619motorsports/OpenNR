#include "ogl_crt_error.h"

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
// shortcut: MSVC reuses live arguments under /O2; use the native frame if copy cost becomes material.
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
            zero_tail(cursor + 4, remaining - 4);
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
