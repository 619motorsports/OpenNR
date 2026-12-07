#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "core/x87_trig.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

extern volatile Word dxg_appearance_pass_100aac9c;
extern void* volatile dxg_active_appearance_100b6bd8;
extern void* volatile dxg_scene_render_state_100aaf3c;
extern volatile Byte dxg_traversal_rotation_ready_100c322c;
extern volatile Word dxg_traversal_bump_cache_100c3230;
extern Byte* volatile dxg_traversal_bump_texture_100c3234;
extern volatile Word dxg_traversal_bump_batch_100c323c;
extern volatile Word dxg_traversal_bump_count_100c3240;
extern volatile Word dxg_traversal_bump_count_100c3244;
extern volatile Word dxg_traversal_bump_cache_100c3248;
extern volatile Word dxg_traversal_bump_cache_100c324c;
extern Byte* volatile dxg_traversal_bump_material_100c3250;
extern volatile Byte dxg_traversal_bump_effect_active_100c3254;
extern Byte dxg_traversal_material_vertices_100bc330[192 * 0x2c];
extern std::uint16_t dxg_traversal_material_indices_100c2b98[448];
extern Word dxg_traversal_material_weights_100c2f18[192];
extern Word dxg_traversal_material_lane_100ab148;
extern const Byte* dxg_traversal_front_polygons_100c2998[128];
extern const Byte* dxg_traversal_front_passes_100b9ce8[128];
extern const Byte* dxg_traversal_back_polygons_100ba118[128];
extern const Byte* dxg_traversal_back_passes_100b9ee8[128];
extern Word dxg_renderer_triplets_100c1030[64][3];
extern Word dxg_renderer_triplets_100c1330[64][3];
extern Word dxg_renderer_triplets_100c1930[64][3];
extern Word dxg_renderer_triplets_100c1c30[64][3];
extern Byte* dxg_device_cache_head_100c4e88;
extern Byte* dxg_batch_index_data_100c4e8c;
extern Word dxg_batch_index_count_100c56a8;

void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, Word, Word);
void __cdecl cache_dxg_texture_address_1003bec0(Word, Word, Word);
void __cdecl dxg_traversal_finish_materials_100509b0(Word, Word, Byte);
void __cdecl dxg_traversal_reflect_materials_1004e030(Byte*, Word);
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word, Word, Byte, Word);
Byte __cdecl lock_dxg_batch_indices_10052fd0(Word);
Byte __cdecl draw_dxg_batch_indexed_100530c0(Word, Word, Word);
void dxg_append_item_vertices(const void*, Word);
void dxg_append_item_strip_indices(Word);

// The item weight sampler also uses this bank before it queues the strips.
Word dxg_traversal_sample_parameters_100c2330[64];

