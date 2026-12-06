#include "core/x87_trig.h"
#include "dxg_renderer_dispatch.h"

#include <cstring>

#pragma STDC FENV_ACCESS ON
static_assert(sizeof(void*) == 4 && __LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr::graphics {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

struct DeviceConfig;
extern volatile DeviceConfig dxg_device_config_100b6138;
double __cdecl uniform_dxg_random_10061b00(Word stream);
extern void* volatile dxg_scene_render_state_100aaf3c;
extern volatile Word dxg_immediate_color_100b5a98;
extern volatile Byte dxg_line_list_active_100b5ab6;
extern Byte* dxg_device_cache_head_100c56ac;
extern Byte* dxg_device_cache_head_100c4e88;
extern Byte* dxg_batch_vertex_data_100c4e84;
extern Byte* dxg_batch_index_data_100c4e8c;
extern Word dxg_batch_vertex_count_100c3270;
extern Word dxg_batch_index_count_100c56a8;

void __cdecl reset_dxg_texture_binding_1003bd60(int stage);
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, Word, Word);
void __fastcall dxg_set_stage_zero_texture_10035ca0(void*, void*, Word texture, Byte wrap);
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word stride, Word format, Byte bind_format, Word reserve);
Byte __cdecl lock_dxg_batch_indices_10052fd0(Word reserve);
Byte __cdecl draw_dxg_batch_indexed_100530c0(Word type, Word first_index, Word indices);

DxgImmediateVertex dxg_line_vertices_100b5948[2];

namespace {
constexpr Word line_list = 2;
constexpr Word triangle_fan = 6;
constexpr Word fvf_xyzrhw_diffuse = 0x44;
constexpr unsigned coordinate_stride = 0x18;
Byte split_first_texture_100c3255;
Byte split_second_texture_100c3256;

// Caller records and cache rows need not be aligned.
template<class T> T read_at(const void* data, unsigned offset = 0) {
    T result;
    std::memcpy(&result, static_cast<const Byte*>(data) + offset, sizeof result);
    return result;
}

template<class T> void write_at(void* data, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(data) + offset, &value, sizeof value);
}

void set_stage_filter(Word state, Word value) {
    using Filter = Int (__thiscall*)(void*, int, Word, Word);
    auto* const frame = dxg_scene_render_state_100aaf3c;
    read_at<Filter>(read_at<const void*>(frame), 0x0c)(frame, 0, state, value);
}

void prepare_untextured() {
    reset_dxg_texture_binding_1003bd60(0);
    set_dxg_immediate_filters_10009cf0(dxg_active_renderer_100b5aa0, nullptr, 1, 1);
}

bool reserve_batch(Word stride, Word format) {
    return lock_dxg_batch_vertices_10052e90(stride, format, 1, 0x800) &&
           lock_dxg_batch_indices_10052fd0(0x1800);
}

void submit_locked_batch(Word type, const void* vertices, Int count) {
    const Word total = static_cast<Word>(count);
    auto* const vertex_row = dxg_device_cache_head_100c56ac;
    const Word stride = read_at<Word>(vertex_row);
    if (const Word bytes = stride * total)
        std::memcpy(dxg_batch_vertex_data_100c4e84 + stride * dxg_batch_vertex_count_100c3270, vertices, bytes);
    dxg_batch_vertex_count_100c3270 += total;
    write_at(vertex_row, 0x0c, read_at<Word>(vertex_row, 0x0c) + total);

    auto* const indices = dxg_batch_index_data_100c4e8c + 2 * dxg_batch_index_count_100c56a8;
    for (Int i = 0; i < count; ++i) write_at(indices, 2u * Word(i), static_cast<std::uint16_t>(i));
    auto* const index_row = dxg_device_cache_head_100c4e88;
    write_at(index_row, 4, read_at<Word>(index_row, 4) + total);
    dxg_batch_index_count_100c56a8 += total;

    // The producer stops on a lock failure, not on an unlock or draw failure.
    draw_dxg_batch_indexed_100530c0(type, 0, 0xffffffffu);
}

template<std::size_t Count> bool submit_batch(Word type, const DxgImmediateVertex (&vertices)[Count]) {
    if (!reserve_batch(sizeof(DxgImmediateVertex), fvf_xyzrhw_diffuse)) return false;
    submit_locked_batch(type, vertices, static_cast<Int>(Count));
    return true;
}

void convert_xy(DxgImmediateVertex& vertex, const Byte* coordinate) {
    vertex.x = static_cast<float>(read_at<double>(coordinate));
    vertex.y = static_cast<float>(read_at<double>(coordinate, 8));
}

