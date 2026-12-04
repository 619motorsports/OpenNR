#include "surface_conversion.h"
#include "runtime/rts.h"

#include <cstring>

namespace nr::graphics {

// rend_ogl.dll 0x100036a0. See docs/graphics.md.
PixelSurface* __fastcall convert_format_12(const PixelSurface* source) {
    PixelSurface* output = nullptr;
    if (create_surface(&output, 12, source->width, source->height) == 0) return nullptr;
    auto input = source->pixels;
    auto destination = output->pixels;
    const auto height = source->height;
    const auto width = source->width;
    for (std::int32_t y = 0; y < height; ++y) {
        for (std::int32_t x = 0; x < width; ++x) {
            const auto green = input[1];
            const auto red = input[2];
            input += 4;
            destination[0] = static_cast<std::uint8_t>(red - 127);
            destination[1] = static_cast<std::uint8_t>(green - 127);
            destination += 2;
        }
    }
    return output;
}

// rend_ogl.dll 0x10003710. See docs/graphics.md.
PixelSurface* __fastcall convert_format_13(const PixelSurface* source) {
    PixelSurface* output = nullptr;
    if (create_surface(&output, 13, source->width, source->height) == 0) return nullptr;
    auto input = source->pixels;
    auto destination = output->pixels;
    const auto height = source->height;
    const auto width = source->width;
    for (std::int32_t y = 0; y < height; ++y) {
        for (std::int32_t x = 0; x < width; ++x) {
            const auto green = (static_cast<int>(input[1]) - 127) >> 3;
            const auto red = (static_cast<int>(input[2]) - 127) >> 3;
            const auto alpha = input[3] >> 2;
            input += 4;
            const auto packed = static_cast<std::uint16_t>((alpha << 10) | ((green & 31) << 5) | (red & 31));
            std::memcpy(destination, &packed, sizeof(packed));
            destination += 2;
        }
    }
    return output;
}

// rend_ogl.dll 0x100037c0. See docs/graphics.md.
PixelSurface* __fastcall convert_format_14(const PixelSurface* source) {
    PixelSurface* output = nullptr;
    if (create_surface(&output, 14, source->width, source->height) == 0) return nullptr;
    auto input = source->pixels;
    auto destination = output->pixels;
    const auto height = source->height;
    const auto width = source->width;
    for (std::int32_t y = 0; y < height; ++y) {
        for (std::int32_t x = 0; x < width; ++x) {
            const auto green = input[1];
            const auto red = input[2];
            const auto alpha = input[3];
            input += 4;
            destination[0] = static_cast<std::uint8_t>(red - 127);
            destination[1] = static_cast<std::uint8_t>(green - 127);
            destination[2] = alpha;
            destination[3] = 0;
            destination += 4;
        }
    }
    return output;
}

// rend_ogl.dll 0x10003850. See docs/graphics.md.
PixelSurface* __fastcall convert_format_15(const PixelSurface* source) {
    PixelSurface* output = nullptr;
    if (create_surface(&output, 15, source->width, source->height) == 0) return nullptr;
    auto input = source->pixels;
    auto destination = output->pixels;
    const auto height = source->height;
    const auto width = source->width;
    for (std::int32_t y = 0; y < height; ++y) {
        for (std::int32_t x = 0; x < width; ++x) {
            const auto green = input[1];
            const auto red = input[2];
            input += 4;
            destination[0] = static_cast<std::uint8_t>(red - 127);
            destination[1] = static_cast<std::uint8_t>(green - 127);
            destination[2] = 255;
            destination += 3;
        }
    }
    return output;
}

// rend_ogl.dll 0x100038d0. See docs/graphics.md.
PixelSurface* __fastcall convert_format_16(const PixelSurface* source) {
    PixelSurface* output = nullptr;
    if (create_surface(&output, 16, source->width, source->height) == 0) return nullptr;
    auto input = source->pixels;
    auto destination = output->pixels;
    const auto height = source->height;
    const auto width = source->width;
    for (std::int32_t y = 0; y < height; ++y) {
        for (std::int32_t x = 0; x < width; ++x) {
            const auto green = input[1];
            const auto red = input[2];
            const auto alpha = input[3];
            input += 4;
            destination[0] = static_cast<std::uint8_t>(red - 127);
            destination[1] = static_cast<std::uint8_t>(green - 127);
            destination[2] = 255;
            destination[3] = alpha;
            destination += 4;
        }
    }
    return output;
}

// rend_ogl.dll 0x10003960. See docs/graphics.md.
PixelSurface* __fastcall convert_format_17(const PixelSurface* source) {
    PixelSurface* output = nullptr;
    if (create_surface(&output, 17, source->width, source->height) == 0) return nullptr;
    auto input = source->pixels;
    auto destination = output->pixels;
    const auto height = source->height;
    const auto width = source->width;
    for (std::int32_t y = 0; y < height; ++y) {
        for (std::int32_t x = 0; x < width; ++x) {
            const auto green = input[1];
            const auto red = input[2];
            input += 4;
            destination[0] = static_cast<std::uint8_t>(red - 127);
            destination[1] = static_cast<std::uint8_t>(green - 127);
            destination += 2;
        }
    }
    return output;
}

// rend_ogl.dll 0x10010610. See docs/graphics.md.
void __fastcall release_surface_set(SurfaceSet* owner) {
    auto index = static_cast<std::uint32_t>(owner->count) - 1;
    while (static_cast<std::int32_t>(index) >= 0) {
        auto surface = owner->surfaces[index];
        if (surface != nullptr) release_surface(surface);
        --index;
    }
    owner->count = 0;
    if (owner->surfaces != nullptr) _memFree(owner->surfaces);
    owner->surfaces = nullptr;
}

// rend_ogl.dll 0x10011840. See docs/graphics.md.
std::int32_t __fastcall convert_surface_set(SurfaceSet* owner) {
    const auto vtable = *static_cast<void***>(renderer_10079e88);
    using Format = std::int32_t (__thiscall*)(void*);
    const auto format = reinterpret_cast<Format>(vtable[0x1ac / 4])(renderer_10079e88);
    if (format == 0 || owner->count < 1 || owner->count > 32) return 0;
    PixelSurface* converted[32]{};
    for (std::int32_t index = 0; index < owner->count; ++index) {
        const auto source = owner->surfaces[index];
        if (source->format == 7) {
            switch (format) {
            case 1: converted[index] = convert_format_12(source); break;
            case 2: converted[index] = convert_format_13(source); break;
            case 3: converted[index] = convert_format_14(source); break;
            case 4: converted[index] = convert_format_15(source); break;
            case 5: converted[index] = convert_format_16(source); break;
            case 6: converted[index] = convert_format_17(source); break;
            }
        }
        if (converted[index] == nullptr) {
            for (std::int32_t earlier = 0; earlier < index; ++earlier) release_surface(converted[earlier]);
            return 0;
        }
    }
    for (std::int32_t index = 0; index < owner->count; ++index) {
        release_surface(owner->surfaces[index]);
        owner->surfaces[index] = converted[index];
    }
    return 1;
}

}
