#include "dxg_renderer_dispatch.h"
#include "dxg_scene_effect.h"
#include "core/x87_trig.h"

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
extern void* volatile dxg_scene_render_state_100aaf3c;
extern Byte dxg_device_cache_100c3678[0x2000];
extern Byte dxg_device_cache_100c4680[0x800];
extern Byte dxg_device_cache_100c4ea8[0x1000];
extern Byte* dxg_device_cache_head_100c3268;
extern Byte* dxg_device_cache_head_100c56ac;
extern Byte* dxg_device_cache_head_100c4e88;
extern Word dxg_device_cache_count_100c3264;
extern Word dxg_device_cache_count_100c4e90;
extern Word dxg_device_cache_count_100c56b4;

void __cdecl reset_dxg_texture_binding_1003bd60(int stage);
std::int64_t __cdecl truncate_10085ce4(long double value);
void* __fastcall dxg_scene_get_dimensions_10007ea0(void*);
Word __fastcall dxg_scene_suspend_device_10008c60(void*);
Word __fastcall dxg_scene_resume_device_10008c10(void*);
long double __cdecl dxg_crt_power_10085d10(long double, long double);
extern volatile Word dxg_frame_timing_100b6348[];

Word dxg_dynamic_vertex_ring_start_100c467c;
Word dxg_batch_vertex_count_100c3270;
Word dxg_batch_index_count_100c56a8;
Word dxg_batch_base_vertex_100c4e98;
Word dxg_batch_start_index_100c3258;
Byte* dxg_batch_vertex_data_100c4e84;
Byte* dxg_batch_index_data_100c4e8c;
Byte dxg_batch_vertex_locked_100c326c;
Byte dxg_batch_index_locked_100c4e94;

namespace {
constexpr double draw_threshold_1009a7b0 = 0.0001;
constexpr float direction_scale_10095518 = 100.0f;
constexpr float color_scale_10095234 = 255.0f;
constexpr unsigned glow_color_offset = 0x0c;
constexpr Word lock_no_overwrite = 0x1000;
constexpr Word lock_discard = 0x2000;
constexpr Word triangle_strip = 5;
constexpr Word dynamic_ring_half_slots = 256u;
constexpr Word dynamic_ring_total_slots = dynamic_ring_half_slots * 2u;
constexpr Word dynamic_vertex_capacity = 0x8000u;
constexpr Word static_vertex_capacity = 0x2000u;
constexpr Word dynamic_index_capacity = 0x20000u;
constexpr SignedWord static_vertex_slots = 0x800 / 0x10;

// IDirect3DDevice8 and its resource interfaces take the receiver on the stack.
constexpr unsigned create_vertex_buffer = 0x5c;
constexpr unsigned create_index_buffer = 0x60;
constexpr unsigned draw_indexed_primitive = 0x11c;
constexpr unsigned set_vertex_shader = 0x130;
constexpr unsigned set_stream_source = 0x14c;
constexpr unsigned set_indices = 0x154;
constexpr unsigned buffer_lock = 0x2c;
constexpr unsigned buffer_unlock = 0x30;

constexpr unsigned vertex_stride = 0;
constexpr unsigned vertex_format = 4;
constexpr unsigned vertex_buffer = 8;
constexpr unsigned vertex_count = 0x0c;
constexpr unsigned vertex_record_size = 0x10;
constexpr unsigned index_buffer = 0;
constexpr unsigned index_count = 4;
constexpr unsigned index_record_size = 8;

struct GlowVertex {
    float x, y, z, rhw;
    Word diffuse;
};
static_assert(sizeof(GlowVertex) == 0x14 && offsetof(GlowVertex, diffuse) == 0x10);
GlowVertex glow_vertices_100aafe8[4] = {
    {0.f, 0.f, 1.f, 1.f, 0xffffffffu}, {0.f, 0.f, 1.f, 1.f, 0xffffffffu},
    {0.f, 0.f, 1.f, 1.f, 0xffffffffu}, {0.f, 0.f, 1.f, 1.f, 0xffffffffu},
};

template<class T> T read_at(const void* object, unsigned offset = 0) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}
template<class T> void write_at(void* object, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}
template<unsigned Offset, class Result = void, class... Args>
Result method(void* object, Args... args) {
    using Call = Result (__thiscall*)(void*, Args...);
    return read_at<Call>(read_at<DxgSceneMethods>(object), Offset)(object, args...);
}
template<unsigned Offset, class... Args>
SignedWord com_status(void* object, Args... args) {
    using Call = SignedWord (__stdcall*)(void*, Args...);
    return read_at<Call>(read_at<DxgSceneMethods>(object), Offset)(object, args...);
}

void* context_from(DxgRenderer* renderer) {
    return read_at<void*>(renderer, 0x96a4);
}
void* device_from(void* context) {
    return context ? read_at<void*>(context, 0x32) : nullptr;
}
void* active_device() {
    return device_from(context_from(dxg_active_renderer_100b5aa0));
}

void set_render_state(Word state, Word value) {
    method<8>(dxg_scene_render_state_100aaf3c, state, value);
}
void set_stage_zero(Word state, Word value) {
    method<0x0c>(dxg_scene_render_state_100aaf3c, 0u, state, value);
}

Byte* view_base(void* view) { return view ? static_cast<Byte*>(view) - 4 : nullptr; }

// Draws leave the saved view in place even if a later check or device call fails.
// The caller, 1003AD50, restores it through 1003B330.
void save_view(DxgSceneEffect* effect, Byte* base) {
    effect->saved_view = 1;
    const auto* position = method<0x34, const void*>(base);
    std::memcpy(&effect->saved_position, position, sizeof effect->saved_position);
    method<8>(base, 0.f, 0.f, 0.f);
    method<0x0c>(base + 4);
}