template<bool Depth> void draw_pairs(Int count, const void* indices, const void* positions) {
    prepare_untextured();
    const Int pairs = count / 2;
    for (Int pair = 0; pair < pairs; ++pair) {
        DxgImmediateVertex vertices[2];
        const Word color = dxg_immediate_color_100b5a98;
        for (Word end = 0; end < 2; ++end) {
            const Word position = 2u * static_cast<Word>(pair) + end;
            const Word index = indices ? read_at<Word>(indices, 4 * position) : position;
            const auto* coordinate = reinterpret_cast<const Byte*>(reinterpret_cast<std::uintptr_t>(positions) +
                                                                    index * coordinate_stride);
            auto& vertex = vertices[end];
            vertex.diffuse = color;
            convert_xy(vertex, coordinate);
            if constexpr (Depth) {
                const auto z = static_cast<long double>(read_at<double>(coordinate, 0x10));
                vertex.z = static_cast<float>(z);
                vertex.reciprocalW = static_cast<float>(1.0L / z);
            } else {
                vertex.z = 0.5f;
                vertex.reciprocalW = 1.0f;
            }
        }
        if (!submit_batch(line_list, vertices)) return;
    }
}

// The integer additions wrap before the x87 signed conversion.
Int add_coordinates(Int value, Int offset) {
    return static_cast<Int>(static_cast<Word>(value) + static_cast<Word>(offset));
}

// These are binary64 constants in the native image, not decimal long doubles.
constexpr double line_start_bias = 0.1;
constexpr double line_end_bias = 0.2;

float biased_coordinate(Int value, double bias) {
    return static_cast<float>(static_cast<long double>(value) + bias);
}

void set_split_render_state(Word state, Word value) {
    using SetState = Int (__thiscall*)(void*, Word, Word);
    auto* const frame = dxg_scene_render_state_100aaf3c;
    read_at<SetState>(read_at<const void*>(frame), 8)(frame, state, value);
}

void begin_split(Byte& bindTexture) {
    using Reset = void (__thiscall*)(DxgRenderer*);
    auto* const renderer = dxg_active_renderer_100b5aa0;
    read_at<Reset>(read_at<const void*>(renderer), 0x180)(renderer);
    set_split_render_state(0x0e, 0);
    set_split_render_state(0x17, 4);
    set_split_render_state(0x2f, 0);
    set_split_render_state(0x1b, 1);
    set_split_render_state(0x13, 5);
    set_split_render_state(0x14, 6);
    set_split_render_state(0x0f, 1);
    set_stage_filter(1, 4);
    set_stage_filter(2, 2);
    set_stage_filter(3, 0);
    set_stage_filter(4, 4);
    set_stage_filter(5, 2);
    set_stage_filter(6, 0);
    set_split_render_state(0x89, 0);
    bindTexture = 1;
}

void draw_split(Byte* strip, Byte& bindTexture) {
    if (bindTexture) {
        dxg_scene_apply_record_1003bd90(read_at<void*>(strip, 0x2c), nullptr, 0, 0);
        bindTexture = 0;
    }
    const Int count = read_at<Int>(strip, 0x20);
    if (count < 3) return;
    const Word v_reserve = static_cast<Word>(count) > 0x800u ? static_cast<Word>(count) : 0x800u;
    const Word i_reserve = static_cast<Word>(count) > 0x1800u ? static_cast<Word>(count) : 0x1800u;
    if (!lock_dxg_batch_vertices_10052e90(0x18, 0x142, 1, v_reserve) ||
        !lock_dxg_batch_indices_10052fd0(i_reserve)) return;
    submit_locked_batch(5, read_at<const void*>(strip, 0x24), count);
}
} // namespace

// Both native split passes share the state packet and keep separate texture flags.
void __cdecl dxg_traversal_begin_split_10051a40() { begin_split(split_first_texture_100c3255); }
void __fastcall dxg_traversal_draw_split_10051b50(Byte* strip) { draw_split(strip, split_first_texture_100c3255); }
void __cdecl dxg_traversal_begin_split_10051c40() { begin_split(split_second_texture_100c3256); }
void __fastcall dxg_traversal_draw_split_10051d50(Byte* strip) { draw_split(strip, split_second_texture_100c3256); }

// 10009CF0. The first dispatch can republish the frame before the second.
void __fastcall set_dxg_immediate_filters_10009cf0(DxgRenderer*, void*, Word mag, Word min) {
    set_stage_filter(0x11, mag);
    set_stage_filter(0x10, min);
}

