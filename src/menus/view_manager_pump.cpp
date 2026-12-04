#include "view_manager_pump.h"
#include "view_registry_finalizers.h"
#include "view_tables.h"
#include "audio_device_lifetime.h"
#include "../core/application.h"
#include "../core/task_feedback.h"
#include "../core/task_state_exchange.h"
#include "../core/task_scheduler.h"
#include <windows.h>

namespace nr2003::menus {
using pump_detail::field;

namespace {
// Refresh the software cursor overlay coordinates every foreground frame
// instead of waiting for the 36 Hz game_interrupt_005bea00 timer tick.
// Leaves game_foreground_view_00f75168 (+0x04/+0x08/edges/ring) untouched so
// the interrupt thread's pointer event dispatch stays race-free.
void refresh_foreground_cursor_overlay() {
    if (!*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_ready_007564d0)) {
        return;
    }
    auto* input = core::game_foreground_view_00f75168;
    if (!field<std::uint8_t>(input, 0x24) || !field<std::uint8_t>(input, 0x25) ||
        field<std::uint8_t>(input, 0x2C) || field<std::uint32_t>(input, 0x2D)) {
        return;
    }
    HWND hwnd = core::main_window_005f50b0();
    if (!hwnd) return;
    POINT cursor;
    if (!GetCursorPos(&cursor) || !ScreenToClient(hwnd, &cursor)) return;
    std::int32_t x = cursor.x;
    std::int32_t y = cursor.y;
    const auto min_x = field<std::int32_t>(input, 0x14);
    const auto max_x = field<std::int32_t>(input, 0x1C);
    const auto min_y = field<std::int32_t>(input, 0x18);
    const auto max_y = field<std::int32_t>(input, 0x20);
    if (x > max_x) x = max_x;
    else if (x < min_x) x = min_x;
    if (y > max_y) y = max_y;
    else if (y < min_y) y = min_y;
    auto& overlay_x = *reinterpret_cast<volatile std::int32_t*>(registry_overlay_width_00f72874);
    auto& overlay_y = *reinterpret_cast<volatile std::int32_t*>(registry_overlay_height_00f72878);
    if (overlay_x != x || overlay_y != y) {
        overlay_x = x;
        overlay_y = y;
        if (*reinterpret_cast<volatile std::uint8_t*>(registry_overlay_guard_007564d1)) {
            get_view_registry_00610890();
            invalidate_primary_registry_00611930();
        }
    }
}
} // namespace

// NR2003.exe 0060EFC0..0060F17E.
__declspec(noinline) void __fastcall pump_view_manager_0060efc0(ViewManager* view, void*) {
    struct Capture { ViewManager* view; std::uint32_t dirty; };
    volatile Capture saved;
    auto selector = static_cast<std::uint32_t>(static_cast<volatile std::int32_t&>(view_selector_007564d8));
    saved.view = view;
    static_cast<volatile std::int32_t&>(view_selector_007564d8) = selector + 1u;
    field<std::uint8_t>(saved.view, 0x11) = 0;
    std::uint32_t event[5];
    do {
        if (get_application_view_005fb040()) pump_detail::invoke(get_application_view_005fb040(), 0x2C);
        acquire_view_profile_005fb5b0();
        bool flagged = false;
        if (!field<std::uint8_t>(saved.view, 0x11)) {
            for (;;) {
                if (field<std::uint8_t>(saved.view, 0x12)) { flagged = true; break; }
                if (!poll_view_event_0061a750(event)) break;
                if (!preprocess_view_event_0060f180(saved.view, nullptr, event)) dispatch_view_event_0060f380(saved.view, nullptr, event);
                if (field<std::uint8_t>(saved.view, 0x11)) break;
            }
        }
        if ((flagged || field<std::uint8_t>(saved.view, 0x12)) && get_application_view_005fb040()) {
            if (static_cast<volatile std::int32_t&>(view_selector_007564d8) > 0) mark_view_dirty_0060eee0(saved.view, nullptr);
            else pump_detail::invoke(get_application_view_005fb040(), 0x50);
        }
        saved.dirty = field<std::uint8_t>(saved.view, 0x11);
        if (!saved.dirty) {
            auto* current = field<void*>(saved.view, 4);
            if (current) pump_detail::invoke(current, 0xC);
            update_acquired_view_005fb630();
        }
        auto pending = *reinterpret_cast<volatile std::int32_t*>(pending_view_overlay_007564d4);
        if (pending != -1) {
            select_view_overlay_00610550(pending);
            *reinterpret_cast<volatile std::int32_t*>(pending_view_overlay_007564d4) = -1;
        }
        if (core::foreground_request_mode_005f8a20() == 1) {
            if (get_view_registry_00610890()) {
                get_view_registry_00610890();
                invalidate_primary_registry_00611930();
            }
            core::set_foreground_request_mode_005f8a30(2);
        }
        if (!saved.dirty) advance_active_view_005fb680();
        refresh_foreground_cursor_overlay();
        advance_view_draw_0060f6c0();
        if (!field<std::uint8_t>(saved.view, 0x11)) advance_view_resources_0060f670(saved.view, nullptr);
        else {
            advance_view_draw_0060f6c0();
            advance_view_draw_0060f6c0();
        }
        saved.dirty = field<std::uint8_t>(saved.view, 0x11);
        if (!saved.dirty && get_application_view_005fb040()) pump_detail::invoke(get_application_view_005fb040(), 0x30);
        if (core::foreground_action_requested_005f79f0()) {
            enter_foreground_view_006199a0(core::game_foreground_view_00f75168, nullptr);
            release_view_profile_005fb650();
            core::service_foreground_request_005f7a00();
            leave_foreground_view_006199e0(core::game_foreground_view_00f75168, nullptr);
        } else release_view_profile_005fb650();
        drain_completed_audio_ring_004ef680();
    } while (!saved.dirty);
    selector = static_cast<volatile std::int32_t&>(view_selector_007564d8);
    while (!selector) {
        if (!audio_device_started_004ee910() || !static_cast<std::uint8_t>(audio_queues_pending_004ef720())) break;
        drain_completed_audio_ring_004ef680();
        selector = static_cast<volatile std::int32_t&>(view_selector_007564d8);
    }
    selector = static_cast<volatile std::int32_t&>(view_selector_007564d8);
    field<std::uint8_t>(saved.view, 0x11) = 0;
    static_cast<volatile std::int32_t&>(view_selector_007564d8) = selector - 1u;
}
}
