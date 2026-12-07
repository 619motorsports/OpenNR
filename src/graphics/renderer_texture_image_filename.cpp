#include "../platform/ptr32.h"
#include "renderer_texture_image.h"
#include "core/crt_strings.h"
#include <intrin.h>

using nr2003::core::find_last_character_006c5b20;

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 0075443C and 0075443E.
static char texture_path_fallback_0075443c[] = "\\";
static char texture_directory_fallback_0075443e[] = "\\";
static constexpr auto path_fallback = texture_path_fallback_0075443c;
static constexpr auto directory_fallback = texture_directory_fallback_0075443e;
#else
namespace nr2003::menus {

// NR2003.exe 007553D4..D5, existing writable two-byte fallback.
static char texture_path_fallback_007553d4[] = "\\";
// NR2003.exe 007553D6..D7, existing writable two-byte fallback.
static char texture_directory_fallback_007553d6[] = "\\";
static constexpr auto path_fallback = texture_path_fallback_007553d4;
static constexpr auto directory_fallback = texture_directory_fallback_007553d6;
#endif

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E9250..005E935A.
__declspec(noinline) char* __cdecl read_texture_header_005e9250(
#else
// NR2003.exe 005E9740..005E984A, 267 bytes. Keep the late path home and suffix copy widths.
__declspec(noinline) char* __cdecl read_texture_header_005e9740(
#endif
    PapyFile*, const char*, std::uint32_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    char copied_name[0x404];
    const Word copied = nr::platform::ptr_to_u32(copied_name);
    Word source = nr::platform::ptr_to_u32(::fileName(reinterpret_cast<::PapyFile*>(homes[0])));
    Word destination = copied;
    for (;;) {
        const Byte byte = *reinterpret_cast<const volatile Byte*>(source);
        ++source;
        *reinterpret_cast<volatile Byte*>(destination) = byte;
        ++destination;
        if (byte == 0) break;
    }
    Word length = 0;
    while (*reinterpret_cast<const volatile Byte*>(copied + length) != 0) ++length;
    Word prefix = nr::platform::ptr_to_u32(path_fallback);
    if (static_cast<std::int32_t>(length - 1u) > 0) {
        const Word home = nr::platform::ptr_to_u32(::fileGetHomeDir());
        Word index = 0;
        if (*reinterpret_cast<const volatile Byte*>(copied) != 0) {
            for (;;) {
                const Byte byte = *reinterpret_cast<const volatile Byte*>(home + index);
                if (byte == 0) break;
                if (*reinterpret_cast<const volatile Byte*>(copied + index) != byte) break;
                const Byte next = *reinterpret_cast<const volatile Byte*>(copied + index + 1u);
                ++index;
                if (next == 0) break;
            }
        }
        if (*reinterpret_cast<const volatile Byte*>(copied + index) == '\\') ++index;
        prefix = copied + index;
        if (prefix == 0) prefix = nr::platform::ptr_to_u32(path_fallback);
    }
    length = 0;
    while (*reinterpret_cast<const volatile Byte*>(prefix + length) != 0) ++length;
    void* volatile allocation;
    if (::_memAlloc(const_cast<void**>(&allocation), length + 12u) == 0) return nullptr;
    const Word output = nr::platform::ptr_to_u32(allocation);
    if (output == 0) return nullptr;
    source = prefix;
    destination = output;
    for (;;) {
        const Byte byte = *reinterpret_cast<const volatile Byte*>(source);
        *reinterpret_cast<volatile Byte*>(destination) = byte;
        ++source;
        ++destination;
        if (byte == 0) break;
    }
    const Word suffix = nr::platform::ptr_to_u32(find_last_character_006c5b20(reinterpret_cast<const char*>(homes[1]), '|'));
    if (suffix != 0) {
        Word count = 1;
        while (*reinterpret_cast<const volatile Byte*>(suffix + count - 1u) != 0) ++count;
        destination = output;
        while (*reinterpret_cast<const volatile Byte*>(destination) != 0) ++destination;
        source = suffix;
        for (Word words = count >> 2u; words != 0; --words) {
            const Word word = *reinterpret_cast<const volatile Word*>(source);
            *reinterpret_cast<volatile Word*>(destination) = word;
            source += 4u;
            destination += 4u;
        }
        for (Word bytes = count & 3u; bytes != 0; --bytes) {
            const Byte byte = *reinterpret_cast<const volatile Byte*>(source);
            *reinterpret_cast<volatile Byte*>(destination) = byte;
            ++source;
            ++destination;
        }
    }
    return reinterpret_cast<char*>(output);
}
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
// Server 005E9360..005E9501.
__declspec(noinline) std::uint32_t __fastcall prepare_texture_names_005e9360(
#else
// NR2003.exe 005E9850..005E99F1, 418 bytes. Keep reused output cell and full final difference.
__declspec(noinline) std::uint32_t __fastcall prepare_texture_names_005e9850(
#endif
    void* object, void*, PapyFile*, const char*) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    const Word self = nr::platform::ptr_to_u32(object);
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* volatile output_cell = object;
    Word prefix = 0;
    char copied_name[0x404];
    const Word copied = nr::platform::ptr_to_u32(copied_name);
    const Word old_name = *reinterpret_cast<const volatile Word*>(self + 0x10u);
    if (old_name) _memFree(reinterpret_cast<void*>(old_name));
    const Word old_directory = *reinterpret_cast<const volatile Word*>(self + 0x14u);
    if (old_directory) _memFree(reinterpret_cast<void*>(old_directory));
    const Word file = homes[0];
    *reinterpret_cast<volatile Word*>(self + 0x10u) = 0;
    *reinterpret_cast<volatile Word*>(self + 0x14u) = 0;
    Word source = nr::platform::ptr_to_u32(::fileName(reinterpret_cast<::PapyFile*>(file)));
    Word destination = copied;
    for (;;) {
        const Byte byte = *reinterpret_cast<const volatile Byte*>(source);
        ++source;
        *reinterpret_cast<volatile Byte*>(destination) = byte;
        ++destination;
        if (byte == 0) break;
    }
    Word length = 0;
    while (*reinterpret_cast<const volatile Byte*>(copied + length) != 0) ++length;
    if (static_cast<std::int32_t>(length - 1u) > 0) {
        const Word home = nr::platform::ptr_to_u32(::fileGetHomeDir());
        Word index = 0;
        if (*reinterpret_cast<const volatile Byte*>(copied) != 0) {
            for (;;) {
                const Byte byte = *reinterpret_cast<const volatile Byte*>(home + index);
                if (byte == 0) break;
                if (*reinterpret_cast<const volatile Byte*>(copied + index) != byte) break;
                const Byte next = *reinterpret_cast<const volatile Byte*>(copied + index + 1u);
                ++index;
                if (next == 0) break;
            }
        }
        if (*reinterpret_cast<const volatile Byte*>(copied + index) == '\\') ++index;
        prefix = copied + index;
    }
    length = 0;
    while (*reinterpret_cast<const volatile Byte*>(copied + length) != 0) ++length;
    Word name_index = length - 1u;
    const Word path = homes[1];
    if (static_cast<std::int32_t>(name_index) > 0) {
        length = 0;
        while (*reinterpret_cast<const volatile Byte*>(path + length) != 0) ++length;
        Word path_index = length - 1u;
        const Word separator = nr::platform::ptr_to_u32(
            find_last_character_006c5b20(reinterpret_cast<const char*>(path), '|'));
        if (separator) path_index = separator - path - 1u;
        while (static_cast<std::int32_t>(path_index) >= 0) {
            const Byte from_name = *reinterpret_cast<const volatile Byte*>(copied + name_index);
            const Byte from_path = *reinterpret_cast<const volatile Byte*>(path + path_index);
            if (from_name != from_path) break;
            --name_index;
            --path_index;
            if (static_cast<std::int32_t>(name_index) < 0) break;
        }
        if (static_cast<std::int32_t>(name_index) > 0) {
            const Byte byte = *reinterpret_cast<const volatile Byte*>(copied + name_index);
            if (byte == '\\') *reinterpret_cast<volatile Byte*>(copied + name_index) = 0;
        }
    }
    if (prefix == 0) prefix = nr::platform::ptr_to_u32(directory_fallback);
    length = 0;
    while (*reinterpret_cast<const volatile Byte*>(prefix + length) != 0) ++length;
    const auto directory_status = ::_memAlloc(const_cast<void**>(&output_cell), length + 1u);
    const Word directory_cell = nr::platform::ptr_to_u32(output_cell);
    const Word directory = (0u - static_cast<Word>(directory_status != 0)) & directory_cell;
    *reinterpret_cast<volatile Word*>(self + 0x14u) = directory;
    source = prefix;
    Word difference = directory - prefix;
    for (;;) {
        const Byte byte = *reinterpret_cast<const volatile Byte*>(source);
        *reinterpret_cast<volatile Byte*>(source + difference) = byte;
        ++source;
        if (byte == 0) break;
    }
    length = 0;
    while (*reinterpret_cast<const volatile Byte*>(path + length) != 0) ++length;
    const auto name_status = ::_memAlloc(const_cast<void**>(&output_cell), length + 1u);
    const Word name_cell = nr::platform::ptr_to_u32(output_cell);
    const Word name = (0u - static_cast<Word>(name_status != 0)) & name_cell;
    *reinterpret_cast<volatile Word*>(self + 0x10u) = name;
    difference = name - path;
    source = path;
    for (;;) {
        const Byte byte = *reinterpret_cast<const volatile Byte*>(source);
        *reinterpret_cast<volatile Byte*>(source + difference) = byte;
        ++source;
        if (byte == 0) break;
    }
    return difference;
}
#pragma runtime_checks("", restore)

}