// 1000B6F6. Both paths submit a triangle fan. The solid fan does not write UVs.
void __fastcall draw_dxg_noise_overlay_1000b6f6(DxgRenderer* renderer, void*, Int x, Int y, Int width, Int height) {
    constexpr unsigned textureOffset = 0x96b0;
    constexpr double halfTurn = 0x1.921fb54441c5fp+1;
    struct Vertex { DxgImmediateVertex position; float u, v; };
    static_assert(sizeof(Vertex) == 0x1c && offsetof(Vertex, u) == 0x14);
    Vertex quad[4];
    Word color;
    if (read_at<void*>(renderer, textureOffset)) {
        const auto u = static_cast<float>(uniform_dxg_random_10061b00(0));
        const auto v = static_cast<float>(uniform_dxg_random_10061b00(0));
        const auto angleHalf = static_cast<long double>(uniform_dxg_random_10061b00(0)) * halfTurn;
        const auto angle = static_cast<float>(angleHalf + angleHalf);
        // 1000DD90 rounds both results to float before they enter the UV math.
        float c, s;
        nr2003::core::binding_sincos(angle, c, s);
        dxg_scene_apply_record_1003bd90(read_at<void*>(renderer, textureOffset), nullptr, 0, 0);

        const auto alongU = 2.0L * s;
        const auto alongV = 2.0L * c;
        const auto acrossU = 0.8f * static_cast<long double>(c) + u;
        const auto acrossV = 0.8f * static_cast<long double>(s) + v;
        quad[0].u = static_cast<float>(u - alongU);
        quad[0].v = static_cast<float>(alongV + v);
        quad[1].u = static_cast<float>(acrossU - alongU);
        quad[1].v = static_cast<float>(acrossV + alongV);
        quad[2].u = static_cast<float>(acrossU);
        quad[2].v = static_cast<float>(acrossV);
        quad[3].u = u;
        quad[3].v = v;
        color = 0xffffffffu;
    } else {
        reset_dxg_texture_binding_1003bd60(0);
        color = 0xff202020u;
    }

    const auto left = static_cast<float>(x);
    const auto top = static_cast<float>(y);
    const auto right = static_cast<float>(add_coordinates(x, width));
    const auto bottom = static_cast<float>(add_coordinates(y, height));
    quad[0].position = {left, bottom, 0.5f, 1.0f, color};
    quad[1].position = {right, bottom, 0.5f, 1.0f, color};
    quad[2].position = {right, top, 0.5f, 1.0f, color};
    quad[3].position = {left, top, 0.5f, 1.0f, color};

    reinterpret_cast<volatile Byte*>(dxg_active_renderer_100b5aa0)[0x7b] = 0;
    struct [[gnu::packed, gnu::may_alias]] FilterWord { Word value; };
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_device_config_100b6138);
    const auto min = reinterpret_cast<const volatile FilterWord*>(config + 0x1c)->value;
    const auto mag = reinterpret_cast<const volatile FilterWord*>(config + 0x20)->value;
    set_dxg_immediate_filters_10009cf0(renderer, nullptr, mag, min);
    set_split_render_state(0x1b, 0);
    if (reserve_batch(sizeof(Vertex), 0x144)) submit_locked_batch(triangle_fan, quad, 4);
    reinterpret_cast<volatile Byte*>(dxg_active_renderer_100b5aa0)[0x7b] = 1;
}

void __fastcall draw_dxg_lines3_1000a280(DxgRenderer*, void*, Int count, const void* indices, const void* positions) {
    draw_pairs<true>(count, indices, positions);
}

void __fastcall draw_dxg_lines2_1000a400(DxgRenderer*, void*, Int count, const void* indices, const void* positions) {
    draw_pairs<false>(count, indices, positions);
}

// 1000A5B0. Reuse the slots in place. Odd steps write the second slot;
// even steps write the first. Do not swap the endpoint order before drawing.
void __fastcall draw_dxg_strip2_1000a5b0(DxgRenderer*, void*, Int count, const void* positions) {
    prepare_untextured();
    auto* coordinate = static_cast<const Byte*>(positions);
    DxgImmediateVertex vertices[2];
    for (Int i = 0; i < count; ++i, coordinate += coordinate_stride) {
        auto& vertex = vertices[i & 1];
        convert_xy(vertex, coordinate);
        if (i < 2) {
            vertex.diffuse = dxg_immediate_color_100b5a98;
            vertex.z = 0.5f;
            vertex.reciprocalW = 1.0f;
        }
        if (i > 0 && !submit_batch(line_list, vertices)) return;
    }
}

