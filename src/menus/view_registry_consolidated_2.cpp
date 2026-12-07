#include "../platform/ptr32.h"
#include "view_registry_registration.h"
#include <intrin.h>
#include "view_registry_renderer.h"
#include "bff_input.h"
#include "graphics/main_bitmap.h"
#include "view_registry_update.h"
#include "view_registry_finalizers.h"
#include "core/crt_curve_math.h"
#include "core/task_clock_math.h"

// === src/menus/view_registry_bind.cpp ===
#if defined(_WIN32) && (!defined(_MSC_VER) || !defined(_M_IX86))
#error These recovered functions require MSVC x86.
#endif

namespace nr2003::menus {

// Main 00610DA0..00610E12 reloads the identity after its callback.
__declspec(noinline) bool __fastcall bind_registry_identity_00610da0(ViewRegistry* registry, void*, void*, void*) {
    using U = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    U identity = homes[0];
    const bool inserted = insert_registry_resource_00610e50(registry, nullptr, reinterpret_cast<void*>(identity));
    if (!inserted) return inserted;
    const U resource = homes[1];
    auto* table = *reinterpret_cast<const volatile U* const volatile*>(identity);
    *reinterpret_cast<volatile U*>(identity + 0x43u) = resource;
    reinterpret_cast<void(__thiscall*)(void*)>(table[2])(reinterpret_cast<void*>(identity));
    identity = *reinterpret_cast<const volatile U*>(identity + 0x43u);
    if (!identity) return inserted;
    table = *reinterpret_cast<const volatile U* const volatile*>(identity);
    if (!reinterpret_cast<std::uint8_t(__thiscall*)(void*)>(table[0x5C / 4])(reinterpret_cast<void*>(identity))) return inserted;
    const U self = nr::platform::ptr_to_u32(registry);
    const auto count = *reinterpret_cast<const volatile std::int32_t*>(self + 0x2419u);
    std::int32_t index = 0;
    while (index < count) {
        const U entry = *reinterpret_cast<const volatile U*>(self + 0x1819u + 4u * static_cast<U>(index));
        if (entry == identity) break;
        ++index;
    }
    if (index == count) {
        *reinterpret_cast<volatile U*>(self + 0x1819u + 4u * static_cast<U>(count)) = identity;
        const U live_count = *reinterpret_cast<const volatile U*>(self + 0x2419u);
        *reinterpret_cast<volatile U*>(self + 0x2419u) = live_count + 1u;
    }
    return inserted;
}

// Main 00610E20..00610E46 retains the insertion result across the callback.
__declspec(noinline) bool __fastcall bind_registry_resource_00610e20(ViewRegistry* registry, void*, void*, void*) {
    using U = std::uint32_t;
    auto* homes = reinterpret_cast<const volatile U*>(_AddressOfReturnAddress()) + 1;
    const U identity = homes[0];
    const bool inserted = insert_registry_resource_00610e50(registry, nullptr, reinterpret_cast<void*>(identity));
    if (inserted) {
        const U resource = homes[1];
        auto* table = *reinterpret_cast<const volatile U* const volatile*>(identity);
        *reinterpret_cast<volatile U*>(identity + 0x43u) = resource;
        reinterpret_cast<void(__thiscall*)(void*)>(table[2])(reinterpret_cast<void*>(identity));
    }
    return inserted;
}

}

// === src/menus/view_registry_renderer_text.cpp ===
namespace nr2003::menus {

void __cdecl draw_registry_renderer_text_005d4340(std::int32_t x, std::int32_t y, const char* text, std::uint32_t color, std::uint32_t last) {
    auto last_value = static_cast<volatile std::uint32_t&>(last);
    auto* initial_receiver = static_cast<void* volatile&>(renderer_00f5e874);
    auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(initial_receiver);
    struct ColorPacket { std::uint32_t color, last; };
    volatile ColorPacket packet{last_value, last_value};
    reinterpret_cast<BitmapColorView*>(const_cast<std::uint32_t*>(&packet.color))->copy_bitmap_color_00446e70(&color);
    auto* text_value = static_cast<const char* volatile&>(text);
    auto y_value = static_cast<volatile std::int32_t&>(y);
    auto x_value = static_cast<volatile std::int32_t&>(x);
    auto* receiver = static_cast<void* volatile&>(renderer_00f5e874);
    using Callback = void(__thiscall*)(void*, std::int32_t, std::int32_t, const char*, std::uint32_t, std::uint32_t);
    reinterpret_cast<Callback>(table[35])(receiver, x_value, y_value, text_value, packet.color, packet.last);
}

std::uint8_t* __cdecl construct_registry_color_0047aa90(std::uint8_t* output, std::uint32_t red, std::uint32_t green, std::uint32_t blue) {
    auto* destination = static_cast<std::uint8_t* volatile&>(output);
    auto blue_value = *reinterpret_cast<volatile std::uint8_t*>(&blue);
    auto green_value = *reinterpret_cast<volatile std::uint8_t*>(&green);
    auto* fields = static_cast<volatile std::uint8_t*>(destination);
    fields[0] = blue_value;
    auto red_value = *reinterpret_cast<volatile std::uint8_t*>(&red);
    fields[1] = green_value;
    fields[2] = red_value;
    fields[3] = 0xFF;
    return destination;
}

}

