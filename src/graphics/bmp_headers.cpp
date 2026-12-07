#include "main_bitmap.h"
#include "runtime/rts.h"
#include <intrin.h>

#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86 inline assembly.
#endif

__declspec(dllimport) success __cdecl _fileReadUint32(::PapyFile*, unsigned long*);
__declspec(dllimport) success __cdecl _fileReadInt32(::PapyFile*, long*);
__declspec(dllimport) success __cdecl fileReadUint8(::PapyFile*, unsigned char*);
__declspec(dllimport) success __cdecl fileSeekFromCurrent(::PapyFile*, long);

namespace nr2003::menus {

#pragma runtime_checks("", off)
#pragma optimize("", off)
// Main 005D5AF0..005D5B5C. Capture the output before the file home.
__declspec(noinline) std::uint32_t __cdecl read_bitmap_header_005d5af0(PapyFile*, BitmapFileHeader*) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word output = homes[1];
    auto* file = reinterpret_cast<::PapyFile*>(homes[0]);
    if (fileReadUint16(file, reinterpret_cast<unsigned short*>(output)) == 0) return 0;
    if (_fileReadUint32(file, reinterpret_cast<unsigned long*>(output + 2u)) == 0) return 0;
    if (fileReadUint16(file, reinterpret_cast<unsigned short*>(output + 6u)) == 0) return 0;
    if (fileReadUint16(file, reinterpret_cast<unsigned short*>(output + 8u)) == 0) return 0;
    return _fileReadUint32(file, reinterpret_cast<unsigned long*>(output + 10u)) != 0 ? 1u : 0u;
}

// Main 005D5B60..005D5D91. The original output home also receives signed WORD values.
__declspec(noinline) std::uint32_t __cdecl read_bitmap_info_005d5b60(PapyFile*, BitmapInfo*) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    auto* file = reinterpret_cast<::PapyFile*>(homes[0]);
    const Word output = homes[1];
    for (Word offset = 0; offset != 40u; offset += 4u)
        *reinterpret_cast<volatile Word*>(output + offset) = 0;
    if (_fileReadUint32(file, reinterpret_cast<unsigned long*>(output)) == 0) return 0;
    const Word initial_size = *reinterpret_cast<const volatile Word*>(output);
    const bool small = initial_size <= 12u;
    Word consumed;
    if (small) {
        if (fileReadInt16(file, reinterpret_cast<short*>(const_cast<Word*>(homes + 1))) == 0) return 0;
        const auto value = *reinterpret_cast<const volatile std::int16_t*>(homes + 1);
        *reinterpret_cast<volatile Word*>(output + 4u) = static_cast<Word>(static_cast<std::int32_t>(value));
        consumed = 6;
    } else {
        if (_fileReadInt32(file, reinterpret_cast<long*>(output + 4u)) == 0) return 0;
        consumed = 8;
    }
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (small) {
        if (fileReadInt16(file, reinterpret_cast<short*>(const_cast<Word*>(homes + 1))) == 0) return 0;
        const auto value = *reinterpret_cast<const volatile std::int16_t*>(homes + 1);
        *reinterpret_cast<volatile Word*>(output + 8u) = static_cast<Word>(static_cast<std::int32_t>(value));
        consumed += 2;
    } else {
        if (_fileReadInt32(file, reinterpret_cast<long*>(output + 8u)) == 0) return 0;
        consumed += 4;
    }
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (fileReadUint16(file, reinterpret_cast<unsigned short*>(output + 12u)) == 0) return 0;
    consumed += 2;
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (fileReadUint16(file, reinterpret_cast<unsigned short*>(output + 14u)) == 0) return 0;
    consumed += 2;
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (_fileReadUint32(file, reinterpret_cast<unsigned long*>(output + 16u)) == 0) return 0;
    consumed += 4;
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (_fileReadUint32(file, reinterpret_cast<unsigned long*>(output + 20u)) == 0) return 0;
    consumed += 4;
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (_fileReadInt32(file, reinterpret_cast<long*>(output + 24u)) == 0) return 0;
    consumed += 4;
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (_fileReadInt32(file, reinterpret_cast<long*>(output + 28u)) == 0) return 0;
    consumed += 4;
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (_fileReadUint32(file, reinterpret_cast<unsigned long*>(output + 32u)) == 0) return 0;
    consumed += 4;
    if (consumed >= *reinterpret_cast<const volatile Word*>(output)) return 1;
    if (_fileReadUint32(file, reinterpret_cast<unsigned long*>(output + 36u)) == 0) return 0;
    consumed += 4;
    const Word current_size = *reinterpret_cast<const volatile Word*>(output);
    if (consumed >= current_size) return 1;
    return fileSeekFromCurrent(file, static_cast<long>(current_size - consumed)) != 0 ? 1u : 0u;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

#pragma runtime_checks("", off)
#pragma optimize("", off)
// Main 005D5DA0..005D5E39. Alpha is written before the late file capture.
__declspec(noinline) std::uint32_t __cdecl read_bitmap_color_005d5da0(PapyFile*, void*, std::int32_t) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word width = homes[2];
    const Word output = homes[1];
    *reinterpret_cast<volatile std::uint8_t*>(output + 3u) = 0xff;
    if (width == 0) return 1;
    auto* file = reinterpret_cast<::PapyFile*>(homes[0]);
    if (fileReadUint8(file, reinterpret_cast<unsigned char*>(output)) == 0) return 0;
    if (width == 1) return 1;
    if (fileReadUint8(file, reinterpret_cast<unsigned char*>(output + 1u)) == 0) return 0;
    if (width == 2) return 1;
    if (fileReadUint8(file, reinterpret_cast<unsigned char*>(output + 2u)) == 0) return 0;
    if (width == 3) return 1;
    return fileSeekFromCurrent(file, static_cast<long>(width - 3u)) != 0 ? 1u : 0u;
}

// Main 005D5E40..005D5E81. Reload the original file home for each color.
__declspec(noinline) std::int32_t __cdecl read_bitmap_palette_005d5e40(PapyFile*, void*, std::int32_t, std::uint32_t) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto count = static_cast<std::int32_t>(homes[2]);
    if (count <= 0) return 1;
    Word output = homes[1];
    const Word width = homes[3];
    Word index = 0;
    do {
        auto* file = reinterpret_cast<PapyFile*>(homes[0]);
        if (read_bitmap_color_005d5da0(file, reinterpret_cast<void*>(output), static_cast<std::int32_t>(width)) == 0) return 0;
        ++index;
        output += 4u;
    } while (static_cast<std::int32_t>(index) < count);
    return 1;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

}
