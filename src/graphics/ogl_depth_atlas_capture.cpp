#include "ogl_depth_atlas.h"
#include <cstring>

namespace nr::graphics {
// BEGIN SELECTED NATIVE FRAMES
// rend_ogl.dll 10014D2E, 365 bytes. Native projector workgroup addresses cross the capture callbacks.
// rend_ogl.dll 10014E9B, 1089 bytes. Native capture workgroups and their aliases are published to the capture operation.
// rend_ogl.dll 1004FBE0, 195 bytes. The getter observes a pending16-byte packet later extended to a24-byte setter packet.
// END SELECTED NATIVE FRAMES
namespace {
template<class Method> Method capture_method(void* object, std::size_t slot) {
    auto* table = ogl_frame_field<const std::uint8_t*>(object, 0);
    return *reinterpret_cast<Method const volatile*>(table + slot);
}
inline void capture_unit(std::uint32_t index) {
    if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
        const auto active = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2B);
        if (active) {
            const auto first = ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27);
            ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0xC) = index;
            active(first + index);
        }
        if (ogl_frame_field<std::int32_t>(ogl_capabilities_10075d60, 0x19) > 1) {
            const auto client = ogl_frame_field<OglTextureUnit>(ogl_capabilities_10075d60, 0x2F);
            if (client) client(ogl_frame_field<std::uint32_t>(ogl_capabilities_10075d60, 0x27) + index);
        }
    }
}
inline void capture_environment(std::uint32_t value) {
    using Environment = void (__stdcall*)(std::uint32_t, std::uint32_t, std::uint32_t);
    reinterpret_cast<Environment>(&glTexEnvf)(0x2300, 0x2200, value);
}
struct CaptureColors { std::uint32_t first, second, third; };
inline CaptureColors read_capture_colors() {
    const auto first = ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 4);
    const auto second = ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 8);
    const auto third = ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 12);
    return {first, second, third};
}
inline void clear_capture_colors() {
    ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 4) = 0;
    ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 8) = 0;
    ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 12) = 0;
}
inline void restore_capture_colors(const CaptureColors& saved) {
    ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 4) = saved.first;
    ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 8) = saved.second;
    ogl_frame_field<std::uint32_t>(ogl_lighting_inputs_10072430, 12) = saved.third;
}
inline std::uint8_t enter_capture(void* resource, void* record) {
    if (ogl_frame_field<std::uint8_t>(resource, 0x2C07F)) return 1;
    auto* pbuffer = ogl_frame_field<void*>(record, 0);
    const auto result = capture_method<std::uint8_t (__thiscall*)(void*)>(pbuffer, 4)(pbuffer);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    return result;
}
inline void* save_capture_view(void* resource) {
    if (!ogl_frame_field<std::uint8_t>(resource, 0x2C07F))
        return ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    return nullptr;
}
inline void finish_capture_view(void* resource, void* saved, void* record) {
    if (ogl_frame_field<std::uint8_t>(resource, 0x2C07F)) return;
    ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0) = saved;
    capture_method<void (__thiscall*)(void*)>(saved, 0xC)(saved);
    auto* view = ogl_frame_field<void*>(ogl_material_draw_view_1017a90c, 0);
    capture_method<void (__thiscall*)(void*)>(view, 0x38)(view);
    auto* pbuffer = ogl_frame_field<void*>(record, 0);
    capture_method<void (__thiscall*)(void*)>(pbuffer, 8)(pbuffer);
}
inline bool capture_fog_test() {
    return ogl_frame_field<float>(ogl_depth_atlas_view_1017a918, 0) > ogl_image_zero_10065820;
}
}
// rend_ogl.dll 1004FCB0, 1457 bytes.
__declspec(noinline) std::uint8_t __fastcall execute_ogl_atlas_capture_1004fcb0(
    void* resource, void*, void* volatile record_word, void* volatile excluded_word) {
    if (!ogl_frame_field<void*>(resource, 0xC)) return 0;
    auto* record = record_word;
    if (!record || !ogl_frame_field<void*>(record, 0)) return 0;
    auto* renderer = ogl_renderer_interface_10079e64;
    const auto mode = ogl_frame_field<std::uint32_t>(renderer, 0x6C9);
    std::uint8_t result = 0;
    if (mode == 1) {
        const auto fog = capture_method<std::uint8_t (__thiscall*)(void*)>(renderer, 0x218)(renderer);
        const bool restore_fog_mode1 = fog && capture_fog_test();
        capture_unit(1);
        auto volatile disable = &glDisable;
        disable(GL_TEXTURE_2D);
        capture_unit(0);
        auto volatile enable = &glEnable;
        enable(GL_TEXTURE_2D);
        disable(GL_FOG);
        disable(GL_ALPHA_TEST);
        disable(GL_DEPTH_TEST);
        capture_environment(0x46040000);
        enable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glFrontFace(GL_CCW);
        if (enter_capture(resource, record)) {
            auto* saved_view = save_capture_view(resource);
            prepare_ogl_atlas_capture_1004fbe0(resource, nullptr, record);
            const auto colors = read_capture_colors();
            clear_capture_colors();
            apply_ogl_ambient_lighting_1004c810();
            if (ogl_frame_field<std::uint8_t>(ogl_renderer_interface_10079e64, 0x6CD) & 1)
                result = draw_ogl_atlas_list_1004f890(resource);
            if (ogl_frame_field<std::uint8_t>(ogl_renderer_interface_10079e64, 0x6CD) & 4)
                result |= draw_ogl_atlas_pass1_1004fa20();
            if (ogl_frame_field<std::uint8_t>(ogl_renderer_interface_10079e64, 0x6CD) & 2)
                result |= draw_ogl_atlas_tree_1004f8f0(resource, nullptr, excluded_word);
            if (result) fill_ogl_atlas_capture_1004fb20();
            restore_capture_colors(colors);
            apply_ogl_ambient_lighting_1004c810();
            finish_capture_view(resource, saved_view, record);
        }
        if (restore_fog_mode1) glEnable(GL_FOG);
        glEnable(GL_DEPTH_TEST);
        disable(GL_BLEND);
        glFrontFace(GL_CW);
        return result;
    }
    if (mode != 2) return 0;
    const auto fog = capture_method<std::uint8_t (__thiscall*)(void*)>(renderer, 0x218)(renderer);
    const auto restore_fog = fog && capture_fog_test();
    auto volatile disable = &glDisable;
    disable(GL_FOG);
    disable(GL_ALPHA_TEST);
    disable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    auto volatile blend = &glBlendFunc;
    blend(GL_DST_COLOR, 0);
    glFrontFace(GL_CW);
    if (enter_capture(resource, record)) {
        auto* saved_view = save_capture_view(resource);
        const auto flags = ogl_frame_field<std::uint8_t>(ogl_renderer_interface_10079e64, 0x6CD);
        if ((flags & 2) && ogl_frame_field<std::uint8_t>(ogl_configuration_10079ed0, 0x20)) {
            auto* excluded = excluded_word;
            project_ogl_depth_record_10014d2e(ogl_renderer_interface_10079e64, nullptr, excluded, record, reinterpret_cast<void*>(1));
            prepare_ogl_atlas_capture_1004fbe0(resource, nullptr, record);
            blend(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glFrontFace(GL_CCW);
            capture_environment(0x46040000);
            auto colors = read_capture_colors();
            excluded_word = reinterpret_cast<void*>(static_cast<std::uintptr_t>(colors.first));
            clear_capture_colors();
            apply_ogl_ambient_lighting_1004c810();
            result = draw_ogl_atlas_tree_1004f8f0(resource, nullptr, excluded);
            if (result) fill_ogl_atlas_capture_1004fb20();
            record = record_word;
            project_ogl_depth_record_10014d2e(ogl_renderer_interface_10079e64, nullptr, excluded, record, reinterpret_cast<void*>(2));
            prepare_ogl_atlas_capture_1004fbe0(resource, nullptr, record);
            capture_environment(0x45F00800);
            blend(GL_DST_COLOR, 0);
            glFrontFace(GL_CW);
            colors.first = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(excluded_word));
            restore_capture_colors(colors);
        } else {
            capture_environment(0x45F00800);
            blend(GL_DST_COLOR, 0);
            glFrontFace(GL_CW);
            prepare_ogl_atlas_capture_1004fbe0(resource, nullptr, record);
        }
        disable_ogl_lighting_1004c7d0();
        result |= draw_ogl_atlas_pass2_1004faa0();
        blend(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        result |= draw_ogl_atlas_strip_list_100510f0(resource);
        finish_capture_view(resource, saved_view, record);
    }
    if (restore_fog) glEnable(GL_FOG);
    glEnable(GL_DEPTH_TEST);
    glFrontFace(GL_CCW);
    return result;
}
}

