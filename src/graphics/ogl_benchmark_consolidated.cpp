#include "../platform/msvc_alias.h"
#include "ogl_benchmark_textures.h"
#include "ogl_texture_upload.h"
#include "ogl_texture_interface.h"
#include "ogl_first_context.h"
#include <GL/glu.h>
#include "ogl_benchmark_progress.h"
#include "ogl_configuration_construct.h"
#include "ogl_texture_convert.h"
#include "ogl_crt_format.h"
#include "ogl_benchmark_draw.h"
#include <intrin.h>

// === src/graphics/ogl_benchmark_textures.cpp ===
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
        const double scaled_value = static_cast<double>(size) * static_cast<double>(ogl_benchmark_texture_scale_100661a8);
        const std::uint32_t scaled = static_cast<std::uint32_t>(static_cast<std::int64_t>(scaled_value));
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
#pragma optimize("", on)

// === src/graphics/ogl_benchmark_texture_data.cpp ===
namespace nr::graphics {
char ogl_benchmark_texture_text_10071584[18] = "creating textures";
char ogl_benchmark_texture_text_10071598[18] = "creating textures";
char ogl_benchmark_texture_text_100715b0[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\quality.cpp";
char ogl_benchmark_texture_text_100715f8[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\quality.cpp";
volatile std::uint32_t ogl_benchmark_texture_refresh_1007a50c = 0;
volatile std::uint32_t ogl_benchmark_texture_width_1007a510 = 0;
volatile std::uint32_t ogl_benchmark_texture_height_1007a514 = 0;
void* volatile ogl_benchmark_texture_pixels_1007a518 = nullptr;
const float ogl_benchmark_texture_scale_100661a8 = -1.334f;
}

// === src/graphics/ogl_benchmark_progress.cpp ===
#pragma optimize("", off)
namespace nr::graphics {
namespace {
struct ProgressScratch {
    std::uint8_t pink[4], yellow[4], black[4];
    char text[512];
};
NR_ASSERT_LAYOUT_32((sizeof(ProgressScratch) == 0x20C && offsetof(ProgressScratch, text) == 12), "");

void* renderer() {
    return *reinterpret_cast<void* volatile*>(&ogl_renderer_interface_10079e64);
}

void draw_line(ProgressScratch* scratch, const std::uint8_t* color, std::int32_t y) {
    auto* table = ogl_frame_field<void*>(renderer(), 0);
    auto* text = scratch->text;
    std::uint8_t copied_color[4];
    copy_ogl_upload_color_10003ba0(copied_color, nullptr, color);
    std::uint32_t color_word = 0;
    std::memcpy(&color_word, copied_color, sizeof(color_word));
    using DrawTextFn = void (__thiscall*)(void*, std::int32_t, std::int32_t, const char*, std::uint32_t, std::uint32_t);
    ogl_frame_field<DrawTextFn>(table, 0x8C)(ogl_renderer_interface_10079e64, 30, y, text, color_word, 0u);
}

void projection(void* owner) {
    const double height = static_cast<double>(*reinterpret_cast<const std::int32_t*>(static_cast<const std::uint8_t*>(owner) + 8));
    const double width = static_cast<double>(*reinterpret_cast<const std::int32_t*>(static_cast<const std::uint8_t*>(owner) + 4));
    ortho_ogl_100594f0(0.0, width, 0.0, height);
}
}

// rend_ogl.dll 1001CC80..1001CC97. Retain the first sampled pop target across matrix-mode callbacks.
void __cdecl restore_ogl_benchmark_matrices_1001cc80() {
    auto pop = &glPopMatrix;
    pop();
    glMatrixMode(GL_MODELVIEW);
    pop();
}

// rend_ogl.dll 1001CB40..1001CC73. Capability fields remain views into the real unsized object.
void __fastcall setup_ogl_benchmark_state_1001cb40(void* object) {
    void* volatile owner = object;
    auto units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
    auto disable_client = &glDisableClientState;
    auto disable = &glDisable;
    if (units > 1) {
        for (auto index = units - 1; index >= 0; --index) {
            if (units > 1) {
                auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
                if (client != nullptr) {
                    const auto base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                    client(base + static_cast<std::uint32_t>(index));
                    units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
                }
                if (units > 1) {
                    auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
                    if (active != nullptr) {
                        const auto base = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
                        ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x0C) = index;
                        active(base + static_cast<std::uint32_t>(index));
                    }
                }
            }
            disable(GL_TEXTURE_2D);
            disable_client(GL_TEXTURE_COORD_ARRAY);
            if (index != 0) units = ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19);
        }
    }
    disable_client(GL_NORMAL_ARRAY);
    auto mode = &glMatrixMode;
    mode(GL_MODELVIEW);
    auto push = &glPushMatrix;
    push();
    auto identity = &glLoadIdentity;
    identity();
    mode(GL_PROJECTION);
    push();
    const auto height = ogl_frame_field<std::int32_t>(owner, 8);
    const auto width = ogl_frame_field<std::int32_t>(owner, 4);
    glViewport(0, 0, width, height);
    identity();
    disable(GL_LIGHTING);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_ALWAYS);
    disable(GL_BLEND);
    disable(GL_ALPHA_TEST);
    disable(GL_SCISSOR_TEST);
    glEnable(GL_TEXTURE_2D);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, static_cast<float>(GL_REPLACE));
    projection(owner);
}

