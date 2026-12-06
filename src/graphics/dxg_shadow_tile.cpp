#include "dxg_renderer_dispatch.h"
#include "dxg_scene_effect.h"

#include <cmath>
#include <cstdint>
#include <cstring>

#pragma STDC FENV_ACCESS ON

namespace nr::graphics {

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

struct DxgTraversalLink;
struct TextureConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern void* volatile dxg_scene_render_state_100aaf3c;
extern void* volatile dxg_scene_view_100c589c;
extern void* volatile dxg_scene_scope_100c58a4;
extern volatile float dxg_traversal_view_threshold_100c58ac;
extern volatile float dxg_traversal_light_color_100ab15c[3];
extern volatile Byte dxg_traversal_distance_enabled_100ab154;
extern Byte* volatile dxg_shadow_batch_head_100c3228;
extern volatile Word dxg_traversal_material_cache_100c3218;
extern Word dxg_traversal_material_lane_100ab148;
extern Byte dxg_traversal_material_vertices_100bc330[192 * 0x2c];

void dxg_transform_vector_10060860(float*, const Byte*, const Byte*);
void dxg_transform_basis_10060730(float*, const Byte*, const Byte*);
void __cdecl dxg_scene_transform_direction_100607c0(DxgSceneVector*, const float*, const DxgSceneVector*);
void __cdecl dxg_traversal_begin_ambient_10054d70();
void __cdecl disable_material_lighting_10054d30();
Byte __fastcall dxg_traversal_draw_extra_strip_10051940(Byte*);
void write_material_strip_position(Word, const Byte*, const Byte*);
void write_material_pair_uv(Word, const Byte*);
void write_material_strip_uv(Word, Int, const Byte*);
void append_material_triangles(Word, Word);
void __fastcall dxg_traversal_effect_enter_10022320(Byte*, void*, void*);
void __fastcall dxg_traversal_effect_leave_100223b0(Byte*);
DxgTraversalLink* __fastcall dxg_traversal_leftmost_10013ca0(DxgTraversalLink*);
DxgTraversalLink* __fastcall dxg_traversal_next_10007440(DxgTraversalLink*);
Int __fastcall get_dxg_transform_1000bc40(DxgRenderer*, void*, Word, float*);
void* __fastcall get_dxg_draw_settings_1001d7a0(DxgRenderer*);
Byte __fastcall portal_bounds_visible_10053b60(const void*, void*, const Byte*);
void __fastcall dxg_scene_apply_record_1003bd90(void*, void*, Word, Word);
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word, Word, Byte, Word);
Byte __cdecl lock_dxg_batch_indices_10052fd0(Word);
Byte __cdecl draw_dxg_batch_indexed_100530c0(Word, Word, Word);
void dxg_append_item_vertices(const void*, Word);
void dxg_append_item_strip_indices(Word);

namespace {

template<class T> T load(const void* object, unsigned offset = 0) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}

template<class T> void store(void* object, unsigned offset, T value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}

template<class R = void, class... Args> auto method(const void* object, unsigned slot) {
    return load<R (__thiscall*)(void*, Args...)>(load<const Byte*>(object), slot);
}

template<class R = void, class... Args> R call(void* object, unsigned slot, Args... args) {
    return method<R, Args...>(object, slot)(object, args...);
}

void state(Word key, Word value) { call<Int>(dxg_scene_render_state_100aaf3c, 8, key, value); }
void stage(Word index, Word key, Word value) { call<Int>(dxg_scene_render_state_100aaf3c, 0xc, index, key, value); }
void cull(Word mode) { set_dxg_cull_mode_1000c278(dxg_active_renderer_100b5aa0, nullptr, mode); }

Byte setting(unsigned offset) {
    return static_cast<const volatile Byte*>(get_dxg_draw_settings_1001d7a0(dxg_active_renderer_100b5aa0))[offset];
}