// === src/menus/view_registry_draw.cpp ===
namespace nr2003::menus {

using RegistryConsoleQuery = const std::uint16_t*(__thiscall*)(void*);
// Main IAT 006E9608 (Server 006E8608): named DATA import rts.dll!mgetDebugMemory.
extern "C" __declspec(dllimport) RegistryConsoleQuery mgetDebugMemory;

// NR2003.exe 006112A0..006115D0.
void __fastcall draw_view_registry_006112a0(ViewRegistry* registry, void*) {
    ViewRegistry* volatile captured_registry = registry;
    auto* fields = static_cast<volatile ViewRegistry*>(registry);
    std::uint8_t secondary_changed = 0;
    std::uint8_t identity_changed = 0;
    const auto clock_changed = update_registry_clock_00611090(registry);
    if (registry == static_cast<ViewRegistry* volatile&>(view_registry_00f728a4)) {
        const auto elapsed = fields->value_2424;
        secondary_changed = update_registry_secondary_006110e0(
            registry, nullptr, elapsed, static_cast<std::uint32_t>(clock_changed));
        const auto identity_elapsed = fields->value_2424;
        identity_changed = update_registry_identities_00611210(registry, nullptr, identity_elapsed);
    }
    auto skip = fields->unknown_241e;
    skip &= static_cast<std::uint8_t>((identity_changed | secondary_changed) == 0);
    fields->unknown_241e = skip;
    if (skip) return;
    if (registry == static_cast<ViewRegistry* volatile&>(view_registry_00f728a4)) {
        auto* array = static_cast<ViewRegistryArray* volatile&>(view_registry_array_00f728d0);
        if (array) {
            auto cursor = reinterpret_cast<std::uintptr_t>(static_cast<volatile ViewRegistryArray*>(array)->values);
            auto end = cursor + static_cast<volatile ViewRegistryArray*>(array)->count * 4;
            while (cursor != end) {
                auto* child = *reinterpret_cast<volatile ViewRegistry* volatile*>(cursor);
                cursor += 4;
                child->unknown_241e = 0;
            }
        }
    }
    struct Captured {
        std::int32_t left, top, right, bottom;
        float scale_x, scale_y;
        std::uint32_t offset;
        std::int32_t screen_left, screen_top, screen_right, screen_bottom;
    };
    volatile Captured saved;
    saved.left = fields->rectangle[0];
    saved.top = fields->rectangle[1];
    saved.right = fields->rectangle[2];
    saved.bottom = fields->rectangle[3];
    saved.scale_x = static_cast<volatile ViewManager*>(get_view_manager_0060ebc0())->scale_x;
    saved.scale_y = static_cast<volatile ViewManager*>(get_view_manager_0060ebc0())->scale_y;
    saved.offset = static_cast<volatile ViewManager*>(get_view_manager_0060ebc0())->value_26;
    if (captured_registry == get_view_registry_00610890())
        begin_registry_renderer_005d4430(saved.offset, 0);
    auto* screen = static_cast<volatile ViewRegistry*>(get_view_registry_00610890());
    saved.screen_left = screen->rectangle[0];
    saved.screen_top = screen->rectangle[1];
    saved.screen_right = screen->rectangle[2];
    saved.screen_bottom = screen->rectangle[3];
    auto remaining = fields->resource_count;
    auto cursor = reinterpret_cast<std::uintptr_t>(registry) + 0x11;
    using core::crt_ceil_006c510e;
    using core::_ftol;
    while (remaining > 0) {
        auto* resource = *reinterpret_cast<volatile std::uint8_t* volatile*>(cursor);
        if (resource[0x18]) {
            auto rectangle = reinterpret_cast<std::uintptr_t>(resource) + (resource[0x29] ? 0x19 : 8);
            struct Rectangle { std::int32_t left, top, right, bottom; };
            volatile Rectangle area;
            area.left = *reinterpret_cast<volatile std::int32_t*>(rectangle);
            area.top = *reinterpret_cast<volatile std::int32_t*>(rectangle + 4);
            area.right = *reinterpret_cast<volatile std::int32_t*>(rectangle + 8);
            area.bottom = *reinterpret_cast<volatile std::int32_t*>(rectangle + 12);
            auto screen_height = static_cast<std::uint32_t>(saved.screen_bottom) - saved.screen_top + 1;
            auto screen_width = static_cast<std::uint32_t>(saved.screen_right) - saved.screen_left + 1;
            auto bounds_x = static_cast<std::uint32_t>(saved.screen_left) + saved.offset;
            set_registry_renderer_bounds_005d43c0(bounds_x, saved.screen_top, screen_width, screen_height);
            const auto height = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(area.bottom) - area.top + 1);
            const auto scale_y = saved.scale_y;
            const auto viewport_height = static_cast<std::int32_t>(
                crt_ceil_006c510e(static_cast<double>(height) * static_cast<double>(scale_y)));
            const auto width = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(area.right) - area.left + 1);
            const auto scale_x = saved.scale_x;
            const auto viewport_width = static_cast<std::int32_t>(
                crt_ceil_006c510e(static_cast<double>(width) * static_cast<double>(scale_x)));
            const auto y = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(area.top) + saved.top);
            const auto viewport_y = static_cast<std::int32_t>(
                static_cast<double>(y) * static_cast<double>(saved.scale_y));
            const auto x = static_cast<std::int32_t>(
                static_cast<std::uint32_t>(area.left) + saved.left);
            const auto viewport_x = static_cast<std::int32_t>(
                static_cast<double>(x) * static_cast<double>(saved.scale_x));
            set_registry_renderer_viewport_005d4380(viewport_x, viewport_y, viewport_width, viewport_height);
            auto* current = *reinterpret_cast<void* volatile*>(cursor);
            using Draw = void(__thiscall*)(void*, std::int32_t, std::int32_t);
            auto* table = *reinterpret_cast<const volatile std::uintptr_t* volatile*>(current);
            reinterpret_cast<Draw>(table[21])(current, saved.left, saved.top);
        }
        cursor += 4;
        --remaining;
    }
    if (captured_registry == get_view_registry_00610890()) {
        auto height = static_cast<std::uint32_t>(saved.screen_bottom) - saved.screen_top + 1;
        auto width = static_cast<std::uint32_t>(saved.screen_right) - saved.screen_left + 1;
        auto bounds_x = static_cast<std::uint32_t>(saved.screen_left) + saved.offset;
        set_registry_renderer_bounds_005d43c0(bounds_x, saved.screen_top, width, height);
        set_registry_renderer_viewport_005d4380(saved.screen_left, saved.screen_top, width, height);
        auto* query = &mgetDebugMemory;
        auto* console = (*static_cast<RegistryConsoleQuery volatile*>(query))(query);
        if (reinterpret_cast<std::uintptr_t>(console) != 0xB0000) {
            std::int32_t y = 0;
            do {
                char text[81];
                std::uint8_t nonblank = 0;
                for (std::uint32_t column = 0; column < 80; ++column) {
                    auto value = *reinterpret_cast<const volatile std::uint8_t*>(
                        reinterpret_cast<std::uintptr_t>(console) + column * 2);
                    text[column] = value;
                    nonblank |= value != 0x20;
                }
                text[80] = 0;
                if (nonblank) {
                    struct Color { std::uint32_t value, last; };
                    volatile Color color;
                    color.last = 0;
                    construct_registry_color_0047aa90(reinterpret_cast<std::uint8_t*>(const_cast<Color*>(&color)), 230, 110, 30);
                    draw_registry_renderer_text_005d4340(1, y, text, color.value, color.last);
                }
                y += 9;
                console += 80;
            } while (y < 225);
        }
        get_view_manager_0060ebc0();
        finish_registry_load_00610640();
        finish_registry_overlay_006105b0(get_view_manager_0060ebc0(), nullptr);
        struct Present { std::uint8_t color[4]; };
        volatile Present present;
        present.color[0] = 0;
        present.color[1] = 0;
        present.color[2] = 0;
        present.color[3] = 255;
        present_registry_renderer_005d4100(0, const_cast<Present*>(&present));
        advance_registry_timing_0060fcb0(registry_timing_state_00f72820, nullptr);
    }
    static_cast<volatile ViewRegistry*>(captured_registry)->unknown_241e = 1;
}

}
