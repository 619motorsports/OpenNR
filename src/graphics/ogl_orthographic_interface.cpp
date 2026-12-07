#include "../platform/msvc_alias.h"
#include "ogl_renderer_factories.h"

#include "ogl_basic_adapter.h"
#include "ogl_compiled_state.h"
#include "ogl_depth_atlas.h"
#include "ogl_frustum_planes.h"
#include "ogl_named_resource_runtime.h"
#include "ogl_named_resource_virtuals.h"
#include "ogl_perspective_projection.h"
#include "ogl_perspective_apply.h"
#include "ogl_perspective_region.h"
#include "ogl_perspective_view.h"
#include "ogl_profile_export_leaves.h"
#include "ogl_white_resource.h"
#include "ogl_scene_lighting.h"
#include "../core/x87_trig.h"
#include <cstring>
#include <intrin.h>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

namespace nr::graphics {

const float ogl_perspective_angle_scale_100653f4 = 0x1.ca5dc2p+5f;
const float ogl_projection_pixels_1006556c = 640.0f;
alignas(float) const std::uint8_t ogl_depth_atlas_view_10065624[] = {0x8f, 0xc2, 0x05, 0x40};

void* __cdecl set_ogl_resource_quaternion_matrix_10058220(void*, const void*);
std::uint32_t __stdcall ogl_constant_word_10005ba0(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

constexpr char camera_source_1006a3a8[] = R"(C:\Views\prgbuild2_nr2003_beta\psys\render\OpenGL\src\camera.cpp)";

// 10004E00: keep the live quotient for renderer scaling.
__declspec(noinline) void store_orthographic_zoom_10004e00(Byte* reference, bool unscaled) {
    auto* owner = reference - 4;
    const auto width = static_cast<std::int32_t>(ogl_module_field<Word>(owner, 0x22)
        - ogl_module_field<Word>(owner, 0x1a));
    auto* output = reference + (unscaled ? 0x10 : 0x0c);
    const auto quotient = static_cast<long double>(ogl_projection_pixels_1006556c) / width;
    nr2003::core::binding_store_float(owner + 0x0c, quotient);
    const auto zoom = unscaled ? quotient : quotient * ogl_module_field<float>(ogl_renderer_interface_10079e64, 0x6b);
    nr2003::core::binding_store_float(output, zoom);
}

template<bool Negate = false>
double projection_term(const Byte* field) {
    const auto value = static_cast<long double>(ogl_module_field<float>(field, 0));
    return static_cast<double>(Negate ? -value : value);
}

float negative_coordinate(const Byte* field) {
    return -ogl_module_field<float>(field, 0);
}

// These offsets are relative to the reference at owner+4.
void apply_gl_ortho(const Byte* reference, bool reverse_x, const void* clip) {
    const auto* depth = static_cast<const Byte*>(clip);
    const double far_clip = projection_term(depth + 4);
    const double near_clip = projection_term(depth);
    const double gl_top = projection_term<true>(reference + 0xf6);
    const double gl_bottom = projection_term<true>(reference + 0xfa);
    const double right = projection_term(reference + (reverse_x ? 0xee : 0xf2));
    const double left = projection_term(reference + (reverse_x ? 0xf2 : 0xee));
    glOrtho(left, right, gl_bottom, gl_top, near_clip, far_clip);
}

// GLU takes four doubles. The native window setter stores their eight raw words.
void apply_window_override(const Byte* reference) {
    struct Window { double left, bottom, right, top; };
    Window bounds;
    std::memcpy(&bounds, reference + 0x26, sizeof(bounds));
    ortho_ogl_100594f0(bounds.left, bounds.right, bounds.bottom, bounds.top);
}

// 10005040..10005313. The window override does not update the viewport or view matrix.
Word __fastcall apply_ogl_orthographic_10005040(void* receiver) {
    using GetDrawable = void* (__fastcall*)(void*);
    auto* reference = static_cast<Byte*>(receiver);
    auto* renderer = ogl_renderer_interface_10079e64;
    auto* drawable = ogl_module_field<GetDrawable>(ogl_module_field<void*>(renderer, 0), 0x210)(renderer);
    const bool window_override = reference[0x15] != 0;
    if (!window_override) {
        const Word bottom = ogl_module_field<Word>(reference, 0x22);
        const Word top = ogl_module_field<Word>(reference, 0x1a);
        const Word right = ogl_module_field<Word>(reference, 0x1e);
        const Word left = ogl_module_field<Word>(reference, 0x16);
        const Word drawable_height = ogl_module_field<Word>(drawable, 0x20);
        glViewport(static_cast<GLint>(left), static_cast<GLint>(drawable_height - bottom),
            static_cast<GLsizei>(right - left + 1), static_cast<GLsizei>(bottom - top + 1));
    }
    store_orthographic_zoom_10004e00(reference, false);
    store_orthographic_zoom_10004e00(reference, true);

    const auto matrix_mode = &glMatrixMode;
    matrix_mode(GL_PROJECTION);
    glLoadIdentity();
    if (window_override) {
        alignas(8) float capture[16];
        apply_window_override(reference);
        glGetFloatv(GL_PROJECTION_MATRIX, capture);
        matrix_mode(GL_MODELVIEW);
        glLoadIdentity();
    } else {
        const bool reverse_x = reference[0x14] != 0;
        apply_gl_ortho(reference, reverse_x, reference + 0xe6);
        alignas(8) float projection[16];
        glGetFloatv(GL_PROJECTION_MATRIX, projection);
        matrix_mode(GL_MODELVIEW);
        glLoadIdentity();

        const auto rotate = &glRotatef;
        rotate(90.0f, 0.0f, 1.0f, 0.0f);
        rotate(270.0f, 1.0f, 0.0f, 0.0f);
        switch (ogl_module_field<Word>(reference, 0x52)) {
        case 0:
            rotate(negative_coordinate(reference + 0xc6), ogl_module_field<float>(reference, 0xca),
                ogl_module_field<float>(reference, 0xce), ogl_module_field<float>(reference, 0xd2));
            break;
        case 1:
            rotate(negative_coordinate(reference + 0xc2), 1.0f, 0.0f, 0.0f);
            rotate(negative_coordinate(reference + 0xbe), 0.0f, 1.0f, 0.0f);
            rotate(negative_coordinate(reference + 0xba), 0.0f, 0.0f, 1.0f);
            break;
        }
        const float z = negative_coordinate(reference + 0x4e);
        const float y = negative_coordinate(reference + 0x4a);
        const float x = negative_coordinate(reference + 0x46);
        glTranslatef(x, y, z);
        alignas(8) float capture[16];
        glGetFloatv(GL_MODELVIEW_MATRIX, capture);

        alignas(8) float product[16];
        alignas(8) Word converted[16];
        multiply_ogl_perspective_matrices_100591c7(product, capture, projection);
        transfer_ogl_float_matrix_10058b60(converted, nullptr, product);
        transfer_ogl_word_matrix_10058d50(reference + 0x7a, nullptr, converted);
        transpose_ogl_float_matrix_10058dc0(reference + 0x7a);
    }
    return consume_ogl_error_100143b3(camera_source_1006a3a8, 0x3fc, 1) ? 0u : 1u;
}

// 10005320 has the same body as 10004750 after adjusting the four relative calls.
void* __fastcall capture_ogl_orthographic_matrix_10005320(void* reference, void*, void* output) {
    return capture_ogl_perspective_matrix_10004750(reference, nullptr, output);
}

// 100053D0..10005452. The original near and far words are published after GL calls.
__declspec(noinline) void __fastcall set_ogl_orthographic_clip_100053d0(void* receiver, void*, Word, Word) {
    auto* reference = static_cast<Byte*>(receiver);
    const auto* clip = static_cast<const Byte*>(_AddressOfReturnAddress()) + sizeof(void*);
    const auto matrix_mode = &glMatrixMode;
    matrix_mode(GL_PROJECTION);
    glLoadIdentity();
    apply_gl_ortho(reference, false, clip);
    matrix_mode(GL_MODELVIEW);
    const auto* words = reinterpret_cast<const volatile Word*>(clip);
    const Word near_clip = words[0];
    const Word far_clip = words[1];
    reference[0xfe] = 1;
    ogl_module_store(reference, 0xff, near_clip);
    ogl_module_store(reference, 0x103, far_clip);
}

// 10005460..100054D0. Restoring projection does not change modelview contents.
void __fastcall reset_ogl_orthographic_clip_10005460(void* receiver) {
    auto* reference = static_cast<Byte*>(receiver);
    const auto matrix_mode = &glMatrixMode;
    matrix_mode(GL_PROJECTION);
    glLoadIdentity();
    apply_gl_ortho(reference, false, reference + 0xe6);
    matrix_mode(GL_MODELVIEW);
    reference[0xfe] = 0;
}

Word __fastcall publish_ogl_orthographic_planes_100054d0(void* receiver) {
    auto* reference = static_cast<Byte*>(receiver);
    return initialize_ogl_frustum_planes_1004bd80(ogl_frustum_plane_manager_1017a914, nullptr,
        reference + 0x46, reference + 0x56, reference + 0xe6, 0);
}

// 10005540..100055C4. Keep the input quaternion separate from its normalized axis.
void __fastcall set_ogl_orthographic_quaternion_10005540(void* receiver, void*, Word scalar, Word x, Word y, Word z) {
    auto* owner = static_cast<Byte*>(receiver);
    auto* quaternion = owner + 0xda;
    auto* angle_and_axis = owner + 0xca;
    ogl_module_store(quaternion, 12, scalar);
    ogl_module_store(quaternion, 4, y);
    ogl_module_store(quaternion, 8, z);
    ogl_module_store(quaternion, 0, x);
    const auto angle = acos_ogl_float_bits(scalar);
    const auto twice_angle = angle + angle;
    ogl_module_store(angle_and_axis, 8, y);
    const auto degrees = twice_angle * ogl_perspective_angle_scale_100653f4;
    ogl_module_store(angle_and_axis, 4, x);
    ogl_module_store(angle_and_axis, 12, z);
    nr2003::core::binding_store_float(angle_and_axis, degrees);
    normalize_ogl_vector_10057e50(reinterpret_cast<float*>(angle_and_axis + 4));
    ogl_module_store(owner, 0x56, 0u);
    set_ogl_resource_quaternion_matrix_10058220(owner + 0x5a, quaternion);
}

void __fastcall set_ogl_orthographic_window_10005650(void* receiver, void*, Word w0, Word w1,
    Word w2, Word w3, Word w4, Word w5, Word w6, Word w7) {
    ogl_module_store(receiver, 0x2a, w0);
    ogl_module_store(receiver, 0x2e, w1);
    ogl_module_store(receiver, 0x32, w2);
    ogl_module_store(receiver, 0x36, w3);
    ogl_module_store(receiver, 0x3a, w4);
    ogl_module_store(receiver, 0x3e, w5);
    ogl_module_store<Byte>(receiver, 0x19, 1);
    ogl_module_store(receiver, 0x42, w6);
    ogl_module_store(receiver, 0x46, w7);
}

Word __fastcall set_ogl_orthographic_position_10005ad0(void* receiver, void*, Word x, Word y, Word z) {
    ogl_module_store(receiver, 0x4a, x);
    ogl_module_store(receiver, 0x4e, y);
    ogl_module_store(receiver, 0x52, z);
    return z;
}

void __fastcall set_ogl_orthographic_flip_10005af0(void* receiver, void*, Byte flip) {
    ogl_module_store(receiver, 0x18, flip);
}

void* __fastcall read_ogl_orthographic_position_10005b10(Byte* reference) { return reference + 0x46; }
void* __fastcall read_ogl_orthographic_rotation_10005b20(Byte* reference) { return reference + 0x56; }
float __fastcall read_ogl_orthographic_far_10005b50(void* reference) { return ogl_module_field<float>(reference, 0xea); }
void* __fastcall read_ogl_orthographic_matrix_10005b60(Byte* reference) { return reference + 0x7a; }
void* __fastcall read_ogl_orthographic_frustum_10005b70(Byte* reference) { return reference + 0xe6; }
void* __fastcall read_ogl_orthographic_rectangle_10005b80(Byte* reference) { return reference + 0x16; }
Byte __fastcall read_ogl_orthographic_flip_10005b90(const Byte* reference) { return reference[0x14]; }

Word __fastcall set_ogl_orthographic_reference_position_10005d30(Byte* reference, void*, Word x, Word y, Word z) {
    return set_ogl_orthographic_position_10005ad0(reference - 4, nullptr, x, y, z);
}

void __fastcall set_ogl_orthographic_reference_frustum_10005d40(Byte* reference, void*, float near_clip,
    float far_clip, float left, float right, float bottom, float top) {
    set_ogl_orthographic_frustum_10005600(reference - 4, nullptr, near_clip, far_clip, left, right, bottom, top);
}

void __fastcall set_ogl_orthographic_reference_rectangle_10005d50(Byte* reference, void*, Word x, Word y,
    Word width, Word height) {
    set_ogl_orthographic_rectangle_100055d0(reference - 4, nullptr, x, y, width, height);
}
} // namespace

__declspec(allocate(".rdata")) void* ogl_orthographic_reference_table_10065578[] = {
    reinterpret_cast<void*>(&retain_ogl_named_secondary_100317b0),
    reinterpret_cast<void*>(&release_ogl_named_secondary_10057d00),
    reinterpret_cast<void*>(&delete_ogl_basic_adapter_1000a7e0),
    reinterpret_cast<void*>(&apply_ogl_orthographic_10005040),
    reinterpret_cast<void*>(&read_ogl_orthographic_rotation_10005b20),
    reinterpret_cast<void*>(&set_ogl_orthographic_reference_position_10005d30),
    reinterpret_cast<void*>(&read_ogl_orthographic_position_10005b10),
    reinterpret_cast<void*>(&read_ogl_bound_x_10005b30),
    reinterpret_cast<void*>(&read_ogl_bound_y_10005b40),
    reinterpret_cast<void*>(&read_ogl_orthographic_far_10005b50),
    reinterpret_cast<void*>(&read_ogl_orthographic_matrix_10005b60),
    reinterpret_cast<void*>(&capture_ogl_orthographic_matrix_10005320),
    reinterpret_cast<void*>(&set_ogl_orthographic_reference_frustum_10005d40),
    reinterpret_cast<void*>(&read_ogl_orthographic_frustum_10005b70),
    reinterpret_cast<void*>(&publish_ogl_orthographic_planes_100054d0),
    reinterpret_cast<void*>(&read_ogl_orthographic_rectangle_10005b80),
    reinterpret_cast<void*>(&read_ogl_view_far_10005c70),
    reinterpret_cast<void*>(&set_ogl_orthographic_clip_100053d0),
    reinterpret_cast<void*>(&reset_ogl_orthographic_clip_10005460),
    reinterpret_cast<void*>(&ogl_default_false_10005b00),
    reinterpret_cast<void*>(&read_ogl_orthographic_flip_10005b90),
    reinterpret_cast<void*>(&set_ogl_orthographic_reference_rectangle_10005d50),
    reinterpret_cast<void*>(&ogl_constant_word_10005ba0),
    reinterpret_cast<void*>(&ogl_empty_one_word_10005bf0),
    reinterpret_cast<void*>(&ogl_default_false_10005b00),
};

__declspec(allocate(".rdata")) void* ogl_orthographic_table_100655dc[] = {
    reinterpret_cast<void*>(&retain_ogl_named_resource_10055410),
    reinterpret_cast<void*>(&release_ogl_named_resource_10055420),
    reinterpret_cast<void*>(&set_ogl_orthographic_position_10005ad0),
    reinterpret_cast<void*>(&set_ogl_orthographic_orientation_100054f0),
    reinterpret_cast<void*>(&set_ogl_orthographic_quaternion_10005540),
    reinterpret_cast<void*>(&set_ogl_orthographic_flip_10005af0),
    reinterpret_cast<void*>(&set_ogl_orthographic_rectangle_100055d0),
    reinterpret_cast<void*>(&set_ogl_orthographic_frustum_10005600),
    reinterpret_cast<void*>(&set_ogl_orthographic_window_10005650),
};

__declspec(allocate(".rdata")) void* ogl_orthographic_base_table_10065600[] = {
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c), reinterpret_cast<void*>(&ogl_purecall_1005954c),
    reinterpret_cast<void*>(&ogl_purecall_1005954c),
};

