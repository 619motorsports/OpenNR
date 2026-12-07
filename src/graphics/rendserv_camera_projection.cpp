#include "../platform/msvc_alias.h"
#include "../core/x87_trig.h"
#include "rendserv_renderer_state.h"
#include "../runtime/rts_startup.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

namespace nr::graphics {

extern "C" long double __cdecl rendserv_crt_acos_10029470(long double);
extern "C" void __cdecl rendserv_normalize_vector_10027ec0(volatile void*);
extern "C" void* __cdecl rendserv_euler_matrix_10028370(void*, float, float, float);
extern "C" std::uint32_t __fastcall rendserv_zero_word_10004e00();
extern "C" bool __fastcall rendserv_false_10004df0();
extern "C" void __cdecl rendserv_noop_10004e10();
extern "C" void __fastcall rendserv_ignore_word_10026f50(void*, void*, std::uint32_t);
extern "C" void __cdecl rendserv_pure_call_10029160();

namespace {

using Byte = std::uint8_t;
using Word = std::uint32_t;

#pragma pack(push, 1)
struct Viewport {
    volatile Word left, top, right, bottom;
};

struct Window {
    volatile Word near_plane, far_plane, left, right, bottom, top;
};

// Renderer slot 37 allocates 0x103 bytes. Its secondary receiver is at +4.
struct PerspectiveCamera {
    const void* const* volatile table;
    ServiceRef refs;
    std::byte untouched_0c[4];
    Viewport viewport;
    volatile Byte mirrored;
    volatile Word word_21;
    volatile Word position[3];
    std::byte unknown_31[4];
    volatile Word rotation[9];
    std::byte unknown_59[0xc];
    volatile float axis_angle_degrees;
    volatile Word normalized_axis[3], raw_axis[3], quaternion_scalar;
    volatile Byte window_valid;
    Window window;
    volatile Word shift_x, shift_y;
    volatile float scalar_a6, scalar_aa;
    volatile Word matrix[16];
    volatile Word field_of_view, aspect_scale, near_plane, far_plane;
    std::byte unknown_fe[4];
    volatile Byte flag_102;
};

// Renderer slot 38 allocates 0xc2 bytes. Its viewport has exclusive bounds.
struct OrthographicCamera {
    const void* const* volatile table;
    ServiceRef refs;
    std::byte untouched_0c[4];
    volatile float scalar_10, scalar_14;
    volatile Byte flag_18, use_window_override;
    Viewport viewport;
    volatile Word window_override[8];
    volatile Word position[3];
    volatile Word use_euler_angles;
    volatile Word rotation[9];
    volatile float euler_degrees[3];
    volatile float axis_angle_degrees;
    volatile Word normalized_axis[3], raw_axis[3], quaternion_scalar;
    Window window;
};
#pragma pack(pop)

NR_ASSERT_LAYOUT_32((sizeof(Viewport) == 0x10 && sizeof(Window) == 0x18), "");
NR_ASSERT_LAYOUT_32((sizeof(PerspectiveCamera) == 0x103 && offsetof(PerspectiveCamera, viewport) == 0x10 &&
              offsetof(PerspectiveCamera, mirrored) == 0x20 && offsetof(PerspectiveCamera, word_21) == 0x21 &&
              offsetof(PerspectiveCamera, position) == 0x25 && offsetof(PerspectiveCamera, rotation) == 0x35 &&
              offsetof(PerspectiveCamera, axis_angle_degrees) == 0x65 &&
              offsetof(PerspectiveCamera, normalized_axis) == 0x69 &&
              offsetof(PerspectiveCamera, quaternion_scalar) == 0x81 &&
              offsetof(PerspectiveCamera, window_valid) == 0x85 && offsetof(PerspectiveCamera, window) == 0x86 &&
              offsetof(PerspectiveCamera, shift_x) == 0x9e && offsetof(PerspectiveCamera, scalar_a6) == 0xa6 &&
              offsetof(PerspectiveCamera, matrix) == 0xae && offsetof(PerspectiveCamera, field_of_view) == 0xee &&
              offsetof(PerspectiveCamera, flag_102) == 0x102), "");
NR_ASSERT_LAYOUT_32((sizeof(OrthographicCamera) == 0xc2 && offsetof(OrthographicCamera, use_window_override) == 0x19 &&
              offsetof(OrthographicCamera, viewport) == 0x1a && offsetof(OrthographicCamera, window_override) == 0x2a &&
              offsetof(OrthographicCamera, position) == 0x4a && offsetof(OrthographicCamera, use_euler_angles) == 0x56 &&
              offsetof(OrthographicCamera, rotation) == 0x5a && offsetof(OrthographicCamera, euler_degrees) == 0x7e &&
              offsetof(OrthographicCamera, axis_angle_degrees) == 0x8a &&
              offsetof(OrthographicCamera, normalized_axis) == 0x8e &&
              offsetof(OrthographicCamera, quaternion_scalar) == 0xa6 &&
              offsetof(OrthographicCamera, window) == 0xaa), "");

template<class Camera>
Camera* primary_from_secondary(void* view) {
    return reinterpret_cast<Camera*>(static_cast<std::byte*>(view) - 4);
}

float as_float(Word word) {
    float value;
    std::memcpy(&value, &word, sizeof value);
    return value;
}

Word as_word(float value) {
    Word word;
    std::memcpy(&word, &value, sizeof word);
    return word;
}

constexpr long double degrees_per_radian_10034214 = 0x1.ca5dc2p+5f;

template<class Camera>
void set_camera_axis_angle(Camera& camera, Word scalar, Word x, Word y, Word z) {
    camera.quaternion_scalar = scalar;
    camera.raw_axis[0] = x;
    camera.raw_axis[1] = y;
    camera.raw_axis[2] = z;
    const auto half_angle = rendserv_crt_acos_10029470(as_float(scalar));
    camera.normalized_axis[1] = y;
    camera.normalized_axis[0] = x;
    camera.normalized_axis[2] = z;
    camera.axis_angle_degrees = static_cast<float>((half_angle + half_angle) * degrees_per_radian_10034214);
    rendserv_normalize_vector_10027ec0(camera.normalized_axis);
}

} // namespace

// This native entry consumes three words and does not read or write the object.
extern "C" void __fastcall rendserv_perspective_angles_10004490(void*, void*, float, float, float) {}

extern "C" void __fastcall rendserv_perspective_axis_angle_100044a0(
    void* self, void*, Word scalar, Word x, Word y, Word z) {
    set_camera_axis_angle(*static_cast<PerspectiveCamera*>(self), scalar, x, y, z);
}

extern "C" volatile Word* __fastcall rendserv_initialize_view_matrix_10028ae0(volatile Word* matrix) {
    for (unsigned index = 0; index < 16; ++index)
        matrix[index] = index % 5 ? 0u : 0x3f800000u;
    return matrix;
}

extern "C" void __fastcall rendserv_perspective_viewport_10004500(void* self, void*, Word x, Word y,
                                                                 Word width, Word height) {
    auto& viewport = static_cast<PerspectiveCamera*>(self)->viewport;
    viewport.left = x;
    viewport.top = y;
    viewport.right = x + width - 1u;
    viewport.bottom = y + height - 1u;
}

extern "C" void __fastcall rendserv_perspective_fov_10004800(void* self, void*, Word field_of_view) {
    auto* const camera = static_cast<PerspectiveCamera*>(self);
    camera->window_valid = 0;
    camera->field_of_view = field_of_view;
}

extern "C" void __fastcall rendserv_perspective_aspect_100048c0(void* self, void*, Word scale) {
    auto* const camera = static_cast<PerspectiveCamera*>(self);
    camera->window_valid = 0;
    camera->aspect_scale = scale;
}

extern "C" void __fastcall rendserv_perspective_depth_100048e0(void* self, void*, Word near_plane, Word far_plane) {
    auto* const camera = static_cast<PerspectiveCamera*>(self);
    camera->window_valid = 0;
    camera->near_plane = near_plane;
    camera->far_plane = far_plane;
}

extern "C" void __fastcall rendserv_perspective_window_10004900(void* self, void*, Word near_plane, Word far_plane,
                                                               Word left, Word right, Word bottom, Word top) {
    auto* const camera = static_cast<PerspectiveCamera*>(self);
    const long double span = static_cast<long double>(as_float(left)) - as_float(right);
    camera->window.near_plane = near_plane;
    camera->window.far_plane = far_plane;
    camera->window.left = left;
    const volatile Word rounded_span = as_word(static_cast<float>(span));
    camera->window.right = right;
    camera->window.bottom = bottom;
    camera->window.top = top;

    const auto width = as_float(rounded_span & 0x7fffffffu);
    const long double ratio = static_cast<long double>(width) / as_float(near_plane);
    camera->window_valid = 1;
    const auto angle = nr2003::core::binding_atan(ratio, 1.0L);
    camera->field_of_view = as_word(static_cast<float>(angle + angle));
}

extern "C" void __fastcall rendserv_perspective_set_flag_10004980(void* self, void*, Byte flag) {
    static_cast<PerspectiveCamera*>(self)->flag_102 = flag;
}

extern "C" Byte __fastcall rendserv_perspective_get_flag_10004990(void* self, void*) {
    return static_cast<PerspectiveCamera*>(self)->flag_102;
}

extern "C" void __fastcall rendserv_orthographic_angles_10004ae0(void* self, void*, float x, float y, float z) {
    auto* const camera = static_cast<OrthographicCamera*>(self);
    const auto x_degrees = degrees_per_radian_10034214 * x;
    camera->use_euler_angles = 1;
    camera->euler_degrees[0] = static_cast<float>(x_degrees);
    camera->euler_degrees[1] = static_cast<float>(degrees_per_radian_10034214 * y);
    camera->euler_degrees[2] = static_cast<float>(degrees_per_radian_10034214 * z);
}

extern "C" void __fastcall rendserv_orthographic_axis_angle_10004b20(
    void* self, void*, Word scalar, Word x, Word y, Word z) {
    auto* const camera = static_cast<OrthographicCamera*>(self);
    set_camera_axis_angle(*camera, scalar, x, y, z);
    camera->use_euler_angles = 0;
}

extern "C" void __fastcall rendserv_orthographic_viewport_10004ba0(void* self, void*, Word x, Word y,
                                                                  Word width, Word height) {
    auto& viewport = static_cast<OrthographicCamera*>(self)->viewport;
    viewport.left = x;
    viewport.right = x + width;
    viewport.top = y;
    viewport.bottom = y + height;
}

extern "C" void __fastcall rendserv_orthographic_window_10004bd0(void* self, void*, Word near_plane, Word far_plane,
                                                                Word left, Word right, Word bottom, Word top) {
    auto* const camera = static_cast<OrthographicCamera*>(self);
    camera->window.near_plane = near_plane;
    camera->window.far_plane = far_plane;
    camera->window.left = left;
    camera->window.right = right;
    camera->use_window_override = 0;
    camera->window.bottom = bottom;
    camera->window.top = top;
}

extern "C" void __fastcall rendserv_orthographic_window_override_10004c20(void* self, void*, Word word0, Word word1,
    Word word2, Word word3, Word word4, Word word5, Word word6, Word word7) {
    auto* const camera = static_cast<OrthographicCamera*>(self);
    auto& window = camera->window_override;
    window[0] = word0;
    window[1] = word1;
    window[2] = word2;
    window[3] = word3;
    window[4] = word4;
    window[5] = word5;
    camera->use_window_override = 1;
    window[6] = word6;
    window[7] = word7;
}

extern "C" void __fastcall rendserv_perspective_position_10004c80(void* self, void*, Word x, Word y, Word z) {
    auto& position = static_cast<PerspectiveCamera*>(self)->position;
    position[0] = x;
    position[1] = y;
    position[2] = z;
}

extern "C" void __fastcall rendserv_perspective_mirror_10004ca0(void* self, void*, Byte flag) {
    static_cast<PerspectiveCamera*>(self)->mirrored = flag;
}

extern "C" void __fastcall rendserv_perspective_shift_10004cb0(void* self, void*, Word x, Word y) {
    auto* const camera = static_cast<PerspectiveCamera*>(self);
    camera->shift_x = x;
    camera->shift_y = y;
    camera->window_valid = 0;
}

extern "C" void __fastcall rendserv_orthographic_position_10004dc0(void* self, void*, Word x, Word y, Word z) {
    auto& position = static_cast<OrthographicCamera*>(self)->position;
    position[0] = x;
    position[1] = y;
    position[2] = z;
}

extern "C" void __fastcall rendserv_orthographic_set_flag_10004de0(void* self, void*, Byte flag) {
    static_cast<OrthographicCamera*>(self)->flag_18 = flag;
}

// The primary getters use the allocation base.
extern "C" void* __fastcall rendserv_perspective_rotation_10004cf0(void* self, void*) {
    return static_cast<std::byte*>(self) + offsetof(PerspectiveCamera, rotation);
}

extern "C" void* __fastcall rendserv_perspective_get_position_10004d00(void* self, void*) {
    return static_cast<std::byte*>(self) + offsetof(PerspectiveCamera, position);
}

// The secondary table supplies allocation+4 in ECX, not the allocation base.
extern "C" Word __fastcall rendserv_perspective_kind_10004430(void*, void*) { return 1; }
extern "C" Word __fastcall rendserv_orthographic_kind_10004ab0(void*, void*) { return 0; }
extern "C" Byte __fastcall rendserv_perspective_true_10004cd0(void*, void*) { return 1; }

extern "C" void* __fastcall rendserv_perspective_matrix_10004ce0(void* view, void*) {
    return reinterpret_cast<std::byte*>(primary_from_secondary<PerspectiveCamera>(view)) +
        offsetof(PerspectiveCamera, matrix);
}

extern "C" float __fastcall rendserv_perspective_scalar_10004d10(void* view, void*) {
    return primary_from_secondary<PerspectiveCamera>(view)->scalar_a6;
}

extern "C" float __fastcall rendserv_perspective_scalar_10004d20(void* view, void*) {
    return primary_from_secondary<PerspectiveCamera>(view)->scalar_aa;
}

extern "C" float __fastcall rendserv_perspective_far_10004d30(void* view, void*) {
    return as_float(primary_from_secondary<PerspectiveCamera>(view)->window.far_plane);
}

extern "C" void* __fastcall rendserv_perspective_get_window_10004d40(void* view, void*) {
    return &primary_from_secondary<PerspectiveCamera>(view)->window;
}

extern "C" float __fastcall rendserv_perspective_get_fov_10004d50(void* view, void*) {
    return as_float(primary_from_secondary<PerspectiveCamera>(view)->field_of_view);
}

extern "C" void* __fastcall rendserv_perspective_get_viewport_10004d60(void* view, void*) {
    return &primary_from_secondary<PerspectiveCamera>(view)->viewport;
}

extern "C" Byte __fastcall rendserv_perspective_get_mirror_10004d70(void* view, void*) {
    return primary_from_secondary<PerspectiveCamera>(view)->mirrored;
}

extern "C" Word __fastcall rendserv_perspective_word_10004d80(void* view, void*) {
    return primary_from_secondary<PerspectiveCamera>(view)->word_21;
}

extern "C" void* __fastcall rendserv_orthographic_get_position_10004e20(void* view, void*) {
    return static_cast<std::byte*>(view) + (offsetof(OrthographicCamera, position) - 4);
}

extern "C" void* __fastcall rendserv_orthographic_rotation_10004e30(void* view, void*) {
    return static_cast<std::byte*>(view) + (offsetof(OrthographicCamera, rotation) - 4);
}

extern "C" float __fastcall rendserv_orthographic_scalar_10004e40(void* view, void*) {
    return primary_from_secondary<OrthographicCamera>(view)->scalar_10;
}

extern "C" float __fastcall rendserv_orthographic_scalar_10004e50(void* view, void*) {
    return primary_from_secondary<OrthographicCamera>(view)->scalar_14;
}

extern "C" float __fastcall rendserv_orthographic_far_10004e60(void* view, void*) {
    return as_float(primary_from_secondary<OrthographicCamera>(view)->window.far_plane);
}

extern "C" void* __fastcall rendserv_orthographic_get_window_10004e70(void* view, void*) {
    return &primary_from_secondary<OrthographicCamera>(view)->window;
}

extern "C" float __fastcall rendserv_orthographic_constant_10004e80(void*, void*) {
    return 0x1.0b851ep+1f; // 10034418, word 4005C28F.
}

extern "C" void* __fastcall rendserv_orthographic_get_viewport_10004e90(void* view, void*) {
    return &primary_from_secondary<OrthographicCamera>(view)->viewport;
}

extern "C" Byte __fastcall rendserv_orthographic_get_flag_10004ea0(void* view, void*) {
    return primary_from_secondary<OrthographicCamera>(view)->flag_18;
}

extern "C" Word __fastcall rendserv_orthographic_clip_10004eb0(void*, void*, Word, Word, Word, Word,
                                                             Word, Word, Word, Word) {
    return 0; // Stock orthographic secondary slot 20 does not clip.
}

extern "C" void __fastcall rendserv_orthographic_secondary_viewport_10004ec0(void* view, void*, Word x, Word y,
                                                                            Word width, Word height) {
    rendserv_orthographic_viewport_10004ba0(primary_from_secondary<OrthographicCamera>(view), nullptr, x, y, width, height);
}

extern "C" void* __fastcall rendserv_perspective_secondary_rotation_10004ed0(void* view, void*) {
    return rendserv_perspective_rotation_10004cf0(primary_from_secondary<PerspectiveCamera>(view), nullptr);
}

extern "C" void* __fastcall rendserv_perspective_secondary_position_10004ee0(void* view, void*) {
    return rendserv_perspective_get_position_10004d00(primary_from_secondary<PerspectiveCamera>(view), nullptr);
}

extern "C" void __fastcall rendserv_perspective_secondary_viewport_10004ef0(void* view, void*, Word x, Word y,
                                                                           Word width, Word height) {
    rendserv_perspective_viewport_10004500(primary_from_secondary<PerspectiveCamera>(view), nullptr, x, y, width, height);
}

extern "C" void __fastcall rendserv_perspective_secondary_set_flag_10004f00(void* view, void*, Byte flag) {
    rendserv_perspective_set_flag_10004980(primary_from_secondary<PerspectiveCamera>(view), nullptr, flag);
}

extern "C" Byte __fastcall rendserv_perspective_secondary_get_flag_10004f10(void* view, void*) {
    return rendserv_perspective_get_flag_10004990(primary_from_secondary<PerspectiveCamera>(view), nullptr);
}

namespace {

void __fastcall ignore_camera_words_10004ac0(void*, void*, Word, Word) {}
void __fastcall ignore_camera_word_10004440(void*, void*, Word) {}

void set_viewport_through_table(PerspectiveCamera* camera, Word x, Word y, Word width, Word height) {
    using SetViewport = void (__thiscall*)(PerspectiveCamera*, Word, Word, Word, Word);
    reinterpret_cast<SetViewport>(const_cast<void*>(camera->table[6]))(camera, x, y, width, height);
}

// 100043A0: build the window at the near plane, then shift each edge.
void rebuild_perspective_window(PerspectiveCamera& camera) {
    auto& viewport = camera.viewport;
    long double aspect = 1;
    if (viewport.right - viewport.left + 1u && viewport.bottom - viewport.top + 1u) {
        const auto width = static_cast<std::int32_t>(viewport.right - viewport.left + 1u);
        const auto height = static_cast<std::int32_t>(viewport.bottom - viewport.top + 1u);
        aspect = static_cast<long double>(width) / height;
    }
    const volatile float scaled_aspect = static_cast<float>(aspect * as_float(camera.aspect_scale));
    const auto half_angle = static_cast<long double>(as_float(camera.field_of_view)) * 0.5L;
    auto& window = camera.window;
    window.near_plane = camera.near_plane;
    window.far_plane = camera.far_plane;
    const auto right = nr2003::core::binding_tan(half_angle) * as_float(window.near_plane);
    const auto top = right / scaled_aspect;
    const auto left = -right, bottom = -top;
    const auto x = ((right - left) * as_float(camera.shift_x)) * 0.5L;
    const volatile float y = static_cast<float>(((top - bottom) * as_float(camera.shift_y)) * 0.5L);
    window.left = as_word(static_cast<float>(left - x));
    window.right = as_word(static_cast<float>(right - x));
    window.bottom = as_word(static_cast<float>(bottom - y));
    window.top = as_word(static_cast<float>(top - y));
    camera.window_valid = 1;
}

using Pixel = std::int32_t;

Pixel pixel_add(Pixel a, Pixel b) { return static_cast<Pixel>(static_cast<Word>(a) + static_cast<Word>(b)); }
Pixel pixel_subtract(Pixel a, Pixel b) { return static_cast<Pixel>(static_cast<Word>(a) - static_cast<Word>(b)); }

Word __fastcall clip_perspective_10004530(void* view, void*, Pixel x, Pixel y, Pixel width, Pixel height,
                                          Pixel left, Pixel top, Pixel right, Pixel bottom) {
    if (x >= right || y >= bottom) return 0;
    const auto x_end = pixel_add(x, width), y_end = pixel_add(y, height);
    if (x_end <= left || y_end <= top || width < 1 || height < 1) return 0;
    auto* const camera = primary_from_secondary<PerspectiveCamera>(view);
    set_viewport_through_table(camera, x, y, width, height);
    if (x >= left && y >= top && x_end < right && y_end < bottom) return 1;

    rebuild_perspective_window(*camera);
    auto& window = camera->window;
    auto new_left = window.left, new_bottom = window.bottom, new_top = window.top;
    long double new_right = as_float(window.right);
    auto x_origin = x, y_origin = y, new_width = width, new_height = height;
    if (x < left) {
        x_origin = left;
        const volatile float ratio = static_cast<float>(static_cast<long double>(pixel_subtract(left, x)) / width);
        const auto span = static_cast<long double>(as_float(window.right)) - as_float(window.left);
        if (camera->mirrored)
            new_right = as_float(window.right) - span * ratio;
        else
            new_left = as_word(static_cast<float>(span * ratio + as_float(window.left)));
    }
    if (x_end > right) {
        new_width = pixel_subtract(right, x);
        const volatile float ratio = static_cast<float>(static_cast<long double>(new_width) / width);
        const auto span = static_cast<long double>(as_float(window.right)) - as_float(window.left);
        if (camera->mirrored)
            new_left = as_word(static_cast<float>(span * (1.0L - ratio) + as_float(window.left)));
        else
            new_right = span * ratio + as_float(window.left);
    }
    if (y < top) {
        y_origin = top;
        const auto ratio = static_cast<long double>(pixel_subtract(top, y)) / height;
        const auto span = static_cast<long double>(as_float(window.top)) - as_float(window.bottom);
        new_bottom = as_word(static_cast<float>(span * ratio + as_float(window.bottom)));
    }
    if (y_end > bottom) {
        new_height = pixel_subtract(bottom, y);
        const auto ratio = static_cast<long double>(new_height) / height;
        const auto span = static_cast<long double>(as_float(window.top)) - as_float(window.bottom);
        new_top = as_word(static_cast<float>(span * ratio + as_float(window.bottom)));
    }
    window.right = as_word(static_cast<float>(new_right));
    window.left = new_left;
    window.bottom = new_bottom;
    window.top = new_top;
    set_viewport_through_table(camera, x_origin, y_origin, new_width, new_height);
    return 1;
}

extern const void* const perspective_primary_table_10034288[16];
extern const void* const perspective_secondary_table_10034220[25];

// 10004410 restores the two views before 10005120 resets the reference base.
void* __fastcall delete_perspective_10004d90(void* view, void*, Word flags) {
    auto* const camera = primary_from_secondary<PerspectiveCamera>(view);
    camera->table = perspective_primary_table_10034288;
    camera->refs.table = perspective_secondary_table_10034220;
    camera->refs.table = rendserv_ref_base_10034430;
    if (flags & 1u) ::_memFree(camera);
    return camera;
}

const void* const perspective_primary_table_10034288[]{
    reinterpret_cast<const void*>(add_service_ref_10004c60),
    reinterpret_cast<const void*>(release_service_ref_10004c70),
    reinterpret_cast<const void*>(rendserv_perspective_position_10004c80),
    reinterpret_cast<const void*>(rendserv_perspective_angles_10004490),
    reinterpret_cast<const void*>(rendserv_perspective_axis_angle_100044a0),
    reinterpret_cast<const void*>(rendserv_perspective_mirror_10004ca0),
    reinterpret_cast<const void*>(rendserv_perspective_viewport_10004500),
    reinterpret_cast<const void*>(rendserv_perspective_fov_10004800),
    reinterpret_cast<const void*>(rendserv_perspective_aspect_100048c0),
    reinterpret_cast<const void*>(rendserv_perspective_depth_100048e0),
    reinterpret_cast<const void*>(rendserv_perspective_shift_10004cb0),
    reinterpret_cast<const void*>(rendserv_perspective_window_10004900),
    reinterpret_cast<const void*>(rendserv_perspective_rotation_10004cf0),
    reinterpret_cast<const void*>(rendserv_perspective_get_position_10004d00),
    reinterpret_cast<const void*>(rendserv_perspective_set_flag_10004980),
    reinterpret_cast<const void*>(rendserv_perspective_get_flag_10004990),
};

const void* const perspective_secondary_table_10034220[]{
    reinterpret_cast<const void*>(add_gdi_ref_10027d90),
    reinterpret_cast<const void*>(release_gdi_ref_10027da0),
    reinterpret_cast<const void*>(delete_perspective_10004d90),
    reinterpret_cast<const void*>(rendserv_perspective_kind_10004430),
    reinterpret_cast<const void*>(rendserv_perspective_secondary_rotation_10004ed0),
    reinterpret_cast<const void*>(rendserv_perspective_matrix_10004ce0),
    reinterpret_cast<const void*>(ignore_camera_word_10004440),
    reinterpret_cast<const void*>(rendserv_perspective_secondary_position_10004ee0),
    reinterpret_cast<const void*>(rendserv_perspective_scalar_10004d10),
    reinterpret_cast<const void*>(rendserv_perspective_scalar_10004d20),
    reinterpret_cast<const void*>(rendserv_perspective_far_10004d30),
    reinterpret_cast<const void*>(rendserv_perspective_word_10004d80),
    reinterpret_cast<const void*>(rendserv_perspective_get_window_10004d40),
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 10004480
    reinterpret_cast<const void*>(rendserv_perspective_get_viewport_10004d60),
    reinterpret_cast<const void*>(rendserv_perspective_get_fov_10004d50),
    reinterpret_cast<const void*>(ignore_camera_words_10004ac0), // 10004470
    reinterpret_cast<const void*>(rendserv_perspective_true_10004cd0),
    reinterpret_cast<const void*>(rendserv_perspective_get_mirror_10004d70),
    reinterpret_cast<const void*>(rendserv_perspective_secondary_viewport_10004ef0),
    reinterpret_cast<const void*>(clip_perspective_10004530),
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 10004450
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 10004460
    reinterpret_cast<const void*>(rendserv_perspective_secondary_set_flag_10004f00),
    reinterpret_cast<const void*>(rendserv_perspective_secondary_get_flag_10004f10),
};
NR_ASSERT_LAYOUT_32((sizeof perspective_primary_table_10034288 / sizeof(void*) == 16), "");
NR_ASSERT_LAYOUT_32((sizeof perspective_secondary_table_10034220 / sizeof(void*) == 25), "");

#define CAMERA_PURE reinterpret_cast<const void*>(rendserv_pure_call_10029160)
const void* const perspective_base_10034330[]{
    CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE,
    CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE,
    CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE,
};

const void* const camera_secondary_base_100342c8[]{
    reinterpret_cast<const void*>(rendserv_service_ref_retain_100050f0),
    reinterpret_cast<const void*>(rendserv_service_ref_release_10005100),
    reinterpret_cast<const void*>(delete_ref_100052d0),
    CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE,
    CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE,
    CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE,
    CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE, CAMERA_PURE,
    reinterpret_cast<const void*>(rendserv_ignore_word_10026f50),
    reinterpret_cast<const void*>(rendserv_false_10004df0),
};
#undef CAMERA_PURE

const void* const orthographic_secondary_table_10034390[]{
    reinterpret_cast<const void*>(add_gdi_ref_10027d90),
    reinterpret_cast<const void*>(release_gdi_ref_10027da0),
    reinterpret_cast<const void*>(delete_driver_names_1000a310),
    reinterpret_cast<const void*>(rendserv_orthographic_kind_10004ab0),
    reinterpret_cast<const void*>(rendserv_orthographic_rotation_10004e30),
    reinterpret_cast<const void*>(rendserv_zero_word_10004e00),
    reinterpret_cast<const void*>(rendserv_ignore_word_10026f50),
    reinterpret_cast<const void*>(rendserv_orthographic_get_position_10004e20),
    reinterpret_cast<const void*>(rendserv_orthographic_scalar_10004e40),
    reinterpret_cast<const void*>(rendserv_orthographic_scalar_10004e50),
    reinterpret_cast<const void*>(rendserv_orthographic_far_10004e60),
    reinterpret_cast<const void*>(rendserv_zero_word_10004e00),
    reinterpret_cast<const void*>(rendserv_orthographic_get_window_10004e70),
    reinterpret_cast<const void*>(rendserv_noop_10004e10), // 10004AD0
    reinterpret_cast<const void*>(rendserv_orthographic_get_viewport_10004e90),
    reinterpret_cast<const void*>(rendserv_orthographic_constant_10004e80),
    reinterpret_cast<const void*>(ignore_camera_words_10004ac0),
    reinterpret_cast<const void*>(rendserv_false_10004df0),
    reinterpret_cast<const void*>(rendserv_orthographic_get_flag_10004ea0),
    reinterpret_cast<const void*>(rendserv_orthographic_secondary_viewport_10004ec0),
    reinterpret_cast<const void*>(rendserv_orthographic_clip_10004eb0),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_noop_10004e10),
    reinterpret_cast<const void*>(rendserv_ignore_word_10026f50),
    reinterpret_cast<const void*>(rendserv_false_10004df0),
};

const void* const orthographic_primary_table_100343f4[]{
    reinterpret_cast<const void*>(add_service_ref_10004c60),
    reinterpret_cast<const void*>(release_service_ref_10004c70),
    reinterpret_cast<const void*>(rendserv_orthographic_position_10004dc0),
    reinterpret_cast<const void*>(rendserv_orthographic_angles_10004ae0),
    reinterpret_cast<const void*>(rendserv_orthographic_axis_angle_10004b20),
    reinterpret_cast<const void*>(rendserv_orthographic_set_flag_10004de0),
    reinterpret_cast<const void*>(rendserv_orthographic_viewport_10004ba0),
    reinterpret_cast<const void*>(rendserv_orthographic_window_10004bd0),
    reinterpret_cast<const void*>(rendserv_orthographic_window_override_10004c20),
};
NR_ASSERT_LAYOUT_32((sizeof orthographic_primary_table_100343f4 / sizeof(void*) == 9), "");
NR_ASSERT_LAYOUT_32((sizeof orthographic_secondary_table_10034390 / sizeof(void*) == 25), "");

} // namespace