namespace {

using nr2003::core::binding_store_float;

constexpr Int vertex_stride = 0x2c;
constexpr Word triangle_list = 4, triangle_strip = 5;
constexpr Word all_indices = ~Word{0};

template<class T> T read(const Byte* p) {
    T value;
    std::memcpy(&value, p, sizeof value);
    return value;
}

template<class T> void write(Byte* p, T value) {
    std::memcpy(p, &value, sizeof value);
}

template<class Result = void, class... Args>
Result call(void* object, unsigned slot, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    const auto* table = read<const Byte*>(static_cast<const Byte*>(object));
    return read<Method>(table + slot)(object, args...);
}

long double load_float(const Byte* input) { return read<float>(input); }

float round_float(long double value) {
    float result;
    binding_store_float(&result, value);
    return result;
}

struct BumpUv {
    float u_offset, u_scale, v_offset, v_scale;
};

BumpUv load_uv(const Byte* coefficients) {
    return {round_float(load_float(coefficients)), round_float(load_float(coefficients + 4)),
            round_float(load_float(coefficients + 8)), round_float(load_float(coefficients + 0xc))};
}

void write_uv(Byte* vertex, const BumpUv& uv, float parameter) {
    binding_store_float(vertex + 0x1c, static_cast<long double>(uv.u_scale) * parameter + uv.u_offset);
    binding_store_float(vertex + 0x20, static_cast<long double>(uv.v_scale) * parameter + uv.v_offset);
}

const Byte* pass_table() {
    return read<const Byte*>(dxg_traversal_bump_material_100c3250 + 0x5c);
}

void* current_appearance(const Byte* table) {
    return read<void*>(table + 8 + 4 * dxg_appearance_pass_100aac9c);
}

void flush_pending_bump_list() {
    if (!dxg_traversal_bump_batch_100c323c) return;
    draw_dxg_batch_indexed_100530c0(triangle_list, 0, all_indices);
    dxg_traversal_bump_batch_100c323c = 0;
}

void apply_bump_material(void* appearance) {
    auto* texture = dxg_traversal_bump_texture_100c3234;
    if (dxg_active_appearance_100b6bd8 == appearance &&
        dxg_traversal_bump_cache_100c3230 == reinterpret_cast<Word>(texture)) return;

    dxg_traversal_bump_cache_100c3230 = reinterpret_cast<Word>(texture);
    flush_pending_bump_list();
    const Word back = dxg_traversal_bump_count_100c3244;
    const Word front = dxg_traversal_bump_count_100c3240;
    if (front + back) {
        dxg_traversal_finish_materials_100509b0(front, back, 1);
        dxg_traversal_bump_count_100c3240 = 0;
        dxg_traversal_bump_count_100c3244 = 0;
        dxg_traversal_bump_cache_100c324c = 0;
    }
    texture = dxg_traversal_bump_texture_100c3234;
    if (texture) {
        dxg_scene_apply_record_1003bd90(texture, nullptr, 1, 1);
        call<Int>(dxg_scene_render_state_100aaf3c, 0xc, Word{1}, Word{0xd}, Word{1});
        call<Int>(dxg_scene_render_state_100aaf3c, 0xc, Word{1}, Word{0xe}, Word{1});
        cache_dxg_texture_address_1003bec0(1, 1, 1);
    }
    appearance = current_appearance(pass_table());
    if (dxg_active_appearance_100b6bd8 != appearance) {
        call(appearance, 0xc);
        dxg_active_appearance_100b6bd8 = appearance;
    }
}

void defer_attached_polygons(const Byte* entry, const Byte* pass) {
    if (const auto* polygon = read<const Byte*>(entry + 0x30)) {
        const Word i = dxg_traversal_bump_count_100c3240;
        dxg_traversal_front_polygons_100c2998[i] = polygon;
        dxg_traversal_front_passes_100b9ce8[i] = pass;
        dxg_traversal_bump_count_100c3240 = i + 1;
    }
    if (const auto* polygon = read<const Byte*>(entry + 0x34)) {
        const Word i = dxg_traversal_bump_count_100c3244;
        dxg_traversal_back_polygons_100ba118[i] = polygon;
        dxg_traversal_back_passes_100b9ee8[i] = pass;
        dxg_traversal_bump_count_100c3244 = i + 1;
    }
}

bool lock_bump_batch() {
    return lock_dxg_batch_vertices_10052e90(vertex_stride, 0x252, !dxg_traversal_bump_effect_active_100c3254, 0x800) &&
           lock_dxg_batch_indices_10052fd0(0x1800);
}

void append_bump_indices(const std::uint16_t* source, Word count) {
    auto& used = dxg_batch_index_count_100c56a8;
    std::memcpy(dxg_batch_index_data_100c4e8c + 2 * used, source, count * sizeof(*source));
    auto* row = dxg_device_cache_head_100c4e88;
    write(row + 4, read<Word>(row + 4) + count);
    used += count;
}

Byte* plain_vertex(Int lane) { return dxg_traversal_material_vertices_100bc330 + lane * vertex_stride; }

void write_plain_position(Int lane, const Byte* position, Word parameter, Word color) {
    auto* vertex = plain_vertex(lane);
    std::memcpy(vertex, position, 0xc);
    write(vertex + 0x18, color);
    dxg_traversal_material_weights_100c2f18[lane] = parameter;
}

void write_plain_uv(Int lane, Int count, const Byte* coefficients) {
    if (count == 2) {
        const long double u_offset = load_float(coefficients);
        const long double u_scale = load_float(coefficients + 4);
        const float v_offset = round_float(load_float(coefficients + 8));
        const float v_scale = round_float(load_float(coefficients + 0xc));
        for (unsigned i = 0; i != 2; ++i, lane += 2) {
            const auto parameter = __builtin_bit_cast(float, dxg_traversal_material_weights_100c2f18[lane]);
            binding_store_float(plain_vertex(lane) + 0x1c, u_scale * parameter + u_offset);
            binding_store_float(plain_vertex(lane) + 0x20, static_cast<long double>(v_scale) * parameter + v_offset);
        }
    } else {
        const auto uv = load_uv(coefficients);
        for (Int i = 0; i < count; ++i, lane += 2)
            write_uv(plain_vertex(lane), uv, __builtin_bit_cast(float, dxg_traversal_material_weights_100c2f18[lane]));
    }
}

void append_plain_triangles(Word first, Int count) {
    Word written = 0;
    auto* indices = dxg_traversal_material_indices_100c2b98;
    for (Int i = 0; i < count - 2; i += 2, first += 2) {
        indices[written++] = static_cast<std::uint16_t>(first);
        indices[written++] = static_cast<std::uint16_t>(first + 1);
        indices[written++] = static_cast<std::uint16_t>(first + 2);
        indices[written++] = static_cast<std::uint16_t>(first + 1);
        indices[written++] = static_cast<std::uint16_t>(first + 3);
        indices[written++] = static_cast<std::uint16_t>(first + 2);
    }
    append_bump_indices(indices, written);
}

using Triplet = Word[3];
using Vector = float[3];

// Scratch rooted at 100BE430. The helper receives this whole packet in ECX.
// Each output vertex leaves the last two words for the reflection pass.
struct WeightedPacket {
    Byte vertices[0x3200];
    Vector diagonal_positions[192];
    Vector diagonal_normals[64];
    Byte padding[0x200];
    float diagonal_parameters[64];
    std::uint16_t indices[512];
    Word index_count;
    Triplet* near_positions;
    Triplet* far_positions;
    Triplet* near_normals;
    Triplet* far_normals;
    Word* near_parameters;
    Word* far_parameters;
    Word subdivisions;
    Word vertex_count;
    const Byte* far_edge;
    const Byte* near_edge;
    Int row;
    BumpUv near_uv;
    BumpUv far_uv;
    const Byte* weights;
    Int rows;
    Int extras;
    Int weighted_spans;
    Byte resample_far;
};
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, diagonal_positions) == 0x3200), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, diagonal_normals) == 0x3b00), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, diagonal_parameters) == 0x4000), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, indices) == 0x4100), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, index_count) == 0x4500), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, near_positions) == 0x4504), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, subdivisions) == 0x451c), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, vertex_count) == 0x4520), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, row) == 0x452c), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, near_uv) == 0x4530), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, far_uv) == 0x4540), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, weights) == 0x4550), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, extras) == 0x4558), "");
NR_ASSERT_LAYOUT_32((offsetof(WeightedPacket, resample_far) == 0x4560), "");

