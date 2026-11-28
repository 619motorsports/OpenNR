#include "ogl_crt_input.h"
#include "ogl_first_context.h"
#include "ogl_frame_timing.h"
#include "ogl_gamma_control.h"
#include "ogl_material_draw.h"
#include "ogl_renderer_factories.h"
#include "ogl_renderer_module.h"
#include "ogl_resource_constructor.h"
#include "ogl_resource_partition_rebuild.h"
#include "ogl_texture_refresh.h"
#include "runtime/rts_startup.h"
#include <initializer_list>

namespace nr::graphics {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using VoidMethod = void (__thiscall*)(void*);

Byte* at(void* object, std::size_t offset) { return static_cast<Byte*>(object) + offset; }

template<class T> T field(const void* object, std::size_t offset) {
    return ogl_module_field<T>(object, offset);
}
template<class T> void store(void* object, std::size_t offset, T value) {
    ogl_module_store(object, offset, value);
}
template<class Method> Method method(void* object, std::size_t offset) {
    return field<Method>(field<const void*>(object, 0), offset);
}

// 100318B0 and 100318D0 copy forward in eight word steps and a final byte.
void copy_settings(void* output, const void* input) {
    for (unsigned offset = 0; offset != 0x20; offset += 4)
        store(output, offset, field<Word>(input, offset));
    store(output, 0x20, field<Byte>(input, 0x20));
}

// 10032460: freeing the arrays does not change their associated count.
void clear_samples(Byte* samples) {
    for (const auto offset : {8u, 0xcu}) {
        if (auto* const array = field<void*>(samples, offset)) {
            ogl_mem_free_10057d08(array);
            store<void*>(samples, offset, nullptr);
        }
    }
}

struct Sample { float x, y, z, w; };
static_assert(sizeof(Sample) == 0x10);

Sample* allocate_samples(int count) {
    void* allocation;
    if (!ogl_mem_allocate_10057d0e(&allocation, static_cast<Word>(count) * sizeof(Sample)) || !allocation)
        return nullptr;
    auto* const array = static_cast<Sample*>(allocation);
    for (int index = 0; index < count; ++index) array[index] = {0, 0, 0, 1};
    return array;
}

// 10032380, reached with ECX translated by 10032B10.
Word replace_samples(Byte* samples, int count) {
    clear_samples(samples);
    store(samples, 0, count);
    auto* const input = allocate_samples(count);
    store(samples, 8, input);
    if (!input) return 0;
    auto* const projected = allocate_samples(field<int>(samples, 0));
    store(samples, 0xc, projected);
    if (projected) return 1;
    clear_samples(samples);
    return 0;
}

// 10032270: release the embedded texture interface, not the enclosing record.
void release_element_texture(Byte* element) {
    if (auto* const texture = field<void*>(element, 0x21)) {
        auto* const reference = at(texture, 8);
        method<VoidMethod>(reference, 4)(reference);
        store<void*>(element, 0x21, nullptr);
    }
}
// 10031D80: each record starts at the next CRT alphanumeric character.
const char* next_config_line(const char* text, int& position, int length) {
    while (position < length) {
        const int code = static_cast<std::int8_t>(text[position]);
        const auto classified = ogl_multibyte_width_10072bac > 1
            ? classify_ogl_character_1005d34b(code, 0x107)
            : ogl_character_types_100729a0[code] & 0x107u;
        if (classified) break;
        ++position;
    }
    if (position >= length) return nullptr;
    const auto* const first = text + position;
    const auto newline = [](char byte) { return byte == '\n' || byte == '\r'; };
    while (position < length && !newline(text[position])) ++position;
    while (position < length && newline(text[position])) ++position;
    return first;
}

// 100320E0: the scanner writes to the original unaligned field destinations.
bool read_element(Byte* element, const char* line) {
    int primary = 0;
    if (ogl_scan_string_10059ea7(line, "%s %f %f %f %f %f %f %d %d",
        element + 0x25, element + 4, element + 8, element + 0xc, element + 0x10,
        element + 0x14, element + 0x18, &primary, element + 0x1d) != 9) return false;
    store<Byte>(element, 0x1c, primary != 0);
    return true;
}

// 10031E10: group equal texture names without moving the unaligned records.
void group_elements(void* object) {
    auto* current = field<Byte*>(object, 0x4d);
    const auto count = field<int>(object, 0x51);
    for (int i = 1; i < count; ++i) {
        auto* const next = current + 0x6fu * i;
        store(next - 0x6f, 0x6b, next);
    }
    // The native routine writes the tail link even when the parsed count is zero.
    const auto tail = reinterpret_cast<std::uintptr_t>(current) + 0x6fu * static_cast<Word>(count) - 4u;
    store<Byte*>(reinterpret_cast<void*>(tail), 0, nullptr);
    auto* pending = field<Byte*>(current, 0x6b);
    store<Byte*>(current, 0x6b, nullptr);
    if (current) {
        for (;;) {
            Byte* remainder = nullptr;
            while (pending) {
                auto* const next = field<Byte*>(pending, 0x6b);
                if (compare_ogl_name_100641f0(reinterpret_cast<const char*>(pending + 0x25),
                                             reinterpret_cast<const char*>(current + 0x25)) == 0) {
                    store(pending, 0x6b, current);
                    current = pending;
                } else {
                    store(pending, 0x6b, remainder);
                    remainder = pending;
                }
                pending = next;
            }
            store<Byte>(current, 0x65, 1);
            for (auto* member = field<Byte*>(current, 0x6b); member && !field<Byte>(member, 0x65);
                 member = field<Byte*>(member, 0x6b)) store(member, 0x66, current);
            if (!remainder) break;
            pending = field<Byte*>(remainder, 0x6b);
            store(remainder, 0x6b, current);
            current = remainder;
        }
    }
    store(object, 0x55, current);
}

// 10032150: only the leader of each texture-name group owns a texture.
void load_element_texture(Byte* element) {
    if (!field<Byte>(element, 0x65)) return;
    store<void*>(element, 0x21, nullptr);
    void* image;
    if (!ogl_mem_allocate_10057d0e(&image, 0x42) || !image) return;
    store(image, 4, 1u);
    for (unsigned offset = 8; offset != 0x1c; offset += 4) store(image, offset, 0u);
    store<std::uint16_t>(image, 0x24, 1);
    store<std::uint16_t>(image, 0x26, 1);
    for (const auto offset : {0x28u, 0x30u, 0x35u, 0x3du}) store(image, offset, 0u);
    store<Byte>(image, 0x34, 0);
    store<Byte>(image, 0x41, 0);
    store<void* const*>(image, 0, ogl_image_table_10065830);
    auto* const name = reinterpret_cast<const char*>(element + 0x25);
    PapyFile* file;
    if (libfileOpenRead(&file, name)) {
        if (load_ogl_image_100114e0(image, nullptr, name, file, 0, 0, 1)) {
            void* reference = nullptr;
            auto* const renderer = ogl_renderer_interface_10079e64;
            using Bind = Word (__thiscall*)(void*, void**, void*, Word);
            if (method<Bind>(renderer, 0xf4)(renderer, &reference, image, 1))
                store(element, 0x21, reference ? static_cast<Byte*>(reference) - 0x34 : nullptr);
        }
        fileClose(file);
    }
    const auto remaining = field<Word>(image, 4) - 1u;
    store(image, 4, remaining);
    if (static_cast<int>(remaining) <= 0) {
        using Delete = void* (__thiscall*)(void*, Word);
        method<Delete>(image, 0)(image, 1);
    }
}


struct SinCos { float sin, cos; };
SinCos sincos_x87(float radians) {
    float sine, cosine;
    __asm {
        fld radians
        fsincos
        fstp cosine
        fstp sine
    }
    return {sine, cosine};
}

constexpr double draw_threshold = 0.0001; // 10066EA0 (binary64)
volatile Byte project_draw_samples_100720e4 = 1;

struct ViewState { Word words[3]; };
using ReadViewState = const ViewState* (__thiscall*)(void*);
using SetViewState = void (__thiscall*)(void*, Word, Word, Word);
using ReadRect = const RECT* (__thiscall*)(void*);
using ReadFloats = const float* (__thiscall*)(void*);
using ViewReady = Byte (__thiscall*)(void*);
using DrawElement = void (__thiscall*)(void*, const RECT*, float, float, float, const void*, int);

void* current_view() {
    return field<void*>(ogl_material_draw_view_1017a90c, 0);
}
Byte* view_owner(void* view) {
    return view ? static_cast<Byte*>(view) - 4 : nullptr;
}
void apply_view(Byte* owner, const ViewState& state) {
    method<SetViewState>(owner, 8)(owner, state.words[0], state.words[1], state.words[2]);
    auto* const view = owner + 4;
    method<VoidMethod>(view, 0xc)(view);
}
void reset_matrices() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
void ortho_view(const RECT* rect) {
    ortho_ogl_100594f0(rect->left, rect->right, rect->bottom, rect->top);
}
bool has_intensity(const void* object) {
    return field<float>(object, 0x39) > draw_threshold || field<float>(object, 0x3d) > draw_threshold;
}

// 100324A0: transform homogeneous points and compact the inside samples in place.
void project_samples_100324a0(void* samples, Byte* owner) {
    if (!owner || !field<Sample*>(samples, 8) || !field<Sample*>(samples, 0xc)) return;
    auto* const view = owner + 4;
    const auto* const matrix = method<ReadFloats>(view, 0x28)(view);
    const auto count = field<int>(samples, 0);
    if (count > 0) {
        const auto* const input = field<Sample*>(samples, 8);
        auto* const output = field<Sample*>(samples, 0xc);
        for (int i = 0; i < count; ++i) {
            const auto [x, y, z, w] = input[i];
            const auto product = [&](float value, int index) { return static_cast<double>(value) * matrix[index]; };
            output[i] = {
                static_cast<float>(((product(w, 3) + product(y, 1)) + product(x, 0)) + product(z, 2)),
                static_cast<float>(((product(w, 7) + product(z, 6)) + product(x, 4)) + product(y, 5)),
                static_cast<float>(((product(w, 11) + product(y, 9)) + product(z, 10)) + product(x, 8)),
                static_cast<float>(((product(z, 14) + product(x, 12)) + product(w, 15)) + product(y, 13)),
            };
        }
    }
    store(samples, 4, 0);
    const auto near_plane = *method<ReadFloats>(view, 0x34)(view);
    for (int i = 0; i < field<int>(samples, 0); ++i) {
        auto* const output = field<Sample*>(samples, 0xc);
        const auto [x, y, z, w] = output[i];
        if (!(w > near_plane)) continue;
        const auto inverse = 1.0 / w;
        const Sample divided{static_cast<float>(x * inverse), static_cast<float>(y * inverse),
                             static_cast<float>(z * inverse), static_cast<float>(w * inverse)};
        output[i] = divided;
        if (divided.x > -1 && divided.x < 1 && divided.y > -1 && divided.y < 1) {
            const auto index = field<int>(samples, 4);
            output[index] = divided;
            store(samples, 4, index + 1);
        }
    }
}

int truncate_x87(double value) {
    int result;
    __asm {
        fld value
        call truncate_ogl_x87_10059614
        mov result, eax
    }
    return result;
}
Byte color_byte(double value) { return static_cast<Byte>(truncate_x87(value * 255.0)); }

// 100326C0: only the leading record binds its group texture, once per pass.
void __fastcall bind_element_texture_100326c0(void* element) {
    if (!field<Byte>(element, 0x65) || field<Byte>(element, 0x6a)) return;
    const auto* const texture = field<void*>(element, 0x21);
    store<Byte>(element, 0x6a, 1);
    glBindTexture(GL_TEXTURE_2D, ogl_texture_names_1016d9d0[field<Word>(texture, 0x8c)]);
}

// 100326F0: draw the clipped optical-element quad; the final stack word is unused.
void __attribute__((thiscall)) draw_element_100326f0(void* element, const RECT* rect,
    float x, float y, float intensity, const void* color, int) {
    if (field<Byte>(element, 0x65) && !field<void*>(element, 0x21)) return;
    const auto origin_x = rect->left;
    const auto origin_y = rect->top;
    const auto width = rect->right - origin_x + 1;
    const auto height = rect->bottom - origin_y + 1;
    const double extent = static_cast<double>(width) * field<float>(element, 4);
    const double radius = extent * 0.5;
    const auto scale = field<float>(element, 8);
    const auto center_x = (static_cast<double>(x) * scale + 1.0) * (static_cast<float>(width) * 0.5);
    const auto center_y = static_cast<float>((1.0 - static_cast<double>(y) * scale) *
                                             (static_cast<float>(height) * 0.5));
    float x0 = static_cast<float>(center_x - radius), x1 = static_cast<float>(center_x + radius);
    float y0 = static_cast<float>(center_y - radius), y1 = static_cast<float>(center_y + radius);
    if (!(x1 >= 0 && y1 >= 0 && x0 < static_cast<float>(width) && y0 < static_cast<float>(height))) return;

    double alpha = static_cast<double>(intensity) * field<float>(element, 0x18);
    if (alpha < 0) alpha = 0;
    else if (alpha > 1) alpha = 1;
    Byte red, green, blue, opacity;
    const auto tint_r = field<float>(element, 0xc);
    const auto tint_g = field<float>(element, 0x10);
    const auto tint_b = field<float>(element, 0x14);
    const auto r = static_cast<double>(tint_r) * field<float>(color, 0);
    const auto g = static_cast<double>(tint_g) * field<float>(color, 4);
    const auto b = static_cast<double>(tint_b) * field<float>(color, 8);
    if (field<Byte>(element, 0x1c)) {
        red = color_byte(r * alpha);
        green = color_byte(g * alpha);
        blue = color_byte(b * alpha);
        opacity = 255;
    } else {
        const auto rounded_r = static_cast<float>(r);
        const auto rounded_g = static_cast<float>(g);
        const auto rounded_b = static_cast<float>(b);
        const auto ratio_r = tint_r > draw_threshold ? static_cast<float>(static_cast<double>(rounded_r) / tint_r) : 1.0f;
        const auto ratio_g = tint_g > draw_threshold ? static_cast<float>(static_cast<double>(rounded_g) / tint_g) : 1.0f;
        const auto ratio_b = tint_b > draw_threshold ? static_cast<double>(rounded_b) / tint_b : 1.0;
        const auto ratio_rg = ratio_r > ratio_g ? ratio_r : ratio_g;
        opacity = color_byte(alpha * (ratio_rg > ratio_b ? ratio_rg : ratio_b));
        red = color_byte(rounded_r);
        green = color_byte(rounded_g);
        blue = color_byte(rounded_b);
    }
    const auto size = static_cast<float>(extent);
    float u0 = 0, u1 = 1, v1 = 1;
    if (y0 < 0) {
        u0 = static_cast<float>(-static_cast<double>(y0) / size);
        y0 = 0;
    }
    if (x1 >= static_cast<float>(width)) {
        u1 = static_cast<float>(1.0 - (static_cast<double>(x1) - (width - 1)) / size);
        x1 = static_cast<float>(width - 1);
    }
    if (y1 >= static_cast<float>(height)) {
        v1 = static_cast<float>(1.0 - (static_cast<double>(y1) - (height - 1)) / size);
        y1 = static_cast<float>(height - 1);
    }
    x0 = static_cast<float>(static_cast<double>(x0) + origin_x);
    x1 = static_cast<float>(static_cast<double>(x1) + origin_x);
    y0 = static_cast<float>(static_cast<double>(y0) + origin_y);
    y1 = static_cast<float>(static_cast<double>(y1) + origin_y);
    auto* const leader = field<void*>(element, 0x66);
    auto* const texture_owner = leader ? leader : element;
    method<VoidMethod>(texture_owner, 4)(texture_owner);
    glColor4ub(red, green, blue, opacity);
    glBegin(GL_POLYGON);
    glTexCoord2f(0, u0); glVertex2f(x0, y0);
    glTexCoord2f(u1, u0); glVertex2f(x1, y0);
    glTexCoord2f(u1, v1); glVertex2f(x1, y1);
    glTexCoord2f(0, v1); glVertex2f(x0, y1);
    glEnd();
}

void* const element_table_10066ec4[2]{
    reinterpret_cast<void*>(&draw_element_100326f0), reinterpret_cast<void*>(&bind_element_texture_100326c0),
};

// 10033D20: initialize overlay state once, but select blending on every call.
void prepare_overlay_10033d20(void* object, Byte additive) {
    if (!field<Byte>(object, 0x6d)) {
        auto* const view = current_view();
        store<Byte>(object, 0x6d, 1);
        const auto* const rect = method<ReadRect>(view, 0x3c)(view);
        auto* const renderer = ogl_renderer_interface_10079e64;
        method<VoidMethod>(renderer, 0x180)(renderer);
        reset_matrices();
        ortho_view(rect);
        glDisable(GL_LIGHTING);
        glDisable(GL_LIGHT0);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glEnable(GL_BLEND);
        glShadeModel(GL_SMOOTH);
        glDisableClientState(GL_NORMAL_ARRAY);
        glDisableClientState(GL_COLOR_ARRAY);
        glDisableClientState(GL_VERTEX_ARRAY);
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
    }
    if (additive) glBlendFunc(GL_ONE, GL_ONE);
    else glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void save_overlay_view(void* object, Byte* owner) {
    if (field<Byte>(object, 0x6e)) return;
    store<Byte>(object, 0x6e, 1);
    store(object, 0x6f, field<ViewState>(method<ReadViewState>(owner, 0x34)(owner), 0));
    apply_view(owner, {});
}

// 10033970: project the source and draw the configured optical elements.
void draw_overlay_elements_10033970(void* object) {
    const auto intensity = static_cast<float>(static_cast<double>(field<float>(object, 0x39)) *
                                              field<float>(object, 0x35));
    if (!field<void*>(object, 0x4d) || !(intensity > draw_threshold)) return;
    auto* const active = current_view();
    if (!active || !method<ViewReady>(active, 0x4c)(active)) return;
    auto* const owner = view_owner(current_view());
    save_overlay_view(object, owner);
    auto* const view = owner + 4;
    const auto* const matrix = method<ReadFloats>(view, 0x28)(view);
    const auto x = field<float>(object, 0x25) * 100.0;
    const auto y = field<float>(object, 0x29) * 100.0;
    const auto z = field<float>(object, 0x2d) * 100.0;
    const auto component = [&](int offset) {
        return static_cast<float>(((matrix[offset + 2] * z + matrix[offset + 1] * y) +
                                    matrix[offset] * x) + matrix[offset + 3]);
    };
    const auto projected_x = component(0), projected_y = component(4), w = component(12);
    const auto near_plane = *method<ReadFloats>(view, 0x34)(view);
    const auto* const rect = method<ReadRect>(view, 0x3c)(view);
    if (!rect || !(w > near_plane)) return;
    const auto reciprocal = 1.0 / w;
    const auto view_x = static_cast<float>(projected_x * reciprocal);
    const auto view_y = static_cast<float>(projected_y * reciprocal);
    glEnable(GL_TEXTURE_2D);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    auto* const first = field<Byte*>(object, 0x55);
    for (auto* node = first; node; node = field<Byte*>(node, 0x6b)) store<Byte>(node, 0x6a, 0);
    int index = 0;
    for (auto* node = first; node; node = field<Byte*>(node, 0x6b), ++index) {
        if (field<int>(node, 0x1d) == (field<Byte>(object, 0x34) ? 2 : 1)) continue;
        prepare_overlay_10033d20(object, field<Byte>(node, 0x1c));
        method<DrawElement>(node, 0)(node, rect, view_x, view_y, intensity, at(object, 0xc), index);
    }
}

// 10033B70: draw the viewport-sized translucent color wash.
void draw_overlay_wash_10033b70(void* object) {
    const auto intensity = static_cast<float>(static_cast<double>(field<float>(object, 0x3d)) *
                                              field<float>(object, 0x35));
    auto* view = current_view();
    if (!view) return;
    const auto* const rect = method<ReadRect>(view, 0x3c)(view);
    if (!rect || !(intensity > draw_threshold)) return;
    view = current_view();
    if (!view || !method<ViewReady>(view, 0x4c)(view)) return;
    const auto alpha = color_byte(intensity);
    const auto red = color_byte(field<float>(object, 0xc));
    const auto green = color_byte(field<float>(object, 0x10));
    const auto blue = color_byte(field<float>(object, 0x14));
    if (!field<Byte>(object, 0x6e)) save_overlay_view(object, view_owner(current_view()));
    prepare_overlay_10033d20(object, 0);
    glDisable(GL_TEXTURE_2D);
    glColor4ub(red, green, blue, alpha);
    glBegin(GL_POLYGON);
    glVertex2f(static_cast<float>(rect->left), static_cast<float>(rect->top + 1));
    glVertex2f(static_cast<float>(rect->right), static_cast<float>(rect->top + 1));
    glVertex2f(static_cast<float>(rect->right), static_cast<float>(rect->bottom));
    glVertex2f(static_cast<float>(rect->left), static_cast<float>(rect->bottom));
    glEnd();
    glGetError();
}

// 10033E20: restore only the state that this two-part overlay saved.
void restore_overlay_10033e20(void* object) {
    if (field<Byte>(object, 0x6d)) {
        store<Byte>(object, 0x6d, 0);
        glEnable(GL_LIGHTING);
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_CULL_FACE);
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    }
    if (field<Byte>(object, 0x6e)) {
        auto* const owner = view_owner(current_view());
        store<Byte>(object, 0x6e, 0);
        apply_view(owner, field<ViewState>(object, 0x6f));
    }
}

struct PixelPosition { float x, y, z; };
using PixelColor = Byte[3];
static_assert(sizeof(PixelPosition) == 0xc && sizeof(PixelColor) == 3);
constexpr int sample_limit = 32 * 32;

// 10032B60 and 10032BC0: write a black pixel or read its back-buffer RGB value.
void write_occlusion_pixels_10032b60(const PixelPosition* positions, int count) {
    glFlush();
    const PixelColor black{};
    for (int i = 0; i < count; ++i) {
        glRasterPos2fv(&positions[i].x);
        glDrawPixels(1, 1, GL_RGB, GL_UNSIGNED_BYTE, black);
    }
}

void read_occlusion_pixels_10032bc0(const PixelPosition* positions, PixelColor* pixels, int count) {
    glFlush();
    glReadBuffer(GL_BACK);
    glPixelTransferi(GL_MAP_COLOR, 0);
    glPixelTransferi(GL_RED_SCALE, 1);
    glPixelTransferi(GL_RED_BIAS, 0);
    glPixelTransferi(GL_GREEN_SCALE, 1);
    glPixelTransferi(GL_GREEN_BIAS, 0);
    glPixelTransferi(GL_BLUE_SCALE, 1);
    glPixelTransferi(GL_BLUE_BIAS, 0);
    glPixelTransferi(GL_ALPHA_SCALE, 1);
    glPixelTransferi(GL_ALPHA_BIAS, 0);
    for (int i = 0; i < count; ++i) {
        const auto y = truncate_x87(positions[i].y);
        const auto x = truncate_x87(positions[i].x);
        glReadPixels(x, y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, pixels[i]);
        glGetError();
    }
}

double pixel_match(double value, bool& matched) {
    if (value >= 0.97f && value <= 1.02f) return 1;
    value *= value < 0.97f ? 1.0309278f : 0.98039216f;
    if (!(value > 0.9f && value < 1.05f)) {
        matched = false;
        return 0;
    }
    return value < 1.0 ? (value - 0.9f) * 9.999998f : (1.05f - value) * 20.00002f;
}

// 10031CA0: keep the x87 power result live through the native interpolation.
void smooth_occlusion_10031ca0(void* object, int count) {
    const auto frequency = field<float>(ogl_frame_timing_10079f40, 0);
    if (!(frequency > 0)) {
        store(object, 0x35, 0.0f);
        return;
    }
    const auto increment = static_cast<float>(1.0 / frequency);
    if (count != field<int>(object, 0x45)) {
        store(object, 0x45, count);
        store(object, 0x49, 0.0f);
    }
    const auto elapsed = static_cast<float>(static_cast<double>(increment) + field<float>(object, 0x49));
    store(object, 0x49, elapsed);
    const float old_value = field<float>(object, 0x35), next_value = field<float>(object, 0x41);
    const double half = 0.5;
    const float one = 1.0f, scale_elapsed = 32.0f, scale_increment = 4.0f;
    const float threshold = 0.001f, interpolate_scale = 999.99994f;
    float rounded_power, mix, result;
    __asm {
        fld half
        fld elapsed
        fmul scale_elapsed
        call ogl_x87_power_10059640
        fcom threshold
        fst rounded_power
        fnstsw ax
        and eax, 4100h
        je interpolate_done
        fmul interpolate_scale
        fstp mix
        fld half
        fld increment
        fmul scale_increment
        call ogl_x87_power_10059640
        fld one
        fsub mix
        fmulp st(1), st
        fld mix
        fmul rounded_power
        faddp st(1), st
    interpolate_done:
        fld one
        fsub st, st(1)
        fmul next_value
        fxch st(1)
        fmul old_value
        faddp st(1), st
        fstp result
    }
    store(object, 0x35, result);
}

void* current_drawable() {
    auto* const renderer = ogl_renderer_interface_10079e64;
    using GetDrawable = void* (__thiscall*)(void*);
    return renderer ? method<GetDrawable>(renderer, 0x210)(renderer) : nullptr;
}

int sample_occlusion(void* object, Byte* owner, float sample_count) {
    const auto saved = field<ViewState>(method<ReadViewState>(owner, 0x34)(owner), 0);
    apply_view(owner, {});
    project_samples_100324a0(at(object, 0x5d), owner);
    apply_view(owner, saved);
    auto* const view = owner + 4;
    const auto* const rect = method<ReadRect>(view, 0x3c)(view);
    const auto half_width = static_cast<float>((rect->right - rect->left + 1) * 0.5);
    const auto origin_x = rect->left, origin_y = rect->top;
    const auto half_height = static_cast<float>((rect->bottom - origin_y + 1) * 0.5);
    auto* const drawable = current_drawable();
    auto* const client = reinterpret_cast<RECT*>(at(drawable, 0x14));
    GetClientRect(field<HWND>(drawable, 8), client);
    if (client->left == client->right) client->right = client->left + 1;
    if (client->top == client->bottom) client->bottom = client->top + 1;
    const auto client_width = static_cast<float>(client->right - client->left);
    const auto client_height = static_cast<float>(client->bottom - client->top);
    const auto count = field<int>(object, 0x61);
    if (count <= 0) return 0;
    const auto* const projected = field<Sample*>(object, 0x69);
    PixelPosition positions[sample_limit];
    int visible = 0;
    for (int i = 0; i < count; ++i) {
        const auto& point = projected[i];
        if (!(point.x > -1 && point.x < 1 && point.y > -1 && point.y < 1)) continue;
        const auto x = static_cast<float>((point.x + 1.0) * half_width + origin_x);
        const auto y = static_cast<float>((client_height - 1.0) - ((1.0 - point.y) * half_height + origin_y));
        if (x >= 0 && x < client_width && y >= 0 && y < client_height) {
            positions[visible].x = x;
            positions[visible].y = y;
            ++visible;
        }
    }
    if (!visible) return 0;
    PixelColor colors[sample_limit];
    read_occlusion_pixels_10032bc0(positions, colors, visible);
    bool inverted[3];
    float reciprocal[3];
    for (unsigned c = 0; c < 3; ++c) {
        const auto reference = field<float>(object, 0xc + 4 * c);
        inverted[c] = reference < 0.0001f;
        reciprocal[c] = inverted[c] ? 0.0f : static_cast<float>(1.0 / (reference * 255.0));
    }
    int matched = 0;
    double total = 0;
    for (int i = 0; i < visible; ++i) {
        const auto normalize = [&](unsigned c) {
            return inverted[c] ? 1.0 - colors[i][c] * static_cast<double>(0.003921569f)
                               : colors[i][c] * static_cast<double>(reciprocal[c]);
        };
        bool valid = true;
        const auto red = pixel_match(normalize(0), valid);
        const auto green = pixel_match(static_cast<float>(normalize(1)), valid);
        const auto blue = pixel_match(static_cast<float>(normalize(2)), valid);
        total += (blue * green) * red;
        matched += valid;
    }
    const auto strength = total / sample_count;
    store(object, 0x41, static_cast<float>(strength > 1 ? 1 : strength));
    return matched;
}
} // namespace