// 1000CE37..1000CFA3: snap the lateral center to the shadow texel grid.
void snap_origin(const DxgRenderer* renderer, const Byte* item, Byte* packet, Word mode) {
    const auto* anchor = load<const Byte*>(item, 0x4ac) + 0x44;
    const auto* basis = packet + 0x34;
    const auto tile_size = load<Word>(renderer, 0x9db3);
    const auto width = load<float>(packet, 0x14);
    const auto height = load<float>(packet, 0x18);
    const float step_y = static_cast<float>(static_cast<long double>(width) / tile_size);
    const float step_z = static_cast<float>(static_cast<long double>(height) / tile_size);
    float local[3];
    dxg_transform_vector_10060860(local, basis, anchor);
    DxgSceneVector center{mode == 1 ? -1.f : -20.f, load<float>(packet, 0x20), load<float>(packet, 0x24)};
    const float edge_y = static_cast<float>((static_cast<long double>(local[1]) + center.y) + width / 2.L);
    const float edge_z = static_cast<float>((static_cast<long double>(local[2]) + center.z) + height / 2.L);
    const auto fraction = [](float edge, float step) {
        const long double grid = static_cast<long double>(edge) / step;
        const float grid_single = static_cast<float>(grid);
        return static_cast<float>(static_cast<long double>(grid_single) - std::floor(static_cast<double>(grid)));
    };
    const float fraction_y = fraction(edge_y, step_y);
    const float fraction_z = fraction(edge_z, step_z);
    center.y = static_cast<float>(center.y - static_cast<long double>(fraction_y) * step_y);
    center.z = static_cast<float>(center.z - static_cast<long double>(fraction_z) * step_z);
    float aligned_basis[9];
    std::memcpy(aligned_basis, basis, sizeof aligned_basis);
    DxgSceneVector rotated;
    dxg_scene_transform_direction_100607c0(&rotated, aligned_basis, &center);
    store(packet, 0x28, static_cast<float>(static_cast<long double>(load<float>(anchor)) + rotated.x));
    store(packet, 0x2c, static_cast<float>(static_cast<long double>(load<float>(anchor, 4)) + rotated.y));
    store(packet, 0x30, static_cast<float>(static_cast<long double>(load<float>(anchor, 8)) + rotated.z));
}

// 10057AF0..10057BB2: install the orthographic view, projection bounds and viewport.
void install_view(Byte* scene, Byte* packet) {
    auto* view = load<Byte*>(scene, 0xc);
    call(view, 8, load<float>(packet, 0x28), load<float>(packet, 0x2c), load<float>(packet, 0x30));
    call(load<Byte*>(scene, 0xc), 0x14, packet + 0x34);
    const float bottom = static_cast<float>(static_cast<long double>(load<float>(packet, 0x18)) * -0.5f);
    auto* const renderer = dxg_active_renderer_100b5aa0;
    const auto set_depth = method<void, float, float, float, float, float, float>(load<Byte*>(scene, 0xc), 0x20);
    const float top = static_cast<float>(static_cast<long double>(load<float>(packet, 0x18)) * 0.5f);
    const float right = static_cast<float>(static_cast<long double>(load<float>(packet, 0x14)) * 0.5f);
    const float left = static_cast<float>(static_cast<long double>(load<float>(packet, 0x14)) * -0.5f);
    const float far_depth = call<float>(renderer, 0x20c);
    set_depth(load<Byte*>(scene, 0xc), 0.001f, far_depth, left, right, top, bottom);
    call(load<Byte*>(scene, 0xc), 0x1c, load<Word>(packet, 4), load<Word>(packet, 8),
         load<Word>(packet, 0xc), load<Word>(packet, 0x10));
    view = load<Byte*>(scene, 0xc);
    auto* const receiver = view ? view + 4 : nullptr;
    const auto apply = method(receiver, 0xc);
    dxg_scene_view_100c589c = receiver;
    apply(receiver);
    call(dxg_scene_view_100c589c, 0x3c);
}

// 100577F0..10057842 and 100593C0..100593EB traverse sentinel lists.
template<class Draw> Byte draw_list(Byte* scene, unsigned offset, Draw draw) {
    auto* const end = scene + offset;
    Byte result = 0;
    for (auto* node = load<Byte*>(end, 4); node != end; node = load<Byte*>(node, 4))
        result |= draw(load<Byte*>(node, 8));
    return result;
}

Byte draw_effect(Byte* effect) {
    dxg_traversal_effect_enter_10022320(effect, nullptr, load<void*>(effect, 0x44));
    const auto result = call<Byte>(load<void*>(effect, 0x30), 0x14);
    dxg_traversal_effect_leave_100223b0(effect);
    return result;
}

// 10057850..100578D8 -> 100272D0..100272EA.
Byte draw_other_items(Byte* scene, Byte* excluded) {
    auto* const end = reinterpret_cast<DxgTraversalLink*>(scene + 0x23ff5);
    auto* root = load<DxgTraversalLink*>(end, 8);
    Byte result = 0;
    for (auto* node = root ? dxg_traversal_leftmost_10013ca0(root) : end; node != end;) {
        auto* item = load<Byte*>(node, 0x10);
        node = dxg_traversal_next_10007440(node);
        if (item == excluded) continue;
        call(load<void*>(item, 0x4a8), 8, item);
        result |= call<Byte>(load<void*>(item, 0x4ac), 0x14);
    }
    return result;
}