WeightedPacket weighted_packet_100be430;
Word sample_parameters_100c2230[64];

void set_sample_banks(WeightedPacket& packet, bool swap) {
    packet.far_positions = swap ? dxg_renderer_triplets_100c1030 : dxg_renderer_triplets_100c1330;
    packet.near_positions = swap ? dxg_renderer_triplets_100c1330 : dxg_renderer_triplets_100c1030;
    packet.far_normals = swap ? dxg_renderer_triplets_100c1930 : dxg_renderer_triplets_100c1c30;
    packet.near_normals = swap ? dxg_renderer_triplets_100c1c30 : dxg_renderer_triplets_100c1930;
    packet.far_parameters = swap ? sample_parameters_100c2230 : dxg_traversal_sample_parameters_100c2330;
    packet.near_parameters = swap ? dxg_traversal_sample_parameters_100c2330 : sample_parameters_100c2230;
}

void sample_weighted_edges(WeightedPacket& packet, Byte* far, Byte* near, const Byte* entry, bool reuse) {
    const Word subdivisions = read<Word>(entry + 0x10);
    packet.subdivisions = subdivisions < 0x40 ? subdivisions : 0x40;
    const float reciprocal = round_float(1.L / packet.subdivisions);
    set_sample_banks(packet, reuse && packet.far_normals == dxg_renderer_triplets_100c1c30);
    if (!reuse) {
        packet.rows = call<Int>(far, 0, packet.subdivisions, reciprocal, packet.far_positions, packet.far_parameters);
        packet.resample_far = 1;
    } else {
        packet.resample_far = 0;
    }
    call(far, 0x14, packet.rows, packet.far_parameters[0], reciprocal, packet.far_normals);
    packet.rows = call<Int>(near, 0, packet.subdivisions, reciprocal, packet.near_positions, packet.near_parameters);
    call(near, 0x18, packet.rows, packet.near_parameters[0], reciprocal, packet.near_normals);
    packet.near_edge = near;
    packet.far_edge = far;
    packet.weighted_spans = 0;
    packet.index_count = 0;
    packet.weights = read<const Byte*>(entry + 0x24);
}