extern "C" Word __fastcall rendserv_create_perspective_camera_10004200(RendservRenderer*, void*, void** output) {
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(PerspectiveCamera))) == 0 || !storage) {
        *output = nullptr;
        return 0;
    }
    auto* const camera = ::new (storage) PerspectiveCamera;
    camera->table = rendserv_service_base_10034370;
    camera->table = perspective_base_10034330;
    camera->refs.count = 1;
    camera->refs.table = camera_secondary_base_100342c8;
    camera->viewport.top = 0;
    camera->viewport.bottom = 0;
    camera->viewport.left = 0;
    camera->viewport.right = 0;
    camera->mirrored = 0;
    camera->axis_angle_degrees = 0.0f;
    camera->window_valid = 0;
    camera->shift_x = 0;
    camera->shift_y = 0;
    camera->scalar_a6 = 1.0f;
    rendserv_initialize_view_matrix_10028ae0(reinterpret_cast<volatile Word*>(
        reinterpret_cast<std::byte*>(camera) + offsetof(PerspectiveCamera, matrix)));
    camera->field_of_view = 0x3fc90fdb;
    camera->aspect_scale = 0x3f800000;
    camera->near_plane = 0x3e800000;
    camera->far_plane = 0x461c4000;
    camera->flag_102 = 0;
    camera->table = perspective_primary_table_10034288;
    camera->refs.table = perspective_secondary_table_10034220;
    rendserv_euler_matrix_10028370(reinterpret_cast<std::byte*>(camera) +
        offsetof(PerspectiveCamera, rotation), 0, 0, 0);
    for (auto& axis : camera->normalized_axis) axis = 0x3f800000;
    for (auto& word : camera->position) word = 0;
    rendserv_perspective_viewport_10004500(camera, nullptr, 0, 0, 64, 64);
    rebuild_perspective_window(*camera);
    *output = camera;
    return 1;
}