Byte* shadow_vertex(Word lane) { return dxg_traversal_material_vertices_100bc330 + lane * 0x2c; }

void write_strip_side(Word lane, Int count, const Byte* positions, const Byte* weights) {
    for (Int i = 0; i < count; ++i, lane += 2)
        write_material_strip_position(lane, positions + 0xc * i, weights + 4 * i);
}

void write_strip_uv(Word lane, Int count, const Byte* uv) {
    if (count == 2) write_material_pair_uv(lane, uv);
    else write_material_strip_uv(lane, count, uv);
}

bool lock_shadow_batch() {
    return lock_dxg_batch_vertices_10052e90(0x2c, 0x252, 1, 0x800) && lock_dxg_batch_indices_10052fd0(0x1800);
}

// 10050260..100509AF: alternate lanes across adjacent sections; batch short strips as triangles.
Byte draw_shadow_strips(Byte* record, Word mode) {
    if (mode == 2 && !setting(9)) return 0;
    Byte drawn = 0;
    Word pending = 0;
    for (; record; record = load<Byte*>(record, 0x20)) {
        const auto* material = load<const Byte*>(load<const Byte*>(record), 0x5c);
        const Int passes = load<Int>(material, 0x1c);
        const auto* pass = material + 0x24;
        Int i = 0;
        for (; i < passes && load<Word>(pass) != mode; ++i, pass += 0x1c) {}
        if (i == passes) continue;
        const auto* far_section = load<const Byte*>(record, 8);
        const auto* near_section = load<const Byte*>(record, 4);
        const auto* mesh = load<const Byte*>(record, 0x14);
        const auto stride = load<std::uint16_t>(mesh, 0x14);
        const auto far_index = load<std::uint16_t>(far_section, 0x176);
        const auto near_index = load<std::uint16_t>(near_section, 0x176);
        const auto* positions = load<const Byte*>(mesh, 4);
        const auto* weights = load<const Byte*>(mesh, 8);
        const auto count = load<Int>(load<const Byte*>(mesh, 0xc), 4 * far_index);
        const bool reverse = record[0xe] || !dxg_traversal_distance_enabled_100ab154;
        if (dxg_traversal_material_cache_100c3218 != reinterpret_cast<Word>(far_section)) {
            dxg_traversal_material_lane_100ab148 = 0x20;
            write_strip_side(0x20, count, positions + 12 * Word(stride) * far_index,
                             weights + 4 * Word(stride) * far_index);
        }
        const Word far_lane = dxg_traversal_material_lane_100ab148;
        const Word near_lane = reverse ? far_lane - 1 : far_lane + 1;
        write_strip_side(near_lane, count, positions + 12 * Word(stride) * near_index,
                         weights + 4 * Word(stride) * near_index);
        const Word uv = 0x20 * load<Word>(pass, 0xc);
        write_strip_uv(far_lane, count, far_section + 0x54 + uv);
        write_strip_uv(near_lane, count, near_section + 0x64 + uv);

        const Int vertices = 2 * count;
        if (portal_bounds_visible_10053b60(dxg_scene_scope_100c58a4, nullptr, record + 0x38) && vertices > 2) {
            drawn = 1;
            auto* const first = shadow_vertex(reverse ? near_lane : far_lane);
            if (vertices < 10 && pending + static_cast<Word>(vertices) <= 0x800u) {
                if (!pending && !lock_shadow_batch()) return 0;
                dxg_append_item_vertices(first, vertices);
                append_material_triangles(pending, vertices);
                pending += vertices;
            } else {
                if (pending) {
                    draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
                    pending = 0;
                }
                if (!lock_shadow_batch()) return 0;
                dxg_append_item_vertices(first, vertices);
                dxg_append_item_strip_indices(vertices);
                draw_dxg_batch_indexed_100530c0(5, 0, ~Word{0});
            }
        }
        dxg_traversal_material_lane_100ab148 = near_lane;
        dxg_traversal_material_cache_100c3218 = reinterpret_cast<Word>(near_section);
    }
    if (pending) draw_dxg_batch_indexed_100530c0(4, 0, ~Word{0});
    return drawn;
}