float project_row(const Byte* row, long double x, long double y, long double z) {
    const auto mz = read_at<float>(row, 8) * z;
    const auto my = read_at<float>(row, 4) * y;
    const auto yz = mz + my;
    const auto mx = read_at<float>(row) * x;
    return static_cast<float>((yz + mx) + read_at<float>(row, 0x0c));
}

Word color_byte(long double value) {
    return static_cast<Word>(truncate_10085ce4(value * color_scale_10095234)) & 0xff;
}

Word primitive_count(Word type, Word indices) {
    switch (type) {
    case 1: return indices;
    case 2: return static_cast<Word>(static_cast<SignedWord>(indices) / 2);
    case 3: return indices >= 2u ? indices - 1u : 0u;
    case 4: return static_cast<Word>(static_cast<SignedWord>(indices) / 3);
    case 5:
    case 6: return indices >= 3u ? indices - 2u : 0u;
    default: return 0;
    }
}

struct SceneAngle {
    float sine, cosine;
};

SceneAngle sincos(float angle) {
    SceneAngle result;
    nr2003::core::binding_sincos(angle, result.cosine, result.sine);
    return result;
}
} // namespace

// 100607C0. Compute Y and Z before changing X in the in-place path.
void __cdecl dxg_scene_transform_direction_100607c0(DxgSceneVector* output, const float* matrix,
                                                   const DxgSceneVector* input) {
    const auto x = [&] {
        return static_cast<long double>(matrix[1]) * input->y +
               static_cast<long double>(matrix[2]) * input->z +
               static_cast<long double>(matrix[0]) * input->x;
    };
    const auto row = [&](unsigned offset) {
        return static_cast<long double>(matrix[offset + 1]) * input->y +
               static_cast<long double>(matrix[offset]) * input->x +
               static_cast<long double>(matrix[offset + 2]) * input->z;
    };
    if (output == input) {
        const auto y = row(3), z = row(6);
        output->x = static_cast<float>(x());
        output->y = static_cast<float>(y);
        output->z = static_cast<float>(z);
    } else {
        output->x = static_cast<float>(x());
        output->y = static_cast<float>(row(3));
        output->z = static_cast<float>(row(6));
    }
}

// 100609C0. The sine and cosine pairs are stored as floats before the products.
void __cdecl dxg_scene_rotation_matrix_100609c0(float* matrix, float yaw, float pitch, float roll) {
    const auto a = sincos(yaw);
    const auto b = sincos(pitch);
    const auto c = sincos(roll);
    const auto sb_sc = static_cast<long double>(c.sine) * b.sine;
    const auto sb_cc = static_cast<long double>(c.cosine) * b.sine;
    matrix[0] = static_cast<float>(static_cast<long double>(b.cosine) * a.cosine);
    matrix[1] = static_cast<float>(a.cosine * sb_sc - static_cast<long double>(c.cosine) * a.sine);
    matrix[2] = static_cast<float>(a.cosine * sb_cc + static_cast<long double>(c.sine) * a.sine);
    matrix[3] = static_cast<float>(static_cast<long double>(b.cosine) * a.sine);
    matrix[4] = static_cast<float>(sb_sc * a.sine + static_cast<long double>(c.cosine) * a.cosine);
    matrix[5] = static_cast<float>(sb_cc * a.sine - static_cast<long double>(c.sine) * a.cosine);
    matrix[6] = -b.sine;
    matrix[7] = static_cast<float>(static_cast<long double>(c.sine) * b.cosine);
    matrix[8] = static_cast<float>(static_cast<long double>(c.cosine) * b.cosine);
}

// 10038D00. Sample the open disk, then rotate and scale the accepted points.
void __fastcall dxg_scene_prepare_10038d00(DxgSceneEffect* effect) {
    constexpr float max_radius = 0x1.657184p-1f;
    constexpr std::int32_t max_grid = 32;
    method<0x2c>(effect);
    if (read_at<float>(effect, 0x18) > max_radius) write_at(effect, 0x18, max_radius);
    if (read_at<SignedWord>(effect, 0x1c) > max_grid) write_at(effect, 0x1c, max_grid);
    const auto grid = read_at<SignedWord>(effect, 0x1c);
    if (!read_at<Byte>(effect, 0x24) || grid <= 1 || !(read_at<float>(effect, 0x18) > 0.f)) {
        write_at(effect, 0x24, Byte{0});
        return;
    }

    struct GridPoint { float x, y; };
    GridPoint points[max_grid * max_grid];
    SignedWord count = 0;
    const float step = static_cast<float>(1.0L / (grid - 1));
    for (SignedWord y = 0; y < grid; ++y) {
        const auto u = static_cast<long double>(y) * step - 0.5L;
        const auto square = u * u;
        for (SignedWord x = 0; x < grid; ++x) {
            const auto v = static_cast<long double>(x) * step - 0.5L;
            if (v * v + square < 0.25L)
                points[count++] = {static_cast<float>(u), static_cast<float>(v)};
        }
    }
    if (!method<0x30, Word>(effect, count)) {
        write_at(effect, 0x24, Byte{0});
        return;
    }

    float matrix[9];
    dxg_scene_rotation_matrix_100609c0(matrix, read_at<float>(effect, 4), read_at<float>(effect, 8), 0.f);
    const DxgSceneVector forward{1.f, 0.f, 0.f};
    dxg_scene_transform_direction_100607c0(&effect->direction, matrix, &forward);
    for (SignedWord i = 0; i < count; ++i) {
        const auto a = sincos(static_cast<float>(static_cast<long double>(points[i].x) *
                                                 read_at<float>(effect, 0x18) * -0.5L));
        auto ray = DxgSceneVector{
            static_cast<float>(static_cast<long double>(a.cosine) - static_cast<long double>(a.sine) * 0.f),
            static_cast<float>(static_cast<long double>(a.sine) + static_cast<long double>(a.cosine) * 0.f),
            0.f};
        const auto b = sincos(static_cast<float>(static_cast<long double>(points[i].y) *
                                                 read_at<float>(effect, 0x18) * 0.5L));
        const float old_z = ray.z;
        ray.z = static_cast<float>(static_cast<long double>(b.cosine) * old_z -
                                   static_cast<long double>(b.sine) * ray.x);
        ray.x = static_cast<float>(static_cast<long double>(b.sine) * old_z +
                                   static_cast<long double>(b.cosine) * ray.x);
        DxgSceneVector rotated;
        dxg_scene_transform_direction_100607c0(&rotated, matrix, &ray);
        const DxgSceneVector point{
            static_cast<float>(static_cast<long double>(rotated.x) * 100.f),
            static_cast<float>(static_cast<long double>(rotated.y) * 100.f),
            static_cast<float>(static_cast<long double>(rotated.z) * 100.f)};
        method<0x34>(effect, i, &point);
    }
}