extern "C" Word __fastcall rendserv_create_orthographic_camera_100049a0(RendservRenderer*, void*, void** output) {
    void* storage = nullptr;
    if (static_cast<int>(::_memAlloc(&storage, sizeof(OrthographicCamera))) == 0 || !storage) {
        *output = nullptr;
        return 0;
    }
    auto* const camera = ::new (storage) OrthographicCamera;
    camera->table = rendserv_service_base_10034370;
    camera->refs.count = 1;
    camera->refs.table = camera_secondary_base_100342c8;
    camera->scalar_10 = 1.0f;
    camera->flag_18 = 0;
    camera->use_window_override = 0;
    camera->viewport.bottom = 0;
    camera->viewport.left = 0;
    camera->viewport.top = 0;
    camera->viewport.right = 0;
    camera->axis_angle_degrees = 0.0f;
    camera->table = orthographic_primary_table_100343f4;
    camera->refs.table = orthographic_secondary_table_10034390;
    for (auto& axis : camera->normalized_axis) axis = 0x3f800000;
    for (auto& word : camera->position) word = 0;
    rendserv_orthographic_angles_10004ae0(camera, nullptr, 0, 0, 0);
    rendserv_orthographic_viewport_10004ba0(camera, nullptr, 0, 0, 10, 10);
    rendserv_orthographic_window_10004bd0(camera, nullptr, 0x3e800000, 0x47c35000,
                                         0xc3480000, 0x43480000, 0xc3480000, 0x43480000);
    rendserv_euler_matrix_10028370(reinterpret_cast<std::byte*>(camera) +
        offsetof(OrthographicCamera, rotation), 0, 0, 0);
    *output = camera;
    return 1;
}

} // namespace nr::graphics