// 1000A780. Count one carries the old second vertex to the first before
// selecting the slot for the new point in the two-entry scratch pair.
void __fastcall submit_dxg_vertices2_1000a780(DxgRenderer*, void*, Int count, const void* positions) {
    if (count == 1) dxg_line_vertices_100b5948[0] = dxg_line_vertices_100b5948[1];
    if (count > 0) {
        const bool forward = dxg_line_list_active_100b5ab6 != 0;
        auto* coordinate = static_cast<const Byte*>(positions);
        for (Int i = 0; i < count; ++i, coordinate += coordinate_stride)
            convert_xy(dxg_line_vertices_100b5948[forward ? i : 1 - i], coordinate);
    }
    if (submit_batch(line_list, dxg_line_vertices_100b5948)) dxg_line_list_active_100b5ab6 = 0;
}

void __fastcall draw_dxg_integer_line_1000a8b0(DxgRenderer* renderer, void*, Int x0, Int y0, Int x1, Int y1,
                                             const void* color) {
    const Word diffuse = read_at<Word>(color);
    if (x0 != 0 || x1 != read_at<Int>(renderer, 0x39)) {
        const auto origin = read_at<Int>(renderer, 0x63);
        x0 = add_coordinates(x0, origin);
        x1 = add_coordinates(x1, origin);
    }
    if (y0 != 0 || y1 != read_at<Int>(renderer, 0x3d)) {
        const auto origin = read_at<Int>(renderer, 0x67);
        y0 = add_coordinates(y0, origin);
        y1 = add_coordinates(y1, origin);
    }
    const DxgImmediateVertex vertices[]{
        {biased_coordinate(x0, line_start_bias), biased_coordinate(y0, line_start_bias), 0.5f, 1.0f, diffuse},
        {biased_coordinate(x1, line_end_bias), biased_coordinate(y1, line_end_bias), 0.5f, 1.0f, diffuse},
    };
    prepare_untextured();
    submit_batch(line_list, vertices);
}

void __fastcall fill_dxg_integer_rectangle_1000aa70(DxgRenderer* renderer, void*, Int left, Int top, Int width,
                                                  Int height, const void* color) {
    const Word diffuse = read_at<Word>(color);
    if (left != 0 || width != read_at<Int>(renderer, 0x39))
        left = add_coordinates(left, read_at<Int>(renderer, 0x63));
    if (top != 0 || height != read_at<Int>(renderer, 0x3d))
        top = add_coordinates(top, read_at<Int>(renderer, 0x67));

    const auto x0 = static_cast<float>(left);
    const auto y0 = static_cast<float>(top);
    const auto x1 = static_cast<float>(add_coordinates(left, width));
    const auto y1 = static_cast<float>(add_coordinates(top, height));
    const DxgImmediateVertex vertices[]{
        {x0, y0, 0.5f, 1.0f, diffuse}, {x1, y0, 0.5f, 1.0f, diffuse},
        {x1, y1, 0.5f, 1.0f, diffuse}, {x0, y1, 0.5f, 1.0f, diffuse},
    };
    prepare_untextured();
    submit_batch(triangle_fan, vertices);
}

