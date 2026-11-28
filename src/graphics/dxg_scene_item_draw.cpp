#include "dxg_renderer_dispatch.h"
#include "core/x87_trig.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

struct TextureConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern volatile Word dxg_appearance_pass_100aac9c;
extern void* volatile dxg_active_appearance_100b6bd8;
extern void* volatile dxg_scene_view_100c589c;
extern void* volatile dxg_device_buffers_100b6ac4[4];
extern volatile Byte dxg_vertex_projection_override_100b6bbc;
extern volatile Byte dxg_traversal_bump_enabled_100ab140;
extern volatile float dxg_traversal_distance_scale_100ab14c;
extern volatile float dxg_traversal_depth_scale_100ab150;
extern volatile Byte dxg_traversal_rotation_ready_100c322c;
extern float dxg_traversal_bump_rotation_100ba0f0[9];
extern Byte* volatile dxg_traversal_plain_head_100c321c;
extern Byte* volatile dxg_traversal_plain_tail_100c3220;
extern Byte* volatile dxg_traversal_texture_head_100c3224;
extern Byte dxg_traversal_material_vertices_100bc330[192 * 0x2c];
extern Word dxg_renderer_triplets_100c1330[64][3];

long double __cdecl dxg_crt_power_10085d10(long double, long double);
extern Word dxg_traversal_sample_parameters_100c2330[64];
std::int64_t __cdecl truncate_10085ce4(long double);
Byte* __fastcall dxg_resolve_view_cache_first_1004c680(Byte*, void*, Byte*);
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, Word, Word);
void __cdecl reset_dxg_texture_binding_1003bd60(int);
void __cdecl dxg_scene_rotation_matrix_100609c0(float*, float, float, float);
void __cdecl dxg_traversal_reflect_materials_1004e030(Byte*, Word);
Byte __cdecl dxg_begin_item_bump_effect_10028c80(Word);
void __cdecl dxg_end_item_bump_effect_10028f10();
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word, Word, Byte, Word);
Byte __cdecl lock_dxg_batch_indices_10052fd0(Word);
Byte __cdecl draw_dxg_batch_indexed_100530c0(Word, Word, Word);
void dxg_append_item_vertices(const void*, Word);
void dxg_append_item_strip_indices(Word);

namespace {

template<class T> T read(const Byte* p) {
    T value;
    std::memcpy(&value, p, sizeof value);
    return value;
}

template<class T> void write(Byte* p, T value) {
    std::memcpy(p, &value, sizeof value);
}

template<class R = void, class... Args>
R call(void* object, unsigned slot, Args... args) {
    using Method = R (__thiscall*)(void*, Args...);
    return reinterpret_cast<const Method*>(read<const Byte*>(static_cast<const Byte*>(object)))[slot / 4](object, args...);
}

const Byte* renderer() { return reinterpret_cast<const Byte*>(dxg_active_renderer_100b5aa0); }

Word bump_mode() {
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14) + 0x32;
    Word result = config[0];
    for (unsigned i = 1; i != sizeof(Word); ++i) result |= static_cast<Word>(config[i]) << (8 * i);
    return result;
}

constexpr float bump_weight_floor = 0.0001f;

} // namespace

Int dxg_traversal_item_subdivisions(const Byte* item) {
    const auto minimum = read<Int>(item + 0x80);
    if (read<Int>(item + 0x7c) <= minimum) return minimum;

    const auto distance = (static_cast<long double>(read<float>(item + 0x1cd)) - read<float>(item + 0x70)) *
                          dxg_traversal_distance_scale_100ab14c;
    const volatile float base = static_cast<float>(distance);
    long double falloff = 0;
    if (!(distance < 0)) {
        constexpr float max_view_angle = 0x1.5c81e2p+0f;
        const auto view_angle = call<float>(dxg_scene_view_100c589c, 0x44);
        const volatile float angle = view_angle > max_view_angle
            ? max_view_angle : call<float>(dxg_scene_view_100c589c, 0x44);
        falloff = dxg_crt_power_10085d10(base, static_cast<long double>(angle) * 0.35 + 0.1);
    }
    const volatile float stored = static_cast<float>((falloff + read<float>(item + 0x78)) * read<float>(item + 0x74));
    long double fraction = stored;
    if (fraction < 0) fraction = 0;
    else if (fraction > 1) fraction = 1;
    auto range = static_cast<long double>(read<Int>(item + 0x7c)) * dxg_traversal_depth_scale_100ab150;
    if (range < 1) range = 1;
    else if (range > 62) range = 62;
    const auto subdivisions = static_cast<Int>(truncate_10085ce4((1 - fraction) * range + fraction + 0.33f));
    const auto current_minimum = read<Int>(item + 0x80);
    return subdivisions < current_minimum ? current_minimum : subdivisions;
}