void write_weighted_vertex(WeightedPacket& packet, Word index, const void* position,
                           const void* normal, const BumpUv& uv, float parameter, bool normal_x87) {
    auto* vertex = packet.vertices + index * vertex_stride;
    auto* position_bytes = static_cast<const Byte*>(position);
    auto* normal_bytes = static_cast<const Byte*>(normal);
    for (unsigned offset = 0; offset < 0xc; offset += 4)
        binding_store_float(vertex + offset, load_float(position_bytes + offset));
    if (normal_x87) {
        for (unsigned offset = 0; offset < 0xc; offset += 4)
            binding_store_float(vertex + 0xc + offset, load_float(normal_bytes + offset));
    } else {
        std::memcpy(vertex + 0xc, normal_bytes, 0xc);
    }
    write(vertex + 0x18, Word{0});
    write_uv(vertex, uv, parameter);
}

void copy_vector(Vector& output, const Triplet& input) {
    for (unsigned axis = 0; axis != 3; ++axis) output[axis] = round_float(__builtin_bit_cast(float, input[axis]));
}

// [100610E0, 1006112F). Leave short or unordered vectors unchanged.
void normalize(void* output) {
    auto* value = static_cast<Byte*>(output);
    const long double z = load_float(value + 8);
    const long double y = load_float(value + 4);
    const long double x = load_float(value);
    const auto length = __builtin_sqrtl((x * x + y * y) + z * z);
    constexpr double threshold = 1e-7;
    if (!(length > threshold)) return;
    const long double inverse = 1.L / length;
    for (unsigned offset = 0; offset != 0xc; offset += 4)
        binding_store_float(value + offset, load_float(value + offset) * inverse);
}

void subtract_vector(Vector& delta, const Vector& next, const Vector& first) {
    for (unsigned axis = 0; axis != 3; ++axis)
        delta[axis] = round_float(static_cast<long double>(next[axis]) - first[axis]);
}

void position_at(void* output, const Vector& first, const Vector& delta, float fraction, unsigned wide_axis) {
    auto* value = static_cast<Byte*>(output);
    for (unsigned axis = 0; axis != 3; ++axis) {
        const long double product = static_cast<long double>(delta[axis]) * fraction;
        const long double term = axis == wide_axis ? product : round_float(product);
        binding_store_float(value + 4 * axis, term + first[axis]);
    }
}

void normal_at(void* output, const Vector& first, const Vector& next, float fraction, long double complement) {
    auto* value = static_cast<Byte*>(output);
    for (unsigned axis = 0; axis != 3; ++axis) {
        const auto first_term = round_float(static_cast<long double>(first[axis]) * complement);
        const auto next_term = static_cast<long double>(next[axis]) * fraction;
        const long double sum = axis == 0 ? next_term + first_term :
                                static_cast<long double>(first_term) + round_float(next_term);
        binding_store_float(value + 4 * axis, sum);
    }
    normalize(output);
}