namespace {
using nr2003::core::binding_equal_float;
using nr2003::core::binding_store_float;

struct NamedQuadAxis {
    float first, last, extent;
    float uv_first, uv_last;
};

float round_named_coordinate(long double value) {
    float stored;
    binding_store_float(&stored, value);
    return stored;
}

template<class T> T named_device_config(unsigned offset) {
    struct [[gnu::packed, gnu::may_alias]] Cell { T value; };
    return reinterpret_cast<const volatile Cell*>(
        reinterpret_cast<const volatile Byte*>(&dxg_device_config_100b6138) + offset)->value;
}

enum class NamedOrder : unsigned { Greater = 0, Less = 0x0100, Equal = 0x4000, Unordered = 0x4500 };
NamedOrder compare_named_coordinates(long double first, long double second) {
    if (first > second) return NamedOrder::Greater;
    if (first < second) return NamedOrder::Less;
    if (first == second) return NamedOrder::Equal;
    return NamedOrder::Unordered;
}

bool empty_named_extent(long double extent) {
    const auto order = compare_named_coordinates(extent, 0);
    return order == NamedOrder::Less || order == NamedOrder::Equal;
}

void set_named_resource_filters(bool configured) {
    const Word min = configured ? named_device_config<Word>(0x1c) : 1;
    const Word mag = configured ? named_device_config<Word>(0x20) : 1;
    set_dxg_immediate_filters_10009cf0(dxg_active_renderer_100b5aa0, nullptr, mag, min);
}

void clip_named_first(NamedQuadAxis& axis, long double minimum, long double uv_span) {
    if (compare_named_coordinates(axis.first, minimum) != NamedOrder::Less) return;
    const auto change = (minimum - axis.first) * (uv_span / axis.extent);
    axis.uv_first = round_named_coordinate(change + axis.uv_first);
    axis.first = round_named_coordinate(minimum);
}

void clip_named_last(NamedQuadAxis& axis, float maximum, long double uv_span) {
    if (compare_named_coordinates(axis.last, maximum) != NamedOrder::Greater) return;
    const auto change = (static_cast<long double>(maximum) - axis.last) * (uv_span / axis.extent);
    axis.last = maximum;
    axis.uv_last = round_named_coordinate(change + axis.uv_last);
}

bool clip_named_quad(DxgRenderer* renderer, NamedQuadAxis& x, NamedQuadAxis& y,
                     Word dimensions = 0, const Byte* region = nullptr) {
    if (!read_at<Byte>(renderer, 0x7b)) return true;
    if (empty_named_extent(x.extent) || empty_named_extent(y.extent)) return false;

    if (dimensions) {
        const auto horizontal = (1.0L / x.extent) * named_device_config<float>(0x10);
        x.uv_first = round_named_coordinate(horizontal);
        const auto vertical = (1.0L / y.extent) * named_device_config<float>(0x14);
        y.uv_first = round_named_coordinate(vertical);
        x.uv_last = round_named_coordinate(dimensions & 4u
            ? static_cast<long double>(x.extent) / read_at<float>(region, 0x18)
            : static_cast<long double>(x.uv_first) + 1);
        y.uv_last = round_named_coordinate(dimensions & 8u
            ? static_cast<long double>(y.extent) / read_at<float>(region, 0x1c)
            : vertical + 1);
    }

    const auto du = static_cast<long double>(x.uv_last) - x.uv_first;
    const auto dv = round_named_coordinate(static_cast<long double>(y.uv_last) - y.uv_first);
    const long double left = read_at<Int>(renderer, 0x6b);
    const float top = round_named_coordinate(read_at<Int>(renderer, 0x6f));
    const float right = round_named_coordinate(left + read_at<Int>(renderer, 0x73));
    const float bottom = round_named_coordinate(static_cast<long double>(top) + read_at<Int>(renderer, 0x77));
    clip_named_first(x, left, du);
    clip_named_first(y, top, dv);
    clip_named_last(x, right, du);
    clip_named_last(y, bottom, dv);
    return !empty_named_extent(static_cast<long double>(x.last) - x.first) &&
           !empty_named_extent(static_cast<long double>(y.last) - y.first);
}

struct NamedTextureBinding { Word texture; Byte wrap; };

template<class ReadBinding>
bool draw_named_quad(DxgRenderer* renderer, const NamedQuadAxis& x, const NamedQuadAxis& y,
                     Word color, ReadBinding read_binding) {
    Int origin[2]{};
    using Origin = void (__thiscall*)(DxgRenderer*, Int*);
    read_at<Origin>(read_at<const void*>(renderer), 0x18)(renderer, origin);
    const long double origin_x = origin[0], origin_y = origin[1];
    const auto rounded_x = round_named_coordinate(origin_x);
    const float left = round_named_coordinate(origin_x + x.first);
    const float right = round_named_coordinate(static_cast<long double>(rounded_x) + x.last);
    const float top = round_named_coordinate(origin_y + y.first);
    const float bottom = round_named_coordinate(origin_y + y.last);
    struct Vertex { DxgImmediateVertex screen; float u, v; };
    static_assert(sizeof(Vertex) == 0x1c);
    const Vertex quad[]{
        {{left, top, 0.5f, 1.0f, color}, x.uv_first, y.uv_first},
        {{right, top, 0.5f, 1.0f, color}, x.uv_last, y.uv_first},
        {{right, bottom, 0.5f, 1.0f, color}, x.uv_last, y.uv_last},
        {{left, bottom, 0.5f, 1.0f, color}, x.uv_first, y.uv_last}
    };
    const auto [texture, wrap] = read_binding();
    dxg_set_stage_zero_texture_10035ca0(nullptr, nullptr, texture, wrap);
    if (!reserve_batch(sizeof(Vertex), 0x144)) return false;
    submit_locked_batch(triangle_fan, quad, 4);
    return true;
}

NamedQuadAxis split_resource_axis(float position, float scale, const Byte* region, unsigned axis,
                                  bool explicit_extent = false, Int requested = 0) {
    const auto first = round_named_coordinate(static_cast<long double>(position) -
        static_cast<long double>(scale) * read_at<float>(region, 0x10 + axis * 4));
    const long double size = explicit_extent ? static_cast<long double>(requested) :
        static_cast<long double>(read_at<float>(region, 0x18 + axis * 4));
    const auto extent = round_named_coordinate(size * scale);
    return {first, round_named_coordinate(static_cast<long double>(extent) + first), extent,
            read_at<float>(region, axis * 8), read_at<float>(region, axis * 8 + 4)};
}
}