// 10057980/10057990 -> 1004D4F0..1004D533.
Byte draw_shadow_batches(Word mode) {
    auto* owner = dxg_shadow_batch_head_100c3228;
    dxg_traversal_material_cache_100c3218 = 0;
    Byte result = 0;
    for (; owner; owner = load<Byte*>(owner, 0x4c)) {
        dxg_scene_apply_record_1003bd90(owner, nullptr, 0, 0);
        result |= draw_shadow_strips(load<Byte*>(owner, 0x44), mode);
    }
    return result;
}

// 100579A0..10057AE1: blend the grey atlas background via DrawPrimitiveUP.
void draw_background() {
    struct Vertex { float x, y, z, rhw; Word color; };
    auto* renderer = dxg_active_renderer_100b5aa0;
    const float width = static_cast<float>(load<Word>(renderer, 0x9dab));
    const float height = static_cast<float>(load<Word>(renderer, 0x9daf));
    constexpr Word grey = 0xff888888;
    const Vertex quad[]{ {0, 0, 0.5f, 1, grey}, {width, 0, 0.5f, 1, grey},
                         {width, height, 0.5f, 1, grey}, {0, height, 0.5f, 1, grey} };
    disable_material_lighting_10054d30();
    stage(0, 1, 2);
    stage(0, 2, 0);
    state(0x13, 2);
    state(0x14, 2);
    cull(3);
    renderer = dxg_active_renderer_100b5aa0;
    if (load<Word>(renderer, 0x35) != 0x44) {
        auto* device = load<void*>(load<const Byte*>(renderer, 0x96a4), 0x32);
        using SetFormat = Int (__stdcall*)(void*, Word);
        load<SetFormat>(load<const Byte*>(device), 0x130)(device, 0x44);
        store(renderer, 0x35, Word{0x44});
        renderer = dxg_active_renderer_100b5aa0;
    }
    auto* context = load<const Byte*>(renderer, 0x96a4);
    auto* device = context ? load<void*>(context, 0x32) : nullptr;
    using Draw = Int (__stdcall*)(void*, Word, Word, const void*, Word);
    load<Draw>(load<const Byte*>(device), 0x120)(device, 6, 2, quad, sizeof(Vertex));
}

volatile Word& ambient_channel(unsigned lane) {
    struct [[gnu::may_alias]] FloatWord { Word bits; };
    return reinterpret_cast<volatile FloatWord&>(dxg_traversal_light_color_100ab15c[lane]).bits;
}

struct AmbientColor { Word r, g, b; };

AmbientColor begin_shadow_ambient() {
    const AmbientColor old{ambient_channel(0), ambient_channel(1), ambient_channel(2)};
    ambient_channel(0) = 0;
    ambient_channel(1) = 0;
    ambient_channel(2) = 0;
    dxg_traversal_begin_ambient_10054d70();
    return old;
}

bool enabled(Byte mask) { return load<Byte>(dxg_active_renderer_100b5aa0, 0x9d9e) & mask; }

// 10057BC0..100580C7: the two atlas modes share setup but not pass or restore order.
Byte render_tile(Byte* scene, Byte* packet, Byte* item) {
    if (!load<void*>(scene, 0xc) || !packet || !load<void*>(packet)) return 0;
    auto* renderer = dxg_active_renderer_100b5aa0;
    const auto mode = load<Word>(renderer, 0x9d9a);
    if (mode != 1 && mode != 2) return 0;
    const Word fog = call<Byte>(renderer, 0x21c) && dxg_traversal_view_threshold_100c58ac > 0.f;
    state(0x1c, 0);
    state(0xf, 0);
    state(7, 0);
    stage(0, 1, 2);
    stage(0, 2, mode == 1 ? 0 : 2);
    stage(0, 4, 2);
    stage(0, 5, 2);
    state(0x1b, 1);
    state(0x13, mode == 1 ? 5 : 9);
    state(0x14, mode == 1 ? 6 : 1);
    if (mode == 1) cull(2);
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    if (*reinterpret_cast<const volatile Int*>(config + 8) > 1) stage(1, 1, 1);
    if (!scene[0x2416f]) {
        float transform[16];
        get_dxg_transform_1000bc40(dxg_active_renderer_100b5aa0, nullptr, 0x100, transform);
    }

    Byte result = 0;
    if (mode == 1) {
        install_view(scene, packet);
        const auto ambient = begin_shadow_ambient();
        if (enabled(1)) result = draw_list(scene, 0x24056, draw_effect);
        if (enabled(4)) result |= draw_shadow_batches(1);
        if (enabled(2)) result |= draw_other_items(scene, item);
        if (result) draw_background();
        ambient_channel(1) = ambient.g;
        ambient_channel(2) = ambient.b;
        ambient_channel(0) = ambient.r;
    } else {
        if (enabled(2) && setting(0)) {
            snap_origin(dxg_active_renderer_100b5aa0, item, packet, 1);
            install_view(scene, packet);
            state(0x13, 5);
            state(0x14, 6);
            cull(2);
            stage(0, 2, 0);
            const auto ambient = begin_shadow_ambient();
            result = draw_other_items(scene, item);
            if (result) {
                draw_background();
            }
            stage(0, 2, 2);
            snap_origin(dxg_active_renderer_100b5aa0, item, packet, 2);
            install_view(scene, packet);
            state(0x13, 9);
            state(0x14, 1);
            cull(3);
            ambient_channel(0) = ambient.r;
            ambient_channel(1) = ambient.g;
            ambient_channel(2) = ambient.b;
            disable_material_lighting_10054d30();
        } else {
            install_view(scene, packet);
            disable_material_lighting_10054d30();
            cull(3);
        }
        result |= draw_shadow_batches(2);
        state(0x13, 5);
        state(0x14, 6);
        result |= draw_list(scene, 0x24086, dxg_traversal_draw_extra_strip_10051940);
    }
    state(0x1c, fog);
    state(7, 1);
    if (mode == 2) cull(2);
    return result;
}

} // namespace