struct EdgeSpan {
    Vector position[2];
    Vector normal[2];
    float parameter[2];
};

void load_span(EdgeSpan& span, const Triplet* positions, const Triplet* normals, const Word* parameters) {
    for (unsigned i = 0; i != 2; ++i) {
        copy_vector(span.position[i], positions[i]);
        copy_vector(span.normal[i], normals[i]);
        span.parameter[i] = round_float(__builtin_bit_cast(float, parameters[i]));
    }
}

void interpolate_weighted_samples(WeightedPacket& packet, float weight, const EdgeSpan& near, const EdgeSpan& far) {
    Vector diagonal_delta, diagonal_normal_delta;
    subtract_vector(diagonal_delta, far.position[1], near.position[0]);
    subtract_vector(diagonal_normal_delta, far.normal[1], near.normal[0]);

    const Int split = packet.extras / 2;
    const Int start = packet.rows + packet.weighted_spans * packet.extras;
    for (unsigned half = 0; half != 2; ++half) {
        const Int first = half ? split : 0;
        const Int last = half ? packet.extras : split;
        if (first == last) continue;
        const auto from = half;
        const auto to = 1 - half;
        Vector near_delta, far_delta;
        subtract_vector(near_delta, near.position[to], near.position[from]);
        if (packet.resample_far) subtract_vector(far_delta, far.position[to], far.position[from]);
        const float near_parameter_delta = round_float(static_cast<long double>(near.parameter[to]) - near.parameter[from]);
        const float far_parameter_delta = packet.resample_far
            ? round_float(static_cast<long double>(far.parameter[to]) - far.parameter[from]) : 0.f;
        for (Int i = first; i < last; ++i) {
            const Int numerator = half ? packet.extras - i : i + 1;
            const float progress = round_float(static_cast<long double>(numerator) * weight / (packet.extras + 1));
            const long double complement = 1.L - progress;
            // The near normal uses the live x87 complement. The far normal
            // and the diagonal reload its binary32 store.
            const float stored_complement = round_float(complement);
            const Int sample = start + i;
            position_at(packet.near_positions[sample], near.position[from], near_delta, progress, 0);
            normal_at(packet.near_normals[sample], near.normal[from], near.normal[to], progress, complement);
            packet.near_parameters[sample] = __builtin_bit_cast(Word, round_float(static_cast<long double>(near_parameter_delta) * progress + near.parameter[from]));
            if (packet.resample_far)
                position_at(packet.far_positions[sample], far.position[from], far_delta, progress, 0);
            normal_at(packet.far_normals[sample], far.normal[from], far.normal[to], progress, stored_complement);
            if (packet.resample_far)
                packet.far_parameters[sample] = __builtin_bit_cast(Word, round_float(static_cast<long double>(far_parameter_delta) * progress + far.parameter[from]));

            const float diagonal_progress = half ? stored_complement : progress;
            position_at(packet.diagonal_positions[i], near.position[0], diagonal_delta, diagonal_progress, half ? 2 : 0);
            position_at(packet.diagonal_normals[i], near.normal[0], diagonal_normal_delta, diagonal_progress, half ? 2 : 0);
            normalize(packet.diagonal_normals[i]);
            packet.diagonal_parameters[i] = half ? progress : stored_complement;
        }
    }
}