// 10036070 selects explicit dimensions and UV spans from the layout bits.
void __fastcall draw_dxg_compact_resource_10036070(void* object, void*, Word index, float left, float top,
                                                   Word color, float sx, float sy, Word, Word layout,
                                                   Byte nearest, Word width, Word height) {
    constexpr float unit = 1.0f;
    set_named_resource_filters(!nearest &&
        (layout || !binding_equal_float(sx, unit) || !binding_equal_float(sy, unit)));
    const auto* region = read_at<const Byte*>(object, 0x110) + index * 0x20;
    auto x = split_resource_axis(left, sx, region, 0, (layout & 1u) != 0, static_cast<Int>(width));
    auto y = split_resource_axis(top, sy, region, 1, (layout & 2u) != 0, static_cast<Int>(height));
    auto* const renderer = dxg_active_renderer_100b5aa0;
    if (clip_named_quad(renderer, x, y, layout, region))
        draw_named_quad(renderer, x, y, color, [&] { return NamedTextureBinding{read_at<Word>(object, 0x114), 0}; });
}

// 10036880 draws one texture from the split resource's parallel texture array.
void __fastcall draw_dxg_split_resource_10036880(void* object, void*, Word index, float left, float top,
                                                 Word color, float sx, float sy, Word, Word, Byte, Word, Word) {
    constexpr float unit = 1.0f;
    set_named_resource_filters(read_at<Byte>(object, 0x118) ||
        !binding_equal_float(sx, unit) || !binding_equal_float(sy, unit));
    const auto* region = read_at<const Byte*>(object, 0x110) + index * 0x20;
    auto x = split_resource_axis(left, sx, region, 0);
    auto y = split_resource_axis(top, sy, region, 1);
    auto* const renderer = dxg_active_renderer_100b5aa0;
    if (clip_named_quad(renderer, x, y)) {
        draw_named_quad(renderer, x, y, color, [&] {
            const auto* textures = read_at<const Word*>(object, 0x114);
            return NamedTextureBinding{textures[index], read_at<Byte>(object, 0x118)};
        });
    }
}

// 10037670 stops on the first rejected atlas tile or failed buffer lock.
void __fastcall draw_dxg_atlas_resource_10037670(void* object, void*, Word index, float left, float top,
                                                 Word color, float sx, float sy, Word, Word, Byte, Word, Word) {
    constexpr float unit = 1.0f;
    set_named_resource_filters(!binding_equal_float(sx, unit) || !binding_equal_float(sy, unit));
    const auto* region = read_at<const Byte*>(object, 0x110) + index * 0x1c;
    const auto anchor_x = round_named_coordinate(static_cast<long double>(left) -
        (static_cast<long double>(sx) * read_at<float>(region) + read_at<float>(region, 8)));
    const auto anchor_y = round_named_coordinate(static_cast<long double>(top) -
        (static_cast<long double>(sy) * read_at<float>(region, 4) + read_at<float>(region, 0xc)));
    for (auto* tile = read_at<const Byte*>(region, 0x18); tile; tile = read_at<const Byte*>(tile, 0x24)) {
        const auto width = round_named_coordinate(static_cast<long double>(read_at<Int>(tile, 8)) * sx);
        const auto height = round_named_coordinate(static_cast<long double>(read_at<Int>(tile, 0xc)) * sy);
        const auto x0 = round_named_coordinate(static_cast<long double>(read_at<Int>(tile)) * sx + anchor_x);
        const auto y0 = round_named_coordinate(static_cast<long double>(read_at<Int>(tile, 4)) * sy + anchor_y);
        NamedQuadAxis x{x0, round_named_coordinate(static_cast<long double>(x0) + width), width,
                        read_at<float>(tile, 0x10), read_at<float>(tile, 0x14)};
        NamedQuadAxis y{y0, round_named_coordinate(static_cast<long double>(y0) + height), height,
                        read_at<float>(tile, 0x18), read_at<float>(tile, 0x1c)};
        auto* const renderer = dxg_active_renderer_100b5aa0;
        if (!clip_named_quad(renderer, x, y)) return;
        if (!draw_named_quad(renderer, x, y, color, [&] {
            return NamedTextureBinding{read_at<Word>(tile, 0x20), 0};
        })) return;
    }
}