void __attribute__((thiscall)) set_ogl_scene_shared_settings_100318b0(void* object, const void* settings) {
    if (settings) copy_settings(at(object, 4), settings);
}

void __attribute__((thiscall)) get_ogl_scene_shared_settings_100318d0(void* object, void* settings) {
    if (settings) copy_settings(settings, at(object, 4));
}

void __attribute__((thiscall)) set_ogl_scene_shared_flag_100318f0(void* object, Byte enabled) {
    store(object, 0x33, enabled);
}

void __attribute__((thiscall)) set_ogl_scene_shared_flag_10031900(void* object, Byte enabled) {
    store(object, 0x32, enabled);
}

void __fastcall rebuild_ogl_scene_shared_samples_10031910(void* object) {
    method<VoidMethod>(object, 0x2c)(object);
    if (field<float>(object, 0x18) > 0x1.657184p-1f) store(object, 0x18, 0x1.657184p-1f);
    if (field<int>(object, 0x1c) > 32) store(object, 0x1c, 32);
    const auto side = field<int>(object, 0x1c);
    if (field<Byte>(object, 0x24) && side > 1 && field<float>(object, 0x18) > 0) {
        struct GridPoint { float row, column; };
        GridPoint grid[32 * 32];
        int count = 0;
        const auto step = static_cast<float>(1.0 / (side - 1));
        for (int row = 0; row < side; ++row) {
            const auto y = row * static_cast<double>(step) - 0.5;
            for (int column = 0; column < side; ++column) {
                const auto x = column * static_cast<double>(step) - 0.5;
                if (x * x + y * y < 0.25) grid[count++] = {static_cast<float>(y), static_cast<float>(x)};
            }
        }
        using Allocate = Word (__thiscall*)(void*, int);
        if (method<Allocate>(object, 0x30)(object, count)) {
            float rotation[9];
            set_ogl_resource_rotation_10058300(rotation, field<float>(object, 4), field<float>(object, 8), 0);
            const float axis[3]{1, 0, 0};
            transform_ogl_vector_10058100(at(object, 0x25), rotation, axis);
            using SetPoint = void (__thiscall*)(void*, int, const float*);
            for (int index = 0; index < count; ++index) {
                const auto first = sincos_x87(static_cast<float>(grid[index].row *
                    static_cast<double>(field<float>(object, 0x18)) * -0.5));
                const auto rotated_x = static_cast<float>(first.cos - first.sin * 0.0);
                const auto rotated_y = static_cast<float>(first.sin + first.cos * 0.0);
                const auto second = sincos_x87(static_cast<float>(grid[index].column *
                    static_cast<double>(field<float>(object, 0x18)) * 0.5));
                const float direction[3]{
                    static_cast<float>(second.sin * 0.0 + static_cast<double>(second.cos) * rotated_x),
                    rotated_y,
                    static_cast<float>(second.cos * 0.0 - static_cast<double>(second.sin) * rotated_x),
                };
                float point[3];
                transform_ogl_vector_10058100(point, rotation, direction);
                for (auto& component : point) component = static_cast<float>(component * 100.0);
                method<SetPoint>(object, 0x34)(object, index, point);
            }
            return;
        }
    }
    store<Byte>(object, 0x24, 0);
}

