#include "rts_profile_native_error.h"

namespace nr::physics {
namespace {

bool aligned(const void* pointer) {
    return (reinterpret_cast<std::uintptr_t>(pointer) & 3) == 0;
}

bool possible_zero(std::uint32_t word) {
    return ((~word ^ (word + 0x7efefeff)) & 0x81010100) != 0;
}

// Shared original strcpy/strcat tail 0x1001cb61..0x1001cbdf. No new recovered entry.
char* copy_tail(char* result, char* destination, const char* source) {
    while (!aligned(source)) {
        const char byte = *reinterpret_cast<const volatile char*>(source++);
        if (byte == 0) {
            *reinterpret_cast<volatile char*>(destination) = byte;
            return result;
        }
        *reinterpret_cast<volatile char*>(destination++) = byte;
    }
    for (;;) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(source);
        const auto word = *reinterpret_cast<const volatile std::uint32_t*>(source);
        source += 4;
        if (possible_zero(probe)) {
            if ((word & 0xff) == 0) {
                *reinterpret_cast<volatile char*>(destination) = static_cast<char>(word);
                return result;
            }
            if ((word & 0xff00) == 0) {
                *reinterpret_cast<volatile std::uint16_t*>(destination) = static_cast<std::uint16_t>(word);
                return result;
            }
            if ((word & 0xff0000) == 0) {
                *reinterpret_cast<volatile std::uint16_t*>(destination) = static_cast<std::uint16_t>(word);
                *reinterpret_cast<volatile char*>(destination + 2) = 0;
                return result;
            }
            if ((word & 0xff000000) == 0) {
                *reinterpret_cast<volatile std::uint32_t*>(destination) = word;
                return result;
            }
        }
        *reinterpret_cast<volatile std::uint32_t*>(destination) = word;
        destination += 4;
    }
}

}

// rts.dll 0x10019db0, 123 bytes (strlen). Retain the original aligned word probes.
std::uint32_t __cdecl rts_strlen(const char* source) {
    const char* cursor = source;
    while (!aligned(cursor)) {
        if (*reinterpret_cast<const volatile char*>(cursor++) == 0) {
            return static_cast<std::uint32_t>(cursor - source - 1);
        }
    }
    for (;;) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        cursor += 4;
        if (possible_zero(probe)) {
            const auto word = *reinterpret_cast<const volatile std::uint32_t*>(cursor - 4);
            if ((word & 0xff) == 0) return static_cast<std::uint32_t>(cursor - source - 4);
            if ((word & 0xff00) == 0) return static_cast<std::uint32_t>(cursor - source - 3);
            if ((word & 0xff0000) == 0) return static_cast<std::uint32_t>(cursor - source - 2);
            if ((word & 0xff000000) == 0) return static_cast<std::uint32_t>(cursor - source - 1);
        }
    }
}

// rts.dll 0x1001caf0, 7-byte strcpy entry jumps into the shared strcat copy tail.
char* __cdecl rts_strcpy(char* destination, const char* source) {
    return copy_tail(destination, destination, source);
}

// rts.dll 0x1001cb00, 224 bytes (strcat), including the shared copy tail.
char* __cdecl rts_strcat(char* destination, const char* source) {
    char* cursor = destination;
    while (!aligned(cursor)) {
        if (*reinterpret_cast<const volatile char*>(cursor++) == 0) {
            return copy_tail(destination, cursor - 1, source);
        }
    }
    for (;;) {
        const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(cursor);
        cursor += 4;
        if (possible_zero(probe)) {
            const auto word = *reinterpret_cast<const volatile std::uint32_t*>(cursor - 4);
            if ((word & 0xff) == 0) return copy_tail(destination, cursor - 4, source);
            if ((word & 0xff00) == 0) return copy_tail(destination, cursor - 3, source);
            if ((word & 0xff0000) == 0) return copy_tail(destination, cursor - 2, source);
            if ((word & 0xff000000) == 0) return copy_tail(destination, cursor - 1, source);
        }
    }
}

// rts.dll 0x10016800, 254 bytes (strncpy). Word loads occur only with four bytes left.
char* __cdecl rts_strncpy(char* destination, const char* source, std::uint32_t count) {
    char* cursor = destination;
    bool padding = false;
    while (count != 0 && !aligned(source)) {
        const char byte = *reinterpret_cast<const volatile char*>(source++);
        *reinterpret_cast<volatile char*>(cursor++) = byte;
        --count;
        if (count == 0) return destination;
        if (byte == 0) {
            padding = true;
            while (count != 0 && !aligned(cursor)) {
                *reinterpret_cast<volatile char*>(cursor++) = 0;
                --count;
            }
            break;
        }
    }
    while (count >= 4) {
        std::uint32_t word = 0;
        if (!padding) {
            const auto probe = *reinterpret_cast<const volatile std::uint32_t*>(source);
            word = *reinterpret_cast<const volatile std::uint32_t*>(source);
            source += 4;
            if (possible_zero(probe)) {
                if ((word & 0xff) == 0) { word = 0; padding = true; }
                else if ((word & 0xff00) == 0) { word &= 0xff; padding = true; }
                else if ((word & 0xff0000) == 0) { word &= 0xffff; padding = true; }
                else if ((word & 0xff000000) == 0) { padding = true; }
            }
        }
        *reinterpret_cast<volatile std::uint32_t*>(cursor) = word;
        cursor += 4;
        count -= 4;
    }
    while (count != 0) {
        const char byte = padding ? 0 : *reinterpret_cast<const volatile char*>(source++);
        *reinterpret_cast<volatile char*>(cursor++) = byte;
        if (byte == 0) padding = true;
        --count;
    }
    return destination;
}

}