void emit_weighted_samples(WeightedPacket& packet) {
    const Word next_pair = packet.vertex_count;
    const Int start = packet.rows + packet.weighted_spans * packet.extras;
    auto* indices = packet.indices + packet.index_count;
    const Int second_strip = 2 * packet.extras + 5;
    for (Int i = 0; i < packet.extras; ++i) {
        const Int sample = start + i;
        const Word n = packet.vertex_count;
        write_weighted_vertex(packet, n, packet.near_positions[sample], packet.near_normals[sample],
                              packet.near_uv, __builtin_bit_cast(float, packet.near_parameters[sample]), false);
        write_weighted_vertex(packet, n + 1, packet.far_positions[sample], packet.far_normals[sample],
                              packet.far_uv, __builtin_bit_cast(float, packet.far_parameters[sample]), false);
        const auto* near = packet.vertices + n * vertex_stride;
        const auto* far = near + vertex_stride;
        auto* diagonal = packet.vertices + (n + 2) * vertex_stride;
        for (unsigned axis = 0; axis != 3; ++axis)
            binding_store_float(diagonal + axis * 4, packet.diagonal_positions[i][axis]);
        std::memcpy(diagonal + 0xc, packet.diagonal_normals[i], 0xc);
        for (unsigned offset = 0x1c; offset <= 0x20; offset += 4) {
            const float begin = read<float>(near + offset);
            const float end = read<float>(far + offset);
            binding_store_float(diagonal + offset, (static_cast<long double>(end) - begin) * packet.diagonal_parameters[i] + begin);
        }
        write(diagonal + 0x18, Word{0});
        indices[2 * i] = static_cast<std::uint16_t>(n);
        indices[2 * i + 1] = static_cast<std::uint16_t>(n + 1);
        indices[second_strip + 2 * i] = static_cast<std::uint16_t>(n + 1);
        indices[second_strip + 2 * i + 1] = static_cast<std::uint16_t>(n + 2);
        packet.vertex_count += 3;
    }
    const auto next = static_cast<std::uint16_t>(packet.vertex_count);
    const auto previous_near = static_cast<std::uint16_t>(next_pair - 2);
    const auto previous_far = static_cast<std::uint16_t>(next_pair - 1);
    // Degenerate indices join the two runs without creating more triangles.
    auto* bridge = indices + 2 * packet.extras;
    bridge[0] = next;
    bridge[1] = bridge[2] = previous_near;
    bridge[3] = bridge[4] = previous_far;
    indices[second_strip + 2 * packet.extras] = static_cast<std::uint16_t>(next + 1);
    packet.index_count += 4 * packet.extras + 6;
    ++packet.weighted_spans;
}

void emit_weighted_rows(WeightedPacket& packet);

} // namespace

// rend_dxg.dll [1004EB30, 10050177). Insert the weighted part of the current span.
void __fastcall dxg_traversal_expand_weighted_span_1004eb30(Byte* scratch) {
    auto& packet = *reinterpret_cast<WeightedPacket*>(scratch);
    const auto* weight_address = packet.weights + 4 * packet.row;
    constexpr float threshold = 0.0001f;
    if (!(load_float(weight_address) > threshold) || packet.row >= packet.rows - 1 || packet.extras <= 0) return;

    EdgeSpan near, far;
    load_span(near, packet.near_positions + packet.row, packet.near_normals + packet.row, packet.near_parameters + packet.row);
    load_span(far, packet.far_positions + packet.row, packet.far_normals + packet.row, packet.far_parameters + packet.row);
    interpolate_weighted_samples(packet, read<float>(weight_address), near, far);
    emit_weighted_samples(packet);
}

namespace {

void emit_weighted_rows(WeightedPacket& packet) {
    packet.vertex_count = 0;
    for (Int row = 0; row < packet.rows; ++row) {
        const Word n = packet.vertex_count;
        write_weighted_vertex(packet, n, packet.near_positions[row], packet.near_normals[row],
                              packet.near_uv, __builtin_bit_cast(float, packet.near_parameters[row]), true);
        write_weighted_vertex(packet, n + 1, packet.far_positions[row], packet.far_normals[row],
                              packet.far_uv, __builtin_bit_cast(float, packet.far_parameters[row]), true);
        packet.indices[packet.index_count] = static_cast<std::uint16_t>(n);
        packet.indices[packet.index_count + 1] = static_cast<std::uint16_t>(n + 1);
        packet.vertex_count += 2;
        packet.index_count += 2;
        packet.row = row;
        dxg_traversal_expand_weighted_span_1004eb30(reinterpret_cast<Byte*>(&packet));
    }
}

} // namespace