void __fastcall release_ogl_scene_shared_10031ba0(void* object) {
    const auto references = field<Word>(object, 0x59);
    if (static_cast<int>(references) <= 0) return;
    if (references == 1) {
        method<VoidMethod>(object, 0x2c)(object);
        method<VoidMethod>(object, 0x4c)(object);
    }
    store(object, 0x59, field<Word>(object, 0x59) - 1u);
}

void __attribute__((thiscall)) set_ogl_scene_shared_flag_10031bc0(void* object, Byte enabled) {
    store(object, 0x34, enabled);
}

void __attribute__((thiscall)) update_ogl_scene_shared_intensity_10031bd0(void* object, const float* direction) {
    double alignment = 0;
    if (direction) {
        alignment = static_cast<double>(field<float>(object, 0x2d)) * field<float>(direction, 8);
        alignment += static_cast<double>(field<float>(object, 0x29)) * field<float>(direction, 4);
        alignment += static_cast<double>(field<float>(object, 0x25)) * field<float>(direction, 0);
    }
    alignment -= static_cast<double>(0.2f);
    if (alignment < 0) alignment = 0;
    auto* const renderer = ogl_renderer_interface_10079e64;
    const auto intensity = static_cast<float>(alignment * 1.25 * field<float>(object, 0x20));
    store(object, 0x39, field<Byte>(object, 0x32) && field<Byte>(renderer, 0x4e)
        ? static_cast<float>(static_cast<double>(intensity) * intensity) : 0.0f);
    store(object, 0x3d, field<Byte>(object, 0x33) && field<Byte>(renderer, 0x4e)
        ? static_cast<float>(static_cast<double>(intensity) * field<float>(object, 0x39) * 0.8f) : 0.0f);
}

