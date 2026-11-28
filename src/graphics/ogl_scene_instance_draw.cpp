#include "ogl_material_light.h"
#include "ogl_named_resource_destroy.h"
#include "ogl_white_resource.h"

#include <GL/gl.h>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)

static_assert(__LDBL_MANT_DIG__ == 64);

namespace nr::graphics {
// rend_ogl.dll 10042010. ECX holds the track surface; EDX is not an input.
std::int32_t __fastcall sample_ogl_instance_shadow_planes_10042010(
    void* track, void*, float* planes, float* clip_planes, std::int32_t* clip_indices,
    std::int32_t* clip_counts, std::int32_t* skip_planes, float along, float across,
    float radius, float x, float y, std::uint32_t* track_location);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Count = std::int32_t;
constexpr unsigned profile_offset = 0x474;
constexpr unsigned adapter_offset = 0x470;
constexpr unsigned shadow_child_offset = 0x0c;
constexpr unsigned pass_child_offset = 0x10;
constexpr unsigned planes_offset = 0x58;
constexpr unsigned skip_planes_offset = 0xf8;
constexpr unsigned clip_planes_offset = 0x120;
constexpr unsigned clip_indices_offset = 0x3a0;
constexpr unsigned clip_counts_offset = 0x440;
constexpr unsigned plane_count_offset = 0x468;
constexpr float zero_10065820 = 0.0f;
constexpr float one_100653d0 = 1.0f;
constexpr double darkness_limit_10066ea0 = 0.0001;
constexpr double reverse_clip_bias_10067398 = 0x1.47ae14p-7;

Byte* at(void* object, unsigned offset) { return static_cast<Byte*>(object) + offset; }

template<class T> volatile T& cell(void* object, unsigned offset) {
    return ogl_frame_field<T>(object, offset);
}

template<class Result = void, class... Args>
Result dispatch(void* receiver, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return cell<Method>(cell<void*>(receiver, 0), slot)(receiver, args...);
}

void* renderer() { return cell<void*>(&ogl_renderer_interface_10079e64, 0); }
void* profile(void* instance) { return cell<void*>(instance, profile_offset); }
void* adapter(void* instance) { return cell<void*>(instance, adapter_offset); }

void copy_words(void* target, void* source, unsigned begin, unsigned end) {
    for (unsigned offset = begin; offset != end; offset += 4)
        cell<Word>(target, offset) = cell<Word>(source, offset);
}

void draw_instance_pass(void* instance, Word flag, unsigned slot) {
    if (cell<Word>(profile(instance), 0x0c) & flag) {
        dispatch(adapter(instance), 0x08, instance);
        dispatch(profile(instance), slot);
    }

    auto* child = cell<void*>(instance, pass_child_offset);
    if (!child) return;
    auto* target = profile(child);
    if (!(cell<Word>(target, 0x0c) & flag)) return;

    auto* source = profile(instance);
    copy_words(target, source, 0x44, 0x5c);
    auto& lighting = cell<Byte>(ogl_lighting_inputs_10072430, 0);
    const auto saved = lighting;
    const auto transform_word = cell<Word>(source, 0x5c);
    lighting = 0;
    cell<Word>(target, 0x5c) = transform_word;
    copy_words(target, source, 0x60, 0x84);
    if (dispatch<Byte>(adapter(instance), 0x10, child))
        dispatch(profile(cell<void*>(instance, pass_child_offset)), slot);
    lighting = saved;
}

template<class T> unsigned compare_x87(long double left, T right) {
    std::uint16_t status;
    if constexpr (sizeof(T) == sizeof(float))
        __asm__ volatile("fcomps %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    else
        __asm__ volatile("fcompl %2; fnstsw %%ax" : "=a"(status) : "t"(left), "m"(right) : "st");
    return status & 0x4500u;
}

float peak_channel(void* rgb) {
    const auto green = cell<float>(rgb, 4);
    const auto red = cell<float>(rgb, 0);
    const auto blue = cell<float>(rgb, 8);
    const auto peak = compare_x87(red, green) == 0 ? red : green;
    return compare_x87(peak, blue) == 0 ? peak : blue;
}

float shadow_gray(void* scene, void* ambient, void* diffuse) {
    if (!cell<Word>(scene, 0x2bf5e)) return zero_10065820;
    const auto a = static_cast<long double>(peak_channel(ambient));
    const auto d = static_cast<long double>(peak_channel(diffuse));
    const auto sum = d + a;
    constexpr unsigned less = 0x0100;
    if (compare_x87(sum, darkness_limit_10066ea0) == less) return one_100653d0;
    const auto ratio = a / sum;
    if (compare_x87(ratio, zero_10065820) == less) return zero_10065820;
    if (compare_x87(ratio, one_100653d0) == 0) return one_100653d0;
    return static_cast<float>(ratio);
}

// 10023930 rounds the z product and diagonal correction before reusing them.
// The packet's fourth word is copied by the caller, but the projection uses zero for w.
void make_shadow_matrix(float* matrix, float x, float y, float z, float w, const float* light) {
    const auto lx = -static_cast<long double>(light[0]);
    const auto ly = -static_cast<long double>(light[1]);
    const auto lz = static_cast<float>(-static_cast<long double>(light[2]));
    const auto xx = lx * x;
    const auto yy = ly * y;
    const auto zz = static_cast<float>(static_cast<long double>(lz) * z);
    const auto ww = static_cast<long double>(w) * zero_10065820;
    const auto ww_word = static_cast<float>(ww);
    const auto diagonal = static_cast<float>(-(((ww + zz) + yy) + xx));
    matrix[0] = static_cast<float>(xx + diagonal);
    matrix[4] = static_cast<float>(lx * y);
    matrix[8] = static_cast<float>(lx * z);
    matrix[12] = static_cast<float>(lx * w);
    matrix[1] = static_cast<float>(ly * x);
    matrix[5] = static_cast<float>(yy + diagonal);
    matrix[9] = static_cast<float>(static_cast<long double>(z) * ly);
    matrix[13] = static_cast<float>(ly * w);
    matrix[2] = static_cast<float>(static_cast<long double>(lz) * x);
    matrix[6] = static_cast<float>(static_cast<long double>(lz) * y);
    matrix[10] = static_cast<float>(static_cast<long double>(zz) + diagonal);
    matrix[14] = static_cast<float>(static_cast<long double>(lz) * w);
    matrix[3] = static_cast<float>(static_cast<long double>(x) * zero_10065820);
    matrix[7] = static_cast<float>(static_cast<long double>(y) * zero_10065820);
    matrix[11] = static_cast<float>(static_cast<long double>(z) * zero_10065820);
    matrix[15] = static_cast<float>(static_cast<long double>(ww_word) + diagonal);
}

void enable_shadow_clip(void* instance, unsigned indices, Count clip) {
    const auto index = cell<Count>(instance, indices + 4u * clip);
    const bool reversed = index < 0;
    const auto raw = static_cast<Word>(index);
    const auto plane = clip_planes_offset + 16u * (reversed ? 0u - raw : raw);
    double equation[]{cell<float>(instance, plane), cell<float>(instance, plane + 4),
                      cell<float>(instance, plane + 8), cell<float>(instance, plane + 12)};
    if (reversed) {
        equation[0] = -equation[0];
        equation[1] = -equation[1];
        equation[2] = -equation[2];
        equation[3] = static_cast<double>(-static_cast<long double>(equation[3]) + reverse_clip_bias_10067398);
    }
    const auto slot = GL_CLIP_PLANE0 + static_cast<GLenum>(clip);
    glClipPlane(slot, equation);
    glEnable(slot);
}

void draw_shadow_model(void* instance) {
    if (auto* child = cell<void*>(instance, shadow_child_offset)) {
        auto* source = profile(instance);
        copy_words(profile(child), source, 0x44, 0x84);
        auto* method_owner = adapter(instance);
        if (dispatch<Byte>(method_owner, 0x0c, cell<void*>(instance, shadow_child_offset)))
            dispatch(profile(cell<void*>(instance, shadow_child_offset)), 0x20);
    } else if (dispatch<Byte>(adapter(instance), 0x0c, instance)) {
        dispatch(profile(instance), 0x20);
    }
}

void draw_shadow_plane(void* instance, unsigned plane, const float* light) {
    if (cell<Word>(instance, skip_planes_offset + 4 * plane)) return;
    const auto clips = cell<Count>(instance, clip_counts_offset + 4 * plane);
    for (Count clip = 0; clip < clips; ++clip)
        enable_shadow_clip(instance, clip_indices_offset + 16 * plane, clip);

    const auto offset = planes_offset + 16 * plane;
    const auto w = cell<float>(instance, offset + 12);
    const auto z = cell<float>(instance, offset + 8);
    const auto y = cell<float>(instance, offset + 4);
    const auto x = cell<float>(instance, offset);
    float matrix[16];
    make_shadow_matrix(matrix, x, y, z, w, light);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glMultMatrixf(matrix);
    draw_shadow_model(instance);
    dispatch(renderer(), 0x158, Word{0});
    glPopMatrix();

    for (Count clip = 0; clip < clips; ++clip) glDisable(GL_CLIP_PLANE0 + static_cast<GLenum>(clip));
}
} // namespace

void __fastcall prepare_ogl_instance_shadows_10022050(void* instance, void*, void* track) {
    auto* state = profile(instance);
    const auto along = cell<float>(state, 0x38);
    const auto across = cell<float>(state, 0x3c);
    if (track) {
        const auto y = cell<float>(state, 0x48);
        const auto x = cell<float>(state, 0x44);
        const auto count = sample_ogl_instance_shadow_planes_10042010(track, nullptr,
            reinterpret_cast<float*>(at(instance, planes_offset)),
            reinterpret_cast<float*>(at(instance, clip_planes_offset)),
            reinterpret_cast<Count*>(at(instance, clip_indices_offset)),
            reinterpret_cast<Count*>(at(instance, clip_counts_offset)),
            reinterpret_cast<Count*>(at(instance, skip_planes_offset)), along, across, 4.0f, x, y,
            reinterpret_cast<Word*>(at(instance, 0x50)));
        cell<Count>(instance, plane_count_offset) = count;
        return;
    }

    cell<Word>(instance, planes_offset) = 0;
    cell<Word>(instance, planes_offset + 4) = 0;
    cell<float>(instance, planes_offset + 8) = one_100653d0;
    cell<Word>(instance, planes_offset + 12) = 0;
    cell<Word>(instance, skip_planes_offset) = 0;
    cell<Count>(instance, clip_counts_offset) = 0;
    cell<Count>(instance, plane_count_offset) = 1;
}

void __fastcall draw_ogl_instance_pass8_100223e0(void* instance) {
    draw_instance_pass(instance, 8, 0x10);
}

void __fastcall draw_ogl_instance_pass16_10022310(void* instance) {
    draw_instance_pass(instance, 16, 0x0c);
}

void __fastcall draw_ogl_scene_instance_shadows_10051190(void* scene, void*, float* light,
                                                        void* ambient, void* diffuse, void* tree) {
    float projection_light[4];
    projection_light[1] = cell<float>(light, 4);
    projection_light[0] = cell<float>(light, 0);
    projection_light[3] = cell<float>(light, 12);
    projection_light[2] = cell<float>(light, 8);
    dispatch(renderer(), 0x180);
    glEnable(GL_BLEND);
    glBlendFunc(GL_DST_COLOR, GL_ZERO);
    glDisable(GL_ALPHA_TEST);
    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    const auto gray = shadow_gray(scene, ambient, diffuse);
    glColor4f(gray, gray, gray, one_100653d0);

    auto* const end = at(tree, 4);
    auto* root = cell<void*>(tree, 0x0c);
    auto* node = root ? leftmost_ogl_node_10011cc0(root) : end;
    // 1007A68C holds the instance being drawn, including when its shadow uses a child.
    auto& active_lod = cell<Word>(&ogl_scene_matrix_bank_1007a688, offsetof(OglSceneMatrixBank, matrixIndex));
    while (node != end) {
        auto* next = next_ogl_named_node_1002ddc0(node);
        auto* instance = cell<void*>(node, 0x10);
        if (!cell<Byte>(scene, 0x2bf49)) {
            projection_light[0] = cell<float>(instance, 0x34);
            projection_light[1] = cell<float>(instance, 0x38);
            projection_light[2] = cell<float>(instance, 0x3c);
            projection_light[3] = zero_10065820;
        }
        const auto count = cell<Count>(instance, plane_count_offset);
        active_lod = reinterpret_cast<std::uintptr_t>(instance);
        for (Count plane = 0; plane < count; ++plane)
            draw_shadow_plane(instance, static_cast<unsigned>(plane), projection_light);
        node = next;
    }
    glColor4ub(255, 255, 255, 255);
    glEnable(GL_TEXTURE_2D);
    active_lod = 0;
}
} // namespace nr::graphics