// rend_dxg.dll [10051E40, 1005275D). Take positions and normals from the view cache.
void __cdecl dxg_traversal_draw_bump_vertices_10051e40(Byte* entry, Word pass_index) {
    const auto* near = read<const Byte*>(entry + 4);
    const auto* far = read<const Byte*>(entry + 8);
    const auto* cache = read<const Byte*>(entry + 0x14);
    const Word stride = read<std::uint16_t>(cache + 0x14);
    const Word far_section = read<std::uint16_t>(far + 0x176);
    const Word far_row = stride * far_section;
    const Word near_row = stride * read<std::uint16_t>(near + 0x176);
    const auto* positions = read<const Byte*>(cache + 4);
    const auto* parameters = read<const Byte*>(cache + 8);
    const Int rows = read<Int>(read<const Byte*>(cache + 0xc) + 4 * far_section);
    const auto* normals = read<const Byte*>(cache) + 24 * stride * read<std::uint16_t>(entry + 0xc);
    const auto* table = pass_table();
    const auto* pass = table + 0x24 + 0x1c * pass_index;
    apply_bump_material(current_appearance(table));

    if (dxg_traversal_bump_cache_100c324c != reinterpret_cast<Word>(far)) {
        dxg_traversal_material_lane_100ab148 = 0x20;
        for (Int i = 0; i < rows; ++i)
            write_plain_position(0x20 + 2 * i, positions + 12 * (far_row + i),
                                 read<Word>(parameters + 4 * (far_row + i)), dxg_traversal_bump_cache_100c3248);
    }
    const Int far_lane = static_cast<Int>(dxg_traversal_material_lane_100ab148);
    const Int near_lane = far_lane - 1;
    if (rows == 2) {
        for (Int i = 0; i != 2; ++i)
            write_plain_position(near_lane + 2 * i, positions + 12 * (near_row + i),
                                 read<Word>(parameters + 4 * (near_row + i)), dxg_traversal_bump_cache_100c3248);
        for (Int i = 0; i != 2; ++i)
            std::memcpy(plain_vertex(far_lane + 2 * i) + 0xc, normals + 12 * i, 0xc);
        for (Int i = 0; i != 2; ++i)
            std::memcpy(plain_vertex(near_lane + 2 * i) + 0xc, normals + 12 * (2 + i), 0xc);
    } else {
        for (Int i = 0; i < rows; ++i) {
            std::memcpy(plain_vertex(far_lane + 2 * i) + 0xc, normals + 12 * i, 0xc);
            std::memcpy(plain_vertex(near_lane + 2 * i) + 0xc, normals + 12 * (rows + i), 0xc);
            write_plain_position(near_lane + 2 * i, positions + 12 * (near_row + i),
                                 read<Word>(parameters + 4 * (near_row + i)), dxg_traversal_bump_cache_100c3248);
        }
    }
    if (read<Int>(pass + 4) > 0) {
        const Word stage = read<Word>(pass + 0xc) * 0x20;
        write_plain_uv(far_lane, rows, far + 0x54 + stage);
        write_plain_uv(near_lane, rows, near + 0x64 + stage);
    }

    defer_attached_polygons(entry, pass);
    const Int count = 2 * rows;
    if (count > 2) {
        auto* vertices = plain_vertex(near_lane);
        if (dxg_traversal_rotation_ready_100c322c) dxg_traversal_reflect_materials_1004e030(vertices, count);
        const Word pending = dxg_traversal_bump_batch_100c323c;
        if (count < 10 && pending + static_cast<Word>(count) <= 0x800u) {
            if (!pending && !lock_bump_batch()) return;
            dxg_append_item_vertices(vertices, count);
            append_plain_triangles(dxg_traversal_bump_batch_100c323c, count);
            dxg_traversal_bump_batch_100c323c = dxg_traversal_bump_batch_100c323c + count;
        } else {
            flush_pending_bump_list();
            if (!lock_bump_batch()) return;
            dxg_append_item_vertices(vertices, count);
            dxg_append_item_strip_indices(count);
            draw_dxg_batch_indexed_100530c0(triangle_strip, 0, all_indices);
        }
    }
    dxg_traversal_material_lane_100ab148 = near_lane;
    dxg_traversal_bump_cache_100c324c = reinterpret_cast<Word>(near);
}