#include "ogl_depth_atlas.h"
#include <cstring>
#include <intrin.h>

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
using BoundReader = float (__fastcall*)(void*);

struct Extrema { float high_y, low_y, high_z, low_z; };

void store_extents(void* record, const Extrema& extrema) {
    const float span_y = extrema.high_y - extrema.low_y;
    const float span_z = extrema.high_z - extrema.low_z;
    const auto cols = ogl_frame_field<std::uint32_t>(record, 0x0C) - 1u;
    const auto rows = ogl_frame_field<std::uint32_t>(record, 0x10) - 1u;
    const float step_y = static_cast<float>(static_cast<double>(span_y) / static_cast<double>(cols));
    const float step_z = static_cast<float>(static_cast<double>(span_z) / static_cast<double>(rows));
    ogl_frame_field<float>(record, 0x14) = static_cast<float>((static_cast<double>(step_y) + step_y) + span_y);
    ogl_frame_field<float>(record, 0x18) = static_cast<float>((static_cast<double>(step_z) + step_z) + span_z);
    ogl_frame_field<float>(record, 0x20) = static_cast<float>((static_cast<double>(extrema.high_y) + extrema.low_y) / ogl_region_extent_pad_10065f48);
    ogl_frame_field<float>(record, 0x24) = static_cast<float>((static_cast<double>(extrema.high_z) + extrema.low_z) / ogl_region_extent_pad_10065f48);
}
}