NR_ASSERT_LAYOUT_32((sizeof(ogl_orthographic_reference_table_10065578) == 0x64), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_orthographic_table_100655dc) == 0x24), "");
NR_ASSERT_LAYOUT_32((sizeof(ogl_orthographic_base_table_10065600) == 0x24), "");

namespace {

// FLD leaves any trap pending for the caller, as in the native getters.
#pragma STDC FENV_ACCESS OFF
#pragma clang fp exceptions(ignore)
template<std::size_t Offset>
__attribute__((always_inline)) float read_camera_float(void* reference) {
    // These fields have byte alignment.
    typedef float PackedFloat __attribute__((aligned(1), may_alias));
    return *reinterpret_cast<const volatile PackedFloat*>(static_cast<const Byte*>(reference) + Offset);
}

float __fastcall read_ogl_view_float_10005c50(void* reference) { return read_camera_float<0x60>(reference); }
float __fastcall read_ogl_perspective_scalar_10005a60(void* reference) { return read_camera_float<0xde>(reference); }
float __fastcall read_ogl_perspective_scalar_10005a70(void* reference) { return read_camera_float<0xe2>(reference); }
float __fastcall read_ogl_perspective_far_10005a80(void* reference) { return read_camera_float<0xc2>(reference); }
float __fastcall read_ogl_perspective_fov_10005ab0(void* reference) { return read_camera_float<0xe6>(reference); }

#pragma STDC FENV_ACCESS ON
#pragma clang fp exceptions(strict)

void* __fastcall read_ogl_view_position_10005c20(void* reference) {
    return static_cast<Byte*>(reference) + 0x2c;
}

// The native leaves only remove their public stack words.
void __stdcall ignore_four_view_words_10005be0(Word, Word, Word, Word) {}
void __stdcall ignore_eight_view_words_10005c00(Word, Word, Word, Word, Word, Word, Word, Word) {}

void* camera_owner(void* reference) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(reference) - 4u);
}