// 10039890. Divide the front-facing points and compact the open viewport.
void __fastcall project_dxg_scene_points_10039890(DxgScenePoints* points, void*, void* base) {
    if (!base || !points->samples || !points->projected) return;
    auto* view = static_cast<Byte*>(base) + 4;
    const auto* matrix = method<0x14, const float*>(view);
    const auto count = points->sample_count;
    for (SignedWord i = 0; i < count; ++i) {
        const auto& p = points->samples[i];
        const auto mul = [&](unsigned j, float value) { return static_cast<long double>(matrix[j]) * value; };
        points->projected[i] = {
            static_cast<float>(((mul(3, p.w) + mul(1, p.y)) + mul(0, p.x)) + mul(2, p.z)),
            static_cast<float>(((mul(7, p.w) + mul(6, p.z)) + mul(4, p.x)) + mul(5, p.y)),
            static_cast<float>(((mul(11, p.w) + mul(9, p.y)) + mul(10, p.z)) + mul(8, p.x)),
            static_cast<float>(((mul(14, p.z) + mul(12, p.x)) + mul(15, p.w)) + mul(13, p.y)),
        };
    }
    points->visible_count = 0;
    const auto near_plane = *method<0x34, const float*>(view);
    for (SignedWord i = 0; i < points->sample_count; ++i) {
        auto& p = points->projected[i];
        if (!(p.w > near_plane)) continue;
        const auto inverse = 1.0L / p.w;
        p = {static_cast<float>(p.x * inverse), static_cast<float>(p.y * inverse),
             static_cast<float>(p.z * inverse), static_cast<float>(p.w * inverse)};
        if (p.x > -1.f && p.x < 1.f && p.y > -1.f && p.y < 1.f)
            points->projected[points->visible_count++] = p;
    }
}

namespace {
struct LockedBackBuffer { SignedWord pitch; Byte* bytes; };
using SurfaceFormatSlot = const DxgSurfaceFormat* const volatile*;

SurfaceFormatSlot surface_format(void* context) {
    return static_cast<SurfaceFormatSlot>(find_dxg_surface_format_1003a0b0(read_at<Word>(context, 0x5e)));
}

SignedWord project_scene_pixels(DxgSceneEffect* effect, Byte* base, void* context,
                                DxgSurfacePosition* positions) {
    const auto saved = *method<0x34, const DxgSceneVector*>(base);
    auto* const original_view = base + 4;
    method<8>(base, 0.f, 0.f, 0.f);
    method<0x0c>(original_view);
    project_dxg_scene_points_10039890(&effect->points, nullptr, base);
    method<8>(base, saved.x, saved.y, saved.z);
    method<0x0c>(original_view);

    struct Rect { SignedWord left, top, right, bottom; };
    const auto* rect = method<0x40, const Rect*>(original_view);
    const auto half_extent = [](SignedWord low, SignedWord high) {
        const auto width = static_cast<SignedWord>(static_cast<Word>(high) - static_cast<Word>(low) + 1);
        return static_cast<float>(static_cast<long double>(width) * 0.5L);
    };
    const auto left = rect->left, top = rect->top;
    const auto half_width = half_extent(left, rect->right);
    const auto half_height = half_extent(top, rect->bottom);
    auto* const dimensions = dxg_scene_get_dimensions_10007ea0(context);
    const auto width = method<0, SignedWord>(dimensions);
    const auto height = method<4, SignedWord>(dimensions);

    SignedWord count = 0;
    const auto visible = effect->points.visible_count;
    const auto* projected = effect->points.projected;
    for (SignedWord i = 0; i < visible; ++i) {
        const auto x = static_cast<SignedWord>(truncate_10085ce4((projected[i].x + 1.0L) * half_width + left));
        const auto y = static_cast<SignedWord>(truncate_10085ce4((1.0L - projected[i].y) * half_height + top));
        if (x >= 0 && x < width && y >= 0 && y < height)
            positions[count++] = {static_cast<Word>(x), static_cast<Word>(y)};
    }
    return count;
}

long double channel_match(long double value, bool& matched) {
    constexpr float inner_low = 0x1.f0a3d8p-1f, inner_high = 0x1.051eb8p+0f;
    constexpr float outer_low = 0x1.ccccccp-1f, outer_high = 0x1.0cccccp+0f;
    if (value >= inner_low && value <= inner_high) return 1.0L;
    value *= value < inner_low ? 0x1.07eae2p+0f : 0x1.f5f5f6p-1f;
    if (!(value > outer_low && value < outer_high)) {
        matched = false;
        return 0.0L;
    }
    return value < 1.0L ? (value - outer_low) * 0x1.3ffffcp+3f
                        : (outer_high - value) * 0x1.400014p+4f;
}

struct ChannelReference {
    bool invert;
    float reciprocal;
    explicit ChannelReference(float tint)
        : invert(tint < 0x1.a36e2ep-14f),
          reciprocal(invert ? 0.f : static_cast<float>(1.0L / (static_cast<long double>(tint) * 255.f))) {}
    long double normalize(Byte channel) const {
        return invert ? 1.0L - static_cast<long double>(channel) * 0x1.010102p-8f
                      : static_cast<long double>(channel) * reciprocal;
    }
};

Word measure_scene_colors(DxgSceneEffect* effect, const DxgSurfacePixel* pixels, SignedWord count, float samples) {
    const ChannelReference red(read_at<float>(effect, 0x0c));
    const ChannelReference green(read_at<float>(effect, 0x10));
    const ChannelReference blue(read_at<float>(effect, 0x14));
    long double total = 0.0L;
    Word matches = 0;
    for (SignedWord i = 0; i < count; ++i) {
        bool matched = true;
        const auto r = channel_match(red.normalize(pixels[i].red), matched);
        const auto g = channel_match(static_cast<float>(green.normalize(pixels[i].green)), matched);
        const auto b = channel_match(static_cast<float>(blue.normalize(pixels[i].blue)), matched);
        total += (b * g) * r;
        matches += matched;
    }
    const auto strength = total / samples;
    effect->target_intensity = static_cast<float>(strength > 1.0L ? 1.0L : strength);
    return matches;
}
} // namespace

