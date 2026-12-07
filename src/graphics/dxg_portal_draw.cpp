#include "../platform/msvc_alias.h"
#include "dxg_renderer_dispatch.h"
#include "renderer_euler.h"

#include <cstring>

#pragma STDC FENV_ACCESS ON
NR_ASSERT_X87_80();

namespace nr::graphics {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using SignedWord = std::int32_t;

struct DxgSceneEffect;
struct TextureConfig;
extern volatile TextureConfig dxg_texture_config_100b5c14;
extern void* volatile dxg_scene_view_100c589c;
extern void* volatile dxg_scene_scope_100c58a4;
extern void* volatile dxg_scene_render_state_100aaf3c;
extern Byte* dxg_device_cache_head_100c56ac;
extern Byte* dxg_device_cache_head_100c4e88;
extern Byte* dxg_batch_vertex_data_100c4e84;
extern Byte* dxg_batch_index_data_100c4e8c;
extern Word dxg_batch_vertex_count_100c3270;
extern Word dxg_batch_index_count_100c56a8;
Byte __cdecl lock_dxg_batch_vertices_10052e90(Word, Word, Byte, Word);
Byte __cdecl lock_dxg_batch_indices_10052fd0(Word);
Byte __cdecl draw_dxg_batch_indexed_100530c0(Word, Word, Word);
void __fastcall draw_dxg_scene_view_scope_10054c20(DxgSceneEffect*, void*, void*, Word);
std::int64_t __cdecl truncate_10085ce4(long double);

// DXG 100608E0 and 10060F60 use the RenderServer x87 math.
void __cdecl dxg_quaternion_matrix_100608e0(float* output, const float* quaternion) {
    set_renderer_quaternion_matrix(output, quaternion);
}

void __cdecl dxg_matrix_angles_10060f60(float* yaw, float* pitch, float* roll, const float* matrix) {
    get_renderer_matrix_angles(yaw, pitch, roll, matrix);
}

void* volatile dxg_active_appearance_100b6bd8;
volatile Byte dxg_scene_vertex_mode_100b6be0;
volatile Word dxg_appearance_pass_100aac9c = 0xffffffffu;

namespace {
constexpr unsigned portal_child = 0x44, portal_index_count = 0x48, portal_indices = 0x4c;
constexpr unsigned portal_first_index = 0x50, portal_index_range = 0x54, portal_bounds = 0x58;
constexpr unsigned portal_viewport = 0x74, portal_mode = 0x84, portal_view = 0x88, portal_target = 0x8c;
constexpr unsigned renderer_viewport = 0x9d76;

struct PortalRect { Word left, top, right, bottom; };
struct PortalViewport { Word x, y, width, height; };
struct DeviceViewport { PortalViewport area; float min_depth, max_depth; };
NR_ASSERT_LAYOUT_32((sizeof(PortalRect) == 0x10 && sizeof(DeviceViewport) == 0x18), "");

template<class T> T read_field(const void* object, unsigned offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(object) + offset, sizeof value);
    return value;
}

template<class T> void write_field(void* object, unsigned offset, const T& value) {
    std::memcpy(static_cast<Byte*>(object) + offset, &value, sizeof value);
}

template<class Result = void, class... Args>
Result view_call(void* receiver, unsigned offset, Args... args) {
    using Method = Result (__thiscall*)(void*, Args...);
    return read_field<Method>(read_field<const void*>(receiver, 0), offset)(receiver, args...);
}

template<class... Args>
SignedWord device_call(DxgRenderer* renderer, unsigned offset, Args... args) {
    const auto* context = read_field<const void*>(renderer, 0x96a4);
    auto* device = context ? read_field<void*>(context, 0x32) : nullptr;
    using Method = SignedWord (__stdcall*)(void*, Args...);
    return read_field<Method>(read_field<const void*>(device, 0), offset)(device, args...);
}

} // namespace

// 10053B60. Use the corner selected by each plane normal's sign bits.
Byte __fastcall portal_bounds_visible_10053b60(const void* scope, void*, const Byte* bounds) {
    if (!bounds[0x18] || read_field<Byte>(scope, 0x20b0)) return 1;
    auto* plane = read_field<const Byte*>(scope, 0x2032) + 0x60;
    for (unsigned i = 0; i != 6; ++i, plane += 0x14) {
        const auto x_bits = read_field<Word>(plane, 4);
        const auto y_bits = read_field<Word>(plane, 8);
        const auto z_bits = read_field<Word>(plane, 12);
        const auto corner = (x_bits >> 31) * 4 + (y_bits >> 31) * 2 + (z_bits >> 31);
        const auto product = [&](Word bits, unsigned axis) {
            const auto coordinate = read_field<float>(bounds, 4 * (axis + 3 * (bits >> 31)));
            return static_cast<long double>(coordinate) * read_field<float>(&bits, 0);
        };
        const auto x = product(x_bits, 0);
        const auto y = product(y_bits, 1);
        const auto z = product(z_bits, 2);
        long double distance;
        switch (corner) {
        case 2: distance = (y + z) + x; break;
        case 4:
        case 5:
        case 7: distance = (x + z) + y; break;
        case 6: distance = (x + y) + z; break;
        default: distance = (z + y) + x; break;
        }
        if (distance > -static_cast<long double>(read_field<float>(plane, 16))) return 0;
    }
    return 1;
}