// Keep the caller's stack arguments at the same addresses.
Word __fastcall set_ogl_secondary_view_position_10005d00(void* reference, void* edx, Word x, Word y, Word z) {
    [[clang::musttail]] return set_ogl_view_position_10005bb0(camera_owner(reference), edx, x, y, z);
}

Word __fastcall set_ogl_secondary_view_rectangle_10005d20(void* reference, void* edx,
    Word x, Word y, Word width, Word height) {
    [[clang::musttail]] return set_ogl_view_rectangle_10005980(camera_owner(reference), edx, x, y, width, height);
}

} // namespace

// rend_ogl.dll 10005D10. The six public stack words stay in the caller's frame.
Word __fastcall set_ogl_secondary_view_parameters_10005d10(void* reference, void* edx,
    Word near_bits, Word far_bits, Word left, Word right, Word bottom, Word top) {
    [[clang::musttail]] return set_ogl_resource_view_parameters_10005950(
        camera_owner(reference), edx, near_bits, far_bits, left, right, bottom, top);
}

const void* const ogl_resource_view_table_100654a8[25]{
    reinterpret_cast<const void*>(retain_ogl_named_reference_10005f30),
    reinterpret_cast<const void*>(release_ogl_named_reference_10005f40),
    reinterpret_cast<const void*>(delete_ogl_named_base_10006110),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_empty_one_word_10005bf0),
    reinterpret_cast<const void*>(ogl_default_false_10005b00),
};