// rend_ogl.dll 1001C850..1001CB3B. The public status word is read after the first two text callbacks.
void __fastcall draw_ogl_benchmark_progress_1001c850(void* object, void*, const char* volatile status_home) {
    void* volatile owner = object;
    ProgressScratch scratch;
    restore_ogl_benchmark_matrices_1001cc80();
    initialize_ogl_draw_state_100133b0(static_cast<OglRendererStorage*>(renderer()));
    glDisable(GL_SCISSOR_TEST);
    const auto height = ogl_frame_field<std::int32_t>(owner, 8);
    const auto width = ogl_frame_field<std::int32_t>(owner, 4);
    glViewport(0, 0, width, height);
    projection(owner);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
    scratch.pink[0] = 0xFF; scratch.pink[1] = 0x9B; scratch.pink[2] = 0xFF; scratch.pink[3] = 0xFF;
    scratch.yellow[0] = 0x9B; scratch.yellow[1] = 0x9B; scratch.yellow[2] = 0xFF; scratch.yellow[3] = 0xFF;
    const auto next = ogl_benchmark_spinner_index_1007a51c + 1u;
    ogl_benchmark_spinner_index_1007a51c = next;
    if (next > 3) ogl_benchmark_spinner_index_1007a51c = 0;
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_1007163c);
    draw_line(&scratch, scratch.pink, 0x50);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_10071674);
    draw_line(&scratch, scratch.pink, 0x5E);
    const auto index = ogl_benchmark_spinner_index_1007a51c;
    const auto status = status_home;
    const auto spinner = static_cast<signed char>(ogl_benchmark_spinner_10066150[index]);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_100716a0, static_cast<int>(spinner), status);
    draw_line(&scratch, scratch.pink, 0x82);
    auto memory = ogl_frame_field<std::uint32_t>(owner, 0x44) >> 10;
    if (memory > 32000) format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_100716b4, memory >> 10);
    else format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_100716e4, memory);
    draw_line(&scratch, scratch.pink, 0x90);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_10071714,
        ogl_frame_field<const char*>(ogl_configuration_10079ed0, 0x68));
    draw_line(&scratch, scratch.yellow, 0xC2);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_10071720,
        ogl_frame_field<const char*>(ogl_configuration_10079ed0, 0x58));
    draw_line(&scratch, scratch.yellow, 0xD0);
    format_ogl_effect_name_10059e2e(scratch.text, ogl_benchmark_progress_text_10071730,
        ogl_frame_field<const char*>(ogl_configuration_10079ed0, 0x5C));
    draw_line(&scratch, scratch.yellow, 0xDE);
    scratch.black[0] = 0; scratch.black[1] = 0; scratch.black[2] = 0; scratch.black[3] = 0xFF;
    auto* current = renderer();
    using Present = void (__thiscall*)(void*, std::uint32_t, const std::uint8_t*);
    auto table = ogl_frame_field<const volatile std::uintptr_t*>(current, 0);
    reinterpret_cast<Present>(table[0x48 / 4])(current, 0, scratch.black);
    setup_ogl_benchmark_state_1001cb40(owner);
}
}
#pragma optimize("", on)
#pragma optimize("", on)

// === src/graphics/ogl_benchmark_progress_data.cpp ===
namespace nr::graphics {
char ogl_benchmark_progress_text_1007163c[54] = "Measuring your display adapter's OpenGL capabilities.";
char ogl_benchmark_progress_text_10071674[44] = "This may take a few minutes, please wait...";
char ogl_benchmark_progress_text_100716a0[19] = "(%c) Currently %s.";
char ogl_benchmark_progress_text_100716b4[48] = "Detected %dMB of fast texture memory available.";
char ogl_benchmark_progress_text_100716e4[48] = "Detected %dKB of fast texture memory available.";
char ogl_benchmark_progress_text_10071714[11] = "Vendor: %s";
char ogl_benchmark_progress_text_10071720[13] = "Renderer: %s";
char ogl_benchmark_progress_text_10071730[19] = "Driver Version: %s";
const char ogl_benchmark_spinner_10066150[4]{'|', '\\', '-', '/'};
volatile std::uint32_t ogl_benchmark_spinner_index_1007a51c = 0;
}