namespace {
constexpr Word skid_sample_capacity = 0x1000;
constexpr Word skid_sample_mask = skid_sample_capacity - 1;
constexpr unsigned skid_positions = 0x4000, skid_opacities = 0x1c000;
constexpr unsigned skid_by_key = 0x23a04, skid_active = 0x23e04;
constexpr unsigned skid_free = 0x23e0c, skid_cursor = 0x23e10;
constexpr unsigned skid_next = 0, skid_previous = 4, skid_bounds = 8;
constexpr unsigned skid_bounds_valid = 0x20, skid_key = 0x24;
constexpr unsigned skid_expired = 0x2c, skid_count = 0x30, skid_indices = 0x34;
constexpr unsigned skid_input_opacities = 0x30, skid_input_key = 0x34;
constexpr unsigned skid_point_size = 0x0c;
constexpr unsigned skid_strip_order[]{0, 1, 3, 2};
constexpr unsigned skid_seed_count = 4, skid_extend_count = 2, skid_max_count = 0x50;

// Wrap-time decay is shared between scene instances; resetting a pool does not reset it.
Word skid_decay_tick_100b6c0c;

unsigned skid_owner_offset(Word sample) { return sizeof(Byte*) * sample; }
unsigned skid_key_offset(Word key) { return skid_by_key + sizeof(Byte*) * key; }
Word skid_sample_index(const Byte* strip, Word index) {
    return read_at<std::uint16_t>(strip, skid_indices + sizeof(std::uint16_t) * index);
}

// Ordered binary32 FCOMP, including its invalid flag and unordered status on NaNs.
unsigned compare_skid_lanes(const Byte* left, const Byte* right) {
    float a, b;
    std::memcpy(&a, left, sizeof(a));
    std::memcpy(&b, right, sizeof(b));
    if (a > b) return 0x0000u;
    if (a < b) return 0x0100u;
    if (a == b) return 0x4000u;
    return 0x4500u;
}

// 10026A40. Keep the input bits, including signed zero and any first-point NaN.
void include_skid_point(Byte* strip, const Byte* point) {
    auto* const lower = strip + skid_bounds;
    auto* const upper = lower + skid_point_size;
    if (!strip[skid_bounds_valid]) {
        strip[skid_bounds_valid] = 1;
        std::memcpy(upper, point, skid_point_size);
        std::memcpy(lower, point, skid_point_size);
        return;
    }
    for (unsigned axis = 0; axis < skid_point_size; axis += sizeof(Word)) {
        if ((compare_skid_lanes(point + axis, upper + axis) & 0x4100u) == 0)
            write_at(upper, axis, read_at<Word>(point, axis));
        if ((compare_skid_lanes(point + axis, lower + axis) & 0x0500u) == 0x0100u)
            write_at(lower, axis, read_at<Word>(point, axis));
    }
}

// 10034150 / 100341B0. Unlink a strip, but clear its key only if it is
// still current: an older strip with the same key can still be drawable.
void recycle_skid_strip(Byte* section, Byte* strip) {
    const Word end = read_at<Word>(strip, skid_count);
    for (Word i = read_at<Word>(strip, skid_expired); i < end; ++i)
        write_at<Byte*>(section, skid_owner_offset(skid_sample_index(strip, i)), nullptr);

    const auto key = skid_key_offset(read_at<Word>(strip, skid_key));
    if (read_at<Byte*>(section, key) == strip) write_at<Byte*>(section, key, nullptr);
    auto* const next = read_at<Byte*>(strip, skid_next);
    auto* const previous = read_at<Byte*>(strip, skid_previous);
    write_at(previous, skid_next, next);
    write_at(next, skid_previous, previous);

    auto* const free = read_at<Byte*>(section, skid_free);
    write_at(section, skid_free, strip);
    write_at(strip, skid_expired, Word{0});
    write_at(strip, skid_count, Word{0});
    strip[skid_bounds_valid] = 0;
    write_at(strip, skid_next, free);
    write_at<Byte*>(strip, skid_previous, nullptr);
}

// 10034210 / 10034180. Retire the old owner before reusing a wrapped index.
Word reserve_skid_samples(Byte* section, unsigned count) {
    const Word first = read_at<Word>(section, skid_cursor);
    Word cursor = first;
    for (unsigned i = 0; i < count; ++i, ++cursor) {
        if (cursor >= skid_sample_capacity) {
            const auto slot = skid_owner_offset(cursor & skid_sample_mask);
            if (auto* const old = read_at<Byte*>(section, slot)) {
                write_at<Byte*>(section, slot, nullptr);
                const Word expired = read_at<Word>(old, skid_expired) + 1;
                write_at(old, skid_expired, expired);
                if (read_at<Word>(old, skid_count) - expired < skid_seed_count)
                    recycle_skid_strip(section, old);
            }
            if ((++skid_decay_tick_100b6c0c & 0x0fu) == 0) {
                for (Word step = 1; step <= 0x100; ++step) {
                    auto& opacity = section[skid_opacities + ((cursor + step) & skid_sample_mask)];
                    opacity = opacity >= 0x10 ? static_cast<Byte>(opacity - 0x10) : Byte{0};
                }
            }
        }
        write_at(section, skid_cursor, cursor + 1);
    }
    return first;
}

void store_skid_sample(Byte* section, Word sample, const Byte* input, unsigned corner) {
    section[skid_opacities + sample] = input[skid_input_opacities + corner];
    // Only XYZ is replaced here. The renderer consumes the existing diffuse and UV lanes.
    std::memcpy(section + skid_positions + coordinate_stride * sample,
                input + skid_point_size * corner, skid_point_size);
}

void append_skid_samples(Byte* section, Byte* strip, const Byte* input, unsigned first_corner) {
    Word sample = reserve_skid_samples(section, skid_seed_count - first_corner);
    Word length = read_at<Word>(strip, skid_count);
    for (unsigned i = first_corner; i < skid_seed_count; ++i, ++sample) {
        const auto index = static_cast<std::uint16_t>(sample & skid_sample_mask);
        write_at(strip, skid_indices + sizeof(index) * length, index);
        write_at(section, skid_owner_offset(index), strip);
        write_at(strip, skid_count, ++length);
        store_skid_sample(section, index, input, skid_strip_order[i]);
    }
}

// 10033DC0. Match only XY against the strip's last sample, not Z.
bool extend_skid_strip(Byte* section, Byte* strip, const Byte* input) {
    const Word length = read_at<Word>(strip, skid_count);
    if (length + skid_extend_count > skid_max_count) return false;
    const Word tail = read_at<std::uint16_t>(strip, skid_indices - 2 + 2 * length);
    const auto* const position = section + skid_positions + coordinate_stride * tail;
    if ((compare_skid_lanes(position, input + 0x0c) & 0x4400u) != 0x4000u ||
        (compare_skid_lanes(position + 4, input + 0x10) & 0x4400u) != 0x4000u)
        return false;

    append_skid_samples(section, strip, input, skid_extend_count);
    include_skid_point(strip, input + 0x24);
    include_skid_point(strip, input + 0x18);
    return true;
}

// 10033EF0. Strip order and bounds inclusion order differ for the last pair.
void seed_skid_strip(Byte* section, Byte* strip, const Byte* input) {
    append_skid_samples(section, strip, input, 0);
    for (unsigned offset = 0; offset < skid_seed_count * skid_point_size; offset += skid_point_size)
        include_skid_point(strip, input + offset);
}
} // namespace