const void* const ogl_perspective_table_10065510[16]{
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
    reinterpret_cast<const void*>(ogl_purecall_1005954c),
};

const void* const ogl_resource_view_table_10065628[25]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_basic_adapter_1000a7e0),
    reinterpret_cast<const void*>(configure_ogl_atlas_view_10005760),
    reinterpret_cast<const void*>(read_ogl_view_matrix_10005c30),
    reinterpret_cast<const void*>(set_ogl_secondary_view_position_10005d00),
    reinterpret_cast<const void*>(read_ogl_view_position_10005c20),
    reinterpret_cast<const void*>(read_ogl_view_near_10005c40),
    reinterpret_cast<const void*>(read_ogl_view_near_10005c40),
    reinterpret_cast<const void*>(read_ogl_view_float_10005c50),
    reinterpret_cast<const void*>(zero_ogl_white_10005c10),
    reinterpret_cast<const void*>(ogl_empty_one_word_10005bf0),
    reinterpret_cast<const void*>(set_ogl_secondary_view_parameters_10005d10),
    reinterpret_cast<const void*>(read_ogl_view_direction_10005c60),
    reinterpret_cast<const void*>(publish_ogl_view_frustum_10005910),
    reinterpret_cast<const void*>(zero_ogl_white_10005c10),
    reinterpret_cast<const void*>(read_ogl_view_far_10005c70),
    reinterpret_cast<const void*>(ogl_empty_two_words_10005c80),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_default_false_10005b00),
    reinterpret_cast<const void*>(ogl_default_false_10005b00),
    reinterpret_cast<const void*>(set_ogl_secondary_view_rectangle_10005d20),
    reinterpret_cast<const void*>(ogl_constant_word_10005ba0),
    reinterpret_cast<const void*>(ogl_empty_one_word_10005bf0),
    reinterpret_cast<const void*>(ogl_default_false_10005b00),
};

