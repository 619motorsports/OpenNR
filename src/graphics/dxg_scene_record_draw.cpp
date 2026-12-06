#include "dxg_scene_effect.h"
#include "dxg_renderer_dispatch.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr::graphics {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using SignedWord = std::int32_t;

extern void* volatile dxg_scene_view_100c589c;
extern void* volatile dxg_scene_scope_100c58a4;
extern void* volatile dxg_scene_render_state_100aaf3c;
extern Byte* dxg_device_cache_head_100c56ac;
extern Byte* dxg_device_cache_head_100c4e88;
extern Byte* dxg_batch_vertex_data_100c4e84;
extern Byte* dxg_batch_index_data_100c4e8c;
extern Word dxg_batch_vertex_count_100c3270;
extern Word dxg_batch_index_count_100c56a8;

std::int64_t __cdecl truncate_10085ce4(long double value);
Byte __fastcall portal_bounds_visible_10053b60(const void*, void*, const Byte*);
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, Word, Word);
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word stride, Word format, Byte bind_format, Word reserve);
Byte __cdecl lock_dxg_batch_indices_10052fd0(Word reserve);
Byte __cdecl draw_dxg_batch_indexed_100530c0(Word type, Word first_index, Word indices);

namespace {
struct RecordVertex {
    float x, y, z = 1.0f, rhw = 1.0f;
    Word diffuse = 0xffffffffu;
    float u, v;
};
static_assert(sizeof(RecordVertex) == 0x1c && offsetof(RecordVertex, diffuse) == 0x10 &&
              offsetof(RecordVertex, u) == 0x14);

// The texture callback runs after these shared vertices are filled and before they are copied.
RecordVertex record_vertices_100aaf78[4]{};
constexpr Word vertex_total = 4;
constexpr Word vertex_used_offset = 0x0c;
constexpr Word index_used_offset = 4;
constexpr double tint_threshold_1009a7b0 = 0.0001;

template<class T> T read_at(const void* object, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}

template<class T> void write_at(void* object, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}

template<unsigned Slot, class Result = void, class... Args>
Result call_member(void* receiver, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return read_at<Method>(read_at<const void*>(receiver, 0), Slot)(receiver, args...);
}

void advance_used(Byte* row, unsigned offset) {
    const auto used = read_at<Word>(row, offset) + vertex_total;
    std::memcpy(row + offset, &used, sizeof used);
}

SignedWord inclusive_size(SignedWord first, SignedWord last) {
    return static_cast<SignedWord>(static_cast<Word>(last) - static_cast<Word>(first) + 1u);
}

SignedWord last_pixel(SignedWord size) {
    return static_cast<SignedWord>(static_cast<Word>(size) - 1u);
}

float binary32(long double value) {
    volatile float rounded = static_cast<float>(value);
    return rounded;
}

Word color_byte(long double value) {
    return static_cast<Byte>(truncate_10085ce4(value * 255.0L));
}

Word diffuse_color(const DxgSceneEffectRecord* record, float strength, const DxgSceneVector* tint) {
    const auto intensity = static_cast<long double>(strength) * record->parameters[5];
    auto alpha = binary32(intensity);
    if (intensity < 0.0L) alpha = 0.0f;
    else if (alpha > 1.0f) alpha = 1.0f;

    const auto r = static_cast<long double>(record->parameters[2]) * tint->x;
    Word red, green, blue, opacity;
    if (record->enabled) {
        opacity = 255;
        red = color_byte(r * alpha);
        green = color_byte(static_cast<long double>(tint->y) * record->parameters[3] * alpha);
        blue = color_byte(static_cast<long double>(tint->z) * record->parameters[4] * alpha);
    } else {
        // Green and blue spill before the divisions and conversions; red stays extended.
        const auto g = binary32(static_cast<long double>(tint->y) * record->parameters[3]);
        const auto b = binary32(static_cast<long double>(tint->z) * record->parameters[4]);
        const auto ratio_r = record->parameters[2] > tint_threshold_1009a7b0
            ? binary32(r / record->parameters[2]) : 1.0f;
        const auto ratio_g = record->parameters[3] > tint_threshold_1009a7b0
            ? binary32(static_cast<long double>(g) / record->parameters[3]) : 1.0f;
        const auto ratio_b = record->parameters[4] > tint_threshold_1009a7b0
            ? static_cast<long double>(b) / record->parameters[4] : 1.0L;
        const auto ratio_rg = ratio_r > ratio_g ? ratio_r : ratio_g;
        opacity = color_byte((ratio_rg > ratio_b ? ratio_rg : ratio_b) * alpha);
        red = color_byte(r);
        green = color_byte(g);
        blue = color_byte(b);
    }
    return (opacity << 24) | (red << 16) | (green << 8) | blue;
}
} // namespace