// 1003A100. Project with the camera position cleared, then paint valid back-buffer pixels.
void __fastcall dxg_scene_draw_mask_1003a100(DxgSceneEffect* effect) {
    auto* view = dxg_scene_view_100c589c;
    auto* const base = view_base(view);
    auto* const renderer = dxg_active_renderer_100b5aa0;
    auto* context = renderer ? method<0x210, void*>(renderer) : nullptr;
    if (renderer) view = dxg_scene_view_100c589c;
    if (!effect->points.samples || !effect->points.projected || !context || !base ||
        !method<0x4c, Byte>(view)) return;
    DxgSurfacePosition positions[1024];
    const auto count = project_scene_pixels(effect, base, context, positions);
    if (!count) return;

    void* surface;
    if (com_status<0x40>(active_device(), 0u, 0u, &surface) < 0 || !surface) return;
    dxg_scene_suspend_device_10008c60(context);
    LockedBackBuffer locked{};
    if (com_status<0x24>(surface, &locked, static_cast<const void*>(nullptr), 0x800u) >= 0) {
        const auto* slot = surface_format(context);
        if (locked.bytes && locked.pitch > 0 && slot) {
            const DxgSurfacePixel black{0, 0, 0, 255};
            const DxgSurfaceBatch batch{nullptr, positions, count};
            (*slot)->fill_many(locked.bytes, static_cast<Word>(locked.pitch), &batch, &black);
        }
        com_status<0x28>(surface);
    }
    dxg_scene_resume_device_10008c10(context);
}

// 10039090. Round the age before power and keep the result extended through the blend.
void __fastcall dxg_scene_update_intensity_10039090(DxgSceneEffect* effect, void*, Word frame_key) {
    const auto frequency = __builtin_bit_cast(float, static_cast<Word>(dxg_frame_timing_100b6348[0]));
    if (!(frequency > 0.f)) {
        effect->intensity = 0.f;
        return;
    }
    const float step = static_cast<float>(1.0L / frequency);
    if (effect->frame_key != frame_key) {
        effect->frame_key = frame_key;
        effect->frame_age = 0.f;
    }
    const float age = static_cast<float>(static_cast<long double>(step) + effect->frame_age);
    effect->frame_age = age;
    auto weight = dxg_crt_power_10085d10(0.5L, static_cast<long double>(age) * 32.f);
    const volatile float fast = static_cast<float>(weight);
    if (!(weight > 0x1.0624dep-10f)) {
        const float mix = static_cast<float>(weight * 0x1.f3fffep+9f);
        const auto slow = dxg_crt_power_10085d10(0.5L, static_cast<long double>(step) * 4.f);
        weight = (1.0L - mix) * slow + static_cast<long double>(mix) * fast;
    }
    effect->intensity = static_cast<float>((1.0L - weight) * effect->target_intensity + weight * effect->intensity);
}

// 1003A390. Read the visible colors and use the match count as the intensity frame key.
void __fastcall dxg_scene_measure_1003a390(DxgSceneEffect* effect) {
    auto* view = dxg_scene_view_100c589c;
    effect->target_intensity = 0.f;
    auto* const base = view_base(view);
    auto* const renderer = dxg_active_renderer_100b5aa0;
    auto* context = renderer ? method<0x210, void*>(renderer) : nullptr;
    if (renderer) view = dxg_scene_view_100c589c;
    const float samples = static_cast<float>(effect->points.sample_count);
    if (!read_at<Byte>(effect, 0x24) ||
        !(effect->flare_strength > draw_threshold_1009a7b0 || effect->glow_strength > draw_threshold_1009a7b0) ||
        !(samples > 0.f) ||
        !(read_at<float>(effect, 0x0c) >= 0.f && read_at<float>(effect, 0x10) >= 0.f &&
          read_at<float>(effect, 0x14) >= 0.f) ||
        !effect->points.samples || !effect->points.projected || !context || !base ||
        !method<0x4c, Byte>(view)) return dxg_scene_update_intensity_10039090(effect, nullptr, 0);

    DxgSurfacePosition positions[1024];
    const auto count = project_scene_pixels(effect, base, context, positions);
    if (!count) return dxg_scene_update_intensity_10039090(effect, nullptr, 0);
    void* surface;
    // An unavailable back buffer skips smoothing; a failed lock does not.
    if (com_status<0x40>(active_device(), 0u, 0u, &surface) < 0 || !surface) return;

    dxg_scene_suspend_device_10008c60(context);
    LockedBackBuffer locked{};
    Word matches = 0;
    if (com_status<0x24>(surface, &locked, static_cast<const void*>(nullptr), 0x810u) >= 0) {
        const auto* slot = surface_format(context);
        const auto* rect = method<0x40, const void*>(base + 4);
        if (locked.bytes && locked.pitch > 0 && slot && rect) {
            DxgSurfacePixel colors[1024];
            const DxgSurfaceBatch batch{colors, positions, count};
            (*slot)->read_many(locked.bytes, static_cast<Word>(locked.pitch), &batch);
            matches = measure_scene_colors(effect, colors, count, samples);
        }
        com_status<0x28>(surface);
    }
    dxg_scene_resume_device_10008c10(context);
    dxg_scene_update_intensity_10039090(effect, nullptr, matches);
}

