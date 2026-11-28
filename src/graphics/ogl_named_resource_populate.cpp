#include "ogl_named_resource_runtime.h"

namespace nr::graphics {

char ogl_named_resource_texture_path_10072020[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\stamps.cpp)";

namespace {

std::int32_t reciprocal_scales(void* object, void* width, void* height) {
    std::int32_t count;
    __asm {
        mov edx, width
        fild dword ptr [edx]
        mov ecx, object
        mov ecx, dword ptr [ecx + 0x10c]
        mov count, ecx
        fdivr dword ptr [ogl_upload_one_100653d0]
        fstp dword ptr [edx]
        mov edx, height
        fild dword ptr [edx]
        fdivr dword ptr [ogl_upload_one_100653d0]
        fstp dword ptr [edx]
    }
    return count;
}

// Keep late input WORD loads interleaved with output stores, including aliased arrays.
void write_points(void* output, const void* entries, std::int32_t count, float scale_x, float scale_y) {
    std::int32_t temporary;
    std::int32_t width;
    std::int32_t height;
    __asm {
        mov eax, output
        mov ecx, entries
        mov ebx, count
    next_point:
        movsx edx, word ptr [ecx]
        movsx esi, word ptr [ecx + 2]
        mov temporary, edx
        add eax, 0x20
        fild temporary
        movsx edi, word ptr [ecx + 4]
        fmul scale_x
        mov temporary, esi
        mov width, edi
        add edi, edx
        movsx edx, word ptr [ecx + 6]
        fstp dword ptr [eax - 0x20]
        fild temporary
        mov temporary, edi
        mov height, edx
        add edx, esi
        add ecx, 0x0c
        fmul scale_y
        dec ebx
        fstp dword ptr [eax - 0x18]
        fild temporary
        mov temporary, edx
        movsx edx, word ptr [ecx - 4]
        fmul scale_x
        fstp dword ptr [eax - 0x1c]
        fild temporary
        mov temporary, edx
        movsx edx, word ptr [ecx - 2]
        fmul scale_y
        fstp dword ptr [eax - 0x14]
        fild temporary
        mov temporary, edx
        fstp dword ptr [eax - 0x10]
        fild temporary
        fstp dword ptr [eax - 0x0c]
        fild width
        fstp dword ptr [eax - 8]
        fild height
        fstp dword ptr [eax - 4]
        jnz next_point
    }
}

}

// rend_ogl.dll 1002FCE0, 406 bytes. The incoming input word becomes the height output and FLOAT scale.
std::uint32_t __fastcall populate_ogl_compact_resource_1002fce0(void* object, void*, void* input) {
    auto* current = *reinterpret_cast<void* volatile*>(&input);
    const auto count = ogl_frame_field<std::uint32_t>(current, 20);
    auto* description = ogl_frame_field<void*>(current, 12);
    ogl_frame_field<std::uint32_t>(object, 0x10c) = count;
    const auto alpha = ogl_frame_field<std::uint8_t>(object, 0x110);
    const auto kind = ogl_frame_field<std::int32_t>(description, 0);
    std::uint32_t internal;
    std::uint32_t external;
    if (map_ogl_named_resource_format_1002efe0(kind, alpha, &internal, &external) != 1) return 0;
    const auto source_format = *reinterpret_cast<volatile std::uint32_t*>(&external);
    const auto target_format = *reinterpret_cast<volatile std::uint32_t*>(&internal);
    const auto source_height = ogl_frame_field<std::int32_t>(description, 8);
    const auto source_width = ogl_frame_field<std::int32_t>(description, 4);
    std::uint32_t width = 0;
    *reinterpret_cast<volatile std::uint32_t*>(&input) = 0;
    const auto texture = build_ogl_named_texture_1002f040(object, nullptr, description, 0, 0, source_width, source_height,
        static_cast<GLint>(target_format), source_format, &width, reinterpret_cast<std::uint32_t*>(&input), 0);
    const auto height = *reinterpret_cast<volatile std::uint32_t*>(&input);
    ogl_frame_field<std::uint32_t>(object, 0x115) = texture;
    ogl_frame_field<std::uint32_t>(object, 0x11a) = height;
    if (texture == 0) return 0;
    const auto bytes = ogl_frame_field<std::uint32_t>(object, 0x10c) << 5;
    const auto allocated = ogl_mem_allocate_10057d0e(reinterpret_cast<void**>(&internal), bytes);
    const auto memory = *reinterpret_cast<volatile std::uint32_t*>(&internal);
    const auto masked = (0u - static_cast<std::uint32_t>(allocated != 0)) & memory;
    auto* points = reinterpret_cast<void*>(masked);
    ogl_frame_field<void*>(object, 0x111) = points;
    if (points == nullptr) return 0;
    const auto records = reciprocal_scales(object, &width, &input);
    if (records > 0) {
        auto* entries = ogl_frame_field<void*>(current, 8);
        write_points(points, entries, records, *reinterpret_cast<const float*>(&width), *reinterpret_cast<const float*>(&input));
    }
    return 1;
}

// rend_ogl.dll 1002F040, 385 bytes. Preserve the real thiscall receiver and all ten stack words.
std::uint32_t __fastcall build_ogl_named_texture_1002f040(void* object, void*, void* description, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, GLint internal, GLenum external, std::uint32_t* output_width,
    std::uint32_t* output_height, std::uint32_t flags) {
    auto* first_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_width);
    const auto border = *reinterpret_cast<volatile std::uint32_t*>(&flags);
    *reinterpret_cast<volatile std::uint32_t*>(first_output) = 0;
    auto* second_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_height);
    GLuint texture = 0;
    std::uint32_t columns = 0;
    std::uint32_t rows = 0;
    *reinterpret_cast<volatile std::uint32_t*>(second_output) = 0;
    const auto format = *reinterpret_cast<volatile GLenum*>(&external);
    const auto target = *reinterpret_cast<volatile GLint*>(&internal);
    const auto source_height = *reinterpret_cast<volatile std::int32_t*>(&height);
    const auto source_width = *reinterpret_cast<volatile std::int32_t*>(&width);
    const auto padding = static_cast<std::uint8_t>(border) != 0 ? 2u : 0u;
    if (probe_ogl_named_resource_shape_1002ef00(static_cast<std::int32_t>(static_cast<std::uint32_t>(source_width) + padding),
            static_cast<std::int32_t>(static_cast<std::uint32_t>(source_height) + padding), target, format, &columns, &rows) != 1)
        return *reinterpret_cast<volatile GLuint*>(&texture);
    glGenTextures(1, &texture);
    const auto error = consume_ogl_error_100143b3(ogl_named_resource_texture_path_10072020, 0x224, 1);
    const auto generated = *reinterpret_cast<volatile GLuint*>(&texture);
    if (error || generated == 0) return generated;
    glBindTexture(GL_TEXTURE_2D, generated);
    const auto wrap_s = static_cast<std::uint8_t>(border) != 0
        ? 0x2901u : ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x15);
    const auto parameter = &glTexParameteri;
    parameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, static_cast<GLint>(wrap_s));
    const auto wrap_t = static_cast<std::uint8_t>(border) != 0
        ? 0x2901u : ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x15);
    parameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, static_cast<GLint>(wrap_t));
    parameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    parameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, 0x8066, 1.0f);
    const auto upload_internal = *reinterpret_cast<volatile GLint*>(&internal);
    const auto saved_rows = *reinterpret_cast<volatile std::uint32_t*>(&rows);
    const auto upload_height = *reinterpret_cast<volatile std::int32_t*>(&height);
    const auto upload_width = *reinterpret_cast<volatile std::int32_t*>(&width);
    const auto upload_y = *reinterpret_cast<volatile std::int32_t*>(&y);
    const auto saved_columns = *reinterpret_cast<volatile std::uint32_t*>(&columns);
    const auto upload_x = *reinterpret_cast<volatile std::int32_t*>(&x);
    auto* source = *reinterpret_cast<void* volatile*>(&description);
    if (upload_ogl_named_pixels_1002f1d0(object, nullptr, source, upload_x, upload_y, upload_width, upload_height,
            saved_columns, saved_rows, format, upload_internal, border) != 1) {
        glDeleteTextures(1, &texture);
        return 0;
    }
    first_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_width);
    second_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_height);
    *reinterpret_cast<volatile std::uint32_t*>(first_output) = saved_columns;
    *reinterpret_cast<volatile std::uint32_t*>(second_output) = saved_rows;
    return *reinterpret_cast<volatile GLuint*>(&texture);
}

}