// 10039AD0. Build the clipped optical-element triangle strip, bind its group texture, and submit it.
void __fastcall dxg_scene_draw_effect_record_10039ad0(DxgSceneEffectRecord* record, void*, const void* rectangle,
                                                     float x, float y, float strength, const DxgSceneVector* tint) {
    if (record->group_head && !record->resource) return;

    const auto left = read_at<SignedWord>(rectangle, 0);
    const auto top = read_at<SignedWord>(rectangle, 4);
    const auto width = inclusive_size(left, read_at<SignedWord>(rectangle, 8));
    const auto height = inclusive_size(top, read_at<SignedWord>(rectangle, 0x0c));
    const auto width_float = binary32(width);
    const auto extent = static_cast<long double>(width) * record->parameters[0];
    const auto extent_float = binary32(extent);
    const auto radius = extent * 0.5L;
    const auto scale = static_cast<long double>(record->parameters[1]);
    const auto center_x = (x * scale + 1.0L) * (static_cast<long double>(width_float) * 0.5L);
    const auto height_float = binary32(height);
    const auto center_y = binary32((1.0L - y * scale) * (static_cast<long double>(height_float) * 0.5L));
    const auto x0 = binary32(center_x - radius);
    const auto x1 = binary32(center_x + radius);
    auto y0 = binary32(center_y - radius);
    auto y1 = binary32(center_y + radius);
    if (!(x1 >= 0.0f) || !(y1 >= 0.0f) || !(x0 < width_float) || !(y0 < height_float)) return;

    const auto diffuse = diffuse_color(record, strength, tint);

    // The left edge is intentionally not clipped. Both vertical UV trims divide by the quad's width.
    float v0 = 0.0f;
    if (y0 < 0.0f) {
        v0 = binary32(-(static_cast<long double>(y0) / extent_float));
        y0 = 0.0f;
    }
    float u1 = 1.0f;
    long double right = x1;
    if (x1 >= width_float) {
        right = last_pixel(width);
        u1 = binary32(1.0L - (x1 - right) / extent_float);
    }
    float v1 = 1.0f;
    if (y1 >= height_float) {
        const auto bottom = binary32(last_pixel(height));
        v1 = binary32(1.0L - (static_cast<long double>(y1) - bottom) / extent_float);
        y1 = bottom;
    }

    // The left origin is rounded only for x0; x1 and both Y coordinates add the exact integer origin.
    const auto origin_left = binary32(left);
    const auto screen_left = static_cast<float>(static_cast<long double>(origin_left) + x0);
    const auto screen_right = static_cast<float>(static_cast<long double>(left) + right);
    const auto screen_top = static_cast<float>(static_cast<long double>(top) + y0);
    const auto screen_bottom = static_cast<float>(static_cast<long double>(top) + y1);
    auto& vertices = record_vertices_100aaf78;
    vertices[0].x = vertices[2].x = screen_left;
    vertices[1].x = vertices[3].x = screen_right;
    vertices[0].y = vertices[1].y = screen_top;
    vertices[2].y = vertices[3].y = screen_bottom;
    vertices[0].u = vertices[2].u = 0.0f;
    vertices[1].u = vertices[3].u = u1;
    vertices[0].v = vertices[1].v = v0;
    vertices[2].v = vertices[3].v = v1;
    for (auto& vertex : vertices) vertex.diffuse = diffuse;

    auto* const owner = record->group ? record->group : record;
    using ApplyTexture = void (__thiscall*)(DxgSceneEffectRecord*);
    read_at<ApplyTexture>(owner->methods, 4)(owner);

    constexpr Word fvf_xyzrhw_diffuse_tex1 = 0x144;
    if (!lock_dxg_batch_vertices_10052e90(sizeof(RecordVertex), fvf_xyzrhw_diffuse_tex1, 1, 0x800)) return;
    if (!lock_dxg_batch_indices_10052fd0(0x1800)) return;

    auto* const vertex_row = dxg_device_cache_head_100c56ac;
    const auto stride = read_at<Word>(vertex_row, 0);
    // The native REP MOVSD uses the cache's stride as a DWORD count (28 DWORDs for this format).
    std::memcpy(dxg_batch_vertex_data_100c4e84 + stride * dxg_batch_vertex_count_100c3270,
                vertices, stride * sizeof(Word));
    advance_used(vertex_row, vertex_used_offset);
    dxg_batch_vertex_count_100c3270 += vertex_total;

    auto* const indices = dxg_batch_index_data_100c4e8c + 2 * dxg_batch_index_count_100c56a8;
    for (std::uint16_t i = 0; i < vertex_total; ++i) std::memcpy(indices + 2 * i, &i, sizeof i);
    advance_used(dxg_device_cache_head_100c4e88, index_used_offset);
    dxg_batch_index_count_100c56a8 += vertex_total;
    constexpr Word triangle_strip = 5;
    draw_dxg_batch_indexed_100530c0(triangle_strip, 0, 0xffffffffu);
}

