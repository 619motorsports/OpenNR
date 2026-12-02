#include "main_bitmap.h"
#include "pixels.h"
#include "runtime/rts.h"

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

// NR2003.exe 0x005d6b70. See docs/graphics.md.
std::int32_t __cdecl decode_bitmap_rle4_005d6b70(
    PapyFile* file, void* surface_ptr, void* palette, std::int32_t bottom_up) {
    auto* surface = static_cast<nr::graphics::PixelSurface*>(surface_ptr);
    auto* raw_file = reinterpret_cast<::PapyFile*>(file);
    const std::int32_t height = surface->height;
    const bool flip_y = static_cast<std::uint8_t>(bottom_up) != 0;
    std::int32_t x = 0;
    std::int32_t y = 0;

    for (;;) {
        unsigned char count = 0;
        unsigned char value = 0;
        if (fileReadUint8(raw_file, &count) == 0) {
            return 0;
        }
        if (fileReadUint8(raw_file, &value) == 0) {
            return 0;
        }

        if (count != 0) {
            for (std::int32_t i = 0; i < static_cast<std::int32_t>(count); ++i) {
                const std::uint32_t index =
                    (i & 1) == 0 ? (static_cast<std::uint32_t>(value) >> 4)
                                 : (static_cast<std::uint32_t>(value) & 0x0fu);
                const std::int32_t dest_y = flip_y ? (height - y - 1) : y;
                const std::uint32_t color = copy_palette_color(palette, index);
                write_bitmap_color_005d7500(surface, nullptr, color, x, dest_y);
                ++x;
            }
            continue;
        }

        switch (value) {
            case 0:
                ++y;
                x = 0;
                break;
            case 1:
                return 1;
            case 2: {
                unsigned char dx = 0;
                unsigned char dy = 0;
                if (fileReadUint8(raw_file, &dx) == 0) {
                    return 0;
                }
                if (fileReadUint8(raw_file, &dy) == 0) {
                    return 0;
                }
                x += static_cast<std::int32_t>(dx);
                y += static_cast<std::int32_t>(dy);
                break;
            }
            default: {
                std::int32_t remaining = static_cast<std::int32_t>(value);
                while (remaining > 0) {
                    unsigned char b0 = 0;
                    unsigned char b1 = 0;
                    if (fileReadUint8(raw_file, &b0) == 0) {
                        return 0;
                    }
                    if (fileReadUint8(raw_file, &b1) == 0) {
                        return 0;
                    }

                    const std::int32_t dest_y = flip_y ? (height - y - 1) : y;
                    write_bitmap_color_005d7500(
                        surface, nullptr, copy_palette_color(palette, static_cast<std::uint32_t>(b0) >> 4), x, dest_y);
                    ++x;

                    if (remaining > 1) {
                        write_bitmap_color_005d7500(
                            surface, nullptr, copy_palette_color(palette, static_cast<std::uint32_t>(b0) & 0x0fu), x, dest_y);
                        ++x;
                    }

                    if (remaining > 2) {
                        write_bitmap_color_005d7500(
                            surface, nullptr, copy_palette_color(palette, static_cast<std::uint32_t>(b1) >> 4), x, dest_y);
                        ++x;
                    }

                    if (remaining > 3) {
                        write_bitmap_color_005d7500(
                            surface, nullptr, copy_palette_color(palette, static_cast<std::uint32_t>(b1) & 0x0fu), x, dest_y);
                        ++x;
                    }

                    remaining -= 4;
                }
                break;
            }
        }
    }
}

// NR2003.exe 0x005d7100. See docs/graphics.md.
std::int32_t __cdecl decode_bitmap_rle8_005d7100(
    PapyFile* file, void* surface_ptr, void* palette, std::int32_t bottom_up) {
    auto* surface = static_cast<nr::graphics::PixelSurface*>(surface_ptr);
    auto* raw_file = reinterpret_cast<::PapyFile*>(file);
    const std::int32_t height = surface->height;
    const bool flip_y = static_cast<std::uint8_t>(bottom_up) != 0;
    std::int32_t x = 0;
    std::int32_t y = 0;

    for (;;) {
        unsigned char count = 0;
        unsigned char value = 0;
        if (fileReadUint8(raw_file, &count) == 0) {
            return 0;
        }
        if (fileReadUint8(raw_file, &value) == 0) {
            return 0;
        }

        if (count != 0) {
            for (std::int32_t i = 0; i < static_cast<std::int32_t>(count); ++i) {
                const std::int32_t dest_y = flip_y ? (height - y - 1) : y;
                const std::uint32_t color = copy_palette_color(palette, value);
                write_bitmap_color_005d7500(surface, nullptr, color, x, dest_y);
                ++x;
            }
            continue;
        }

        switch (value) {
            case 0:
                ++y;
                x = 0;
                break;
            case 1:
                return 1;
            case 2: {
                unsigned char dx = 0;
                unsigned char dy = 0;
                if (fileReadUint8(raw_file, &dx) == 0) {
                    return 0;
                }
                if (fileReadUint8(raw_file, &dy) == 0) {
                    return 0;
                }
                x += static_cast<std::int32_t>(dx);
                y += static_cast<std::int32_t>(dy);
                break;
            }
            default: {
                std::int32_t remaining = static_cast<std::int32_t>(value);
                while (remaining > 0) {
                    unsigned char b0 = 0;
                    unsigned char b1 = 0;
                    if (fileReadUint8(raw_file, &b0) == 0) {
                        return 0;
                    }
                    if (fileReadUint8(raw_file, &b1) == 0) {
                        return 0;
                    }

                    const std::int32_t dest_y = flip_y ? (height - y - 1) : y;
                    write_bitmap_color_005d7500(
                        surface, nullptr, copy_palette_color(palette, b0), x, dest_y);
                    ++x;

                    if (remaining > 1) {
                        write_bitmap_color_005d7500(
                            surface, nullptr, copy_palette_color(palette, b1), x, dest_y);
                        ++x;
                    }

                    remaining -= 2;
                }
                break;
            }
        }
    }
}

} // namespace nr2003::menus