// rend_dxg.dll [10052760, 10052D94). Reuse the previous near sampler bank as far.
void __cdecl dxg_traversal_draw_bump_vertices_10052760(Byte* entry, Word pass_index) {
    const auto* table = pass_table();
    const auto* pass = table + 0x24 + 0x1c * pass_index;
    auto* far = read<Byte*>(entry + 8);
    auto* near = read<Byte*>(entry + 4);
    apply_bump_material(current_appearance(table));

    auto& packet = weighted_packet_100be430;
    sample_weighted_edges(packet, far, near, entry, dxg_traversal_bump_cache_100c324c == reinterpret_cast<Word>(far));
    const Word stage = read<Word>(pass + 0xc) * 0x20;
    packet.near_uv = load_uv(near + 0x64 + stage);
    packet.far_uv = load_uv(far + 0x54 + stage);
    packet.extras = read<Int>(read<const Byte*>(entry + 0x2c));
    emit_weighted_rows(packet);
    defer_attached_polygons(entry, pass);
    if (dxg_traversal_rotation_ready_100c322c)
        dxg_traversal_reflect_materials_1004e030(packet.vertices, packet.vertex_count);
    if (!lock_bump_batch()) return;
    dxg_append_item_vertices(packet.vertices, packet.vertex_count);
    // The weighted path advances the live index cursor before touching the cache row.
    auto& used = dxg_batch_index_count_100c56a8;
    std::memcpy(dxg_batch_index_data_100c4e8c + 2 * used, packet.indices, 2 * packet.index_count);
    used += packet.index_count;
    auto* row = dxg_device_cache_head_100c4e88;
    write(row + 4, read<Word>(row + 4) + packet.index_count);
    draw_dxg_batch_indexed_100530c0(triangle_strip, 0, all_indices);
    dxg_traversal_bump_cache_100c324c = reinterpret_cast<Word>(near);
}

// rend_dxg.dll [1004DC20, 1004DFE9). The other caller draws the sampled normals.
void __cdecl dxg_traversal_debug_weighted_normals_1004dc20(Byte* entry) {
    auto& packet = weighted_packet_100be430;
    auto* far = read<Byte*>(entry + 8);
    auto* near = read<Byte*>(entry + 4);
    sample_weighted_edges(packet, far, near, entry, false);
    packet.extras = read<Int>(read<const Byte*>(entry + 0x2c));
    emit_weighted_rows(packet);
    for (Word i = 0; i < packet.index_count; ++i) {
        const auto* vertex = packet.vertices + packet.indices[i] * vertex_stride;
        struct Point { float position[3]; Word color; };
        Point points[2];
        std::memcpy(points[0].position, vertex, sizeof(points[0].position));
        for (unsigned axis = 0; axis != 3; ++axis) {
            const long double normal = load_float(vertex + 0xc + axis * 4);
            binding_store_float(&points[1].position[axis], (normal + normal) + points[0].position[axis]);
        }
        points[0].color = 0xff00ff00;
        points[1].color = 0xffff0000;
        auto* renderer = reinterpret_cast<Byte*>(dxg_active_renderer_100b5aa0);
        auto* format = renderer + 0x35;
        if (read<Word>(format) != 0x42) {
            auto* device = read<Byte*>(read<Byte*>(renderer + 0x96a4) + 0x32);
            using SetFormat = Int (__stdcall*)(Byte*, Word);
            read<SetFormat>(read<const Byte*>(device) + 0x130)(device, 0x42);
            renderer = reinterpret_cast<Byte*>(dxg_active_renderer_100b5aa0);
            write(format, Word{0x42});
        }
        auto* context = read<Byte*>(renderer + 0x96a4);
        auto* device = context ? read<Byte*>(context + 0x32) : nullptr;
        using Draw = Int (__stdcall*)(Byte*, Word, Word, const Point*, Word);
        read<Draw>(read<const Byte*>(device) + 0x120)(device, 3, 1, points, sizeof(Point));
    }
}

} // namespace nr::graphics