const void* const ogl_resource_view_table_1006568c[12]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(set_ogl_view_position_10005bb0),
    reinterpret_cast<const void*>(ogl_empty_three_words_10005bd0),
    reinterpret_cast<const void*>(ignore_four_view_words_10005be0),
    reinterpret_cast<const void*>(copy_ogl_view_matrix_10005930),
    reinterpret_cast<const void*>(ogl_empty_one_word_10005bf0),
    reinterpret_cast<const void*>(set_ogl_view_rectangle_10005980),
    reinterpret_cast<const void*>(set_ogl_resource_view_parameters_10005950),
    reinterpret_cast<const void*>(ignore_eight_view_words_10005c00),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
    reinterpret_cast<const void*>(ogl_shared_exit_callback_10057a30),
};

namespace {

// 10004A40: keep the raw quaternion separate from the normalized axis.
void* __fastcall set_ogl_perspective_quaternion_10004a40(void* owner, void*, Word scalar,
    Word x, Word y, Word z) {
    auto* bytes = static_cast<Byte*>(owner);
    auto* quaternion = bytes + 0xb1;
    auto* angle_and_axis = bytes + 0xa1;
    ogl_module_store(quaternion, 12, scalar);
    ogl_module_store(quaternion, 4, y);
    ogl_module_store(quaternion, 8, z);
    ogl_module_store(quaternion, 0, x);
    const auto angle = acos_ogl_float_bits(scalar);
    const auto twice_angle = angle + angle;
    ogl_module_store(angle_and_axis, 8, y);
    const auto degrees = twice_angle * ogl_perspective_angle_scale_100653f4;
    ogl_module_store(angle_and_axis, 4, x);
    ogl_module_store(angle_and_axis, 12, z);
    nr2003::core::binding_store_float(angle_and_axis, degrees);
    normalize_ogl_vector_10057e50(reinterpret_cast<float*>(angle_and_axis + 4));
    ogl_module_store(owner, 0x2d, 0u);
    return set_ogl_resource_quaternion_matrix_10058220(bytes + 0x31, quaternion);
}

__declspec(noinline) Byte __fastcall set_ogl_perspective_range_flag_10004ef0(void* owner, void*, Byte flag) {
    ogl_module_store(owner, 0x103, flag);
    return flag;
}

__declspec(noinline) Byte __fastcall read_ogl_perspective_range_flag_10004f00(void* owner) {
    return ogl_frame_field<Byte>(owner, 0x103);
}

__declspec(noinline) Word __fastcall set_ogl_perspective_position_100059e0(void* owner, void*, Word x, Word y, Word z) {
    ogl_module_store(owner, 0x21, x);
    ogl_module_store(owner, 0x25, y);
    ogl_module_store(owner, 0x29, z);
    return z;
}

Byte __fastcall set_ogl_perspective_flag_10005a00(void* owner, void*, Byte flag) {
    ogl_module_store(owner, 0x20, flag);
    return flag;
}

__declspec(noinline) void* __fastcall read_ogl_perspective_rotation_10005a40(void* owner) {
    return static_cast<Byte*>(owner) + 0x31;
}

__declspec(noinline) void* __fastcall read_ogl_perspective_position_10005a50(void* owner) {
    return static_cast<Byte*>(owner) + 0x21;
}

void* __fastcall read_ogl_perspective_matrix_10005a90(void* reference) { return static_cast<Byte*>(reference) + 0x51; }
void* __fastcall read_ogl_perspective_frustum_10005aa0(void* reference) { return static_cast<Byte*>(reference) + 0xbe; }
void* __fastcall read_ogl_perspective_rectangle_10005ac0(void* reference) { return static_cast<Byte*>(reference) + 0x0c; }

void* __fastcall read_ogl_secondary_perspective_rotation_10005c90(void* reference) {
    [[clang::musttail]] return read_ogl_perspective_rotation_10005a40(camera_owner(reference));
}

Word __fastcall set_ogl_secondary_perspective_position_10005ca0(void* reference, void* edx, Word x, Word y, Word z) {
    [[clang::musttail]] return set_ogl_perspective_position_100059e0(camera_owner(reference), edx, x, y, z);
}

void* __fastcall read_ogl_secondary_perspective_position_10005cb0(void* reference) {
    [[clang::musttail]] return read_ogl_perspective_position_10005a50(camera_owner(reference));
}

Word __fastcall set_ogl_secondary_perspective_frustum_10005cc0(void* reference, void* edx,
    Word near_clip, Word far_clip, Word left, Word right, Word bottom, Word top) {
    [[clang::musttail]] return set_ogl_explicit_frustum_10004e70(
        camera_owner(reference), edx, near_clip, far_clip, left, right, bottom, top);
}

Word __fastcall set_ogl_secondary_perspective_rectangle_10005cd0(void* reference, void* edx,
    Word x, Word y, Word width, Word height) {
    [[clang::musttail]] return set_ogl_perspective_rectangle_10004ad0(camera_owner(reference), edx, x, y, width, height);
}

Byte __fastcall set_ogl_secondary_perspective_range_flag_10005ce0(void* reference, void* edx, Byte flag) {
    [[clang::musttail]] return set_ogl_perspective_range_flag_10004ef0(camera_owner(reference), edx, flag);
}

Byte __fastcall read_ogl_secondary_perspective_range_flag_10005cf0(void* reference) {
    [[clang::musttail]] return read_ogl_perspective_range_flag_10004f00(camera_owner(reference));
}

} // namespace