// 10014E9B..100152DC, 1089 native bytes.
__declspec(noinline) bool __fastcall capture_ogl_depth_record_10014e9b(
    void* renderer, void*, void* instance, void* resource, void* record) {
    if (!record || !instance || !resource) return false;

    Word bounds[7];
    auto source = static_cast<const Word*>(read_ogl_instance_geometry_bounds_10015c40(instance));
    for (unsigned i = 0; i != 7; ++i) bounds[i] = source[i];

    const BoundReader readers[6] = {
        read_ogl_instance_x_10015bf0, read_ogl_instance_y_10015c00,
        read_ogl_instance_z_10015c10, read_ogl_bound_x_10005b30,
        read_ogl_bound_y_10005b40, read_ogl_instance_height_10015c20
    };
    const unsigned corner_readers[8][3] = {
        {0,1,2}, {0,1,5}, {0,4,5}, {0,4,2},
        {3,1,2}, {3,1,5}, {3,4,5}, {3,4,2}
    };
    float corners[8][3];
    for (unsigned corner = 0; corner != 8; ++corner)
        for (unsigned axis = 0; axis != 3; ++axis)
            corners[corner][axis] = readers[corner_readers[corner][axis]](bounds);

    Extrema extrema = {-999999.0f, 999999.0f, -99999.0f, 999999.0f};
    Word matrix[9];
    void* state = read_ogl_instance_state_10015c50(instance);
    if (state) {
        auto record_matrix = static_cast<const Word*>(record) + 13;
        void* state_matrix = read_ogl_instance_matrix_10015c30(state);
        multiply_ogl_atlas_matrix_10058070(matrix, state_matrix, record_matrix);
    } else {
        auto record_matrix = static_cast<const Word*>(record) + 13;
        for (unsigned i = 0; i != 9; ++i) matrix[i] = record_matrix[i];
    }

    float transformed[8][3];
    for (unsigned corner = 0; corner != 8; ++corner) {
        auto* value = transformed[corner];
        transform_ogl_transposed_vector_100581a0(value, matrix, corners[corner]);
        if (value[1] > extrema.high_y) extrema.high_y = value[1];
        if (value[1] < extrema.low_y) extrema.low_y = value[1];
        if (value[2] > extrema.high_z) extrema.high_z = value[2];
        if (value[2] < extrema.low_z) extrema.low_z = value[2];
    }
    store_extents(record, extrema);

    const Word mode = *reinterpret_cast<const Word*>(static_cast<char*>(renderer) + 0x6c9);
    project_ogl_depth_record_10014d2e(renderer, nullptr, instance, record, reinterpret_cast<void*>(mode));

    *static_cast<Word*>(record) = *reinterpret_cast<const Word*>(static_cast<char*>(renderer) + 0x6c1);
    return execute_ogl_atlas_capture_1004fcb0(resource, nullptr, record, instance) != 0;
}
}