float __fastcall get_ogl_scene_shared_intensity_10031c70(void* object) {
    return field<float>(object, 0x39);
}

float __fastcall get_ogl_scene_shared_intensity_10031c80(void* object) {
    return field<float>(object, 0x3d);
}

void __fastcall load_ogl_scene_shared_elements_10031ed0(void* object) {
    if (!fileChDir(fileGetHomeDir()) || !fileChDir("effects")) return;
    PapyFile* file;
    if (!libfileOpenRead(&file, "sunfx.txt")) return;
    const auto size = fileSize(file);
    if (!size) {
        fileClose(file);
        return;
    }
    void* allocation;
    // The native allocation-failure exit does not close the opened file.
    if (!ogl_mem_allocate_10057d0e(&allocation, size) || !allocation) return;
    _fileReadExact(file, allocation, size);
    fileClose(file);
    const auto* const text = static_cast<const char*>(allocation);
    const auto length = static_cast<int>(size);
    int position = 0;
    if (auto* const flags = next_config_line(text, position, length)) {
        int before = 0;
        ogl_scan_string_10059ea7(flags, "%d", &before);
        store<Byte>(object, 0x31, before != 0);
        if (auto* const count = next_config_line(text, position, length)) {
            ogl_scan_string_10059ea7(count, "%d", at(object, 0x51));
            if (field<int>(object, 0x51) > 16) store(object, 0x51, 16);
            method<VoidMethod>(object, 0x50)(object);
            if (field<void*>(object, 0x4d)) {
                int parsed = 0;
                while (parsed < field<int>(object, 0x51)) {
                    const auto* const line = next_config_line(text, position, length);
                    if (!line) break;
                    if (read_element(at(field<void*>(object, 0x4d), 0x6f * parsed), line)) ++parsed;
                }
                store(object, 0x51, parsed);
                group_elements(object);
                for (auto* element = field<Byte*>(object, 0x55); element;
                     element = field<Byte*>(element, 0x6b)) load_element_texture(element);
            }
        }
    }
    ogl_mem_free_10057d08(allocation);
}


