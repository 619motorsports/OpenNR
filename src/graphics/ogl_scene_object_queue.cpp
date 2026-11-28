#include "ogl_depth_atlas.h"
#include "ogl_first_context.h"
#include "ogl_gamma_control.h"
#include "ogl_material_draw.h"
#include "ogl_renderer_module.h"
#include "ogl_texture_interface.h"
#include "core/x87_trig.h"

#include <Windows.h>
#include <GL/gl.h>

#pragma STDC FENV_ACCESS ON
#pragma clang fp contract(off)
#pragma clang fp reassociate(off)
#pragma clang fp exceptions(strict)

static_assert(sizeof(void*) == 4 && __LDBL_MANT_DIG__ == 64);

namespace nr::graphics {
extern volatile std::int32_t ogl_frame_transient_count_101706c8;
extern void* volatile ogl_frame_transient_entries_101706d0[];
volatile std::uint32_t ogl_object_queue_generation_10072404 = 1;

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;

constexpr float subdivision_scale_10065f08 = 3.0f;

template<class T> volatile T& cell(const volatile void* object, Word offset = 0) {
    return *reinterpret_cast<volatile T*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
void* at(void* object, Word offset) {
    return reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
Index increment(Index value) { return static_cast<Index>(static_cast<Word>(value) + 1u); }
Index stage() { return cell<Index>(ogl_material_draw_view_10071aa0); }
void* renderer() { return cell<void*>(&ogl_renderer_interface_10079e64); }
void* view() { return cell<void*>(ogl_material_draw_view_1017a90c); }

template<class Result = void, class... Args>
Result dispatch(void* receiver, Word slot, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return cell<Method>(cell<void*>(receiver), slot)(receiver, args...);
}

// The native comparisons distinguish ordered less from unordered.
Word compare_x87(long double a, long double b) {
    std::uint16_t status;
    __asm__ volatile("fcompp; fnstsw %%ax" : "=a"(status) : "t"(a), "u"(b) : "st", "st(1)");
    return status;
}
bool less_x87(long double a, long double b) { return (compare_x87(a, b) & 0x4500u) == 0x0100u; }
bool greater_x87(long double a, long double b) { return (compare_x87(a, b) & 0x4100u) == 0; }

Index truncate_x87(long double value) {
    Word low, high;
    __asm__ volatile("call *%2" : "=&a"(low), "=&d"(high) : "r"(&truncate_ogl_x87_10059614),
                     "t"(value) : "ecx", "cc", "memory", "st");
    return static_cast<Index>(low);
}

long double power(long double base, long double exponent) {
    long double result;
    __asm__ volatile("call *%3" : "=t"(result) : "0"(exponent), "u"(base),
                     "r"(&ogl_x87_power_10059640) : "eax", "ecx", "edx", "cc", "memory",
                     "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return result;
}

float rounded_float(long double value) {
    float result;
    nr2003::core::binding_store_float(&result, value);
    return result;
}

// 10049F54: compare the wide distance, then use the saved float for the power.
Index select_detail(void* object) {
    const auto distance = (static_cast<long double>(cell<float>(object, 0x1b9)) - cell<float>(object, 0x70)) *
        cell<float>(ogl_depth_atlas_view_1007240c);
    const float saved_distance = rounded_float(distance);
    long double blend = 0;
    if (!less_x87(distance, 0)) {
        const float fov_limit = cell<const float>(ogl_depth_atlas_view_10067118);
        const auto fov = dispatch<long double>(view(), 0x40);
        const float saved_fov = rounded_float(greater_x87(fov, fov_limit) ? fov_limit : fov);
        blend = power(saved_distance,
            static_cast<long double>(saved_fov) * cell<const double>(ogl_depth_atlas_view_10067110) +
            cell<const double>(ogl_depth_atlas_view_10067108));
    }
    blend = (blend + cell<float>(object, 0x78)) * cell<float>(object, 0x74);
    float limit = rounded_float(static_cast<long double>(cell<Index>(object, 0x7c)) *
        cell<float>(ogl_depth_atlas_view_10072410));
    const float maximum = cell<const float>(ogl_depth_atlas_view_10067104);
    if (less_x87(limit, 1)) limit = 1;
    else if (greater_x87(limit, maximum)) limit = maximum;
    if (less_x87(blend, 0)) blend = 0;
    else if (greater_x87(blend, 1)) blend = 1;
    const auto result = truncate_x87((1 - blend) * limit + blend + cell<const float>(ogl_depth_atlas_view_10067100));
    const auto minimum = cell<Index>(object, 0x80);
    return result < minimum ? minimum : result;
}

float row_step(Index segments) {
    if (segments < 2) return 1.0f;
    const volatile float step = static_cast<float>(1.0L / segments);
    return step;
}

// 10045120. The registry holds addresses of the allocation cells, not allocations.
void* __attribute__((thiscall)) acquire_ogl_object_rows_10045120(void* object, Byte* changed) {
    const Word segments = static_cast<Word>(cell<Index>(object, 0x88)) + 1u;
    const Word rows = (cell<Word>(object, 0x2c) + cell<Word>(object, 0x24) +
                       cell<Word>(object, 0x1c)) * segments * 2u;
    auto* first = at(object, 0x195);
    auto* second = at(object, 0x1a1);
    for (auto* record = first;; record = second) {
        if (cell<Word>(record, 4) == rows) {
            auto* allocation = cell<void*>(record);
            cell<Byte>(record, 0xa) = 1;
            if (allocation) {
                *changed = cell<Byte>(record, 0xb);
                return allocation;
            }
        }
        if (record == second) break;
    }

    auto* record = cell<Byte>(first, 0xa) ? second : first;
    auto* old = cell<void*>(record);
    if (old) ogl_mem_free_10057d08(old);
    void* output = object;
    auto* allocation = ogl_mem_allocate_10057d0e(&output, rows * 12u) ? output : nullptr;
    cell<void*>(record) = allocation;
    if (!old) {
        const auto count = ogl_frame_transient_count_101706c8;
        ogl_frame_transient_entries_101706d0[count] = record;
        ogl_frame_transient_count_101706c8 = increment(count);
    }
    cell<Word>(record, 4) = rows;
    cell<Byte>(record, 0xa) = 1;
    cell<Byte>(record, 0xb) = 1;
    cell<std::uint16_t>(record, 8) = static_cast<Byte>(segments);
    *changed = 1;
    return cell<void*>(record);
}

Index build_rows(void* geometry, Index count, float step) {
    return dispatch<Index>(geometry, 4, count, 0u, step,
        static_cast<void*>(ogl_material_draw_view_101789e4),
        static_cast<void*>(ogl_material_draw_view_10179be4));
}

// 100453C0. The second limit uses a zero-extended FILD qword operand.
void __attribute__((thiscall)) choose_ogl_object_subdivisions_100453c0(void* object, float affected) {
    auto* sections = cell<void*>(object, 0x18);
    cell<Index>(object, 0x191) = 0;
    if (!sections || cell<Index>(object, 0x14) <= 0) return;
    const auto step = row_step(cell<Index>(object, 0x88));
    build_rows(cell<void*>(sections), 2, step);
    const Word segments = static_cast<Word>(cell<Index>(object, 0x88)) + 1u;
    const auto first = truncate_x87(static_cast<Index>((128u - segments) * 2u) /
                                    (static_cast<long double>(affected) * subdivision_scale_10065f08));
    const auto second = truncate_x87(static_cast<long double>(64u - segments) / affected);
    const auto count = first <= second ? first : second;
    cell<Index>(object, 0x191) = count;
    if (count <= 0) return;

    auto* points = ogl_material_draw_view_101789e4;
    const volatile float x = static_cast<float>(static_cast<long double>(cell<float>(points, 0)) -
                                               cell<float>(points, 0x10));
    const auto y = static_cast<long double>(cell<float>(points, 4)) - cell<float>(points, 0x14);
    const auto z = static_cast<long double>(cell<float>(points, 8)) - cell<float>(points, 0x18);
    long double length = (static_cast<long double>(x) * x + y * y) + z * z;
    __asm__ volatile("fsqrt" : "+t"(length));
    auto* const device = renderer();
    if (greater_x87(cell<float>(device, 0x6e7), length / increment(count)))
        cell<Index>(object, 0x191) = truncate_x87(length / cell<float>(device, 0x6e7));
}

void apply_distance_weights(void* weights, void* flag, const float* origin,
                            Index count, float inner, float outer) {
    auto* points = ogl_material_draw_view_101789e4;
    for (Index i = 0; i < count; ++i) {
        const Word xyz = static_cast<Word>(i) * 16u;
        const auto z = static_cast<long double>(cell<float>(points, xyz + 8)) - cell<float>(origin, 8);
        const auto y = static_cast<long double>(cell<float>(points, xyz + 4)) - cell<float>(origin, 4);
        const auto x = static_cast<long double>(cell<float>(points, xyz)) - cell<float>(origin);
        const volatile float distance = static_cast<float>((x * x + z * z) + y * y);
        if (!less_x87(distance, outer)) continue;
        const auto inside = less_x87(distance, inner);
        cell<Byte>(flag) = 1;
        const Word off = static_cast<Word>(i) * 4u;
        if (inside) {
            cell<Word>(weights, off) = 0x3f800000u;
            continue;
        }
        const auto weight = 1.0L - (static_cast<long double>(distance) - inner) /
                                   (static_cast<long double>(outer) - inner);
        if (greater_x87(weight, cell<float>(ogl_material_draw_view_100670f0)) &&
            greater_x87(weight, cell<float>(weights, off)))
            cell<float>(weights, off) = static_cast<float>(weight);
    }
}

void append_object_material(void* material, const void* pass, Index type, void* entry) {
    Index texture = 0;
    bool grouped = type == 1;
    if (type == 2) {
        if (cell<Index>(pass, 0xc) == 0) grouped = true;
        else if (cell<Index>(pass, 0x10) == 0) {
            grouped = true;
            texture = 1;
        }
    }
    if (!grouped) {
        if (cell<void*>(ogl_material_draw_view_1017a74c))
            cell<void*>(cell<void*>(ogl_material_draw_view_1017a750), 0x1c) = entry;
        else
            cell<void*>(ogl_material_draw_view_1017a74c) = entry;
        cell<void*>(ogl_material_draw_view_1017a750) = entry;
        return;
    }

    const auto index = cell<Word>(pass, 0xc + 4 * texture);
    auto* bucket = cell<void*>(material, 0x38u + 4u * index);
    if (cell<void*>(bucket, 0x38)) {
        auto* tail = cell<void*>(bucket, 0x3c);
        cell<void*>(bucket, 0x3c) = entry;
        cell<void*>(tail, 0x1c) = entry;
    } else {
        auto* previous = cell<void*>(ogl_material_draw_view_1017a754);
        cell<void*>(bucket, 0x38) = entry;
        cell<void*>(bucket, 0x40) = previous;
        cell<void*>(ogl_material_draw_view_1017a754) = bucket;
        cell<void*>(bucket, 0x3c) = entry;
    }
}

// 10045530. A negative nonzero count still acquires the rows and clears the weights when gated.
void __attribute__((thiscall)) submit_ogl_object_materials_10045530(void* object, Index pass_index,
                                                                  void* entries, Index count) {
    if (count == 0) return;
    const auto step = row_step(cell<Index>(object, 0x88));
    Byte changed;
    auto* rows = acquire_ogl_object_rows_10045120(object, &changed);
    auto* weights = at(object, 0x90);
    auto* weight_flag = at(object, 0x190);
    auto* subdivisions = at(object, 0x191);
    float inner = 0, outer = 0;
    const float* origin = nullptr;
    bool compute_weights = false;
    if (pass_index == 1 && cell<Byte>(ogl_material_draw_view_10072400)) {
        auto* device = renderer();
        if (cell<Byte>(device, 0x49) && cell<Word>(ogl_capabilities_10075d60, 0x7f) &&
            cell<Byte>(device, 0x48)) {
            for (Word i = 0; i < 64; ++i) cell<Word>(weights, i * 4u) = 0;
            auto distance = static_cast<long double>(cell<float>(object, 0x1b9)) - cell<float>(object, 0x70);
            cell<Byte>(weight_flag) = 0;
            if (less_x87(distance, 0.0L)) distance = 0.0L;
            compute_weights = less_x87(distance, cell<float>(device, 0x6ef));
            if (compute_weights) {
                const auto a = static_cast<long double>(cell<float>(device, 0x6eb));
                const auto b = static_cast<long double>(cell<float>(device, 0x6ef));
                const volatile float squared_inner = static_cast<float>(a * a);
                const volatile float squared_outer = static_cast<float>(b * b);
                inner = squared_inner;
                outer = squared_outer;
                origin = dispatch<const float*>(view(), 0x18);
            }
        }
    }

    void* previous = nullptr;
    bool weighted = false;
    for (Index i = 0; i < count; ++i) {
        const Word slot = static_cast<Word>(i) * 4u;
        auto* entry = cell<void*>(entries, slot);
        auto* material = cell<void*>(entry);
        auto* shader = cell<void*>(material, 0x5c);
        if (pass_index >= cell<Index>(shader, 0x1c)) continue;
        const auto detail = cell<Index>(object, 0x88);
        cell<float>(entry, 0x18) = step;
        cell<Index>(entry, 0x10) = detail;
        cell<void*>(entry, 0x1c) = nullptr;
        cell<Byte>(entry, 0xf) = changed;
        cell<void*>(entry, 0x14) = rows;
        cell<void*>(entry, 0x24) = weights;
        cell<void*>(entry, 0x28) = weight_flag;
        cell<void*>(entry, 0x2c) = subdivisions;
        auto* pass = at(shader, 0x24u + 0x1cu * static_cast<Word>(pass_index));
        const auto type = cell<Index>(pass, 4);
        if (compute_weights && cell<Index>(pass) == 4) {
            auto* second = cell<void*>(entry, 8);
            auto* first = cell<void*>(entry, 4);
            weighted = true;
            if (second != previous)
                apply_distance_weights(weights, weight_flag, origin,
                    build_rows(second, increment(detail), step), inner, outer);
            const auto n = build_rows(first, increment(cell<Index>(object, 0x88)), step);
            previous = first;
            apply_distance_weights(weights, weight_flag, origin, n, inner, outer);
            for (Index j = 1; j < n; ++j) {
                const Word off = static_cast<Word>(j) * 4u;
                if (greater_x87(cell<float>(weights, off), cell<float>(weights, off - 4u)))
                    cell<Word>(weights, off - 4u) = cell<Word>(weights, off);
            }
        }
        append_object_material(material, pass, type, cell<void*>(entries, slot));
    }
    if (weighted) {
        volatile float affected = 0.0f;
        const auto end = increment(cell<Index>(object, 0x88));
        for (Index i = 0; i < end; ++i) {
            if (greater_x87(cell<float>(weights, static_cast<Word>(i) * 4u),
                            cell<float>(ogl_material_draw_view_100670f0)))
                affected = static_cast<float>(static_cast<long double>(affected) + 1.0L);
        }
        choose_ogl_object_subdivisions_100453c0(object, affected);
    }
}

// This cache uses the live global stage even when the pass argument differs.
void activate_object_shader(void* material, void* shader) {
    auto live_stage = stage();
    auto* const binding = cell<void*>(ogl_configuration_masks_1016d960, 8);
    if (binding == cell<void*>(shader, 8u + 4u * static_cast<Word>(live_stage))) return;
    for (Index i = 0; i <= live_stage; i = increment(i)) {
        auto* live_shader = cell<void*>(material, 0x5c);
        auto* shader_pass = cell<void*>(live_shader, 8u + 4u * static_cast<Word>(i));
        const Word flag = (static_cast<Word>(live_stage) & ~0xffu) | static_cast<Word>(i != live_stage);
        dispatch(shader_pass, 0xc, flag);
        live_stage = stage();
    }
    cell<void*>(ogl_configuration_masks_1016d960, 8) =
        cell<void*>(cell<void*>(material, 0x5c), 8u + 4u * static_cast<Word>(live_stage));
}

void select_texture_unit(Word unit) {
    if (cell<Index>(ogl_capabilities_10075d60, 0x19) <= 1) return;
    const auto select = cell<OglTextureUnit>(ogl_capabilities_10075d60, 0x2b);
    if (!select) return;
    const auto base = cell<Word>(ogl_capabilities_10075d60, 0x27);
    cell<Word>(ogl_capabilities_10075d60, 0xc) = unit;
    select(base + unit);
}

void bind_object_texture(void* textures, Word index) {
    const auto name = cell<Word>(cell<void*>(textures, 4u * index), 0x8c);
    glBindTexture(GL_TEXTURE_2D, cell<GLuint>(ogl_texture_names_1016d9d0, 4u * name));
}

void copy_float_x87(const volatile float& source, volatile float& destination) {
    __asm__ volatile("flds %1; fstps %0" : "=m"(destination) : "m"(source));
}

void copy_object_uv(void* strip, Word index, bool reverse) {
    const Word base = index * 0x20u + (reverse ? 0x28u : 0x18u);
    auto* uv = ogl_material_draw_view_10179e48;
    for (Word i = 0; i < 8; ++i) {
        const Word source = base + (i / 2u) * 4u + ((i & 1u) ? 0x120u : 0u);
        if (!reverse && (i == 4 || i == 5)) copy_float_x87(cell<float>(strip, source), cell<float>(uv, 4u * i));
        else cell<Word>(uv, 4u * i) = cell<Word>(strip, source);
    }
}

void begin_strip_multitexture() {
    begin_ogl_material_multitexture_1004a470(ogl_material_draw_view_1016fac0,
        ogl_material_draw_view_10179e48, ogl_material_draw_view_101726d0, ogl_material_draw_view_10172cd0);
}

void copy_position_word(void* vertex, Word source, Word destination) {
    copy_float_x87(cell<float>(vertex, source), cell<float>(ogl_material_draw_view_1016fac0, destination));
}

void copy_strip_position(void* vertex, Word source, Word destination) {
    for (Word i = 0; i < 0x10; i += 4) copy_position_word(vertex, source + i, destination + i);
}

void draw_object_quad(Index type) {
    if (type == 2)
        build_ogl_material_reflection_uv_10045e40(ogl_material_draw_view_1016fac0,
            ogl_material_draw_view_101738e0, ogl_material_draw_view_101726d0, 4);
    glBegin(GL_TRIANGLE_FAN);
    for (GLint i = 0; i < 4; ++i) glArrayElement(i);
    glEnd();
}

// 10049820. The second side borrows a first-side session but does not mark its own begin for cleanup.
void __attribute__((thiscall)) draw_ogl_object_quad_material_10049820(void* strip, Index pass_index) {
    Word first_unit = 0, second_unit = 1;
    if (cell<Word>(ogl_capabilities_10075d60, 0x7f) == 6u) {
        first_unit = cell<Word>(ogl_capabilities_10075d60, 0x3f);
        second_unit = cell<Word>(ogl_capabilities_10075d60, 0x43);
    }
    bool first_active = false;
    for (Word side = 0; side < 2; ++side) {
        const Word slot = 4u * side;
        auto* material = cell<void*>(strip, slot);
        if (!material) continue;
        auto* shader = cell<void*>(material, 0x5c);
        if (pass_index >= cell<Index>(shader, 0x1c)) continue;
        activate_object_shader(material, shader);
        material = cell<void*>(strip, slot);
        auto* pass = at(cell<void*>(material, 0x5c), 0x24u + 0x1cu * static_cast<Word>(pass_index));
        const auto type = cell<Index>(pass, 4);
        const bool multi = type == 2 && cell<void*>(material, 0x38u + 4u * cell<Word>(pass, 0x10));
        if (type > 0) {
            select_texture_unit(multi ? first_unit : 0u);
            const auto first_texture = cell<Word>(pass, 0xc);
            auto* textures = at(cell<void*>(strip, slot), 0x38);
            copy_object_uv(strip, first_texture, side != 0);
            bind_object_texture(textures, first_texture);
            if (multi) {
                if (!first_active) {
                    if (!side) first_active = true;
                    begin_strip_multitexture();
                }
                select_texture_unit(second_unit);
                bind_object_texture(textures, cell<Word>(pass, 0x10));
            }
        }

        if (side && !multi && first_active) {
            end_ogl_material_multitexture_1004a7a0(static_cast<Word>(pass_index));
            first_active = false;
        }
        auto* normals = ogl_material_draw_view_101738e0;
        if (!side) {
            auto* vertex = cell<void*>(strip, 8);
            copy_strip_position(vertex, 0xa4, 0);
            dispatch(vertex, 0x2c, static_cast<void*>(normals));
            vertex = cell<void*>(strip, 0xc);
            const auto y = cell<Word>(normals, 4);
            const auto z = cell<Word>(normals, 8);
            copy_position_word(vertex, 0xa4, 0x10);
            copy_position_word(vertex, 0xa8, 0x14);
            copy_position_word(vertex, 0xac, 0x18);
            const auto x = cell<Word>(normals, 0);
            cell<Word>(normals, 0x10) = y;
            cell<Word>(normals, 0xc) = x;
            auto* const next = cell<void*>(strip, 0x10);
            copy_position_word(vertex, 0xb0, 0x1c);
            copy_position_word(next, 0xa4, 0x20);
            copy_position_word(next, 0xa8, 0x24);
            copy_position_word(next, 0xac, 0x28);
            const auto next_x = cell<Word>(normals, 0);
            cell<Word>(normals, 0x14) = z;
            cell<Word>(normals, 0x18) = next_x;
            vertex = cell<void*>(strip, 0x14);
            copy_position_word(next, 0xb0, 0x2c);
            copy_position_word(vertex, 0xa4, 0x30);
            copy_position_word(vertex, 0xa8, 0x34);
            copy_position_word(vertex, 0xac, 0x38);
            const auto last_x = cell<Word>(normals, 0);
            cell<Word>(normals, 0x1c) = y;
            copy_position_word(vertex, 0xb0, 0x3c);
            cell<Word>(normals, 0x20) = z;
            cell<Word>(normals, 0x24) = last_x;
            cell<Word>(normals, 0x28) = y;
            cell<Word>(normals, 0x2c) = z;
        } else {
            for (Word i = 0; i < 4; ++i) {
                auto* vertex = cell<void*>(strip, 0x14u - 4u * i);
                copy_strip_position(vertex, 0xb4, 0x10u * i);
                dispatch(vertex, 0x30, at(normals, 12u * i));
            }
        }
        draw_object_quad(type);
    }
    if (first_active) end_ogl_material_multitexture_1004a7a0(static_cast<Word>(pass_index));
}

void submit_and_draw(void* object, Word offset, Word quad_count) {
    const auto pass = stage();
    const auto count = cell<Index>(object, offset);
    auto* entries = cell<void*>(object, offset + 4);
    submit_ogl_object_materials_10045530(object, pass, entries, count);
    for (Index i = 0; i < cell<Index>(object, quad_count); ++i) {
        auto* quads = cell<void*>(object, quad_count + 4);
        draw_ogl_object_quad_material_10049820(cell<void*>(quads, 4u * static_cast<Word>(i)), pass);
    }
}
} // namespace

// 10049F30. Only the first forward entry updates coefficient and detail state.
void __fastcall queue_ogl_object_pass8_10049f30(void* object) {
    const auto pass = stage();
    auto detail = cell<Index>(object, 0x80);
    if (detail < cell<Index>(object, 0x7c)) detail = select_detail(object);
    const auto generation = ogl_object_queue_generation_10072404;
    cell<Index>(object, 0x88) = detail;
    cell<Word>(object, 0x84) = generation;
    if (pass == 0) {
        auto count = cell<Index>(object, 0x14);
        if (count > 0) {
            auto* entries = cell<void*>(object, 0x18);
            for (Index i = 0; i < count; ++i)
                prepare_ogl_material_coefficients_10043200(cell<void*>(entries, 4u * static_cast<Word>(i)),
                    nullptr, reinterpret_cast<Word>(ogl_material_draw_view_1016fa80), static_cast<Word>(detail));
        }
    }
    const auto count = cell<Index>(object, 0x1c);
    auto* entries = cell<void*>(object, 0x20);
    submit_ogl_object_materials_10045530(object, pass, entries, count);
}

// 1004A0C0 and 1004A3B0 use separate lists but the same submit and draw helpers.
void __fastcall queue_ogl_object_pass16_1004a0c0(void* object) { submit_and_draw(object, 0x24, 0x34); }
void __fastcall queue_ogl_object_reverse_pass_1004a3b0(void* object) { submit_and_draw(object, 0x2c, 0x3c); }
} // namespace nr::graphics
