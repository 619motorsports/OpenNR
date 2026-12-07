#include "../platform/ptr32.h"
#include "window_input_messages.h"
#include "graphics/main_renderer.h"
#include "menus/view_list.h"
#include "menus/view_registry_geometry.h"
#include "menus/view_manager_pump.h"

namespace nr2003::server {

using menus::ViewManager;

void __cdecl clear_keyboard_input_005cfb00();
void __cdecl drain_keyboard_input_005cfb40();
void __fastcall dispose_server_view_0060e7f0(ViewManager*, void*);
ViewManager* __cdecl get_server_view_0060e6d0();
extern volatile LONG input_outer_previous_00f71888;
extern volatile std::uint8_t input_start_flag_00f718e0;
extern volatile std::uint8_t input_draw_enabled_00f718d9, input_drawing_00f718da, input_left_button_00f718f4;
extern volatile std::int32_t input_draw_countdown_00f718dc, input_wheel_remainder_00f7190c;
extern network::RtsRingDescriptor foreground_input_ring_00f741c4;
extern std::uint8_t foreground_input_00f741d8[];
extern ViewManager* server_view_00f71910;
extern void* renderer_00f5d8e4;
extern menus::ViewRegistry* view_registry_00f71914;
extern menus::ViewRegistryArray* view_registry_array_00f71940;
std::int32_t server_view_selector_00755540 = -1;

namespace {
// Server 00610800..006108AB releases only the primary registry's child array.
void dispose_primary_registry_00610800(menus::ViewRegistry* registry) {
    using menus::pump_detail::field;
    auto& primary = static_cast<menus::ViewRegistry* volatile&>(view_registry_00f71914);
    if (registry != primary) return;

    auto& array_slot = static_cast<menus::ViewRegistryArray* volatile&>(view_registry_array_00f71940);
    auto* array = array_slot;
    if (array) {
        while (field<std::int32_t>(array, 0) > 0) {
            const auto count = field<std::uint32_t>(array, 0);
            auto** values = field<void**>(array, 0x0c);
            if (count != 0) {
                auto** end = values + count;
                for (auto** source = values + 1; source != end; ++source)
                    field<void*>(source - 1, 0) = field<void*>(source, 0);
                field<std::uint32_t>(array, 0) = count - 1u;
            }
            // The child comes from the compacted buffer, not the removed entry.
            if (auto* child = field<menus::ViewRegistry*>(values, 0)) {
                dispose_primary_registry_00610800(child);
                ::_memFree(child);
                array = array_slot;
            }
        }
        if (auto* values = field<void**>(array, 0x0c)) {
            ::_memFree(values);
            field<void**>(array, 0x0c) = nullptr;
            field<std::uint32_t>(array, 0) = 0;
            field<std::uint32_t>(array, 4) = 0;
        }
        ::_memFree(array);
    }
    array_slot = nullptr;
}

const float registry_aspect_limit_006f7e34 = 1.34f; // 1f 85 ab 3f

// Server 00610580: the deltas are signed for x87, but their arithmetic wraps.
__declspec(noinline) void __fastcall set_registry_rectangle_00610580(menus::ViewRegistry* registry, void*,
    std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom) {
    auto width_delta = static_cast<std::uint32_t>(right) - static_cast<std::uint32_t>(left);
    auto height_delta = static_cast<std::uint32_t>(bottom) - static_cast<std::uint32_t>(top);
    const bool odd_width = (width_delta & 1u) != 0;
    if (odd_width) {
        ++width_delta;
        ++height_delta;
    }

    const double aspect = static_cast<double>(static_cast<std::int32_t>(width_delta)) /
                          static_cast<double>(static_cast<std::int32_t>(height_delta));
    // Unordered comparisons evaluate false and skip clamping.
    if (aspect >= static_cast<double>(registry_aspect_limit_006f7e34)) {
        auto clamped_width = static_cast<std::int32_t>(height_delta * 4u) / 3;
        if (odd_width) --clamped_width;
        right = static_cast<std::int32_t>(
            static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(clamped_width));
    }

    using menus::pump_detail::field;
    field<std::int32_t>(registry, 8) = right;
    field<std::int32_t>(registry, 0) = left;
    field<std::int32_t>(registry, 4) = top;
    field<std::int32_t>(registry, 0x0c) = bottom;
}
}

// Server 00611490 forwards to 00610550.
void __cdecl end_primary_registry_00611490() {
    auto& slot = static_cast<menus::ViewRegistry* volatile&>(view_registry_00f71914);
    if (auto* registry = slot) {
        dispose_primary_registry_00610800(registry);
        ::_memFree(registry);
        slot = nullptr;
    }
}

// Server 006103A0 and 006106A0 use the same layout as Main.
menus::ViewRegistry* __cdecl get_view_registry_006103a0() {
    return menus::load_registry<::_memAlloc>(view_registry_00f71914, view_registry_array_00f71940);
}

// Server 00610620..00610694 snapshots the child buffer end across recursive callbacks.
__declspec(noinline) void __fastcall refresh_registry_geometry_00610620(menus::ViewRegistry* registry, void*) {
    using menus::pump_detail::field;
    auto* primary = static_cast<menus::ViewRegistry* volatile&>(view_registry_00f71914);
    if (registry == primary) {
        auto* array = static_cast<menus::ViewRegistryArray* volatile&>(view_registry_array_00f71940);
        if (array) {
            auto cursor = nr::platform::ptr_to_u32(field<void**>(array, 0x0c));
            const auto count = field<std::uint32_t>(array, 0);
            const auto end = cursor + count * 4u;
            while (cursor != end) {
                auto* child = static_cast<menus::ViewRegistry*>(field<void*>(reinterpret_cast<void*>(cursor), 0));
                refresh_registry_geometry_00610620(child, nullptr);
                cursor += 4u;
            }
        }
    }
    if (field<std::uint8_t>(registry, 0x10) != 0) {
        using Dimension = std::uint32_t (__thiscall*)(void*);
        auto* surface = get_renderer_surface_005d3100();
        auto* table = field<const volatile std::uintptr_t*>(surface, 0);
        const auto bottom = reinterpret_cast<Dimension>(table[1])(surface) - 1u;
        table = field<const volatile std::uintptr_t*>(surface, 0);
        const auto right = reinterpret_cast<Dimension>(table[0])(surface) - 1u;
        set_registry_rectangle_00610580(registry, nullptr, 0, 0,
            static_cast<std::int32_t>(right), static_cast<std::int32_t>(bottom));
    }
    field<std::uint8_t>(registry, 0x241e) = 0;
}

// Server 00613250 uses its own registry. Removal at 00610A60 matches Main 00610F50.
void __fastcall notify_server_view_removed_00613250(void* resource, void*) {
    if (get_view_registry_006103a0()) {
        auto* identity = static_cast<void**>(resource)[1];
        menus::remove_registry_resource_00610f50(get_view_registry_006103a0(), nullptr, identity);
    }
}

// Server 0060E7A0.
ViewManager* __fastcall initialize_server_view_0060e7a0(ViewManager* view, void*) {
    return menus::initialize_view_fields(view);
}

// Server 0060F5C0. The notification uses Server's resource registry.
bool __fastcall release_server_view_0060f5c0(ViewManager* view, void*, void* resource) {
    return menus::release_view_fields<notify_server_view_removed_00613250>(view, resource);
}

// Server 0060E640 and 0060E7F0.
bool __cdecl release_server_view_resource_0060e640(void* resource) {
    if (!get_server_view_0060e6d0() || !resource) return false;
    return release_server_view_0060f5c0(get_server_view_0060e6d0(), nullptr, resource);
}

void __fastcall dispose_server_view_0060e7f0(ViewManager* view, void*) {
    menus::dispose_view_fields<release_server_view_resource_0060e640>(view);
}

// Server 0060E760..0060E790 clears the selector only when a view was released.
void __cdecl cleanup_view_manager_0060e760() {
    auto& slot = static_cast<ViewManager* volatile&>(server_view_00f71910);
    if (auto* view = slot) {
        dispose_server_view_0060e7f0(view, nullptr);
        ::_memFree(view);
        slot = nullptr;
        server_view_selector_00755540 = -1;
    }
}

// Server 0060E6D0 and 0060E9E0.
ViewManager* __cdecl get_server_view_0060e6d0() {
    if (!server_view_00f71910) {
        void* allocation;
        const auto status = ::_memAlloc(&allocation, sizeof(ViewManager));
        server_view_00f71910 = status == 0 || !allocation ? nullptr
            : initialize_server_view_0060e7a0(static_cast<ViewManager*>(allocation), nullptr);
        server_view_selector_00755540 = -1;
        auto* view = server_view_00f71910;
        if (view && !static_cast<volatile ViewManager*>(view)->ready) {
            dispose_server_view_0060e7f0(view, nullptr);
            ::_memFree(view);
            server_view_selector_00755540 = -1;
            server_view_00f71910 = nullptr;
            return nullptr;
        }
    }
    return server_view_00f71910;
}

// Server 006195C0 and 00619600 read scales from the Server's view.
std::int32_t __fastcall scaled_pointer_x_006195c0(const void* pointer, void*) {
    const auto origin = get_server_view_0060e6d0()->value_26;
    const auto scale = get_server_view_0060e6d0()->value_1e;
    const auto x = static_cast<std::uint32_t>(input::pointer_position(pointer, 4));
    return input::project_window_coordinate(x - origin, scale);
}

std::int32_t __fastcall scaled_pointer_y_00619600(const void* pointer, void*) {
    const auto scale = get_server_view_0060e6d0()->value_22;
    const auto y = static_cast<std::uint32_t>(input::pointer_position(pointer, 8));
    return input::project_window_coordinate(y, scale);
}

namespace {
struct ServerWindowInput {
    static constexpr auto view = get_server_view_0060e6d0;

