#include "ogl_benchmark_textures.h"
#include "ogl_texture_upload.h"
#include "ogl_texture_interface.h"
#include "ogl_first_context.h"
#include <GL/glu.h>

#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1001C620..1001C847. The allocator writes the actual public width word.
std::uint32_t __stdcall create_ogl_benchmark_texture_1001c620(
    std::uint32_t volatile width_home, std::uint32_t volatile height_home, GLuint* volatile output_home) {
    auto height = height_home;
    const auto width = width_home;
    if ((width == 0 && height == 0) || width != ogl_benchmark_texture_width_1007a510 ||
        height != ogl_benchmark_texture_height_1007a514) {
        auto* old = ogl_benchmark_texture_pixels_1007a518;
        ogl_benchmark_texture_width_1007a510 = 0;
        ogl_benchmark_texture_height_1007a514 = 0;
        if (old != nullptr) {
            ogl_mem_free_10057d08(old);
            ogl_benchmark_texture_pixels_1007a518 = nullptr;
        }
        if (width == 0 && height == 0) return 0;
    }
    auto* output = output_home;
    *reinterpret_cast<volatile GLuint*>(output) = 0;
    glGenTextures(1, output);
    if (*reinterpret_cast<volatile GLuint*>(output) == 0) return 0;
    if (consume_ogl_error_100143b3(ogl_benchmark_texture_text_100715b0, 0x7F0, 1)) return 0;
    const auto bytes = width * height * 4u;
    auto* pixels = ogl_benchmark_texture_pixels_1007a518;
    ogl_benchmark_texture_width_1007a510 = width;
    ogl_benchmark_texture_height_1007a514 = height;
    if (pixels == nullptr) {
        const auto allocated = ogl_mem_allocate_10057d0e(
            reinterpret_cast<void**>(const_cast<std::uint32_t*>(&width_home)), bytes);
        const auto candidate = width_home;
        pixels = reinterpret_cast<void*>(allocated != 0 ? candidate : 0u);
        ogl_benchmark_texture_pixels_1007a518 = pixels;
        if (pixels == nullptr) goto failed;
        auto* destination = static_cast<volatile std::uint8_t*>(pixels);
        std::uint32_t factor = 0;
        for (std::uint32_t index = 0; index < bytes; ++index) {
            --factor;
            destination[index] = static_cast<std::uint8_t>(factor * index);
        }
        height = height_home;
    }
    glBindTexture(GL_TEXTURE_2D, *reinterpret_cast<volatile GLuint*>(output));
    {
        auto parameter = &glTexParameteri;
        parameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        parameter(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
        parameter(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        parameter(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
    }
    glTexParameterf(GL_TEXTURE_2D, 0x8066, 1.0f);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    if (gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, width, height, GL_RGBA, GL_UNSIGNED_BYTE,
        ogl_benchmark_texture_pixels_1007a518) != 0) goto failed;
    {
        GLint components;
        glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_COMPONENTS, &components);
        const auto size = static_cast<std::uint32_t>(size_ogl_texture_level_10035cf0(
            *reinterpret_cast<volatile GLuint*>(output), 0));
        const std::uint64_t unsigned_size = size;
        std::uint32_t scaled;
        __asm {
            fild qword ptr unsigned_size
            fmul dword ptr [ogl_benchmark_texture_scale_100661a8]
            call truncate_ogl_x87_10059614
            mov scaled, eax
        }
        const auto result = 1u - scaled;
        if (components == 0 || result == 0 ||
            consume_ogl_error_100143b3(ogl_benchmark_texture_text_100715f8, 0x840, 1)) goto failed;
        return result;
    }
failed:
    glDeleteTextures(1, output);
    *reinterpret_cast<volatile GLuint*>(output) = 0;
    return 0;
}

// rend_ogl.dll 1001C4C0..1001C614. Keep captured arrays and fresh public homes distinct.
std::uint32_t __fastcall adjust_ogl_benchmark_textures_1001c4c0(
    void* object, void*, std::uint32_t* volatile bytes_home, std::int32_t* volatile count_home,
    GLuint* volatile textures_home, std::uint32_t* volatile sizes_home,
    std::int32_t volatile capacity_home, std::uint32_t volatile target_home) {
    void* volatile owner = object;
    GLint maximum = -1;
    std::uint32_t result = 1;
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maximum);
    const auto dimension = maximum >= 64 && maximum < 256 ? maximum : 256;
    draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_benchmark_texture_text_10071584);
    glBindTexture(GL_TEXTURE_2D, 0);
    auto* bytes = bytes_home;
    const auto initial_target = target_home;
    auto* count = count_home;
    auto total = ogl_frame_field<std::uint32_t>(bytes, 0);
    if (total >= initial_target) {
        auto index = ogl_frame_field<std::uint32_t>(count, 0);
        auto* sizes = sizes_home;
        auto previous = ogl_frame_field<std::uint32_t>(sizes, index * 4u - 4u);
        if (total - previous <= initial_target) return 1;
        do {
            previous = ogl_frame_field<std::uint32_t>(sizes, index * 4u - 4u);
            auto* textures = textures_home;
            --index;
            total -= previous;
            ogl_frame_field<std::uint32_t>(bytes, 0) = total;
            ogl_frame_field<std::uint32_t>(count, 0) = index;
            auto* deleted = reinterpret_cast<GLuint*>(reinterpret_cast<std::uintptr_t>(textures) + index * 4u);
            ogl_frame_field<std::uint32_t>(sizes, index * 4u) = 0;
            glDeleteTextures(1, deleted);
            index = ogl_frame_field<std::uint32_t>(count, 0);
            total = ogl_frame_field<std::uint32_t>(bytes, 0);
            ogl_frame_field<std::uint32_t>(textures, index * 4u) = 0;
            previous = ogl_frame_field<std::uint32_t>(sizes, index * 4u - 4u);
        } while (total - previous > target_home);
        return 1;
    }
    for (;;) {
        const auto target = target_home;
        if (target <= ogl_frame_field<std::uint32_t>(bytes, 0)) return result;
        auto index = ogl_frame_field<std::int32_t>(count, 0);
        const auto capacity = capacity_home;
        if (index >= capacity) return 0;
        auto* textures = textures_home;
        auto* output = reinterpret_cast<GLuint*>(reinterpret_cast<std::uintptr_t>(textures) + static_cast<std::uint32_t>(index) * 4u);
        result = create_ogl_benchmark_texture_1001c620(dimension, dimension, output);
        textures = textures_home;
        auto unsigned_index = ogl_frame_field<std::uint32_t>(count, 0);
        if (ogl_frame_field<std::uint32_t>(textures, unsigned_index * 4u) == 0 || result == 0) return 0;
        auto* sizes = sizes_home;
        ++unsigned_index;
        ogl_frame_field<std::uint32_t>(count, 0) = unsigned_index;
        ogl_frame_field<std::uint32_t>(sizes, unsigned_index * 4u - 4u) = result;
        ogl_frame_field<std::uint32_t>(bytes, 0) = ogl_frame_field<std::uint32_t>(bytes, 0) + result;
        const auto previous = ogl_benchmark_texture_refresh_1007a50c;
        ogl_benchmark_texture_refresh_1007a50c = previous + 1u;
        if (static_cast<std::int32_t>(previous) > 8) {
            draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_benchmark_texture_text_10071598);
            ogl_benchmark_texture_refresh_1007a50c = 0;
        }
    }
}
}
#pragma optimize("", on)