// 10053730. Recycle the unused half using D3DLOCK_DISCARD so D3D9/DX12/VK do not stall.
void __cdecl rotate_dxg_batch_caches_10053730() {
    if (dxg_batch_vertex_locked_100c326c) {
        if (auto* const vb = read_at<void*>(dxg_device_cache_head_100c56ac, vertex_buffer))
            com_status<buffer_unlock>(vb);
        dxg_batch_vertex_locked_100c326c = 0;
    }
    if (dxg_batch_index_locked_100c4e94) {
        if (auto* const ib = read_at<void*>(dxg_device_cache_head_100c4e88, index_buffer))
            com_status<buffer_unlock>(ib);
        dxg_batch_index_locked_100c4e94 = 0;
    }

    dxg_dynamic_vertex_ring_start_100c467c += dynamic_ring_half_slots;
    if (dxg_dynamic_vertex_ring_start_100c467c >= dynamic_ring_total_slots)
        dxg_dynamic_vertex_ring_start_100c467c = 0;
    auto* row = dxg_device_cache_100c3678 + vertex_record_size * dxg_dynamic_vertex_ring_start_100c467c;
    auto* const vb_end = row + vertex_record_size * dynamic_ring_half_slots;
    dxg_device_cache_head_100c56ac = row;

    for (; row < vb_end; row += vertex_record_size) {
        auto* const buffer = read_at<void*>(row, vertex_buffer);
        if (!buffer) break;
        const auto count = read_at<Word>(row, vertex_count);
        if (!count) continue;
        void* data = nullptr;
        if (com_status<buffer_lock>(buffer, 0u, 0u, &data, lock_discard) >= 0) {
            com_status<buffer_unlock>(buffer);
        }
        write_at(row, vertex_count, 0u);
    }

    row = dxg_device_cache_100c4ea8 + index_record_size * dxg_dynamic_vertex_ring_start_100c467c;
    auto* const ib_end = row + index_record_size * dynamic_ring_half_slots;
    dxg_device_cache_head_100c4e88 = row;
    for (; row < ib_end; row += index_record_size) {
        auto* const buffer = read_at<void*>(row, index_buffer);
        if (!buffer) break;
        if (read_at<Word>(row, index_count)) {
            void* data = nullptr;
            if (com_status<buffer_lock>(buffer, 0u, 0u, &data, lock_discard) >= 0) {
                com_status<buffer_unlock>(buffer);
            }
            write_at(row, index_count, 0u);
        }
    }
}

// 100537D0. Dynamic buffers use 32768-vertex capacity; static buffers keep 8192 for int16_t captures.
Byte __cdecl create_dxg_batch_vertex_buffer_100537d0(Byte* row, Word stride, Word format, Byte dynamic) {
    constexpr Word write_only = 8, dynamic_usage = 0x200, software_processing = 0x10;
    Word usage = dynamic ? write_only | dynamic_usage : write_only;
    auto* const context = context_from(dxg_active_renderer_100b5aa0);
    if (read_at<Word>(context, 0x8e) != 0x40) usage |= software_processing;
    const Word capacity = dynamic ? dynamic_vertex_capacity : static_vertex_capacity;
    if (com_status<create_vertex_buffer>(device_from(context), stride * capacity, usage, format,
                                         dynamic ? 0u : 1u, row + vertex_buffer) < 0) return 0;
    write_at(row, vertex_format, format);
    write_at(row, vertex_stride, stride);
    write_at(row, vertex_count, 0u);
    return 1;
}

// 10053850. Allocate 131072 16-bit indices (256 KB) in the default pool.
Byte __cdecl create_dxg_batch_index_buffer_10053850(Byte* row) {
    if (com_status<create_index_buffer>(active_device(), dynamic_index_capacity * 2u, 0x208u, 0x65u, 0u, row) < 0)
        return 0;
    write_at(row, index_count, 0u);
    return 1;
}

