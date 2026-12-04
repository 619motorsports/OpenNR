#include "ogl_named_region_construct_draw.h"

namespace nr::graphics {
namespace {

void write_region(void* region, void* record, std::uint32_t columns, std::uint32_t rows, float padding) {
    const double width_padded = static_cast<double>(ogl_frame_field<std::int16_t>(record, 4)) + padding;
    const double height_padded = static_cast<double>(ogl_frame_field<std::int16_t>(record, 6)) + padding;
    const float rounded_height = static_cast<float>(height_padded);
    ogl_frame_field<float>(region, 0) = 0.0f;
    ogl_frame_field<float>(region, 4) = static_cast<float>((static_cast<double>(ogl_upload_one_100653d0) / static_cast<double>(columns)) * width_padded);
    ogl_frame_field<float>(region, 8) = 0.0f;
    ogl_frame_field<float>(region, 12) = static_cast<float>((static_cast<double>(ogl_upload_one_100653d0) / static_cast<double>(rows)) * rounded_height);
    const double half_pad = static_cast<double>(padding) * ogl_region_offset_scale_10065558;
    ogl_frame_field<float>(region, 16) = static_cast<float>(half_pad + static_cast<float>(ogl_frame_field<std::int16_t>(record, 8)));
    ogl_frame_field<float>(region, 20) = static_cast<float>(half_pad + static_cast<float>(ogl_frame_field<std::int16_t>(record, 10)));
    ogl_frame_field<float>(region, 24) = static_cast<float>(width_padded);
    ogl_frame_field<float>(region, 28) = rounded_height;
}

}

// rend_ogl.dll 10030350, 530 bytes.
std::uint32_t __fastcall populate_ogl_region_resource_10030350(void* object, void*, void* incoming) {
    auto* description = ogl_frame_field<void*>(incoming, 12);
    const auto count = ogl_frame_field<std::uint32_t>(incoming, 20);
    const auto alpha = ogl_frame_field<std::uint8_t>(object, 0x110);
    const auto kind = ogl_frame_field<std::int32_t>(description, 0);
    ogl_frame_field<std::uint32_t>(object, 0x10c) = count;
    std::uint32_t internal_format = 0;
    std::uint32_t external_format = 0;
    if (map_ogl_named_resource_format_1002efe0(kind, alpha, &internal_format, &external_format) != 1) return 0;
    void* raw_textures = nullptr;
    const auto first = ogl_mem_allocate_10057d0e(&raw_textures, count * 4u);
    const auto textures = first != 0 ? reinterpret_cast<std::uintptr_t>(raw_textures) : 0u;
    ogl_frame_field<std::uint32_t>(object, 0x115) = static_cast<std::uint32_t>(textures);
    if (textures == 0) return 0;
    const auto bytes = ogl_frame_field<std::uint32_t>(object, 0x10c) * 4u;
    for (std::uint32_t offset = 0; offset < bytes; offset += 4u) {
        ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(textures + offset), 0) = 0;
    }
    void* raw_regions = nullptr;
    const auto second = ogl_mem_allocate_10057d0e(&raw_regions, ogl_frame_field<std::uint32_t>(object, 0x10c) << 5);
    const auto regions = second != 0 ? reinterpret_cast<std::uintptr_t>(raw_regions) : 0u;
    ogl_frame_field<std::uint32_t>(object, 0x111) = static_cast<std::uint32_t>(regions);
    if (regions == 0) return 0;
    const auto total = ogl_frame_field<std::int32_t>(object, 0x10c);
    for (std::int32_t index = 0; index < total; ++index) {
        auto* record = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(
            ogl_frame_field<void*>(incoming, 8)) + static_cast<std::uint32_t>(index) * 12u);
        std::uint32_t columns = 0;
        std::uint32_t rows = 0;
        const auto flag = ogl_frame_field<std::uint8_t>(object, 0x119);
        const auto texture = build_ogl_named_texture_1002f040(object, nullptr, description,
            ogl_frame_field<std::int16_t>(record, 0), ogl_frame_field<std::int16_t>(record, 2),
            ogl_frame_field<std::int16_t>(record, 4), ogl_frame_field<std::int16_t>(record, 6),
            internal_format, external_format, &columns, &rows, flag);
        auto* table = ogl_frame_field<void*>(object, 0x115);
        ogl_frame_field<std::uint32_t>(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(table) + static_cast<std::uint32_t>(index) * 4u), 0) = texture;
        if (texture == 0) return 0;
        const float padding = ogl_frame_field<std::uint8_t>(object, 0x119) != 0
            ? ogl_region_extent_pad_10065f48 : ogl_image_zero_10065820;
        auto* region = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(object, 0x111)) + static_cast<std::uint32_t>(index) * 32u);
        write_region(region, record, columns, rows, padding);
    }
    return 1;
}

// rend_ogl.dll 100300D0, 480 bytes.
void __fastcall draw_ogl_region_resource_100300d0(void* object, void*, std::uint32_t index, float x, float y,
    std::uint32_t color, float scale_x, float scale_y, std::uint32_t, std::uint32_t flags, std::uint32_t filter,
    std::int32_t override_width, std::int32_t override_height) {
    auto* region = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(ogl_frame_field<void*>(object, 0x111)) + (index << 5));
    const auto mode_flags = static_cast<std::uint8_t>(flags);
    x -= scale_x * ogl_frame_field<float>(region, 16);
    y -= scale_y * ogl_frame_field<float>(region, 20);
    const float draw_width = (mode_flags & 1u) != 0
        ? static_cast<float>(override_width) * scale_x
        : scale_x * ogl_frame_field<float>(region, 24);
    const float draw_height = (mode_flags & 2u) != 0
        ? static_cast<float>(override_height) * scale_y
        : scale_y * ogl_frame_field<float>(region, 28);
    const float u1 = (mode_flags & 4u) != 0
        ? draw_width / ogl_frame_field<float>(region, 24)
        : ogl_frame_field<float>(region, 4);
    const float v1 = (mode_flags & 8u) != 0
        ? draw_height / ogl_frame_field<float>(region, 28)
        : ogl_frame_field<float>(region, 12);
    const auto* color_bytes = reinterpret_cast<const std::uint8_t*>(&color);
    glColor4ub(color_bytes[2], color_bytes[1], color_bytes[0], color_bytes[3]);
    glBindTexture(GL_TEXTURE_2D, ogl_frame_field<std::uint32_t>(object, 0x115));
    float saved_mag = 0.0f;
    float saved_min = 0.0f;
    const bool override_filter = static_cast<std::uint8_t>(filter) != 0;
    if (override_filter) {
        glGetTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, &saved_mag);
        glGetTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, &saved_min);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, static_cast<float>(GL_NEAREST));
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, static_cast<float>(GL_NEAREST));
    }
    const float u0 = ogl_frame_field<float>(region, 0);
    const float v0 = ogl_frame_field<float>(region, 8);
    const float x1 = draw_width + x;
    const float y1 = draw_height + y;
    glBegin(GL_POLYGON);
    glTexCoord2f(u0, v1);
    glVertex2f(x, y1);
    glTexCoord2f(u1, v1);
    glVertex2f(x1, y1);
    glTexCoord2f(u1, v0);
    glVertex2f(x1, y);
    glTexCoord2f(u0, v0);
    glVertex2f(x, y);
    glEnd();
    if (override_filter) {
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, saved_mag);
        glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, saved_min);
    }
}

}