void __fastcall release_ogl_scene_shared_elements_100320a0(void* object) {
    if (!field<void*>(object, 0x4d)) return;
    for (int index = 0; index < field<int>(object, 0x51); ++index)
        release_element_texture(at(field<void*>(object, 0x4d), 0x6f * index));
    method<VoidMethod>(object, 0x54)(object);
    store(object, 0x51, 0);
}

Word __attribute__((thiscall)) allocate_ogl_scene_shared_samples_10032b10(void* object, int count) {
    return replace_samples(at(object, 0x5d), count);
}

void __attribute__((thiscall)) set_ogl_scene_shared_sample_10032b20(void* object, Word index, const float* input) {
    if (auto* const array = field<void*>(object, 0x65)) {
        auto* const point = at(array, index * 0x10u);
        __asm {
            mov eax, point
            mov ecx, input
            fld dword ptr [ecx]
            fstp dword ptr [eax]
            fld dword ptr [ecx + 4]
            fstp dword ptr [eax + 4]
            fld dword ptr [ecx + 8]
            fstp dword ptr [eax + 8]
            mov dword ptr [eax + 0ch], 3f800000h
        }
    }
}

void __fastcall release_ogl_scene_shared_samples_10032b50(void* object) {
    clear_samples(at(object, 0x5d));
}