// 10052E90. Select a compatible dynamic vertex buffer, bind it, and lock the next span.
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word stride, Word format, Byte bind_format, Word reserve) {
    if (dxg_batch_vertex_locked_100c326c) {
        if (auto* const vb = read_at<void*>(dxg_device_cache_head_100c56ac, vertex_buffer))
            com_status<buffer_unlock>(vb);
        dxg_batch_vertex_locked_100c326c = 0;
    }
    if (!stride || reserve > dynamic_vertex_capacity) {
        dxg_batch_vertex_count_100c3270 = 0;
        return 0;
    }
    if (reserve == 0u) reserve = 1u;

    auto* const half_begin = dxg_device_cache_100c3678 + vertex_record_size * dxg_dynamic_vertex_ring_start_100c467c;
    auto* const half_end = half_begin + vertex_record_size * dynamic_ring_half_slots;
    auto* row = dxg_device_cache_head_100c56ac;
    const auto limit = static_cast<SignedWord>(dynamic_vertex_capacity - reserve);
    const auto fits = [=](const Byte* entry) {
        return entry >= half_begin && entry < half_end &&
               read_at<void*>(entry, vertex_buffer) != nullptr &&
               read_at<SignedWord>(entry, vertex_count) <= limit &&
               read_at<Word>(entry, vertex_stride) == stride && read_at<Word>(entry, vertex_format) == format;
    };
    Word lock_flags = lock_no_overwrite;
    if (!fits(row)) {
        row = half_begin;
        Byte* matching_full = nullptr;
        while (row < half_end && read_at<void*>(row, vertex_buffer) && !fits(row)) {
            if (!matching_full && read_at<Word>(row, vertex_stride) == stride &&
                read_at<Word>(row, vertex_format) == format) {
                matching_full = row;
            }
            row += vertex_record_size;
        }
        if (row >= half_end) {
            // Active half is full: recycle a matching VB in-place via D3DLOCK_DISCARD instead of walking OOB.
            if (!matching_full) {
                dxg_batch_vertex_count_100c3270 = 0;
                return 0;
            }
            row = matching_full;
            write_at(row, vertex_count, 0u);
            lock_flags = lock_discard;
        } else if (!read_at<void*>(row, vertex_buffer)) {
            if (!create_dxg_batch_vertex_buffer_100537d0(row, stride, format, 1)) {
                dxg_batch_vertex_count_100c3270 = 0;
                return 0;
            }
            ++dxg_device_cache_count_100c3264;
        }
        dxg_device_cache_head_100c56ac = row;
    }

    if (com_status<set_stream_source>(active_device(), 0u, read_at<void*>(row, vertex_buffer), stride) < 0) {
        dxg_batch_vertex_count_100c3270 = 0;
        return 0;
    }
    if (bind_format) {
        auto* const renderer = dxg_active_renderer_100b5aa0;
        if (read_at<Word>(renderer, 0x35) != format) {
            // The native cache updates even when SetVertexShader returns a failure.
            com_status<set_vertex_shader>(read_at<void*>(context_from(renderer), 0x32), format);
            write_at(renderer, 0x35, format);
        }
    }

    row = dxg_device_cache_head_100c56ac;
    const auto cur_count = read_at<Word>(row, vertex_count);
    const auto offset = cur_count * read_at<Word>(row, vertex_stride);
    const auto lock_bytes = (lock_flags == lock_discard) ? 0u : stride * reserve;
    dxg_batch_vertex_data_100c4e84 = nullptr;
    if (com_status<buffer_lock>(read_at<void*>(row, vertex_buffer), offset, lock_bytes,
                                &dxg_batch_vertex_data_100c4e84, lock_flags) < 0 || !dxg_batch_vertex_data_100c4e84) {
        dxg_batch_vertex_count_100c3270 = 0;
        return 0;
    }
    dxg_batch_vertex_count_100c3270 = 0;
    dxg_batch_base_vertex_100c4e98 = cur_count;
    dxg_batch_vertex_locked_100c326c = 1;
    return 1;
}

// 100531C0 uses a strict reserve limit and bounds-checks the static vertex table.
Byte __cdecl select_dxg_static_vertices_100531c0(Word stride, Word format, Word reserve) {
    const auto count = static_cast<SignedWord>(dxg_device_cache_count_100c56b4);
    const auto limit = static_cast<SignedWord>(static_vertex_capacity - reserve);
    auto* row = dxg_device_cache_100c4680;
    SignedWord index = 0;
    for (; index < count && index < static_vertex_slots; ++index, row += vertex_record_size) {
        if (read_at<SignedWord>(row, vertex_count) < limit &&
            read_at<Word>(row, vertex_stride) == stride && read_at<Word>(row, vertex_format) == format) break;
    }
    if (index == count) {
        if (index >= static_vertex_slots) return 0;
        ++dxg_device_cache_count_100c56b4;
        if (!create_dxg_batch_vertex_buffer_100537d0(row, stride, format, 0)) return 0;
    }
    dxg_device_cache_head_100c3268 = row;
    dxg_batch_base_vertex_100c4e98 = read_at<Word>(row, vertex_count);
    dxg_batch_vertex_count_100c3270 = 0;
    return 1;
}

// 10053240 only advances the live cursor after a successful unlock.
Byte __cdecl upload_dxg_static_vertices_10053240(const Byte* source, Word count) {
    auto* const row = dxg_device_cache_head_100c3268;
    const auto stride = read_at<Word>(row, vertex_stride);
    const auto bytes = stride * count;
    const auto offset = stride * read_at<Word>(row, vertex_count);
    void* data;
    if (com_status<buffer_lock>(read_at<void*>(row, vertex_buffer), offset, bytes, &data, 0u) < 0) return 0;
    if (bytes) std::memcpy(data, source, bytes);
    if (com_status<buffer_unlock>(read_at<void*>(dxg_device_cache_head_100c3268, vertex_buffer)) < 0) return 0;
    auto* const current = dxg_device_cache_head_100c3268;
    write_at(current, vertex_count, read_at<Word>(current, vertex_count) + count);
    dxg_batch_vertex_count_100c3270 += count;
    return 1;
}

// 100532D0 stores two short words and the current row, not the COM buffer.
Byte __cdecl capture_dxg_static_vertices_100532d0(void* capture) {
    write_at(capture, 0, static_cast<std::uint16_t>(dxg_batch_base_vertex_100c4e98));
    write_at(capture, 2, static_cast<std::uint16_t>(dxg_batch_vertex_count_100c3270));
    write_at(capture, 4, dxg_device_cache_head_100c3268);
    return 1;
}

Byte __cdecl bind_dxg_static_vertices_10053430(const void* capture, Byte bind_format) {
    const auto* row = read_at<const Byte*>(capture, 4);
    if (com_status<set_stream_source>(active_device(), 0u, read_at<void*>(row, vertex_buffer),
                                      read_at<Word>(row, vertex_stride)) < 0) return 0;
    if (bind_format) {
        row = read_at<const Byte*>(capture, 4);
        auto* const renderer = dxg_active_renderer_100b5aa0;
        const auto format = read_at<Word>(row, vertex_format);
        if (read_at<Word>(renderer, 0x35) != format) {
            com_status<set_vertex_shader>(read_at<void*>(context_from(renderer), 0x32), format);
            write_at(renderer, 0x35, format);
        }
    }
    dxg_batch_vertex_count_100c3270 = static_cast<Word>(read_at<std::int16_t>(capture, 2));
    dxg_batch_base_vertex_100c4e98 = static_cast<Word>(read_at<std::int16_t>(capture, 0));
    return 1;
}