namespace {
constexpr unsigned mark_sample_bank = 0x4000, mark_tag_bank = 0x1c000;
constexpr unsigned mark_texture = 0x1d000, mark_active_list = 0x23e04;
constexpr unsigned mark_bounds = 8, mark_alpha = 0x28;
constexpr unsigned mark_expired = 0x2c, mark_count = 0x30, mark_indices = 0x34;
constexpr Word mark_vertex_size = 0x18, mark_fvf = 0x142; // XYZ, diffuse, one UV pair.
// The camera returns a pointer into a packed pose record.
struct [[gnu::packed, gnu::may_alias]] MarkCoordinate { float value; };
constexpr MarkCoordinate mark_fade_limit{82.0f};
constexpr float mark_inverse_limit = 0x1.8f9c18p-7f;
constexpr Word mark_full_alpha = 0x10000;

void set_mark_render_state(Word state, Word value) {
    call_member<8, SignedWord>(dxg_scene_render_state_100aaf3c, state, value);
}

void set_mark_stage_state(Word state, Word value) {
    call_member<0x0c, SignedWord>(dxg_scene_render_state_100aaf3c, 0, state, value);
}

// Ordered FCOM also raises the x87 invalid flag for a quiet NaN.
unsigned compare_mark_distance(long double left, const volatile MarkCoordinate& right) {
    const long double value = static_cast<long double>(right.value);
    if (left > value) return 0x0000u;
    if (left < value) return 0x0100u;
    if (left == value) return 0x4000u;
    return 0x4500u;
}

bool mark_greater(long double left, const volatile MarkCoordinate& right) {
    return (compare_mark_distance(left, right) & 0x4100u) == 0;
}

bool mark_less(long double left, const volatile MarkCoordinate& right) {
    return (compare_mark_distance(left, right) & 0x0500u) == 0x0100u;
}

long double scaled_mark_distance(const Byte* mark, const volatile MarkCoordinate* position, float scale) {
    const auto min_x = read_at<MarkCoordinate>(mark, mark_bounds);
    const auto min_y = read_at<MarkCoordinate>(mark, mark_bounds + 4);
    const auto max_x = read_at<MarkCoordinate>(mark, mark_bounds + 0x0c);
    const auto max_y = read_at<MarkCoordinate>(mark, mark_bounds + 0x10);

    // Only the X separation spills to binary32 before the maximum and the cutoff.
    MarkCoordinate dx{0.0f};
    if (mark_greater(min_x.value, position[0])) {
        dx.value = binary32(static_cast<long double>(min_x.value) - position[0].value);
    } else if (mark_greater(position[0].value, max_x)) {
        dx.value = binary32(static_cast<long double>(position[0].value) - max_x.value);
    }

    long double dy = 0.0L;
    if (mark_less(position[1].value, min_y)) {
        dy = static_cast<long double>(min_y.value) - position[1].value;
    } else if (mark_greater(position[1].value, max_y)) {
        dy = static_cast<long double>(position[1].value) - max_y.value;
    }
    return (mark_greater(dy, dx) ? dy : dx.value) * scale;
}

// 10034520. Reuse the locked spans, and update each source sample before copying it.
void __fastcall draw_dxg_track_mark_10034520(Byte* mark, void*, Byte* scratch) {
    const Word end_count = read_at<Word>(mark, mark_count);
    const Word expired = read_at<Word>(mark, mark_expired);
    if (end_count <= expired) return;
    const Word reserve = end_count - expired;
    if (reserve < 3u) return;
    if (!lock_dxg_batch_vertices_10052e90(mark_vertex_size, mark_fvf, 1, reserve)) return;
    if (!lock_dxg_batch_indices_10052fd0(reserve)) return;

    auto* const indices = dxg_batch_index_data_100c4e8c + 2u * dxg_batch_index_count_100c56a8;
    for (SignedWord i = 0; i < static_cast<SignedWord>(reserve); ++i)
        write_at(indices, 2u * static_cast<Word>(i), static_cast<std::uint16_t>(i));

    auto* const index_row = dxg_device_cache_head_100c4e88;
    const Word first = read_at<Word>(mark, mark_expired);
    write_at(index_row, index_used_offset, read_at<Word>(index_row, index_used_offset) + reserve);
    const Word end = read_at<Word>(mark, mark_count);
    dxg_batch_index_count_100c56a8 += reserve;

    if (first < end) {
        const Word alpha = read_at<Word>(mark, mark_alpha);
        auto* const vertex_row = dxg_device_cache_head_100c56ac;
        Word used = dxg_batch_vertex_count_100c3270;
        auto* index = mark + mark_indices + 2u * first;
        for (Word count = end - first; count; --count, index += 2) {
            const Word sample_index = read_at<std::uint16_t>(index, 0);
            auto* const sample = scratch + mark_sample_bank + mark_vertex_size * sample_index;
            const Word opacity = scratch[mark_tag_bank + sample_index] * alpha;
            sample[0x0f] = static_cast<Byte>(opacity >> 16);
            const Word stride = read_at<Word>(vertex_row, 0);
            std::memcpy(dxg_batch_vertex_data_100c4e84 + stride * used, sample, stride);
            write_at(vertex_row, vertex_used_offset, read_at<Word>(vertex_row, vertex_used_offset) + 1u);
            ++used;
        }
        dxg_batch_vertex_count_100c3270 = used;
    }
    draw_dxg_batch_indexed_100530c0(5, 0, 0xffffffffu);
}
} // namespace