// 1004C780. Generate the sampled rows only on a cache miss.
void dxg_traversal_sample_cache_rows(Byte* item, Byte* cache, Word subdivisions, float reciprocal) {
    auto* positions = read<Byte*>(cache + 4);
    auto* weights = read<Byte*>(cache + 8);
    auto* counts = read<Byte*>(cache + 0xc);
    const Word rows = subdivisions + 1;
    for (Int i = 0; i < read<Int>(item + 0x14); ++i) {
        auto* section = read<Byte**>(item + 0x18)[i];
        if (rows == 2) {
            call(section, 8, positions, weights);
            write(counts, Word{2});
        } else {
            write(counts, call<Word>(section, 0, subdivisions, reciprocal, positions, weights));
        }
        positions += 12 * rows;
        weights += 4 * rows;
        counts += 4;
    }
}

// 1004C820 and 1004C8F0. Populate the two normal bands for each strip.
void dxg_traversal_sample_cache_normals(Byte* item, Byte* cache, Word subdivisions, float reciprocal) {
    for (unsigned offset : {0x1cu, 0x24u, 0x2cu}) {
        const auto count = read<Int>(item + offset);
        auto* list = read<Byte**>(item + offset + 4);
        for (Int i = 0; i < count; ++i) {
            auto* strip = list[i];
            auto* far = read<Byte*>(strip + 8);
            auto* near = read<Byte*>(strip + 4);
            const auto width = read<Word>(read<const Byte*>(cache + 0xc) + 4 * read<std::uint16_t>(far + 0x176));
            auto* normals = read<Byte*>(cache) + 24u * read<std::uint16_t>(strip + 0xc) * read<std::uint16_t>(cache + 0x14);
            auto* near_normals = normals + 12 * width;
            const Word mode = width == 2 ? 1 : subdivisions;
            call(far, 0x1c, normals, mode);
            call(near, 0x20, near_normals, mode);
            if (width != 2) {
                call(far, 0xc, subdivisions, reciprocal, normals);
                call(near, 0x10, subdivisions, reciprocal, near_normals);
            }
        }
    }
}

