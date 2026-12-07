#include "../platform/ptr32.h"
#include "renderer_texture_callers.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "core/series_profiles.h"
#endif
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error This recovered function requires MSVC x86.
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {

std::int32_t __cdecl format_006c4a91(char*, const char*, ...);

// server.exe 007536C8..007536CB.
static char texture_file_position_format[] = "|%d";
static constexpr auto format_position = format_006c4a91;
static constexpr auto image_table = texture_image_table_006f75d8;
static constexpr auto load_image = load_texture_image_005e9ca0;
#else
namespace nr2003::menus {

// NR2003.exe 00754660..63, existing writable four-byte format.
static char texture_file_position_format[] = "|%d";
static constexpr auto format_position = nr2003::core::format_006c4f81;
static constexpr auto image_table = texture_image_table_006f85d8;
static constexpr auto load_image = load_texture_image_005ea190;
#endif

#pragma runtime_checks("", off)
#if defined(NR2003_SERVER_FOREGROUND)
// server.exe 005D36C0..005D3887, 456 bytes. Keep late homes and original copy widths.
__declspec(noinline) std::uint32_t __cdecl load_texture_file_005d36c0(
#else
// NR2003.exe 005D3BB0..005D3D77, 456 bytes. Keep late homes and original copy widths.
__declspec(noinline) std::uint32_t __cdecl load_texture_file_005d3bb0(
#endif
    PapyFile*, void**, std::uint32_t, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Byte = std::uint8_t;
    auto* homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* initial_output = reinterpret_cast<void* volatile*>(homes[1]);
    void* volatile allocation;
    *initial_output = nullptr;
    Byte* image = nullptr;
    if (_memAlloc(const_cast<void**>(&allocation), 0x42) != 0) {
        image = static_cast<Byte*>(allocation);
        if (image) {
            *reinterpret_cast<volatile Word*>(image + 8) = 0;
            *reinterpret_cast<volatile Word*>(image + 4) = 1;
            for (Word offset = 0xC; offset <= 0x18; offset += 4)
                *reinterpret_cast<volatile Word*>(image + offset) = 0;
            *reinterpret_cast<volatile std::uint16_t*>(image + 0x24) = 1;
            *reinterpret_cast<volatile std::uint16_t*>(image + 0x26) = 1;
            *reinterpret_cast<volatile Word*>(image + 0x28) = 0;
            *reinterpret_cast<volatile Word*>(image + 0x30) = 0;
            *reinterpret_cast<volatile Byte*>(image + 0x34) = 0;
            *reinterpret_cast<volatile Word*>(image + 0x35) = 0;
            *reinterpret_cast<volatile Word*>(image + 0x3D) = 0;
            *reinterpret_cast<volatile Byte*>(image + 0x41) = 0;
            *reinterpret_cast<void** volatile*>(image) = image_table;
        }
    }
    auto* file = reinterpret_cast<PapyFile*>(homes[0]);
    const Word position = fileGetCurrentPosition(reinterpret_cast<::PapyFile*>(file));
    const auto short_name = nr::platform::ptr_to_u32(fileShortName(reinterpret_cast<::PapyFile*>(file)));
    Word name = short_name;
    bool owned = false;
    if (position != 0) {
        Word remaining = 0xFFFFFFFFu;
        Word source = short_name;
        do {
            const Byte byte = *reinterpret_cast<const volatile Byte*>(source++);
            --remaining;
            if (byte == 0) break;
        } while (remaining != 0);
        void* volatile suffix_allocation;
        const Word status = _memAlloc(const_cast<void**>(&suffix_allocation), ~remaining + 15u);
        const Word candidate = nr::platform::ptr_to_u32(suffix_allocation);
        name = candidate & (0u - static_cast<Word>(status != 0));
        if (name == 0) {
            const Word count = *reinterpret_cast<const volatile Word*>(image + 4) - 1u;
            *reinterpret_cast<volatile Word*>(image + 4) = count;
            if (static_cast<std::int32_t>(count) <= 0) {
                auto* table = *reinterpret_cast<void** volatile*>(image);
                using Destroy = void* (__thiscall*)(void*, Word);
                const auto destroy = *reinterpret_cast<Destroy volatile*>(table);
                destroy(image, 1);
            }
            return 0;
        }
        Word destination = name;
        source = short_name;
        for (;;) {
            const Byte byte = *reinterpret_cast<const volatile Byte*>(source++);
            *reinterpret_cast<volatile Byte*>(destination++) = byte;
            if (byte == 0) break;
        }
        char formatted[16];
        format_position(formatted, texture_file_position_format, position);
        Word count = 0;
        const Word suffix = nr::platform::ptr_to_u32(formatted);
        while (*reinterpret_cast<const volatile Byte*>(suffix + count++) != 0) {}
        destination = name;
        while (*reinterpret_cast<const volatile Byte*>(destination) != 0) ++destination;
        source = suffix;
        for (Word words = count >> 2u; words != 0; --words) {
            const Word word = *reinterpret_cast<const volatile Word*>(source);
            *reinterpret_cast<volatile Word*>(destination) = word;
            source += 4;
            destination += 4;
        }
        for (Word bytes = count & 3u; bytes != 0; --bytes) {
            const Byte byte = *reinterpret_cast<const volatile Byte*>(source++);
            *reinterpret_cast<volatile Byte*>(destination++) = byte;
        }
        owned = true;
        file = reinterpret_cast<PapyFile*>(homes[0]);
    }
    if (image) {
        const Word last = homes[4];
        const Word middle = homes[3];
        const Word first = homes[2];
        if (load_image(image, reinterpret_cast<void*>(middle),
                reinterpret_cast<const char*>(name), file, first, middle, last) == 1) {
            if (owned && name != 0) _memFree(reinterpret_cast<void*>(name));
            *reinterpret_cast<void* volatile*>(homes[1]) = image;
            return 1;
        }
        const Word count = *reinterpret_cast<const volatile Word*>(image + 4) - 1u;
        *reinterpret_cast<volatile Word*>(image + 4) = count;
        if (static_cast<std::int32_t>(count) <= 0) {
            auto* table = *reinterpret_cast<void** volatile*>(image);
            using Destroy = void* (__fastcall*)(void*, void*, Word);
            const auto destroy = *reinterpret_cast<Destroy volatile*>(table);
            destroy(image, table, 1);
        }
    }
    if (owned && name != 0) _memFree(reinterpret_cast<void*>(name));
    *reinterpret_cast<void* volatile*>(homes[1]) = nullptr;
    return 0;
}
#pragma runtime_checks("", restore)

}