// 100342C0. The receiver is the packed mark scratch at traversal scene +0xe8.
void __fastcall dxg_traversal_draw_extra_100342c0(Byte* scratch) {
    if (!read_at<void*>(scratch, mark_texture)) return;

    call_member<0x180>(dxg_active_renderer_100b5aa0);
    set_mark_render_state(14, 0);
    set_mark_render_state(23, 4);
    set_mark_render_state(47, 0);
    set_mark_render_state(27, 1);
    set_mark_render_state(19, 5);
    set_mark_render_state(20, 6);
    set_mark_render_state(15, 1);
    set_mark_stage_state(1, 4);
    set_mark_stage_state(2, 2);
    set_mark_stage_state(3, 0);
    set_mark_stage_state(4, 4);
    set_mark_stage_state(5, 2);
    set_mark_stage_state(6, 0);
    set_mark_render_state(137, 0);
    dxg_scene_apply_record_1003bd90(read_at<void*>(scratch, mark_texture), nullptr, 0, 0);

    const auto* const position = call_member<0x20, const volatile MarkCoordinate*>(dxg_scene_view_100c589c);
    auto* const active = scratch + mark_active_list;
    auto* mark = read_at<Byte*>(active, 0);
    const auto scale = read_at<float>(dxg_scene_view_100c589c, 8);
    for (; mark != active; mark = read_at<Byte*>(mark, 0)) {
        if (!portal_bounds_visible_10053b60(dxg_scene_scope_100c58a4, nullptr, mark + mark_bounds)) continue;
        const auto distance = scaled_mark_distance(mark, position, scale);
        if (!mark_less(distance, mark_fade_limit)) continue;
        const long double fade = ((mark_fade_limit.value - distance) * mark_inverse_limit) * mark_full_alpha;
        const auto alpha = static_cast<Word>(truncate_10085ce4(fade));
        write_at(mark, mark_alpha, static_cast<SignedWord>(alpha) > static_cast<SignedWord>(mark_full_alpha)
                                    ? mark_full_alpha : alpha);
        draw_dxg_track_mark_10034520(mark, nullptr, scratch);
    }
}

} // namespace nr::graphics