namespace {

// 1001CE10. Round clip and screen coordinates to float before their next use.
Word __fastcall project_portal_1001ce10(Byte* portal, void*, const float* matrix) {
    auto* const provider = dxg_scene_view_100c589c;
    constexpr Byte corners[]{0, 1, 3, 2, 4, 5, 7, 6};
    float points[8][4];
    for (unsigned i = 0; i != 8; ++i) {
        for (unsigned axis = 0; axis != 3; ++axis)
            points[i][axis] = read_field<float>(portal, portal_bounds + 4 * (axis + 3 * ((corners[i] >> axis) & 1)));
        points[i][3] = 1.0f;
    }

    const auto half_extent = [](Word first, Word last) {
        return static_cast<float>(static_cast<long double>(static_cast<SignedWord>(last - first + 1u)) * 0.5L);
    };
    const auto rect = read_field<PortalRect>(view_call<const void*>(provider, 0x40), 0);
    const float half_width = half_extent(rect.left, rect.right);
    const float half_height = half_extent(rect.top, rect.bottom);
    const float center_x = static_cast<float>(static_cast<long double>(static_cast<SignedWord>(rect.left)) + half_width);
    const float center_y = static_cast<float>(static_cast<long double>(static_cast<SignedWord>(rect.top)) + half_height);

    for (auto& point : points) {
        const auto mul = [&](unsigned offset, unsigned axis) {
            return static_cast<long double>(matrix[offset + axis]) * point[axis];
        };
        const float x = static_cast<float>(((mul(0, 2) + mul(0, 1)) + mul(0, 0)) + mul(0, 3));
        const float y = static_cast<float>(((mul(4, 2) + mul(4, 3)) + mul(4, 1)) + mul(4, 0));
        [[maybe_unused]] const volatile float z = static_cast<float>(((mul(8, 2) + mul(8, 1)) + mul(8, 0)) + mul(8, 3));
        const float w = static_cast<float>(((mul(12, 3) + mul(12, 2)) + mul(12, 0)) + mul(12, 1));
        constexpr double minimum_w = 1e-10;
        if (static_cast<long double>(w) < minimum_w) return 0;
        const long double inverse = 1.0L / w;
        point[0] = static_cast<float>((x * inverse) * half_width + center_x);
        point[1] = static_cast<float>(-((y * inverse) * half_height) + center_y);
    }

    const auto pixel = [](float value) { return static_cast<SignedWord>(truncate_10085ce4(value)); };
    SignedWord left = pixel(points[0][0]), top = pixel(points[0][1]);
    SignedWord right = left, bottom = top;
    for (unsigned i = 1; i != 8; ++i) {
        const auto x = pixel(points[i][0]), y = pixel(points[i][1]);
        if (x < left) left = x;
        else if (x > right) right = x;
        if (y < top) top = y;
        else if (y > bottom) bottom = y;
    }
    const auto viewport_from = [](PortalRect r) -> PortalViewport {
        return {r.left, r.top, r.right - r.left + 1u, r.bottom - r.top + 1u};
    };
    write_field(portal, portal_viewport, viewport_from({static_cast<Word>(left), static_cast<Word>(top),
        static_cast<Word>(right), static_cast<Word>(bottom)}));

    // This call can replace the portal view or change the rectangle just stored.
    const auto clip = read_field<PortalRect>(view_call<const void*>(provider, 0x40), 0);
    auto* const view = read_field<void*>(portal, portal_view);
    const auto viewport = read_field<PortalViewport>(portal, portal_viewport);
    const Word accepted = view_call<Word>(view, 0x58, viewport.x, viewport.y, viewport.width, viewport.height,
        clip.left, clip.top, clip.right + 1u, clip.bottom + 1u);
    if (accepted == 1) {
        const auto cropped = view_call<const void*>(read_field<void*>(portal, portal_view), 0x40);
        write_field(portal, portal_viewport, viewport_from(read_field<PortalRect>(cropped, 0)));
    }
    return accepted;
}

// 1001CDB0. Clear only depth in the half-open portal rectangle.
void __fastcall clear_portal_depth_1001cdb0(Byte* portal, void*, float depth) {
    const auto viewport = read_field<PortalViewport>(portal, portal_viewport);
    const PortalRect region{viewport.x, viewport.y, viewport.x + viewport.width, viewport.y + viewport.height};
    device_call(dxg_active_renderer_100b5aa0, 0x90, 1u, &region, 2u, 0u, depth, 0u);
}

void draw_portal_batch(Byte* portal) {
    const auto* child = read_field<const void*>(portal, portal_child);
    dxg_scene_vertex_mode_100b6be0 = 0;
    const Word stride = read_field<Word>(child, 0x78);
    const auto* vertices = read_field<const Byte*>(child, 0x6c);
    const Word format = read_field<Word>(child, 0x74);
    const Word range = read_field<Word>(portal, portal_index_range);
    const auto count = read_field<SignedWord>(portal, portal_index_count);
    if (!range || count <= 0) return;
    const Word v_reserve = range > 0x800u ? range : 0x800u;
    const Word i_reserve = static_cast<Word>(count) > 0x1800u ? static_cast<Word>(count) : 0x1800u;
    if (!lock_dxg_batch_vertices_10052e90(stride, format, 1, v_reserve) ||
        !lock_dxg_batch_indices_10052fd0(i_reserve)) return;

    auto* const vertex_row = dxg_device_cache_head_100c56ac;
    const Word row_stride = read_field<Word>(vertex_row, 0);
    std::memcpy(dxg_batch_vertex_data_100c4e84 + row_stride * dxg_batch_vertex_count_100c3270,
        vertices + read_field<Word>(portal, portal_first_index) * stride, row_stride * range);
    write_field(vertex_row, 0x0c, read_field<Word>(vertex_row, 0x0c) + range);
    dxg_batch_vertex_count_100c3270 += range;

    const auto* indices = read_field<const void*>(portal, portal_indices);
    auto* const destination = dxg_batch_index_data_100c4e8c + 2u * dxg_batch_index_count_100c56a8;
    if (indices) {
        std::memcpy(destination, indices, 2u * static_cast<Word>(count));
    } else {
        for (SignedWord i = 0; i < count; ++i)
            write_field(destination, 2u * static_cast<Word>(i), static_cast<std::uint16_t>(i));
    }
    auto* const index_row = dxg_device_cache_head_100c4e88;
    write_field(index_row, 4, read_field<Word>(index_row, 4) + static_cast<Word>(count));
    dxg_batch_index_count_100c56a8 += static_cast<Word>(count);
    draw_dxg_batch_indexed_100530c0(4, 0, static_cast<Word>(count));
}

// 1001CBE0. Update depth with no color change. A lock failure still invalidates the appearance cache.
void __fastcall draw_portal_mask_1001cbe0(Byte* portal) {
    constexpr Word states[][2]{{15, 0}, {14, 1}, {23, 8}, {27, 1}, {19, 1}, {20, 2}, {137, 0}};
    for (const auto& state : states)
        view_call<SignedWord>(dxg_scene_render_state_100aaf3c, 8, state[0], state[1]);
    const auto* config = reinterpret_cast<const volatile Byte*>(&dxg_texture_config_100b5c14);
    if (*reinterpret_cast<const volatile SignedWord*>(config + 8) > 1)
        view_call<SignedWord>(dxg_scene_render_state_100aaf3c, 0x0c, 1u, 1u, 1u);
    view_call<SignedWord>(dxg_scene_render_state_100aaf3c, 0x0c, 0u, 1u, 1u);
    draw_portal_batch(portal);
    dxg_active_appearance_100b6bd8 = nullptr;
    dxg_appearance_pass_100aac9c = 0xffffffffu;
}
} // namespace