namespace nr::graphics {
namespace {
float projection_fraction(float center, float step) {
    const double ratio = static_cast<double>(center) / static_cast<double>(step);
    const float rounded_ratio = static_cast<float>(ratio);
    const double floored = floor_ogl_atlas_value_1005a15a(ratio);
    return static_cast<float>(static_cast<double>(rounded_ratio) - floored);
}
}

// 10014D2E..10014E9B, 365 native bytes. Return the latched record+0x28 address.
__declspec(noinline) std::uint32_t __fastcall project_ogl_depth_record_10014d2e(
    void* renderer, void*, void* instance, void* record, void* mode_arg) {
    float position[3] = {
        reinterpret_cast<std::uintptr_t>(mode_arg) == 1u ? -1.0f : -20.0f,
        ogl_frame_field<float>(record, 0x20),
        ogl_frame_field<float>(record, 0x24),
    };

    const auto dimension = static_cast<double>(ogl_frame_field<std::uint32_t>(renderer, 0x6E2));
    const float steps[2] = {
        static_cast<float>(static_cast<double>(ogl_frame_field<float>(record, 0x14)) / dimension),
        static_cast<float>(static_cast<double>(ogl_frame_field<float>(record, 0x18)) / dimension),
    };
    auto* bounds = static_cast<const float*>(read_ogl_instance_bounds_10015be0(instance));
    float transformed[3];
    transform_ogl_transposed_vector_100581a0(transformed, static_cast<const char*>(record) + 0x34, bounds);

    const float centers[2] = {
        static_cast<float>((static_cast<double>(transformed[1]) + position[1]) +
            (static_cast<double>(ogl_frame_field<float>(record, 0x14)) / ogl_region_extent_pad_10065f48)),
        static_cast<float>((static_cast<double>(transformed[2]) + position[2]) +
            (static_cast<double>(ogl_frame_field<float>(record, 0x18)) / ogl_region_extent_pad_10065f48)),
    };
    const float fraction[2] = {
        projection_fraction(centers[0], steps[0]),
        projection_fraction(centers[1], steps[1]),
    };
    position[1] = static_cast<float>(static_cast<double>(position[1]) - static_cast<double>(fraction[0]) * steps[0]);
    position[2] = static_cast<float>(static_cast<double>(position[2]) - static_cast<double>(fraction[1]) * steps[1]);
    transform_ogl_vector_10058100(transformed, static_cast<const char*>(record) + 0x34, position);

    auto* output = reinterpret_cast<float*>(static_cast<char*>(record) + 0x28);
    const float out_x = bounds[0] + transformed[0];
    const float out_y = bounds[1] + transformed[1];
    const float out_z = bounds[2] + transformed[2];
    output[0] = out_x;
    output[1] = out_y;
    output[2] = out_z;
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(output));
}
}