// 10052FD0. Use the vertex span's base index and advance the index cache only when full.
Byte __cdecl lock_dxg_batch_indices_10052fd0(Word reserve) {
    auto unlock_on_fail = [&]() -> Byte {
        if (dxg_batch_vertex_locked_100c326c) {
            if (auto* const vb = read_at<void*>(dxg_device_cache_head_100c56ac, vertex_buffer))
                com_status<buffer_unlock>(vb);
            dxg_batch_vertex_locked_100c326c = 0;
        }
        dxg_batch_index_count_100c56a8 = 0;
        return 0;
    };

    if (dxg_batch_index_locked_100c4e94) {
        if (auto* const ib = read_at<void*>(dxg_device_cache_head_100c4e88, index_buffer))
            com_status<buffer_unlock>(ib);
        dxg_batch_index_locked_100c4e94 = 0;
    }
    if (reserve > dynamic_index_capacity) return unlock_on_fail();
    if (reserve == 0u) reserve = 1u;

    auto* const half_begin = dxg_device_cache_100c4ea8 + index_record_size * dxg_dynamic_vertex_ring_start_100c467c;
    auto* const half_end = half_begin + index_record_size * dynamic_ring_half_slots;
    auto* row = dxg_device_cache_head_100c4e88;
    if (row < half_begin || row >= half_end) {
        row = half_begin;
        dxg_device_cache_head_100c4e88 = row;
    }

    Word lock_flags = lock_no_overwrite;
    if (!read_at<void*>(row, index_buffer)) {
        if (!create_dxg_batch_index_buffer_10053850(row)) return unlock_on_fail();
        row = dxg_device_cache_head_100c4e88;
    } else if (read_at<SignedWord>(row, index_count) > static_cast<SignedWord>(dynamic_index_capacity - reserve)) {
        auto* next_row = row + index_record_size;
        if (next_row >= half_end) {
            // Active half is full: recycle first IB in this half via D3DLOCK_DISCARD instead of walking OOB.
            row = half_begin;
            dxg_device_cache_head_100c4e88 = row;
            write_at(row, index_count, 0u);
            lock_flags = lock_discard;
        } else {
            dxg_device_cache_head_100c4e88 = next_row;
            if (!read_at<void*>(next_row, index_buffer)) {
                if (!create_dxg_batch_index_buffer_10053850(next_row)) {
                    dxg_device_cache_head_100c4e88 = row;
                    return unlock_on_fail();
                }
                ++dxg_device_cache_count_100c4e90;
            }
            row = dxg_device_cache_head_100c4e88;
        }
    }

    if (com_status<set_indices>(active_device(), read_at<void*>(row, index_buffer), dxg_batch_base_vertex_100c4e98) < 0)
        return unlock_on_fail();
    row = dxg_device_cache_head_100c4e88;
    const auto cur_count = read_at<Word>(row, index_count);
    const auto lock_bytes = (lock_flags == lock_discard) ? 0u : 2u * reserve;
    dxg_batch_index_data_100c4e8c = nullptr;
    if (com_status<buffer_lock>(read_at<void*>(row, index_buffer), 2u * cur_count, lock_bytes,
                                &dxg_batch_index_data_100c4e8c, lock_flags) < 0 || !dxg_batch_index_data_100c4e8c)
        return unlock_on_fail();
    dxg_batch_index_count_100c56a8 = 0;
    dxg_batch_start_index_100c3258 = cur_count;
    dxg_batch_index_locked_100c4e94 = 1;
    return 1;
}

// 100530C0. Unlock in order, then skip degenerate/empty draws safely.
Byte __cdecl draw_dxg_batch_indexed_100530c0(Word type, Word first_index, Word indices) {
    if (indices == 0xffffffffu) indices = dxg_batch_index_count_100c56a8;
    first_index += dxg_batch_start_index_100c3258;
    if (dxg_batch_vertex_locked_100c326c) {
        if (com_status<buffer_unlock>(read_at<void*>(dxg_device_cache_head_100c56ac, vertex_buffer)) < 0) return 0;
        dxg_batch_vertex_locked_100c326c = 0;
    }
    if (dxg_batch_index_locked_100c4e94) {
        if (com_status<buffer_unlock>(read_at<void*>(dxg_device_cache_head_100c4e88, index_buffer)) < 0) return 0;
        dxg_batch_index_locked_100c4e94 = 0;
    }
    const Word prims = primitive_count(type, indices);
    if (!dxg_batch_vertex_count_100c3270 || !prims) return 1;
    return com_status<draw_indexed_primitive>(active_device(), type, 0u, dxg_batch_vertex_count_100c3270,
                                              first_index, prims) >= 0;
}

// 1003B1C0. Set up the shared state once, then set the blend mode for each draw.
void __fastcall dxg_scene_set_draw_state_1003b1c0(DxgSceneEffect* effect, void*, Byte additive) {
    if (!effect->draw_state) {
        effect->draw_state = 1;
        method<0x180>(dxg_active_renderer_100b5aa0);
        set_render_state(14, 0);
        set_render_state(30, 0);
        set_render_state(7, 0);
        set_render_state(22, 1);
        set_stage_zero(1, 4);
        set_stage_zero(2, 2);
        set_stage_zero(3, 0);
        set_render_state(27, 1);
        set_render_state(137, 0);
        set_render_state(136, 0);
        set_render_state(15, 0);
        set_render_state(28, 0);
    }
    if (additive) {
        set_stage_zero(4, 2);
        set_render_state(19, 2);
        set_render_state(20, 2);
    } else {
        set_stage_zero(4, 4);
        set_stage_zero(5, 2);
        set_stage_zero(6, 0);
        set_render_state(19, 5);
        set_render_state(20, 6);
    }
}