const void* const ogl_perspective_table_10065400[25]{
    reinterpret_cast<const void*>(retain_ogl_named_secondary_100317b0),
    reinterpret_cast<const void*>(release_ogl_named_secondary_10057d00),
    reinterpret_cast<const void*>(delete_ogl_basic_adapter_1000a7e0),
    reinterpret_cast<const void*>(apply_ogl_perspective_10004430),
    reinterpret_cast<const void*>(read_ogl_secondary_perspective_rotation_10005c90),
    reinterpret_cast<const void*>(set_ogl_secondary_perspective_position_10005ca0),
    reinterpret_cast<const void*>(read_ogl_secondary_perspective_position_10005cb0),
    reinterpret_cast<const void*>(read_ogl_perspective_scalar_10005a60),
    reinterpret_cast<const void*>(read_ogl_perspective_scalar_10005a70),
    reinterpret_cast<const void*>(read_ogl_perspective_far_10005a80),
    reinterpret_cast<const void*>(read_ogl_perspective_matrix_10005a90),
    reinterpret_cast<const void*>(capture_ogl_perspective_matrix_10004750),
    reinterpret_cast<const void*>(set_ogl_secondary_perspective_frustum_10005cc0),
    reinterpret_cast<const void*>(read_ogl_perspective_frustum_10005aa0),
    reinterpret_cast<const void*>(publish_ogl_frustum_planes_10004920),
    reinterpret_cast<const void*>(read_ogl_perspective_rectangle_10005ac0),
    reinterpret_cast<const void*>(read_ogl_perspective_fov_10005ab0),
    reinterpret_cast<const void*>(set_ogl_perspective_clip_10004800),
    reinterpret_cast<const void*>(reset_ogl_perspective_clip_100048b0),
    reinterpret_cast<const void*>(ogl_default_true_10005a30),
    reinterpret_cast<const void*>(ogl_profile_FoundInFile_100155b0),
    reinterpret_cast<const void*>(set_ogl_secondary_perspective_rectangle_10005cd0),
    reinterpret_cast<const void*>(intersect_ogl_perspective_rectangle_10004b00),
    reinterpret_cast<const void*>(set_ogl_secondary_perspective_range_flag_10005ce0),
    reinterpret_cast<const void*>(read_ogl_secondary_perspective_range_flag_10005cf0),
};