// === src/graphics/ogl_benchmark_draw.cpp ===
#pragma optimize("", off)
namespace nr::graphics {
// rend_ogl.dll 1001B050..1001B06D. Both native thresholds compare unsigned DWORDs.
std::uint32_t __cdecl ogl_benchmark_attempts_1001b050(std::uint32_t pixels) {
    if (pixels < 0x96000u) return 4;
    return pixels < 0x226000u ? 3u : 2u;
}

// rend_ogl.dll 1001B070..1001B074.
std::uint32_t __cdecl ogl_benchmark_identity_1001b070(std::uint32_t value) {
    return value;
}

// rend_ogl.dll 1001C110..1001C376. The actual fifth public word also holds the warmup byte.
std::uint32_t __fastcall benchmark_ogl_texture_draw_1001c110(void* owner, void*,
    std::int32_t volatile texture_count_home, GLuint* volatile textures_home,
    std::uint32_t volatile iterations_home, std::uint32_t volatile threshold_home,
    std::uint32_t volatile attempts_home) {
    draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_benchmark_draw_text_1007150c);
    auto passes = attempts_home + 1u;
    std::uint32_t best = 0xFFFFFFFFu;
    auto* warmup = reinterpret_cast<volatile std::uint8_t*>(&attempts_home);
    *warmup = 0;
    if (passes == 0) return best;
    auto begin = &glBegin;
    auto coordinate = &glTexCoord2f;
    auto vertex = &glVertex2i;
    do {
        auto iterations = iterations_home;
        --passes;
        const auto start = static_cast<std::uint32_t>(__rdtsc() >> 6);
        std::uint32_t index = 0;
        while (iterations != 0) {
            const auto count = texture_count_home;
            --iterations;
            ++index;
            if (static_cast<std::int32_t>(index) >= count) index = 0;
            auto* textures = textures_home;
            const auto name = ogl_frame_field<GLuint>(textures, index * 4u);
            glBindTexture(GL_TEXTURE_2D, name);
            if (consume_ogl_error_100143b3(ogl_benchmark_draw_text_10071520, 0x6FC, 1)) return 0;
            auto end = &glEnd;
            for (std::uint32_t polygon = 0; polygon != 100; ++polygon) {
                const auto extent = polygon < 98 ? 4 : polygon == 98 ? 64 : 256;
                const auto low = polygon == 99 ? 0.5f : 0.0f;
                const auto high = polygon == 99 ? 0.55f : 1.0f;
                begin(GL_POLYGON);
                coordinate(low, low); vertex(0, 0);
                coordinate(low, high); vertex(extent, 0);
                coordinate(high, high); vertex(extent, extent);
                coordinate(high, low); vertex(0, extent);
                end();
            }
            const auto elapsed = static_cast<std::uint32_t>(__rdtsc() >> 6) - start;
            if (elapsed > threshold_home) {
                if (*warmup != 0) break;
                if (static_cast<std::int32_t>(iterations) % 5 == 0)
                    draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_benchmark_draw_text_10071564);
            }
        }
        glFinish();
        const auto elapsed = static_cast<std::uint32_t>(__rdtsc() >> 6) - start;
        const auto measured = *warmup;
        if (measured != 0 && elapsed < best) best = elapsed;
        draw_ogl_benchmark_progress_1001c850(owner, nullptr, ogl_benchmark_draw_text_10071574);
        *warmup = 1;
    } while (passes != 0);
    return best;
}
}
#pragma optimize("", on)

// === src/graphics/ogl_benchmark_draw_data.cpp ===
namespace nr::graphics {
// rend_ogl.dll 1007150C.
char ogl_benchmark_draw_text_1007150c[15] = "using textures";
// rend_ogl.dll 10071520.
char ogl_benchmark_draw_text_10071520[66] = "C:\\Views\\prgbuild2_nr2003_beta\\psys\\render\\OpenGL\\src\\quality.cpp";
// rend_ogl.dll 10071564.
char ogl_benchmark_draw_text_10071564[15] = "using textures";
// rend_ogl.dll 10071574.
char ogl_benchmark_draw_text_10071574[15] = "using textures";
}
