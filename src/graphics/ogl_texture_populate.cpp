#include "ogl_texture_create.h"

namespace nr::graphics {
// rend_ogl.dll 10034610, 428 bytes.
std::uint32_t __fastcall populate_ogl_texture_10034610(void* object, void*, void* source, std::uint32_t flags) {
    const auto renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
    const auto table = ogl_frame_field<void*>(renderer, 0);
    using Ready = std::uint8_t (__thiscall*)(void*);
    const auto ready = ogl_frame_field<Ready>(table, 0x104);
    if (!ready(renderer)) flags = (flags & 0xFFFFFF00u) | 1u;
    void* allocation = source;
    for (std::uint32_t index = 0; index != 3; ++index) {
        const std::uint32_t input_offset = index ? 0x0Cu + index * 4u : 8u;
        auto input = ogl_frame_field<std::uintptr_t>(source, input_offset);
        if (index && !input) continue;
        std::uint32_t remaining = 0xFFFFFFFFu;
        while (remaining) {
            const auto byte = *reinterpret_cast<volatile std::uint8_t*>(input++);
            --remaining;
            if (!byte) break;
        }
        const auto allocated = ogl_mem_allocate_10057d0e(&allocation, ~remaining);
        const auto output = allocated ? reinterpret_cast<std::uintptr_t>(allocation) : 0u;
        ogl_frame_field<std::uintptr_t>(object, 0x50u + index * 4u) = output;
        if (!output) return 0;
        input = ogl_frame_field<std::uintptr_t>(source, input_offset);
        const auto displacement = output - input;
        std::uint8_t byte;
        do {
            byte = *reinterpret_cast<volatile std::uint8_t*>(input);
            *reinterpret_cast<volatile std::uint8_t*>(displacement + input) = byte;
            ++input;
        } while (byte);
    }
    const auto metadata = ogl_frame_field<std::uint32_t>(source, 0x0C);
    const auto link = ogl_frame_field<void*>(source, 0x30);
    ogl_frame_field<std::uint32_t>(object, 0x5C) = metadata;
    const auto image = ogl_frame_field<void*>(link, 0);
    auto alpha = reinterpret_cast<volatile std::uint8_t*>(reinterpret_cast<std::uintptr_t>(object) + 0x84u);
    auto binary = alpha + 1;
    *alpha = 0;
    const auto format = ogl_frame_field<std::uint32_t>(image, 0);
    *binary = 0;
    ogl_frame_field<std::uint32_t>(object, 0x70) = format;
    switch (format) {
    case 3: case 6: case 8: case 12: case 13: case 14: case 15: case 16: case 17:
        *alpha = 0;
        *binary = 0;
        break;
    case 4:
        *alpha = 1;
        *binary = 1;
        break;
    case 5: case 11:
        *alpha = 1;
        *binary = 0;
        break;
    default:
        scan_ogl_texture_alpha_10001650(image, nullptr, alpha, binary);
    }
    const auto binary_source = ogl_frame_field<std::uint32_t>(source, 0x2C);
    const auto previous_dirty = ogl_frame_field<std::uint8_t>(object, 0x86);
    const auto requested = static_cast<std::uint8_t>(flags);
    *binary = binary_source != 0;
    const auto pinned = ogl_frame_field<std::uint8_t>(object, 0x87) | requested;
    ogl_frame_field<std::uint8_t>(object, 0x86) = previous_dirty | requested;
    ogl_frame_field<std::uint8_t>(object, 0x87) = pinned;
    if (!pinned) {
        const auto current_renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
        ogl_frame_field<std::uint8_t>(current_renderer, 0x51) = 1;
    }
    ogl_frame_field<std::uint32_t>(object, 0x78) = 0;
    if (requested && ogl_frame_field<std::int32_t>(source, 0x28) > 0)
        return update_ogl_texture_100347e0(object, nullptr, source, flags);
    return 1;
}
}
