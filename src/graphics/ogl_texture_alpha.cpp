#include "ogl_texture_create.h"

namespace nr::graphics {
// rend_ogl.dll 10001650, 418 bytes.
void __fastcall scan_ogl_texture_alpha_10001650(void* image, void*, volatile std::uint8_t* alpha, volatile std::uint8_t* binary) {
    const auto format = ogl_frame_field<std::uint32_t>(image, 0);
    bool partial = false;
    *alpha = 0;
    *binary = 0;
    if (format == 7 || format == 4 || format == 5) {
        std::int32_t row = 0;
        if (ogl_frame_field<std::int32_t>(image, 8) < 1) return;
        const auto width = ogl_frame_field<std::int32_t>(image, 4);
        do {
            if (width > 0) {
                const auto stride = ogl_frame_field<std::uint32_t>(image, 0x0C);
                const auto pixels = ogl_frame_field<std::uintptr_t>(image, 0x10);
                auto pixel = pixels + stride * static_cast<std::uint32_t>(row);
                if (format == 7) pixel += 3;
                auto remaining = static_cast<std::uint32_t>(width);
                do {
                    std::uint8_t value;
                    if (format == 7) value = *reinterpret_cast<volatile std::uint8_t*>(pixel);
                    else if (format == 4) value = (*reinterpret_cast<volatile std::uint16_t*>(pixel) & 0x8000u) ? 255 : 0;
                    else {
                        const auto high = *reinterpret_cast<volatile std::uint8_t*>(pixel + 1u) & 0xF0u;
                        value = static_cast<std::uint8_t>(high | (high >> 4));
                    }
                    if (value != 255) {
                        *alpha = 1;
                        if (value) partial = true;
                    }
                    pixel += format == 7 ? 4u : 2u;
                } while (--remaining);
            }
            ++row;
        } while (row < ogl_frame_field<std::int32_t>(image, 8));
        if (*alpha && !partial) *binary = 1;
    } else if (format == 11) {
        *binary = 0;
        *alpha = 1;
    } else if (format == 10) {
        *binary = 0;
        const auto height = ogl_frame_field<std::int32_t>(image, 8);
        std::uint32_t row = 0;
        *alpha = 0;
        auto pixel = ogl_frame_field<std::uintptr_t>(image, 0x10);
        if (height < 1) return;
        const auto width = ogl_frame_field<std::int32_t>(image, 4);
        do {
            std::uint32_t column = 0;
            if (width > 0) {
                do {
                    const auto first = *reinterpret_cast<volatile std::uint16_t*>(pixel);
                    const auto second = *reinterpret_cast<volatile std::uint16_t*>(pixel + 2u);
                    if (first <= second) {
                        *alpha = 1;
                        *binary = 1;
                        return;
                    }
                    column += 4u;
                    pixel += 8u;
                } while (static_cast<std::int32_t>(column) < width);
            }
            row += 4u;
        } while (static_cast<std::int32_t>(row) < height);
    }
}
}
