#include "ogl_depth_atlas.h"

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
    const auto first = ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072434, 0);
    const auto second = ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072438, 0);
    const auto third = ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1007243c, 0);
    return {first, second, third};
}
inline void clear_capture_colors() {
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072434, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072438, 0) = 0;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1007243c, 0) = 0;
}
inline void restore_capture_colors(const CaptureColors& saved) {
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072434, 0) = saved.first;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_10072438, 0) = saved.second;
    ogl_frame_field<std::uint32_t>(ogl_depth_atlas_view_1007243c, 0) = saved.third;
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
    std::uint32_t status;
    __asm {
        fld dword ptr ogl_depth_atlas_view_1017a918
        fcomp dword ptr ogl_image_zero_10065820
        fnstsw ax
        and eax, 4100h
        mov status, eax
    }
    return status == 0;
}
}
// rend_ogl.dll 1004FCB0, 1457 bytes. The two modes reuse different public homes.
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
        if (fog) {
            std::uint32_t status;
            __asm {
                fld dword ptr ogl_depth_atlas_view_1017a918
                fcomp dword ptr ogl_image_zero_10065820
                mov byte ptr record_word, 1
                fnstsw ax
                and eax, 4100h
                mov status, eax
            }
            if (status) *reinterpret_cast<volatile std::uint8_t*>(&record_word) = 0;
        } else *reinterpret_cast<volatile std::uint8_t*>(&record_word) = 0;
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
        if (*reinterpret_cast<volatile std::uint8_t*>(&record_word)) glEnable(GL_FOG);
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
        if ((flags & 2) && ogl_frame_field<std::uint8_t>(ogl_depth_atlas_view_10079ef0, 0)) {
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
#include <intrin.h>

namespace nr::graphics {
namespace {
using Word = std::uint32_t;
using BoundReader = float (__fastcall*)(void*);

// Each native getter leaves ST0; consume it without a compiler float spill.
__declspec(noinline) Word bound_word(void* bounds, BoundReader reader) {
    Word result;
    __asm {
        mov ecx, bounds
        call reader
        fstp dword ptr [result]
    }
    return result;
}

// Preserve native unordered comparisons and the final x87 status word.
__declspec(noinline) bool above(const Word* value, const Word* limit) {
    Word status;
    __asm {
        mov ecx, value
        mov edx, limit
        fld dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        movzx eax, ax
        mov status, eax
    }
    return (status & 0x4100) == 0;
}

__declspec(noinline) bool below(const Word* value, const Word* limit) {
    Word status;
    __asm {
        mov ecx, value
        mov edx, limit
        fld dword ptr [ecx]
        fcomp dword ptr [edx]
        fnstsw ax
        movzx eax, ax
        mov status, eax
    }
    return (status & 0x0500) == 0x0100 || (status & 0x0500) == 0x0400;
}

struct Extrema { Word high_y, low_y, high_z, low_z; };

// Native 100151BD..10015286: ordered x87 stores and actual public-home reloads.
__declspec(noinline) void store_extents(void* volatile* homes, const Extrema* extrema) {
    std::uint64_t divisor;
    Word step_y, step_z;
    __asm {
        mov ecx, homes
        mov edx, extrema
        fld dword ptr [edx]
        fsub dword ptr [edx+4]
        mov eax, dword ptr [ecx+8]
        fstp dword ptr [eax+14h]
        fld dword ptr [edx+8]
        fsub dword ptr [edx+12]
        mov eax, dword ptr [ecx+8]
        fstp dword ptr [eax+18h]

        mov eax, dword ptr [ecx+8]
        mov eax, dword ptr [eax+0Ch]
        sub eax, 1
        mov dword ptr [divisor], eax
        mov dword ptr [divisor+4], 0
        fild qword ptr [divisor]
        mov eax, dword ptr [ecx+8]
        fdivr dword ptr [eax+14h]
        fstp dword ptr [step_y]
        mov eax, dword ptr [ecx+8]
        mov eax, dword ptr [eax+10h]
        sub eax, 1
        mov dword ptr [divisor], eax
        mov dword ptr [divisor+4], 0
        fild qword ptr [divisor]
        mov eax, dword ptr [ecx+8]
        fdivr dword ptr [eax+18h]
        fstp dword ptr [step_z]

        fld dword ptr [step_y]
        fadd st(0), st(0)
        mov eax, dword ptr [ecx+8]
        fadd dword ptr [eax+14h]
        mov eax, dword ptr [ecx+8]
        fstp dword ptr [eax+14h]
        fld dword ptr [step_z]
        fadd st(0), st(0)
        mov eax, dword ptr [ecx+8]
        fadd dword ptr [eax+18h]
        mov eax, dword ptr [ecx+8]
        fstp dword ptr [eax+18h]

        fld dword ptr [edx]
        fadd dword ptr [edx+4]
        fdiv dword ptr [ogl_region_extent_pad_10065f48]
        mov eax, dword ptr [ecx+8]
        fstp dword ptr [eax+20h]
        fld dword ptr [edx+8]
        fadd dword ptr [edx+12]
        fdiv dword ptr [ogl_region_extent_pad_10065f48]
        mov eax, dword ptr [ecx+8]
        fstp dword ptr [eax+24h]
    }
}
}

// 10014E9B..100152DC, 1089 native bytes. Private readability candidate only.
__declspec(noinline) bool __fastcall capture_ogl_depth_record_10014e9b(
    void* renderer, void*, void*, void*, void*) {
    auto homes = reinterpret_cast<void* volatile*>(_AddressOfReturnAddress()) + 1;
    if (!homes[2] || !homes[0] || !homes[1]) return false;

    Word bounds[7];
    auto source = static_cast<const Word*>(read_ogl_instance_geometry_bounds_10015c40(homes[0]));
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
    Word corners[8][3];
    for (unsigned corner = 0; corner != 8; ++corner)
        for (unsigned axis = 0; axis != 3; ++axis)
            corners[corner][axis] = bound_word(bounds, readers[corner_readers[corner][axis]]);

    Extrema extrema = {0xc97423f0, 0x497423f0, 0xc7c34f80, 0x497423f0};
    Word matrix[9];
    void* state = read_ogl_instance_state_10015c50(homes[0]);
    if (state) {
        // The native code latches the record matrix before calling the state getter.
        auto record_matrix = static_cast<const Word*>(homes[2]) + 13;
        void* state_matrix = read_ogl_instance_matrix_10015c30(state);
        multiply_ogl_atlas_matrix_10058070(matrix, state_matrix, record_matrix);
    } else {
        auto record_matrix = static_cast<const Word*>(homes[2]) + 13;
        for (unsigned i = 0; i != 9; ++i) matrix[i] = record_matrix[i];
    }

    Word transformed[8][3];
    for (unsigned corner = 0; corner != 8; ++corner) {
        auto value = transformed[corner];
        transform_ogl_transposed_vector_100581a0(value, matrix, corners[corner]);
        if (above(value+1, &extrema.high_y)) extrema.high_y = value[1];
        if (below(value+1, &extrema.low_y)) extrema.low_y = value[1];
        if (above(value+2, &extrema.high_z)) extrema.high_z = value[2];
        if (below(value+2, &extrema.low_z)) extrema.low_z = value[2];
    }
    store_extents(homes, &extrema);

    Word mode = *reinterpret_cast<const Word*>(static_cast<char*>(renderer)+0x6c9);
    void* record = homes[2];
    void* instance = homes[0];
    project_ogl_depth_record_10014d2e(renderer, nullptr, instance, record, reinterpret_cast<void*>(mode));

    record = homes[2];
    *static_cast<Word*>(record) = *reinterpret_cast<const Word*>(static_cast<char*>(renderer)+0x6c1);
    // This store can change an incoming home. Reload in native push order.
    instance = homes[0];
    record = homes[2];
    void* resource = homes[1];
    return execute_ogl_atlas_capture_1004fcb0(resource, nullptr, record, instance) != 0;
}
}

#include "ogl_depth_atlas.h"
#include <intrin.h>

namespace nr::graphics {
namespace {
using ProjectWord = std::uint32_t;

// Zero-extend the native unsigned renderer dimension before each FILD.
__declspec(noinline) void projection_steps(void* renderer, void* volatile* homes, ProjectWord* steps) {
    std::uint64_t dimension;
    __asm {
        mov ecx,renderer
        mov edx,homes
        mov eax,dword ptr [ecx+6E2h]
        mov dword ptr [dimension],eax
        mov dword ptr [dimension+4],0
        fild qword ptr [dimension]
        mov eax,dword ptr [edx+4]
        fdivr dword ptr [eax+14h]
        mov eax,steps
        fstp dword ptr [eax]
        mov eax,dword ptr [ecx+6E2h]
        mov dword ptr [dimension],eax
        mov dword ptr [dimension+4],0
        fild qword ptr [dimension]
        mov eax,dword ptr [edx+4]
        fdivr dword ptr [eax+18h]
        mov eax,steps
        fstp dword ptr [eax+4]
    }
}

// Native sum order is (transformed+position)+(extent/pad).
__declspec(noinline) void projection_centers(void* volatile* homes, const ProjectWord* transformed,
    const ProjectWord* position, ProjectWord* centers) {
    __asm {
        mov ecx,transformed
        mov edx,position
        fld dword ptr [ecx+4]
        fadd dword ptr [edx+4]
        mov eax,homes
        mov eax,dword ptr [eax+4]
        fld dword ptr [eax+14h]
        fdiv dword ptr [ogl_region_extent_pad_10065f48]
        faddp st(1),st(0)
        mov eax,centers
        fstp dword ptr [eax]
        fld dword ptr [ecx+8]
        fadd dword ptr [edx+8]
        mov eax,homes
        mov eax,dword ptr [eax+4]
        fld dword ptr [eax+18h]
        fdiv dword ptr [ogl_region_extent_pad_10065f48]
        faddp st(1),st(0)
        mov eax,centers
        fstp dword ptr [eax+4]
    }
}

// Keep the single spill without popping ST0 before the double floor call packet.
__declspec(noinline) ProjectWord projection_fraction(const ProjectWord* center, const ProjectWord* step) {
    ProjectWord ratio, floor_spill, fraction;
    __asm {
        mov ecx,center
        mov edx,step
        fld dword ptr [ecx]
        fdiv dword ptr [edx]
        fst dword ptr [ratio]
        sub esp,8
        fstp qword ptr [esp]
        call floor_ogl_atlas_value_1005a15a
        add esp,8
        fst dword ptr [floor_spill]
        fsubr dword ptr [ratio]
        fstp dword ptr [fraction]
    }
    return fraction;
}

__declspec(noinline) void align_projection_position(ProjectWord* position, const ProjectWord* fraction,
    const ProjectWord* step) {
    __asm {
        mov ecx,position
        mov edx,fraction
        mov eax,step
        fld dword ptr [edx]
        fmul dword ptr [eax]
        fsubr dword ptr [ecx+4]
        fstp dword ptr [ecx+4]
        fld dword ptr [edx+4]
        fmul dword ptr [eax+4]
        fsubr dword ptr [ecx+8]
        fstp dword ptr [ecx+8]
    }
}

// Load all three sums before storing: output may overlap bounds.
__declspec(noinline) void store_projection_position(void* output, const void* bounds, const void* transformed) {
    __asm {
        mov eax,output
        mov edx,bounds
        mov ecx,transformed
        fld dword ptr [edx]
        fadd dword ptr [ecx]
        fld dword ptr [edx+4]
        fadd dword ptr [ecx+4]
        fld dword ptr [edx+8]
        fadd dword ptr [ecx+8]
        fxch st(2)
        fstp dword ptr [eax]
        fstp dword ptr [eax+4]
        fstp dword ptr [eax+8]
    }
}
}

// 10014D2E..10014E9B, 365 native bytes. Return the latched record+0x28 address.
__declspec(noinline) std::uint32_t __fastcall project_ogl_depth_record_10014d2e(
    void* renderer, void*, void*, void*, void*) {
    auto homes=reinterpret_cast<void* volatile*>(_AddressOfReturnAddress())+1;
    auto initial=static_cast<const volatile ProjectWord*>(homes[1])+7;
    ProjectWord position[3]={initial[0],initial[1],initial[2]};
    position[0]=reinterpret_cast<ProjectWord>(homes[2])==1 ? 0xbf800000 : 0xc1a00000;

    ProjectWord steps[2];
    projection_steps(renderer,homes,steps);
    void* bounds=read_ogl_instance_bounds_10015be0(homes[0]);
    ProjectWord transformed[3];
    transform_ogl_transposed_vector_100581a0(transformed,static_cast<const char*>(homes[1])+0x34,bounds);

    ProjectWord centers[2],fraction[2];
    projection_centers(homes,transformed,position,centers);
    fraction[0]=projection_fraction(centers,steps);
    fraction[1]=projection_fraction(centers+1,steps+1);
    align_projection_position(position,fraction,steps);
    transform_ogl_vector_10058100(transformed,static_cast<const char*>(homes[1])+0x34,position);

    void* output=static_cast<char*>(homes[1])+0x28;
    store_projection_position(output,bounds,transformed);
    return reinterpret_cast<ProjectWord>(output);
}
}

#include "ogl_depth_atlas.h"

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

// Four products remain pending during the real getter, then extend to six setter words.
__declspec(noinline) void prepare_projection_parameters(void* resource, const void* record) {
    __asm {
        mov esi,record
        fld dword ptr [esi+18h]
        fmul dword ptr [ogl_depth_atlas_view_10066e6c]
        sub esp,10h
        mov ecx,dword ptr [ogl_renderer_interface_10079e64]
        mov eax,resource
        mov eax,dword ptr [eax+0Ch]
        fstp dword ptr [esp+0Ch]
        fld dword ptr [esi+18h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        mov edx,dword ptr [ecx]
        mov ebx,dword ptr [eax]
        fstp dword ptr [esp+8]
        fld dword ptr [esi+14h]
        fmul dword ptr [ogl_region_offset_scale_10065558]
        fstp dword ptr [esp+4]
        fld dword ptr [esi+14h]
        fmul dword ptr [ogl_depth_atlas_view_10066e6c]
        fstp dword ptr [esp]
        call dword ptr [edx+20Ch]
        push ecx
        mov eax,resource
        mov ecx,dword ptr [eax+0Ch]
        fstp dword ptr [esp]
        push 3A83126Fh
        call dword ptr [ebx+20h]
    }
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
