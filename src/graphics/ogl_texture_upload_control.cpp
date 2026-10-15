#include "ogl_texture_upload.h"

namespace nr::graphics {
// rend_ogl.dll 100347E0, 944 bytes.
std::uint32_t __fastcall update_ogl_texture_100347e0(void* object, void*, void* source, std::uint32_t flags) {
    const auto renderer = ogl_frame_field<void*>(&ogl_renderer_interface_10079e64, 0);
    const auto table = ogl_frame_field<void*>(renderer, 0);
    using Ready = std::uint8_t (__thiscall*)(void*);
    const auto ready = ogl_frame_field<Ready>(table, 0x104);
    const auto requested = ready(renderer) ? static_cast<std::uint8_t>(flags) : std::uint8_t{1};
    const auto dirty = ogl_frame_field<std::uint8_t>(object, 0x86);
    const auto pinned = ogl_frame_field<std::uint8_t>(object, 0x87) | requested;
    ogl_frame_field<std::uint8_t>(object, 0x86) = dirty | requested;
    const auto height = ogl_frame_field<std::uint32_t>(source, 0x20);
    const auto wrap_s = ogl_frame_field<std::uint16_t>(source, 0x24);
    const auto width = ogl_frame_field<std::uint32_t>(source, 0x1C);
    ogl_frame_field<std::uint32_t>(object, 0x68) = height;
    const auto images = ogl_frame_field<void*>(source, 0x30);
    ogl_frame_field<std::uint16_t>(object, 0x6C) = wrap_s;
    const auto levels = ogl_frame_field<std::uint32_t>(source, 0x28);
    ogl_frame_field<std::uint32_t>(object, 0x64) = width;
    const auto wrap_t = ogl_frame_field<std::uint16_t>(source, 0x26);
    ogl_frame_field<std::uint32_t>(object, 0x78) = levels;
    ogl_frame_field<std::uint32_t>(object, 0x74) = levels;
    const auto image = ogl_frame_field<void*>(images, 0);
    const auto bias = ogl_frame_field<std::uint32_t>(source, 0x3D);
    ogl_frame_field<std::uint16_t>(object, 0x6E) = wrap_t;
    const auto format = ogl_frame_field<std::uint32_t>(image, 0);
    const auto priority = ogl_frame_field<std::uint32_t>(source, 0x35);
    ogl_frame_field<std::uint32_t>(object, 0x70) = format;
    const auto option = ogl_frame_field<std::uint8_t>(source, 0x41);
    ogl_frame_field<std::uint8_t>(object, 0x87) = pinned;
    ogl_frame_field<std::uint8_t>(object, 0xBC) = option;
    ogl_frame_field<std::uint32_t>(object, 0xB8) = bias;
    ogl_frame_field<std::uint32_t>(object, 0x60) = priority;
    ogl_frame_field<std::uint32_t>(object, 0xB4) = 0;
    auto internal = reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + 0x90u);
    auto external = internal + 1;
    if (choose_ogl_texture_format_10034ef0(object, nullptr, internal, external, nullptr) != 1) return 0;
    const auto external_format = *external;
    const auto internal_format = *internal;
    auto mip = probe_ogl_texture_mip_10035180(object, nullptr, internal_format, external_format);
    ogl_frame_field<std::int32_t>(object, 0xB4) = mip;
    if (mip < 0) return 0;
    const auto base = ogl_frame_field<std::int32_t>(object, 0xB8);
    std::int32_t adjusted = 0, replacement;
    __asm {
        MOV ECX, object
        FILD DWORD PTR base
        FADD DWORD PTR [ECX + 60h]
        FSUBR DWORD PTR [ogl_texture_accounting_1016fa1c + 8]
        FILD DWORD PTR mip
        FLD ST(1)
        FCOMPP
        FNSTSW AX
        AND EAX, 4100h
        JNZ keep_mip
        FADD DWORD PTR [ogl_upload_one_100653d0]
        CALL truncate_ogl_x87_10059614
        MOV replacement, EAX
        MOV adjusted, 1
        JMP mip_ready
    keep_mip:
        FSTP ST(0)
    mip_ready:
    }
    if (adjusted) {
        const auto current_levels = ogl_frame_field<std::int32_t>(object, 0x78);
        ogl_frame_field<std::int32_t>(object, 0xB4) = replacement;
        if (replacement >= current_levels)
            ogl_frame_field<std::uint32_t>(object, 0xB4) = static_cast<std::uint32_t>(current_levels) - 1u;
    }
    const auto shift = ogl_frame_field<std::uint32_t>(object, 0xB4);
    const auto original_width = ogl_frame_field<std::int32_t>(object, 0x64);
    const auto original_height = ogl_frame_field<std::int32_t>(object, 0x68);
    const auto output_width = original_width >> (shift & 31u);
    const auto output_height = original_height >> (shift & 31u);
    ogl_frame_field<std::uint32_t>(object, 0xB8) = static_cast<std::uint32_t>(base) + shift;
    ogl_frame_field<std::int32_t>(object, 0x98) = output_width;
    ogl_frame_field<std::int32_t>(object, 0x9C) = output_height;
    if (output_width < 1) ogl_frame_field<std::int32_t>(object, 0x98) = 1;
    if (output_height < 1) ogl_frame_field<std::int32_t>(object, 0x9C) = 1;
    const auto probe_width = ogl_frame_field<std::int32_t>(object, 0x98);
    const auto probe_external = *external;
    auto rows = reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(object) + 0xACu);
    auto columns = rows + 1;
    *rows = 1;
    const auto probe_height = ogl_frame_field<std::int32_t>(object, 0x9C);
    const auto probe_internal = *internal;
    *columns = 1;
    if (probe_ogl_texture_shape_100350a0(probe_internal, probe_external, probe_width, probe_height, rows, columns) != 1) return 0;
    const auto column_count = *columns;
    const auto current_width = ogl_frame_field<std::uint32_t>(object, 0x98);
    const auto row_count = *rows;
    const auto current_height = ogl_frame_field<std::uint32_t>(object, 0x9C);
    ogl_frame_field<std::uint32_t>(object, 0x98) = current_width * column_count;
    ogl_frame_field<std::uint32_t>(object, 0x9C) = current_height * row_count;
    if (static_cast<std::int32_t>(row_count) > 1 || static_cast<std::int32_t>(column_count) > 1) {
        const auto current_format = ogl_frame_field<std::uint32_t>(object, 0x70);
        if (current_format == 10 || current_format == 11) {
            ogl_frame_field<std::uint32_t>(object, 0x70) = current_format == 10 ? 3u + (ogl_frame_field<std::uint8_t>(object, 0x84) != 0) : 5u;
            choose_ogl_texture_format_10034ef0(object, nullptr, internal, external, nullptr);
        }
    }
    create_ogl_texture_name_10034d90(object, nullptr, ogl_frame_field<std::uint8_t>(object, 0x88));
    if (ogl_frame_field<std::uint32_t>(object, 0x8C) == 0xFFFFFFFFu) return 0;
    mip = ogl_frame_field<std::int32_t>(object, 0xB4);
    const auto current_levels = ogl_frame_field<std::uint32_t>(object, 0x78);
    auto mip_height = ogl_frame_field<std::int32_t>(object, 0x9C);
    auto mip_width = ogl_frame_field<std::int32_t>(object, 0x98);
    auto mip_columns = *columns;
    const auto first_limit = ogl_frame_field<std::int32_t>(object, 0x74);
    ogl_frame_field<std::uint32_t>(object, 0x78) = current_levels - static_cast<std::uint32_t>(mip);
    auto mip_rows = static_cast<std::int32_t>(*rows);
    std::uint32_t level = 0;
    bool failed = false;
    if (mip < first_limit) {
        do {
            const auto upload_internal = *internal;
            if (upload_ogl_texture_level_100352e0(object, nullptr, level, mip, mip_columns, mip_rows, upload_internal, source) != 1) { failed = true; break; }
            mip_width >>= 1;
            mip_height >>= 1;
            if (mip_width < static_cast<std::int32_t>(mip_columns) && static_cast<std::int32_t>(mip_columns) > 1)
                mip_columns = static_cast<std::uint32_t>(static_cast<std::int32_t>(mip_columns) >> 1);
            if (mip_height < mip_rows && mip_rows > 1) mip_rows >>= 1;
            const auto limit = ogl_frame_field<std::int32_t>(object, 0x74);
            mip = static_cast<std::int32_t>(static_cast<std::uint32_t>(mip) + 1u);
            ++level;
            if (mip >= limit) break;
        } while (true);
    }
    if (!failed) {
        auto index = ogl_frame_field<std::uint32_t>(object, 0x8C);
        auto name = *reinterpret_cast<volatile GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
        const auto bytes = size_ogl_texture_level_10035cf0(name, 0);
        ogl_frame_field<std::int32_t>(object, 0x7C) = bytes;
        ogl_frame_field<std::int32_t>(object, 0x80) = bytes;
        auto limit = ogl_frame_field<std::int32_t>(object, 0x78);
        std::int32_t current = 1;
        while (current < limit) {
            index = ogl_frame_field<std::uint32_t>(object, 0x8C);
            name = *reinterpret_cast<volatile GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
            const auto additional = size_ogl_texture_level_10035cf0(name, current);
            const auto total = ogl_frame_field<std::uint32_t>(object, 0x80);
            limit = ogl_frame_field<std::int32_t>(object, 0x78);
            current = static_cast<std::int32_t>(static_cast<std::uint32_t>(current) + 1u);
            ogl_frame_field<std::uint32_t>(object, 0x80) = total + static_cast<std::uint32_t>(additional);
        }
        if (!consume_ogl_error_100143b3(ogl_upload_path_10072108, 0x2C8, 1)) {
            const auto total = ogl_frame_field<std::uint32_t>(object, 0x80);
            if (total) {
                const auto accounting = ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0);
                ogl_frame_field<std::uint32_t>(ogl_texture_accounting_1016fa1c, 0) = accounting + total;
                return 1;
            }
        }
    }
    const auto index = ogl_frame_field<std::uint32_t>(object, 0x8C);
    if (index != 0xFFFFFFFFu) {
        GLuint texture = *reinterpret_cast<volatile GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + index * 4u);
        glDeleteTextures(1, &texture);
        const auto current_index = ogl_frame_field<std::uint32_t>(object, 0x8C);
        *reinterpret_cast<volatile GLuint*>(reinterpret_cast<std::uintptr_t>(ogl_texture_names_1016d9d0) + current_index * 4u) = 0;
    }
    ogl_frame_field<std::uint32_t>(object, 0x8C) = 0xFFFFFFFFu;
    return 0;
}
}