// 1001CAA0. Preserve the provider snapshot, but reread the live portal after callbacks.
void __fastcall draw_dxg_compiled_portal_1001caa0(void* object) {
    auto* const portal = static_cast<Byte*>(object);
    if (!read_field<Word>(portal, portal_mode) ||
        !portal_bounds_visible_10053b60(dxg_scene_scope_100c58a4, nullptr, portal + portal_bounds) ||
        !read_field<void*>(portal, portal_view) || !read_field<void*>(portal, portal_target)) return;

    auto* const saved_view = dxg_scene_view_100c589c;
    auto* const saved_scope = dxg_scene_scope_100c58a4;
    float matrix[16];
    view_call(saved_view, 0x18, &matrix[0]);
    if (project_portal_1001ce10(portal, nullptr, matrix) != 1) return;

    view_call(saved_view, 0x60);
    clear_portal_depth_1001cdb0(portal, nullptr, 0.0f);
    auto viewport = read_field<DeviceViewport>(dxg_active_renderer_100b5aa0, renderer_viewport);
    viewport.min_depth = 0.925f;
    viewport.max_depth = 0.975f;
    auto* const renderer = dxg_active_renderer_100b5aa0;
    const auto* const device_viewport = &viewport;
    if (device_call(renderer, 0xa0, device_viewport) == 0)
        write_field(renderer, renderer_viewport, viewport);
    draw_portal_mask_1001cbe0(portal);

    view_call<Word>(read_field<void*>(portal, portal_view), 0x5c, 0u, 0x3f666666u);
    const Word mode = read_field<Word>(portal, portal_mode);
    auto* const view = read_field<void*>(portal, portal_view);
    auto* const target = read_field<DxgSceneEffect*>(portal, portal_target);
    draw_dxg_scene_view_scope_10054c20(target, nullptr, view, mode == 2);

    dxg_scene_view_100c589c = saved_view;
    dxg_scene_scope_100c58a4 = saved_scope;
    view_call(saved_view, 0x64);
    clear_portal_depth_1001cdb0(portal, nullptr, 1.0f);
    draw_portal_mask_1001cbe0(portal);
}
} // namespace nr::graphics