const void* const ogl_perspective_table_10065468[16]{
    reinterpret_cast<const void*>(retain_ogl_named_resource_10055410),
    reinterpret_cast<const void*>(release_ogl_named_resource_10055420),
    reinterpret_cast<const void*>(set_ogl_perspective_position_100059e0),
    reinterpret_cast<const void*>(set_ogl_perspective_orientation_100049f0),
    reinterpret_cast<const void*>(set_ogl_perspective_quaternion_10004a40),
    reinterpret_cast<const void*>(set_ogl_perspective_flag_10005a00),
    reinterpret_cast<const void*>(set_ogl_perspective_rectangle_10004ad0),
    reinterpret_cast<const void*>(set_ogl_perspective_fov_10004d80),
    reinterpret_cast<const void*>(set_ogl_perspective_aspect_10004e30),
    reinterpret_cast<const void*>(set_ogl_perspective_range_10004e50),
    reinterpret_cast<const void*>(set_ogl_perspective_offsets_10005a10),
    reinterpret_cast<const void*>(set_ogl_explicit_frustum_10004e70),
    reinterpret_cast<const void*>(read_ogl_perspective_rotation_10005a40),
    reinterpret_cast<const void*>(read_ogl_perspective_position_10005a50),
    reinterpret_cast<const void*>(set_ogl_perspective_range_flag_10004ef0),
    reinterpret_cast<const void*>(read_ogl_perspective_range_flag_10004f00),
};

