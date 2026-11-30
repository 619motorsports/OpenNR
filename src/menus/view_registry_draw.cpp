#include "view_registry_update.h"
#include "view_registry_finalizers.h"
#include "view_registry_renderer.h"
#include "core/crt_curve_math.h"
#include "core/task_clock_math.h"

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
    std::uint32_t initial;
    // Only the low byte is initialized in the native scratch word.
    __asm {
        mov al, clock_changed
        mov byte ptr initial, al
    }
    if (registry == static_cast<ViewRegistry* volatile&>(view_registry_00f728a4)) {
        std::uint32_t raw_initial;
        __asm {
            mov eax, initial
            mov raw_initial, eax
        }
        const auto elapsed = fields->value_2424;
        secondary_changed = update_registry_secondary_006110e0(registry, nullptr, elapsed, raw_initial);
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
            auto height = static_cast<std::uint32_t>(area.bottom) - area.top + 1;
            auto scale_y = saved.scale_y;
            std::int32_t viewport_height;
            __asm {
                fild height
                fmul scale_y
                sub esp, 8
                fstp qword ptr [esp]
                call crt_ceil_006c510e
                add esp, 8
                call _ftol
                mov viewport_height, eax
            }
            auto width = static_cast<std::uint32_t>(area.right) - area.left + 1;
            auto scale_x = saved.scale_x;
            std::int32_t viewport_width;
            __asm {
                fild width
                fmul scale_x
                sub esp, 8
                fstp qword ptr [esp]
                call crt_ceil_006c510e
                add esp, 8
                call _ftol
                mov viewport_width, eax
            }
            auto y = static_cast<std::uint32_t>(area.top) + saved.top;
            scale_y = saved.scale_y;
            std::int32_t viewport_y;
            __asm {
                fild y
                fmul scale_y
                call _ftol
                mov viewport_y, eax
            }
            auto x = static_cast<std::uint32_t>(area.left) + saved.left;
            scale_x = saved.scale_x;
            std::int32_t viewport_x;
            __asm {
                fild x
                fmul scale_x
                call _ftol
                mov viewport_x, eax
            }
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