void __fastcall free_ogl_scene_shared_elements_10033910(void* object) {
    if (auto* const elements = field<void*>(object, 0x4d)) {
        ogl_mem_free_10057d08(elements);
        store<void*>(object, 0x4d, nullptr);
    }
}

void __fastcall draw_ogl_scene_shared_occlusion_10032c90(void* object) {
    auto* const active = current_view();
    auto* const owner = view_owner(active);
    if (!field<Sample*>(object, 0x65) || !field<Sample*>(object, 0x69) || !owner ||
        !method<ViewReady>(active, 0x4c)(active) || !has_intensity(object)) return;

    const auto saved = field<ViewState>(method<ReadViewState>(owner, 0x34)(owner), 0);
    apply_view(owner, {});
    if (project_draw_samples_100720e4) project_samples_100324a0(at(object, 0x5d), owner);
    if (project_draw_samples_100720e4) reset_matrices();
    auto* const view = owner + 4;
    const auto* const rect = method<ReadRect>(view, 0x3c)(view);
    if (project_draw_samples_100720e4) ortho_view(rect);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glDisable(GL_LIGHT0);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    const auto left = rect->left, top = rect->top;
    const auto half_width = static_cast<float>((rect->right - left + 1) * 0.5);
    const auto half_height = static_cast<float>((rect->bottom - top + 1) * 0.5);
    const auto count = field<int>(object, 0x61);
    PixelPosition positions[sample_limit];
    for (int i = 0; i < count; ++i) {
        if (!project_draw_samples_100720e4) {
            const auto& point = field<Sample*>(object, 0x65)[i];
            positions[i] = {point.x, point.y, point.z};
        } else {
            const auto& point = field<Sample*>(object, 0x69)[i];
            const auto x = static_cast<float>((point.x + 1.0) * half_width);
            const auto y = static_cast<float>((1.0 - point.y) * half_height);
            positions[i].x = static_cast<float>(static_cast<double>(left) + x);
            positions[i].y = static_cast<float>(static_cast<double>(top) + y);
        }
    }
    write_occlusion_pixels_10032b60(positions, count);
    apply_view(owner, saved);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_ALWAYS);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
}

