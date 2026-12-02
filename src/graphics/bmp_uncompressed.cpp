#include "main_bitmap.h"
#include "pixels.h"
#include "runtime/rts.h"
#include <intrin.h>

__declspec(dllimport) success __cdecl _fileReadUint32(::PapyFile*, unsigned long*);
__declspec(dllimport) success __cdecl _fileReadInt32(::PapyFile*, long*);
__declspec(dllimport) success __cdecl fileReadUint8(::PapyFile*, unsigned char*);
__declspec(dllimport) success __cdecl fileSeekFromCurrent(::PapyFile*, long);

namespace nr2003::menus {

namespace {

std::uint32_t copy_palette_color(const void* palette, std::uint32_t index) {
    std::uint32_t color = 0;
    const auto* entry = static_cast<const std::uint8_t*>(palette) + index * 4u;
    reinterpret_cast<BitmapColorView*>(&color)->copy_bitmap_color_00446e70(entry);
    return color;
}

} // namespace

// NR2003.exe 0x005d5e90. See docs/graphics.md.
std::int32_t __cdecl decode_bitmap_1_005d5e90(
    PapyFile* file, void* surface_ptr, void* palette, std::int32_t bottom_up) {
    auto* surface = static_cast<nr::graphics::PixelSurface*>(surface_ptr);
    auto* raw_file = reinterpret_cast<::PapyFile*>(file);
    const std::int32_t width = surface->width;
    const std::int32_t height = surface->height;
    const bool flip_y = static_cast<std::uint8_t>(bottom_up) != 0;

    const std::int32_t rem = width % 32;
    long padding = 0;
    if (rem != 0 && rem <= 24) {
        if (rem <= 8) {
            padding = 3;
        } else if (rem <= 16) {
            padding = 2;
        } else {
            padding = 1;
        }
    }

    for (std::int32_t remaining_rows = height; remaining_rows > 0; --remaining_rows) {
        const std::int32_t dest_y = flip_y ? (remaining_rows - 1) : (height - remaining_rows);
        std::int32_t x = 0;
        for (std::int32_t remaining_cols = width; remaining_cols > 0; remaining_cols -= 8) {
            unsigned char byte = 0;
            if (fileReadUint8(raw_file, &byte) == 0) {
                return 0;
            }
            const std::int32_t count = remaining_cols < 8 ? remaining_cols : 8;
            for (std::int32_t bit = 0; bit < count; ++bit) {
                const std::uint32_t index =
                    (byte & static_cast<unsigned char>(1u << (7 - bit))) != 0 ? 1u : 0u;
                write_bitmap_color_005d7500(
                    surface, nullptr, copy_palette_color(palette, index), x, dest_y);
                ++x;
            }
        }
        if (padding != 0 && fileSeekFromCurrent(raw_file, padding) == 0) {
            return 0;
        }
    }
    return 1;
}

// NR2003.exe 0x005d6220. See docs/graphics.md.
std::int32_t __cdecl decode_bitmap_4_005d6220(
    PapyFile* file, void* surface_ptr, void* palette, std::int32_t bottom_up) {
    auto* surface = static_cast<nr::graphics::PixelSurface*>(surface_ptr);
    auto* raw_file = reinterpret_cast<::PapyFile*>(file);
    const std::int32_t width = surface->width;
    const std::int32_t height = surface->height;
    const bool flip_y = static_cast<std::uint8_t>(bottom_up) != 0;

    const std::int32_t rem = width % 8;
    long padding = 0;
    if (rem != 0 && rem <= 6) {
        if (rem <= 2) {
            padding = 3;
        } else if (rem <= 4) {
            padding = 2;
        } else {
            padding = 1;
        }
    }

    for (std::int32_t remaining_rows = height; remaining_rows > 0; --remaining_rows) {
        const std::int32_t dest_y = flip_y ? (remaining_rows - 1) : (height - remaining_rows);
        std::int32_t x = 0;
        for (std::int32_t remaining_cols = width; remaining_cols > 0; remaining_cols -= 2) {
            unsigned char byte = 0;
            if (fileReadUint8(raw_file, &byte) == 0) {
                return 0;
            }
            write_bitmap_color_005d7500(
                surface, nullptr, copy_palette_color(palette, static_cast<std::uint32_t>(byte) >> 4), x, dest_y);
            if (remaining_cols > 1) {
                write_bitmap_color_005d7500(
                    surface, nullptr, copy_palette_color(palette, static_cast<std::uint32_t>(byte) & 0x0fu), x + 1, dest_y);
            }
            x += 2;
        }
        if (padding != 0 && fileSeekFromCurrent(raw_file, padding) == 0) {
            return 0;
        }
    }
    return 1;
}

// NR2003.exe 0x005d65b0. See docs/graphics.md.
std::int32_t __cdecl decode_bitmap_8_005d65b0(
    PapyFile* file, void* surface_ptr, void* palette, std::int32_t bottom_up) {
    auto* surface = static_cast<nr::graphics::PixelSurface*>(surface_ptr);
    auto* raw_file = reinterpret_cast<::PapyFile*>(file);
    const std::int32_t width = surface->width;
    const std::int32_t height = surface->height;
    const bool flip_y = static_cast<std::uint8_t>(bottom_up) != 0;

    const std::int32_t rem = width % 4;
    const long padding = rem == 0 ? 0 : static_cast<long>(4 - rem);

    for (std::int32_t remaining_rows = height; remaining_rows > 0; --remaining_rows) {
        const std::int32_t dest_y = flip_y ? (remaining_rows - 1) : (height - remaining_rows);
        for (std::int32_t x = 0; x < width; ++x) {
            unsigned char byte = 0;
            if (fileReadUint8(raw_file, &byte) == 0) {
                return 0;
            }
            write_bitmap_color_005d7500(
                surface, nullptr, copy_palette_color(palette, byte), x, dest_y);
        }
        if (padding != 0 && fileSeekFromCurrent(raw_file, padding) == 0) {
            return 0;
        }
    }
    return 1;
}

#pragma runtime_checks("", off)
#pragma optimize("", off)
// Main 005D68A0..005D6B50. The original surface home receives each color.
__declspec(noinline) __declspec(safebuffers) std::int32_t __cdecl decode_bitmap_24_005d68a0(PapyFile*, void*, std::int32_t) {
    using Word = std::uint32_t;
    const auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto* surface = reinterpret_cast<const volatile Word*>(homes[1]);
    const auto width = static_cast<std::int32_t>(surface[1]);
    const Word height = surface[2];
    const Word padding = static_cast<Word>(width % 4);
    if (static_cast<std::int32_t>(height) <= 0) return 1;
    std::uint8_t incoming[4];
    volatile std::uint8_t converted[4];
    Word remaining_rows = height;
    do {
        if (width > 0) {
            Word column = 0;
            do {
                auto* file = reinterpret_cast<PapyFile*>(homes[0]);
                if (read_bitmap_color_005d5da0(file, incoming, 3) == 0) return 0;
                const auto reverse = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
                const Word row = reverse ? remaining_rows - 1u : height - remaining_rows;
                reinterpret_cast<BitmapColorView*>(const_cast<Word*>(homes + 1))->copy_bitmap_color_00446e70(incoming);
                const Word format = surface[0];
                if (format >= 3u && format <= 9u) {
                    reinterpret_cast<BitmapColorView*>(const_cast<std::uint8_t*>(converted))->copy_bitmap_color_00446e70(const_cast<const Word*>(homes + 1));
                    if (format == 6u) {
                        Word destination = surface[3] * row;
                        destination += surface[4];
                        destination += column * 3u;
                        *reinterpret_cast<volatile std::uint8_t*>(destination) = converted[2];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 1u) = converted[1];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 2u) = converted[0];
                    } else if (format == 7u) {
                        Word destination = surface[3] * row;
                        destination += surface[4];
                        destination += column * 4u;
                        *reinterpret_cast<volatile std::uint8_t*>(destination) = converted[0];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 1u) = converted[1];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 2u) = converted[2];
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 3u) = converted[3];
                    } else if (format == 8u || format == 9u) {
                        Word destination = surface[3] * row;
                        destination += surface[4];
                        destination += column;
                        *reinterpret_cast<volatile std::uint8_t*>(destination) = converted[format == 8u ? 2u : 3u];
                    } else {
                        Word packed;
                        if (format == 3u) {
                            const Word color = *reinterpret_cast<const volatile Word*>(converted);
                            const Word red = converted[2];
                            packed = ((red & 0xf8u) << 8) | (((color >> 8) & 0xfcu) << 3) | ((color & 0xffu) >> 3);
                        } else if (format == 4u) {
                            const Word alpha = converted[3];
                            const Word red = converted[2];
                            const Word color = *reinterpret_cast<const volatile Word*>(converted);
                            packed = ((alpha & 0x80u) << 8) | ((red & 0xf8u) << 7) |
                                (((color >> 8) & 0xf8u) << 2) | ((color & 0xffu) >> 3);
                        } else {
                            const Word alpha = converted[3];
                            const Word red = converted[2];
                            const Word color = *reinterpret_cast<const volatile Word*>(converted);
                            packed = ((alpha & 0xf0u) << 8) | ((red & 0xf0u) << 4) |
                                ((color >> 8) & 0xf0u) | ((color & 0xffu) >> 4);
                        }
                        Word destination = surface[3] * row;
                        destination += surface[4];
                        destination += column * 2u;
                        *reinterpret_cast<volatile std::uint16_t*>(destination) = static_cast<std::uint16_t>(packed);
                    }
                }
                ++column;
            } while (column < static_cast<Word>(width));
        }
        if (padding != 0) {
            auto* file = reinterpret_cast<::PapyFile*>(homes[0]);
            if (fileSeekFromCurrent(file, static_cast<long>(padding)) == 0) return 0;
        }
        --remaining_rows;
    } while (remaining_rows != 0);
    return 1;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)

} // namespace nr2003::menus