namespace nr::graphics {
namespace {
using PrepareWord = std::uint32_t;

PrepareWord prepare_word(const void* object, unsigned offset) {
    return *reinterpret_cast<const volatile PrepareWord*>(static_cast<const char*>(object)+offset);
}
void* prepare_view(void* resource) {
    return *reinterpret_cast<void* const volatile*>(static_cast<char*>(resource)+0xC);
}
const unsigned char* prepare_table(void* object) {
    return *reinterpret_cast<const unsigned char* const volatile*>(object);
}
template<class Method> Method prepare_slot(const unsigned char* table, unsigned slot) {
    return *reinterpret_cast<Method const volatile*>(table+slot);
}

void prepare_projection_parameters(void* resource, const void* record) {
    float neg_half = 0.0f;
    std::memcpy(&neg_half, ogl_depth_atlas_view_10066e6c, sizeof(neg_half));
    const float extent_x = ogl_frame_field<float>(const_cast<void*>(record), 0x14);
    const float extent_y = ogl_frame_field<float>(const_cast<void*>(record), 0x18);
    const float p3 = extent_y * neg_half;
    const float p2 = extent_y * ogl_region_offset_scale_10065558;
    const float p1 = extent_x * ogl_region_offset_scale_10065558;
    const float p0 = extent_x * neg_half;
    auto* renderer = ogl_renderer_interface_10079e64;
    using GetFarPlane = float (__thiscall*)(void*);
    const float far_plane = prepare_slot<GetFarPlane>(prepare_table(renderer), 0x20C)(renderer);
    void* view = prepare_view(resource);
    using SetProjection = void (__thiscall*)(void*, float, float, float, float, float, float);
    prepare_slot<SetProjection>(prepare_table(view), 0x20)(view, 0.001f, far_plane, p0, p1, p2, p3);
}
}

// 1004FBE0..1004FCA3, 195 native bytes. Forward the final actual callback's EAX.
__declspec(noinline) std::uint32_t __fastcall prepare_ogl_atlas_capture_1004fbe0(
    void* resource, void*, void* record) {
    using Position = PrepareWord (__thiscall*)(void*,PrepareWord,PrepareWord,PrepareWord);
    using Matrix = void (__thiscall*)(void*,const void*);
    using Rectangle = PrepareWord (__thiscall*)(void*,PrepareWord,PrepareWord,PrepareWord,PrepareWord);
    using Publish = PrepareWord (__thiscall*)(void*);

    const PrepareWord z=prepare_word(record,0x30);
    void* view=prepare_view(resource);
    const PrepareWord y=prepare_word(record,0x2C);
    const auto* table=prepare_table(view);
    const PrepareWord x=prepare_word(record,0x28);
    prepare_slot<Position>(table,8)(view,x,y,z);

    view=prepare_view(resource);
    const void* matrix=static_cast<const char*>(record)+0x34;
    table=prepare_table(view);
    prepare_slot<Matrix>(table,0x14)(view,matrix);
    prepare_projection_parameters(resource,record);

    const PrepareWord height=prepare_word(record,0x10);
    view=prepare_view(resource);
    const PrepareWord width=prepare_word(record,0xC);
    table=prepare_table(view);
    const PrepareWord row=prepare_word(record,8);
    const PrepareWord column=prepare_word(record,4);
    prepare_slot<Rectangle>(table,0x1C)(view,column,row,width,height);

    view=prepare_view(resource);
    void* secondary=view?static_cast<char*>(view)+4:nullptr;
    table=prepare_table(secondary);
    *reinterpret_cast<void* volatile*>(ogl_material_draw_view_1017a90c)=secondary;
    prepare_slot<Publish>(table,0xC)(secondary);
    // The actual view callback can change this global through its GL boundary.
    secondary=*reinterpret_cast<void* volatile*>(ogl_material_draw_view_1017a90c);
    table=prepare_table(secondary);
    return prepare_slot<Publish>(table,0x38)(secondary);
}
}