void __fastcall measure_ogl_scene_shared_occlusion_10032f50(void* object) {
    auto* active = current_view();
    store(object, 0x41, 0.0f);
    auto* const owner = view_owner(active);
    auto* drawable = static_cast<void*>(nullptr);
    if (auto* const renderer = ogl_renderer_interface_10079e64) {
        using GetDrawable = void* (__thiscall*)(void*);
        drawable = method<GetDrawable>(renderer, 0x210)(renderer);
        active = current_view();
    }
    const auto sample_count = static_cast<float>(field<int>(object, 0x5d));
    int matched = 0;
    if (field<Byte>(object, 0x24) && has_intensity(object) && sample_count > 0 &&
        field<float>(object, 0xc) >= 0 && field<float>(object, 0x10) >= 0 && field<float>(object, 0x14) >= 0 &&
        field<Sample*>(object, 0x65) && field<Sample*>(object, 0x69) && drawable && owner &&
        method<ViewReady>(active, 0x4c)(active) && has_intensity(object))
        matched = sample_occlusion(object, owner, sample_count);
    smooth_occlusion_10031ca0(object, matched);
}

void __fastcall allocate_ogl_scene_shared_elements_100338a0(void* object) {
    const auto count = field<int>(object, 0x51);
    void* allocation;
    if (!ogl_mem_allocate_10057d0e(&allocation, static_cast<Word>(count) * 0x6fu) || !allocation) {
        store<void*>(object, 0x4d, nullptr);
        return;
    }
    auto* element = static_cast<Byte*>(allocation);
    for (int i = 0; i < count; ++i, element += 0x6f) {
        store<void*>(element, 0x21, nullptr);
        store<Byte>(element, 0x65, 0);
        store<void*>(element, 0x66, nullptr);
        store<Byte>(element, 0x6a, 0);
        store<void*>(element, 0x6b, nullptr);
        store<void* const*>(element, 0, element_table_10066ec4);
    }
    store(object, 0x4d, allocation);
}

