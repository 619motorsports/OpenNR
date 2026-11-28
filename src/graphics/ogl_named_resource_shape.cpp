#include "ogl_named_resource.h"

namespace nr::graphics {

char ogl_named_resource_probe_path_10071f90[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\stamps.cpp)";
char ogl_named_resource_probe_path_10071fd8[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\stamps.cpp)";

namespace {
constexpr auto texture_exponents_1006ed18 = [] {
    struct Table { std::int8_t values[4097]; } table{};
    unsigned limit = 1;
    std::int8_t exponent = 0;
    for (unsigned dimension = 2; dimension <= 4096; ++dimension) {
        if (dimension > limit) {
            limit *= 2;
            ++exponent;
        }
        table.values[dimension] = exponent;
    }
    return table;
}();
}

// rend_ogl.dll 10010410 indexes the ceil-log2 table.
std::int32_t __cdecl lookup_ogl_named_resource_exponent_10010410(std::int32_t dimension) {
    return texture_exponents_1006ed18.values[dimension];
}

// rend_ogl.dll 1002EFE0, 91 bytes. Output aliases retain the native store and flag-load order.
std::uint32_t __cdecl map_ogl_named_resource_format_1002efe0(std::int32_t kind, std::uint8_t alpha, std::uint32_t* internal, std::uint32_t* external) {
    auto* first = *reinterpret_cast<std::uint32_t* volatile*>(&internal);
    auto* second = *reinterpret_cast<std::uint32_t* volatile*>(&external);
    const auto type = *reinterpret_cast<volatile std::int32_t*>(&kind);
    *reinterpret_cast<volatile std::uint32_t*>(first) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(second) = 0;
    if (type < 3) return 0;
    if (type <= 7) {
        const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&alpha);
        *reinterpret_cast<volatile std::uint32_t*>(second) = 0x1908;
        *reinterpret_cast<volatile std::uint32_t*>(first) = flag != 0 ? 0x1908u : 0x1907u;
        return 1;
    }
    if (type != 9) return 0;
    *reinterpret_cast<volatile std::uint32_t*>(first) = 0x1906;
    *reinterpret_cast<volatile std::uint32_t*>(second) = 0x1906;
    return 1;
}

// rend_ogl.dll 1002EF00, 209 bytes. Keep the real proxy calls and signed aspect repair loop.
std::uint32_t __cdecl probe_ogl_named_resource_shape_1002ef00(std::int32_t width, std::int32_t height, GLint internal, GLenum external, std::uint32_t* output_width, std::uint32_t* output_height) {
    GLint format = 0;
    const auto first = *reinterpret_cast<volatile std::int32_t*>(&width);
    auto columns = 1u << (static_cast<std::uint32_t>(lookup_ogl_named_resource_exponent_10010410(first)) & 31u);
    const auto second = *reinterpret_cast<volatile std::int32_t*>(&height);
    const auto exponent = lookup_ogl_named_resource_exponent_10010410(second);
    const auto type = *reinterpret_cast<volatile GLenum*>(&external);
    auto rows = 1u << (static_cast<std::uint32_t>(exponent) & 31u);
    for (;;) {
        const auto target = *reinterpret_cast<volatile GLint*>(&internal);
        glTexImage2D(0x8064, 0, target, static_cast<GLsizei>(columns), static_cast<GLsizei>(rows), 0, type, GL_UNSIGNED_BYTE, nullptr);
        glGetTexLevelParameteriv(0x8064, 0, GL_TEXTURE_INTERNAL_FORMAT, &format);
        if (!consume_ogl_error_100143b3(ogl_named_resource_probe_path_10071f90, 0x1a3, 0) &&
            *reinterpret_cast<volatile GLint*>(&format) != 0) {
            auto* first_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_width);
            auto* second_output = *reinterpret_cast<std::uint32_t* volatile*>(&output_height);
            *reinterpret_cast<volatile std::uint32_t*>(first_output) = columns;
            *reinterpret_cast<volatile std::uint32_t*>(second_output) = rows;
            return 1;
        }
        if (consume_ogl_error_100143b3(ogl_named_resource_probe_path_10071fd8, 0x1b4, 1) || columns == rows) return 0;
        if (static_cast<std::int32_t>(columns) < static_cast<std::int32_t>(rows)) columns += columns;
        else rows += rows;
    }
}

// rend_ogl.dll 10031290, 84 bytes. Capture the name first, then reload the flag after copy.
void* __fastcall construct_ogl_named_resource_10031290(void* object, void*, std::uint8_t alpha, const char* text) {
    const auto* name = *reinterpret_cast<const char* volatile*>(&text);
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066db0;
    ogl_frame_field<std::uint32_t>(object, 8) = 1;
    ogl_frame_field<void*>(object, 4) = ogl_named_resource_table_100656d8;
    ogl_strncpy_10059c00(reinterpret_cast<char*>(object) + 12, name, 256);
    const auto flag = *reinterpret_cast<volatile std::uint8_t*>(&alpha);
    ogl_frame_field<std::uint32_t>(object, 0x10c) = 0;
    ogl_frame_field<std::uint8_t>(object, 0x110) = flag;
    ogl_frame_field<const void*>(object, 0) = ogl_named_resource_table_10066e30;
    ogl_frame_field<const void*>(object, 4) = ogl_named_resource_table_10066e24;
    return object;
}

}