// 1000CFA4..1000D3E4: fit eight bounds corners in the light basis, then add a texel border.
Byte __fastcall dxg_traversal_render_shadow_tile_1000cfa4(DxgRenderer* renderer, void*, Byte* item,
                                                        Byte* scene, Byte* packet) {
    if (!packet || !item || !scene) return 0;
    const auto* attachment = load<const Byte*>(item, 0x4ac);
    const auto* bounds = load<const Byte*>(attachment, 0x40) + 0x10;
    const float x0 = load<float>(bounds), x1 = load<float>(bounds, 0xc);
    const float y0 = load<float>(bounds, 4), y1 = load<float>(bounds, 0x10);
    const float z0 = load<float>(bounds, 8), z1 = load<float>(bounds, 0x14);
    const float corners[8][3]{ {x0, y0, z0}, {x0, y0, z1}, {x0, y1, z1}, {x0, y1, z0},
                              {x1, y0, z0}, {x1, y0, z1}, {x1, y1, z1}, {x1, y1, z0} };
    float basis[9];
    if (attachment) dxg_transform_basis_10060730(basis, attachment + 0x50, packet + 0x34);
    else std::memcpy(basis, packet + 0x34, sizeof basis);

    constexpr float extent = __builtin_bit_cast(float, Word{0x497423f0});
    float min_y = extent, max_y = -extent;
    float min_z = extent, max_z = __builtin_bit_cast(float, Word{0xc7c34f80});
    for (const auto& corner : corners) {
        float point[3];
        dxg_transform_vector_10060860(point, reinterpret_cast<const Byte*>(basis),
                                     reinterpret_cast<const Byte*>(corner));
        if (point[1] > max_y) max_y = point[1];
        if (point[1] < min_y) min_y = point[1];
        if (point[2] > max_z) max_z = point[2];
        if (point[2] < min_z) min_z = point[2];
    }
    const float width = static_cast<float>(static_cast<long double>(max_y) - min_y);
    const float height = static_cast<float>(static_cast<long double>(max_z) - min_z);
    store(packet, 0x14, width);
    store(packet, 0x18, height);
    const float pad_y = static_cast<float>(static_cast<long double>(width) / (load<Word>(packet, 0xc) - 1u));
    const float pad_z = static_cast<float>(static_cast<long double>(height) / (load<Word>(packet, 0x10) - 1u));
    store(packet, 0x14, static_cast<float>(2.L * pad_y + width));
    store(packet, 0x18, static_cast<float>(2.L * pad_z + height));
    store(packet, 0x20, static_cast<float>((static_cast<long double>(max_y) + min_y) / 2.L));
    store(packet, 0x24, static_cast<float>((static_cast<long double>(max_z) + min_z) / 2.L));
    snap_origin(renderer, item, packet, load<Word>(renderer, 0x9d9a));
    store(packet, 0, load<void*>(renderer, 0x9d92));
    return render_tile(scene, packet, item);
}

} // namespace nr::graphics