void __fastcall draw_ogl_scene_shared_overlay_10033930(void* object) {
    if (field<Byte>(object, 0x31)) {
        draw_overlay_wash_10033b70(object);
        draw_overlay_elements_10033970(object);
    } else {
        draw_overlay_elements_10033970(object);
        draw_overlay_wash_10033b70(object);
    }
    restore_overlay_10033e20(object);
}

// 10067150..100671A7, in native address-point order. 100671A8 is independent.
extern void* const ogl_scene_shared_table_10067150[22] = {
    reinterpret_cast<void*>(&retain_ogl_scene_shared_10031b80),
    reinterpret_cast<void*>(&release_ogl_scene_shared_10031ba0),
    reinterpret_cast<void*>(&rebuild_ogl_scene_shared_samples_10031910),
    reinterpret_cast<void*>(&set_ogl_scene_shared_settings_100318b0),
    reinterpret_cast<void*>(&get_ogl_scene_shared_settings_100318d0),
    reinterpret_cast<void*>(&update_ogl_scene_shared_intensity_10031bd0),
    reinterpret_cast<void*>(&get_ogl_scene_shared_intensity_10031c70),
    reinterpret_cast<void*>(&get_ogl_scene_shared_intensity_10031c80),
    reinterpret_cast<void*>(&set_ogl_scene_shared_flag_100318f0),
    reinterpret_cast<void*>(&set_ogl_scene_shared_flag_10031900),
    reinterpret_cast<void*>(&set_ogl_scene_shared_flag_10031bc0),
    reinterpret_cast<void*>(&release_ogl_scene_shared_samples_10032b50),
    reinterpret_cast<void*>(&allocate_ogl_scene_shared_samples_10032b10),
    reinterpret_cast<void*>(&set_ogl_scene_shared_sample_10032b20),
    reinterpret_cast<void*>(&draw_ogl_scene_shared_occlusion_10032c90),
    reinterpret_cast<void*>(&measure_ogl_scene_shared_occlusion_10032f50),
    reinterpret_cast<void*>(&get_ogl_scene_shared_value_10031c90),
    reinterpret_cast<void*>(&draw_ogl_scene_shared_overlay_10033930),
    reinterpret_cast<void*>(&load_ogl_scene_shared_elements_10031ed0),
    reinterpret_cast<void*>(&release_ogl_scene_shared_elements_100320a0),
    reinterpret_cast<void*>(&allocate_ogl_scene_shared_elements_100338a0),
    reinterpret_cast<void*>(&free_ogl_scene_shared_elements_10033910),
};

// 10033970 and 10033B70 also use the three unaligned saved words at +6F..+7A.
alignas(void*) std::uint8_t ogl_scene_shared_object_1017a788[0x7b]{};

void __cdecl initialize_ogl_scene_shared_1004c3d0() {
    auto* const object = ogl_scene_shared_object_1017a788;
    store<Byte>(object, 0x31, 0);
    store<Byte>(object, 0x32, 1);
    store<Byte>(object, 0x33, 1);
    store<Byte>(object, 0x34, 0);
    std::memset(at(object, 0x35), 0, 0x28);
    store<Byte>(object, 0x24, 0);
    std::memset(at(object, 0x5d), 0, 0x12);
    store<void* const*>(object, 0, ogl_scene_shared_table_10067150);
}

void __cdecl initialize_ogl_static_1004c3c0() {
    initialize_ogl_scene_shared_1004c3d0();
}
} // namespace nr::graphics