void __fastcall update_dxg_scene_skidmarks_10033d40(Byte* section, void*, const Byte* input) {
    auto* const current = read_at<Byte*>(section, skid_key_offset(input[skid_input_key]));
    if (current && extend_skid_strip(section, current, input)) return;

    auto* const active = section + skid_active;
    if (!read_at<Byte*>(section, skid_free))
        recycle_skid_strip(section, read_at<Byte*>(active, skid_previous));

    auto* const strip = read_at<Byte*>(section, skid_free);
    auto* const free = read_at<Byte*>(strip, skid_next);
    write_at(strip, skid_previous, active);
    write_at(section, skid_free, free);
    auto* const first = read_at<Byte*>(active, skid_next);
    write_at(active, skid_next, strip);
    const Word key = input[skid_input_key];
    write_at(strip, skid_next, first);
    write_at(first, skid_previous, strip);
    write_at(strip, skid_key, key);
    write_at(section, skid_key_offset(key), strip);
    seed_skid_strip(section, strip, input);
}

void __fastcall draw_dxg_scene_skidmarks_10034080(Byte* section, void*, const Byte* input) {
    auto* const strip = read_at<Byte*>(section, skid_key_offset(input[skid_input_key]));
    if (!strip) return;

    // 100340A0 edits the tail without allocating or flushing. Traversal's 100342C0
    // owns the state/texture packet and 10034520 submits each accepted strip.
    const Word length = read_at<Word>(strip, skid_count);
    store_skid_sample(section, skid_sample_index(strip, length - 2), input, 3);
    store_skid_sample(section, skid_sample_index(strip, length - 1), input, 2);
    include_skid_point(strip, input + 0x24);
    include_skid_point(strip, input + 0x18);
}
} // namespace nr::graphics