// 1003AD90. Project the direction, reset all records, then dispatch the selected modes.
void __fastcall dxg_scene_draw_flares_1003ad90(DxgSceneEffect* effect) {
    const volatile float scale = static_cast<float>(static_cast<long double>(effect->flare_strength) * effect->intensity);
    if (!effect->records || !(scale > draw_threshold_1009a7b0)) return;
    auto* view = dxg_scene_view_100c589c;
    if (!view || !method<0x4c, Byte>(view)) return;
    auto* const base = view_base(dxg_scene_view_100c589c);
    if (!effect->saved_view) save_view(effect, base);
    view = base + 4;

    const auto* matrix = method<0x14, const Byte*>(view);
    const auto& direction = effect->direction;
    const auto x = static_cast<long double>(direction.x) * direction_scale_10095518;
    const auto y = static_cast<long double>(direction.y) * direction_scale_10095518;
    const auto z = static_cast<long double>(direction.z) * direction_scale_10095518;
    const float projected_x = project_row(matrix, x, y, z);
    const float projected_y = project_row(matrix + 0x10, x, y, z);
    const float projected_w = project_row(matrix + 0x30, x, y, z);
    const float near_w = read_at<float>(method<0x34, const void*>(view));
    const auto* rect = method<0x40, const void*>(view);
    if (!rect || !(projected_w > near_w)) return;

    const auto inv_w = 1.0L / projected_w;
    const auto ndc_x = static_cast<float>(projected_x * inv_w);
    const auto ndc_y = static_cast<float>(projected_y * inv_w);
    auto* const first = effect->first_record;
    for (auto* record = first; record; record = record->next) record->applied = 0;
    for (auto* record = first; record; record = record->next) {
        if (record->mode == (effect->mode ? 2 : 1)) continue;
        dxg_scene_set_draw_state_1003b1c0(effect, nullptr, record->enabled);
        const auto* const color = reinterpret_cast<const DxgSceneVector*>(
            reinterpret_cast<const Byte*>(effect) + glow_color_offset);
        method<0>(record, rect, ndc_x, ndc_y, static_cast<float>(scale), color);
    }
}

// 1003AF60. Fill the native XYZRHW/diffuse triangle strip and submit it through D3D8.
void __fastcall dxg_scene_draw_glow_1003af60(DxgSceneEffect* effect) {
    auto* view = dxg_scene_view_100c589c;
    const volatile float scale = static_cast<float>(static_cast<long double>(effect->glow_strength) * effect->intensity);
    if (!view) return;
    const auto* rect = method<0x40, const void*>(view);
    if (!rect || !(scale > draw_threshold_1009a7b0)) return;
    view = dxg_scene_view_100c589c;
    if (!view || !method<0x4c, Byte>(view)) return;

    const auto width = read_at<Word>(rect, 8) - read_at<Word>(rect) + 1;
    const auto height = read_at<Word>(rect, 0x0c) - read_at<Word>(rect, 4) + 1;
    const auto alpha = color_byte(scale);
    const auto red = color_byte(read_at<float>(effect, glow_color_offset));
    const auto green = color_byte(read_at<float>(effect, glow_color_offset + 4));
    const auto blue = color_byte(read_at<float>(effect, glow_color_offset + 8));
    const auto diffuse = (alpha << 24) | (red << 16) | (green << 8) | blue;

    if (!effect->saved_view) save_view(effect, view_base(dxg_scene_view_100c589c));
    dxg_scene_set_draw_state_1003b1c0(effect, nullptr, 0);
    const auto left = read_at<Word>(rect);
    const auto top = read_at<Word>(rect, 4);
    const auto right = static_cast<SignedWord>(left + width - 1);
    const auto bottom = static_cast<SignedWord>(top + height - 1);
    const auto x0 = static_cast<float>(static_cast<SignedWord>(left));
    const auto y0 = static_cast<float>(static_cast<SignedWord>(top));
    // The right coordinate is stored once as binary32 and then reused.
    glow_vertices_100aafe8[0].x = x0;
    glow_vertices_100aafe8[0].y = y0;
    for (auto& vertex : glow_vertices_100aafe8) vertex.diffuse = diffuse;
    const auto x1 = static_cast<float>(right);
    glow_vertices_100aafe8[1].x = x1;
    glow_vertices_100aafe8[1].y = y0;
    glow_vertices_100aafe8[3].x = x1;
    glow_vertices_100aafe8[2].x = x0;
    const auto y1 = static_cast<float>(bottom);
    glow_vertices_100aafe8[2].y = y1;
    glow_vertices_100aafe8[3].y = y1;

    reset_dxg_texture_binding_1003bd60(0);
    constexpr Word fvf_xyzrhw_diffuse = 0x44;
    if (!lock_dxg_batch_vertices_10052e90(sizeof(GlowVertex), fvf_xyzrhw_diffuse, 1, 0x800)) return;
    if (!lock_dxg_batch_indices_10052fd0(0x1800)) return;

    auto* const vertices = dxg_device_cache_head_100c56ac;
    const auto stride = read_at<Word>(vertices, vertex_stride);
    constexpr Word vertex_total = 4;
    std::memcpy(dxg_batch_vertex_data_100c4e84 + stride * dxg_batch_vertex_count_100c3270,
                glow_vertices_100aafe8, stride * vertex_total);
    write_at(vertices, vertex_count, read_at<Word>(vertices, vertex_count) + vertex_total);
    dxg_batch_vertex_count_100c3270 += vertex_total;
    auto* const indices = dxg_batch_index_data_100c4e8c + 2 * dxg_batch_index_count_100c56a8;
    for (std::uint16_t i = 0; i < vertex_total; ++i) write_at(indices, 2 * i, i);
    auto* const index_entry = dxg_device_cache_head_100c4e88;
    write_at(index_entry, index_count, read_at<Word>(index_entry, index_count) + vertex_total);
    dxg_batch_index_count_100c56a8 += vertex_total;
    draw_dxg_batch_indexed_100530c0(triangle_strip, 0, 0xffffffffu);
}

} // namespace nr::graphics