// rend_ogl.dll 10004200..100043B1.
Word __fastcall create_ogl_perspective_view_10004200(void*, void*, void** output) {
    void* allocation;
    if (!ogl_mem_allocate_10057d0e(&allocation, 0x104) || !allocation) {
        *output = nullptr;
        return 0;
    }

    auto* view = static_cast<Byte*>(allocation);
    *reinterpret_cast<const void* volatile*>(view) = ogl_named_resource_table_10065550;
    ogl_module_store(view, 0, static_cast<const void*>(ogl_perspective_table_10065510));
    ogl_module_store(view, 8, 1u);
    ogl_module_store(view, 4, static_cast<const void*>(ogl_resource_view_table_100654a8));
    ogl_module_store(view, 0x1c, 0u);
    ogl_module_store(view, 0x10, 0u);
    ogl_module_store(view, 0x14, 0u);
    ogl_module_store(view, 0x18, 0u);
    ogl_module_store<Byte>(view, 0x20, 0);
    initialize_ogl_perspective_matrix_10058a70(view + 0x55);

    ogl_module_store(view, 0xa1, 0u);
    ogl_module_store<Byte>(view, 0xc1, 0);
    ogl_module_store(view, 0xda, 0u);
    ogl_module_store(view, 0xde, 0u);
    ogl_module_store(view, 0xe2, 1.0f);
    ogl_module_store(view, 0xea, 0x1.921fb6p+0f);
    ogl_module_store(view, 0xee, 1.0f);
    ogl_module_store(view, 0xf2, 0.25f);
    ogl_module_store(view, 0xf6, 10000.0f);
    ogl_module_store<Byte>(view, 0xfa, 0);
    ogl_module_store(view, 0xfb, 0.25f);
    ogl_module_store(view, 0xff, 2500.0f);
    ogl_module_store<Byte>(view, 0x103, 0);
    ogl_module_store(view, 0, static_cast<const void*>(ogl_perspective_table_10065468));
    ogl_module_store(view, 4, static_cast<const void*>(ogl_perspective_table_10065400));
    set_ogl_resource_rotation_10058300(view + 0x31, 0.0f, 0.0f, 0.0f);

    ogl_module_store(view, 0xa5, 1.0f);
    ogl_module_store(view, 0xa9, 1.0f);
    ogl_module_store(view, 0xad, 1.0f);
    ogl_module_store(view, 0x21, 0u);
    ogl_module_store(view, 0x25, 0u);
    ogl_module_store(view, 0x29, 0u);
    set_ogl_perspective_orientation_100049f0(view, nullptr, 0.0f, 0.0f, 0.0f);
    set_ogl_perspective_rectangle_10004ad0(view, nullptr, 0, 0, 64, 64);

    const auto width = static_cast<std::int32_t>(
        ogl_module_field<Word>(view, 0x18) - ogl_module_field<Word>(view, 0x10) + 1u);
    const auto height = static_cast<std::int32_t>(
        ogl_module_field<Word>(view, 0x1c) - ogl_module_field<Word>(view, 0x14) + 1u);
    const long double ratio = width && height ? static_cast<long double>(width) / height : 1.0L;
    const auto aspect = static_cast<float>(ratio * ogl_module_field<float>(view, 0xee));
    set_ogl_perspective_frustum_100043c0(view + 0xc2, nullptr, ogl_module_field<float>(view, 0xea),
        aspect, ogl_module_field<float>(view, 0xf2), ogl_module_field<float>(view, 0xf6),
        ogl_module_field<float>(view, 0xda), ogl_module_field<float>(view, 0xde));
    ogl_module_store<Byte>(view, 0xc1, 1);
    *output = view;
    return 1;
}

} // namespace nr::graphics