    // 005CFB60 and 005D2E60.
    static void clear_keys() {
        clear_keyboard_input_005cfb00();
        drain_keyboard_input_005cfb40();
    }

    static void disable_renderer() {
        auto* renderer = renderer_00f5d8e4;
        using SetFlag = void (__thiscall*)(void*, std::uint32_t);
        auto* table = *static_cast<SetFlag**>(renderer);
        table[0x184 / sizeof(void*)](renderer, 0);
    }

    static void on_activate_app(bool) {}

    // Wheel packets use the sampled pointer position.
    static std::int32_t pointer_x() {
        return scaled_pointer_x_006195c0(foreground_input_00f741d8, nullptr);
    }

    static std::int32_t pointer_y() {
        return scaled_pointer_y_00619600(foreground_input_00f741d8, nullptr);
    }
};
}

// Server 0060F920.
LRESULT CALLBACK input_outer_callback_0060f920(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    const input::WindowInputState state{input_outer_previous_00f71888, input_start_flag_00f718e0,
        input_draw_enabled_00f718d9, input_drawing_00f718da, input_left_button_00f718f4,
        input_draw_countdown_00f718dc, input_wheel_remainder_00f7190c,
        foreground_input_00f741d8, &foreground_input_ring_00f741c4};
    return input::dispatch_window_input<ServerWindowInput>(state, input_outer_callback_0060f920, hwnd, message, wparam, lparam);
}

}