namespace {

float subdivision_reciprocal(Int subdivisions) {
    return subdivisions > 1 ? static_cast<float>(1.L / subdivisions) : 1.f;
}

Int sample_edge(Byte* section, Word count, float reciprocal) {
    return call<Int>(section, 4, count, Word{0}, reciprocal, dxg_renderer_triplets_100c1330,
                     dxg_traversal_sample_parameters_100c2330);
}

long double sample_component(Int point, unsigned axis) {
    return __builtin_bit_cast(float, dxg_renderer_triplets_100c1330[point][axis]);
}

// 1004CA00. Reserve extra samples for the weighted part of the strip.
void finish_item_weights(Byte* item, float weighted_count) {
    write(item + 0x18d, Int{0});
    auto* list = read<Byte**>(item + 0x18);
    if (!list || read<Int>(item + 0x14) <= 0) return;
    sample_edge(list[0], 2, subdivision_reciprocal(read<Int>(item + 0x84)));

    const auto rows = read<Word>(item + 0x84) + 1;
    const auto budget = static_cast<Int>(truncate_10085ce4(static_cast<long double>(static_cast<Int>(2 * (128u - rows))) /
                                                         (static_cast<long double>(weighted_count) * 3.f)));
    const auto capacity = static_cast<Int>(truncate_10085ce4(static_cast<long double>(64u - rows) / weighted_count));
    const Int extra = budget < capacity ? budget : capacity;
    write(item + 0x18d, extra);
    if (extra <= 0) return;

    const volatile float x = static_cast<float>(sample_component(0, 0) - sample_component(1, 0));
    const auto y = sample_component(0, 1) - sample_component(1, 1);
    const auto z = sample_component(0, 2) - sample_component(1, 2);
    const auto length = __builtin_sqrtl(static_cast<long double>(x) * x + z * z + y * y);
    const float max_spacing = read<float>(renderer() + 0x9db8);
    if (max_spacing > length / (extra + 1))
        write(item + 0x18d, static_cast<Int>(truncate_10085ce4(length / max_spacing)));
}

Int weight_edge(Byte* item, Byte* section, Word rows, float reciprocal, const float* eye,
                float near_squared, float far_squared) {
    const Int count = sample_edge(section, rows, reciprocal);
    for (Int i = 0; i < count; ++i) {
        const auto x = sample_component(i, 0) - eye[0];
        const auto y = sample_component(i, 1) - eye[1];
        const auto z = sample_component(i, 2) - eye[2];
        const volatile float squared = static_cast<float>(x * x + z * z + y * y);
        if (!(squared < far_squared)) continue;
        item[0x18c] = 1;
        auto* weight = item + 0x8c + 4 * i;
        if (squared < near_squared) {
            write(weight, 1.f);
        } else {
            const long double fraction = 1 - (static_cast<long double>(squared) - near_squared) /
                                             (static_cast<long double>(far_squared) - near_squared);
            if (fraction > bump_weight_floor && fraction > read<float>(weight)) write(weight, static_cast<float>(fraction));
        }
    }
    return count;
}

void enqueue_strip(Byte* strip, Byte* texture, bool textured) {
    if (!textured) {
        if (dxg_traversal_plain_head_100c321c) write(dxg_traversal_plain_tail_100c3220 + 0x1c, strip);
        else dxg_traversal_plain_head_100c321c = strip;
        dxg_traversal_plain_tail_100c3220 = strip;
    } else {
        if (read<Byte*>(texture + 0x38)) write(read<Byte*>(texture + 0x3c) + 0x1c, strip);
        else {
            write(texture + 0x38, strip);
            write(texture + 0x40, dxg_traversal_texture_head_100c3224);
            dxg_traversal_texture_head_100c3224 = texture;
        }
        write(texture + 0x3c, strip);
    }
}

// 1004CB70. Resolve the sampled view cache, then queue strips by material.
void queue_item_strips(Byte* item, Word pass_index, Byte** list, Int count) {
    if (!count) return;
    const auto reciprocal = subdivision_reciprocal(read<Int>(item + 0x84));
    Byte rebuilt;
    auto* cache = dxg_resolve_view_cache_first_1004c680(item, nullptr, &rebuilt);
    if (rebuilt) {
        dxg_traversal_sample_cache_rows(item, cache, read<Word>(item + 0x84), reciprocal);
        dxg_traversal_sample_cache_normals(item, cache, read<Word>(item + 0x84), reciprocal);
    }

    const float* eye = nullptr;
    float near_squared = 0, far_squared = 0;
    bool weight_strips = false;
    if (pass_index == 1 && dxg_traversal_bump_enabled_100ab140 && renderer()[0x2a] && bump_mode() && renderer()[0x29]) {
        std::memset(item + 0x8c, 0, 0x100);
        item[0x18c] = 0;
        auto distance = static_cast<long double>(read<float>(item + 0x1cd)) - read<float>(item + 0x70);
        if (distance < 0) distance = 0;
        const float far = read<float>(renderer() + 0x9dc0);
        if (distance < far) {
            const float near = read<float>(renderer() + 0x9dbc);
            near_squared = static_cast<float>(static_cast<long double>(near) * near);
            far_squared = static_cast<float>(static_cast<long double>(far) * far);
            weight_strips = true;
            eye = call<const float*>(dxg_scene_view_100c589c, 0x20);
        }
    }

    bool weighted = false;
    Byte* previous_edge = nullptr;
    for (Int i = 0; i < count; ++i) {
        auto* strip = list[i];
        auto* material = read<const Byte*>(strip);
        auto* passes = read<const Byte*>(material + 0x5c);
        if (static_cast<Int>(pass_index) >= read<Int>(passes + 0x1c)) continue;
        const auto subdivisions = read<Word>(item + 0x84);
        write(strip + 0x10, subdivisions);
        write(strip + 0x14, cache);
        write(strip + 0x18, reciprocal);
        write(strip + 0x1c, static_cast<Byte*>(nullptr));
        write(strip + 0x24, item + 0x8c);
        write(strip + 0x28, item + 0x18c);
        write(strip + 0x2c, item + 0x18d);
        const auto* pass = passes + 0x24 + 0x1c * pass_index;
        const auto stage_count = read<Word>(pass + 4);
        if (weight_strips && read<Word>(pass) == 4) {
            weighted = true;
            auto* far_edge = read<Byte*>(strip + 8);
            auto* near_edge = read<Byte*>(strip + 4);
            if (far_edge != previous_edge)
                weight_edge(item, far_edge, subdivisions + 1, reciprocal, eye, near_squared, far_squared);
            const auto samples = weight_edge(item, near_edge, read<Word>(item + 0x84) + 1, reciprocal,
                                             eye, near_squared, far_squared);
            previous_edge = near_edge;
            for (Int j = 0; j + 1 < samples; ++j) {
                auto* weight = item + 0x8c + 4 * j;
                const float next = read<float>(weight + 4);
                if (next > read<float>(weight)) write(weight, next);
            }
        }
        const auto first_stage = read<Word>(pass + 0xc);
        Byte* texture = nullptr;
        const bool textured = stage_count == 1 ||
                              (stage_count == 2 && (first_stage == 0 || read<Word>(pass + 0x10) == 0));
        if (textured) {
            const auto stage = stage_count == 2 && first_stage != 0 ? 0u : first_stage;
            texture = read<Byte*>(material + 0x38 + 4 * stage);
        }
        enqueue_strip(list[i], texture, textured);
    }
    if (!weighted) return;
    float weighted_count = 0;
    const auto rows = static_cast<Int>(read<Word>(item + 0x84) + 1);
    for (Int i = 0; i < rows; ++i)
        if (read<float>(item + 0x8c + 4 * i) > bump_weight_floor) weighted_count += 1.f;
    finish_item_weights(item, weighted_count);
}

constexpr Word vertex_stride = 0x2c;
Byte* quad_vertex(unsigned corner) { return dxg_traversal_material_vertices_100bc330 + vertex_stride * corner; }

void copy_position(Byte* output, const Byte* input) {
    for (unsigned axis = 0; axis != 12; axis += sizeof(float))
        nr2003::core::binding_store_float(output + axis, read<float>(input + axis));
}

bool submit_quad(Byte fixed_function) {
    if (!lock_dxg_batch_vertices_10052e90(vertex_stride, 0x252, fixed_function, 0x800) ||
        !lock_dxg_batch_indices_10052fd0(0x1800)) return false;
    dxg_append_item_vertices(dxg_traversal_material_vertices_100bc330, 4);
    dxg_append_item_strip_indices(4);
    draw_dxg_batch_indexed_100530c0(6, 0, ~Word{0});
    return true;
}

// 10050D60. The front uses a shared normal. The reverse side samples each corner's normal.
void draw_item_quad(Byte* quad, Int pass_index) {
    const bool shader_capable = !dxg_vertex_projection_override_100b6bbc && !read<Word>(renderer() + 0x25) &&
                                dxg_device_buffers_100b6ac4[1];
    // Only the front side's Begin result controls the shared End call.
    bool first_effect_started = false;
    for (unsigned side = 0; side != 2; ++side) {
        auto* material = read<Byte*>(quad + 4 * side);
        if (!material) continue;
        const auto* passes = read<const Byte*>(material + 0x5c);
        if (pass_index >= read<Int>(passes + 0x1c)) continue;
        auto* pass = passes + 0x24 + 0x1c * pass_index;
        const auto count = read<Int>(pass + 4);
        auto* base = read<Byte*>(material + 0x38);
        auto* bump = read<Byte*>(material + 0x50);
        const bool bumped = count > 1 && read<Word>(pass) == 4 && base && bump;
        auto* appearance = read<void*>(passes + 8 + 4 * dxg_appearance_pass_100aac9c);
        if (dxg_active_appearance_100b6bd8 != appearance) {
            call(appearance, 0xc);
            dxg_active_appearance_100b6bd8 = appearance;
        }
        if (count == 1) {
            const auto stage = read<Word>(pass + 0xc);
            const auto* uv = quad + 0x18 + 0x20 * stage + 0x10 * side;
            for (unsigned i = 0; i != 4; ++i) {
                write(quad_vertex(i) + 0x1c, read<Word>(uv + 4 * i));
                write(quad_vertex(i) + 0x20, read<Word>(uv + 0x120 + 4 * i));
            }
            dxg_scene_apply_record_1003bd90(read<Byte*>(read<const Byte*>(quad + 4 * side) + 0x38 + 4 * stage), nullptr, 0, 0);
        } else if (bumped) {
            dxg_scene_apply_record_1003bd90(base, nullptr, 0, 0);
            dxg_scene_apply_record_1003bd90(bump, nullptr, 1, 1);
            const bool started = shader_capable && dxg_begin_item_bump_effect_10028c80(bump_mode() == 1);
            if (!side) first_effect_started = started;
            if (!started) {
                dxg_scene_rotation_matrix_100609c0(dxg_traversal_bump_rotation_100ba0f0, read<float>(renderer() + 0x11), 0, 0);
                if (side) dxg_traversal_rotation_ready_100c322c = 1;
            }
        } else {
            reset_dxg_texture_binding_1003bd60(0);
        }

        for (unsigned i = 0; i != 4; ++i) {
            auto* section = read<Byte*>(quad + 8 + 4 * (side ? 3 - i : i));
            auto* vertex = quad_vertex(i);
            if (!side) {
                write(vertex + 0x18, ~Word{0});
                copy_position(vertex, section + 0x178);
                if (i == 0) call(section, 0x2c, vertex + 0xc);
                else std::memcpy(vertex + 0xc, quad_vertex(0) + 0xc, 12);
            } else {
                copy_position(vertex, section + 0x1a8);
                call(section, 0x30, vertex + 0xc);
            }
        }
        if (bumped && !shader_capable) dxg_traversal_reflect_materials_1004e030(quad_vertex(0), 4);
        if (!submit_quad(!(bumped && shader_capable))) break;
    }
    if (first_effect_started) dxg_end_item_bump_effect_10028f10();
}

void draw_item_group(Byte* item, unsigned strip_offset, unsigned quad_offset) {
    const auto pass = dxg_appearance_pass_100aac9c;
    queue_item_strips(item, pass, read<Byte**>(item + strip_offset + 4), read<Int>(item + strip_offset));
    for (Int i = 0; i < read<Int>(item + quad_offset); ++i)
        draw_item_quad(read<Byte**>(item + quad_offset + 4)[i], static_cast<Int>(pass));
}

} // namespace

// rend_dxg.dll 10051460, 100515D0, 100518F0.
void __fastcall dxg_traversal_draw_item_10051460(Byte* item) {
    const auto pass = dxg_appearance_pass_100aac9c;
    write(item + 0x84, dxg_traversal_item_subdivisions(item));
    queue_item_strips(item, pass, read<Byte**>(item + 0x20), read<Int>(item + 0x1c));
}

void __fastcall dxg_traversal_draw_item_100515d0(Byte* item) {
    draw_item_group(item, 0x24, 0x34);
}

void __fastcall dxg_traversal_draw_item_100518f0(Byte* item) {
    draw_item_group(item, 0x2c, 0x3c);
}

} // namespace nr::graphics
