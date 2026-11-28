#if defined(NR2003_SERVER_FOREGROUND)

#include "task_state_exchange.h"
#include "window_input_messages.h"
#include "../menus/view_registry.h"
#include "../menus/view_manager.h"
#include "../runtime/rts.h"

namespace nr2003::server {

extern std::uint8_t foreground_input_00f741d8[];
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern network::RtsRingDescriptor foreground_input_ring_00f741c4;
extern volatile std::int32_t window_input_width_00f718e4, window_input_height_00f718e8;
extern volatile std::uint8_t window_input_mode_00755538, window_input_ready_00755539;
HWND __cdecl main_window_005f4bc0();
menus::ViewRegistry* __cdecl get_view_registry_006103a0();
std::int32_t __fastcall scaled_pointer_x_006195c0(const void*, void*);
std::int32_t __fastcall scaled_pointer_y_00619600(const void*, void*);
menus::ViewManager* __cdecl get_server_view_0060e6d0();
void __cdecl game_interrupt_005be510();
void __cdecl register_interrupt_005f7720(void (__cdecl*)());
void __cdecl service_foreground_request_005f7510();
void __cdecl initialize_game_states_0059d4e0();
void __cdecl prepare_game_foreground_00594dc0();
void __cdecl load_series_0056b870();
std::uint32_t __cdecl begin_game_session_0043e9f0();
void __cdecl end_game_session_0043eaa0();
void* __cdecl foreground_window_004888c0();
bool __cdecl task_update_available_005f88b0(std::uint8_t*);
void __cdecl submit_task_update_005f8930(std::uint8_t*);

namespace {

template<unsigned Address, class T>
T& foreground_cell() {
    static_assert(Address >= 0x760000 && Address - 0x760000 + sizeof(T) <= sizeof(server_zero_state_00760000));
    return *reinterpret_cast<T*>(server_zero_state_00760000 + (Address - 0x760000));
}

constexpr char foreground_begin_0074eebc[]{'F', 'G', 0, 0};
constexpr char foreground_end_0074eec0[]{'F', 'G', 0, 0};

#pragma pack(push, 1)
struct ForegroundPointer {
    std::uint32_t dispatch;
    std::int32_t x, y;
    std::uint32_t buttons, previous_buttons;
    std::int32_t min_x, min_y, max_x, max_y;
    std::uint8_t enabled, cursor_poll_enabled, unknown_26;
    std::uint32_t edges;
    std::uint8_t queue_suppressed, sample_suppressed;
    std::uint32_t overlay_depth;
};
#pragma pack(pop)
static_assert(offsetof(ForegroundPointer, enabled) == 0x24);
static_assert(offsetof(ForegroundPointer, edges) == 0x27);
static_assert(offsetof(ForegroundPointer, queue_suppressed) == 0x2b);
static_assert(offsetof(ForegroundPointer, sample_suppressed) == 0x2c);
static_assert(offsetof(ForegroundPointer, overlay_depth) == 0x2d);

struct CursorSample {
    std::int16_t dx, dy;
    std::uint32_t buttons;
};

// Server 005D0C10: only the low 16 bits of each cursor delta are returned.
bool poll_cursor_005d0c10(const volatile ForegroundPointer& pointer, CursorSample& sample) {
    if (!pointer.enabled || !pointer.cursor_poll_enabled) return false;

    POINT cursor;
    GetCursorPos(&cursor);
    ScreenToClient(main_window_005f4bc0(), &cursor);
    sample.dx = static_cast<std::int16_t>(static_cast<std::uint32_t>(cursor.x) - pointer.x);
    sample.dy = static_cast<std::int16_t>(static_cast<std::uint32_t>(cursor.y) - pointer.y);
    sample.buttons = 0;
    return true;
}

bool update_pointer_00619350(volatile ForegroundPointer& pointer) {
    CursorSample sample;
    if (!poll_cursor_005d0c10(pointer, sample)) return false;

    const auto old_x = pointer.x;
    const auto old_y = pointer.y;
    const auto next_x = static_cast<std::int32_t>(static_cast<std::uint32_t>(old_x) + sample.dx);
    const auto next_y = static_cast<std::int32_t>(static_cast<std::uint32_t>(old_y) + sample.dy);
    const auto max_x = pointer.max_x;
    pointer.edges = 0;
    pointer.x = next_x;
    pointer.y = next_y;
    if (next_x > max_x) pointer.x = max_x;
    else if (const auto min_x = pointer.min_x; next_x < min_x) pointer.x = min_x;
    if (const auto max_y = pointer.max_y; next_y > max_y) pointer.y = max_y;
    else if (const auto min_y = pointer.min_y; next_y < min_y) pointer.y = min_y;
    if (pointer.x != old_x || pointer.y != old_y) pointer.edges = 1;

    const auto old_buttons = pointer.buttons;
    if (old_buttons != sample.buttons) {
        pointer.previous_buttons = old_buttons;
        pointer.buttons = sample.buttons;
        if ((old_buttons ^ sample.buttons) & 1u) pointer.edges |= sample.buttons & 1u ? 2u : 4u;
        if ((old_buttons ^ sample.buttons) & 2u) pointer.edges |= sample.buttons & 2u ? 8u : 0x10u;
    }
    return pointer.edges != 0;
}

// 00611440 reloads the registry instead of using the first result.
void invalidate_foreground_registry() {
    get_view_registry_006103a0();
    get_view_registry_006103a0()->unknown_241e = 0;
}

// Server 00619570, 00610020, 00611440: movement alone invalidates the overlay.
void update_overlay_position_00619570(const volatile ForegroundPointer& pointer) {
    if (pointer.overlay_depth) return;
    const auto y = pointer.y;
    const auto x = pointer.x;
    window_input_width_00f718e4 = x;
    const auto ready = window_input_ready_00755539;
    window_input_height_00f718e8 = y;
    if (ready) invalidate_foreground_registry();
}

// 0060FFE0 restores the overlay before the pointer is re-enabled.
void restore_view_overlay_0060ffe0() {
    if (!window_input_ready_00755539) {
        if (!window_input_mode_00755538) SendMessageA(main_window_005f4bc0(), 0xd81, 1, 0);
        window_input_ready_00755539 = 1;
    }
    invalidate_foreground_registry();
}

template<std::uint32_t menus::ViewManager::*Hook>
void set_view_hook(std::uint32_t value) {
    if (get_server_view_0060e6d0())
        static_cast<volatile menus::ViewManager*>(get_server_view_0060e6d0())->*Hook = value;
}

// 005FB1F0 sends the packet to the current view profile.
void __cdecl route_application_event_005fb1f0(std::uint32_t* event) {
    if (auto* const receiver = foreground_cell<0xf7180c, void* volatile>()) {
        auto* const table = *static_cast<const std::uintptr_t* const*>(receiver);
        reinterpret_cast<void (__thiscall*)(void*, std::uint32_t*)>(table[0x40 / 4])(receiver, event);
    }
}

template<unsigned Address>
std::uint32_t request_game_state() {
    auto* const request = &foreground_cell<Address, std::uint8_t[17]>()[0];
    if (!task_update_available_005f88b0(request)) return 0;
    submit_task_update_005f8930(request);
    return 1;
}

} // namespace

// Server 00619690..00619738. The object and ring are adjacent in the image.
__declspec(noinline) std::uint32_t __cdecl sample_foreground_pointer_00619690() {
    auto& pointer = *reinterpret_cast<volatile ForegroundPointer*>(foreground_input_00f741d8);
    if (pointer.sample_suppressed || !update_pointer_00619350(pointer)) return 1;

    input::PointerEvent event;
    event.message = 0xb0c;
    event.x = scaled_pointer_x_006195c0(foreground_input_00f741d8, nullptr);
    event.y = scaled_pointer_y_00619600(foreground_input_00f741d8, nullptr);
    // 005D0AE0 and 00619520: read enabled separately for each word.
    event.button = pointer.enabled ? pointer.buttons : 0u;
    event.edge = pointer.enabled ? pointer.edges : 0u;
    if (event.edge == 1) update_overlay_position_00619570(pointer);
    auto* ring = &foreground_input_ring_00f741c4;
    if (!pointer.queue_suppressed && ringbufAvail(ring) > 0)
        ringbufWrite(ring, 1, &event);
    return 1;
}

// Server 00619480: the overlay callback runs with depth increased.
std::uint32_t __fastcall reset_game_view_00619480(void* object) {
    auto& pointer = *static_cast<volatile ForegroundPointer*>(object);
    const auto depth = pointer.overlay_depth;
    pointer.overlay_depth = depth + 1;
    restore_view_overlay_0060ffe0();
    pointer.sample_suppressed = 0;
    pointer.overlay_depth = depth;
    return 1;
}

// Server 005FB1B0, with hook setters at 0060E360 and 0060E3A0.
void __cdecl run_application_views_005fb1b0() {
    set_view_hook<&menus::ViewManager::value_08>(0);
    set_view_hook<&menus::ViewManager::value_0c>(reinterpret_cast<std::uintptr_t>(&route_application_event_005fb1f0));
    while (auto* const current = foreground_cell<0xf71820, void* volatile>()) {
        auto* const table = *static_cast<const std::uintptr_t* const*>(current);
        if (reinterpret_cast<std::uint32_t (__thiscall*)(void*)>(table[0x60 / 4])(current) != 1) break;
    }
    set_view_hook<&menus::ViewManager::value_08>(0);
}

std::uint32_t __cdecl enter_game_state_one_0056f6d0() { return request_game_state<0xc6a4dc>(); }
std::uint32_t __cdecl enter_game_state_other_00570750() { return request_game_state<0xc68204>(); }

// Server 0057DBF0. Only the first acquired state can trigger a transition.
void __cdecl wait_game_foreground_0057dbf0() {
    reset_game_view_00619480(foreground_input_00f741d8);
    if (auto* const window = foreground_window_004888c0()) {
        auto* const table = *static_cast<const std::uintptr_t* const*>(window);
        reinterpret_cast<void (__thiscall*)(void*)>(table[0x48 / 4])(window);
    }
    run_application_views_005fb1b0();
    auto& request = foreground_cell<0xd46e24, core::TaskStateRequest>();
    acquire_task_states_005f86c0(1, &request, nullptr);
    auto* state = static_cast<volatile std::int32_t*>(request.state);
    if (state) {
        const auto initial = *state;
        if (initial == 1) enter_game_state_one_0056f6d0();
        else if (initial != 0 && initial != 7) enter_game_state_other_00570750();
        do {
            const auto current = *state;
            if (current == 0 || current == 7) break;
            release_task_states_005f87c0(1, &request);
            if (static_cast<std::uint8_t>(foreground_action_requested_005f7500())) service_foreground_request_005f7510();
            acquire_task_states_005f86c0(1, &request, nullptr);
            state = static_cast<volatile std::int32_t*>(request.state);
        } while (state);
    }
    release_task_states_005f87c0(1, &request);
}

// Server 0059D740 unregisters row 29 after rows 28 through 0.
void __cdecl destroy_game_states_0059d740() {
    for (unsigned index = 29; index != 0;) unregister_task_state_005f8690(--index);
    unregister_task_state_005f8690(29);
}

// Server 0057DB80. The interrupt covers both catalog scans and the active session.
void __cdecl task_callback_0057db80() {
    testStackUsageBegin(foreground_begin_0074eebc, 0x14000);
    initialize_game_states_0059d4e0();
    register_interrupt_005f7720(game_interrupt_005be510);
    foreground_cell<0xd46e20, volatile std::uint8_t>() = 1;
    prepare_game_foreground_00594dc0();
    load_series_0056b870();
    if (begin_game_session_0043e9f0()) {
        wait_game_foreground_0057dbf0();
        end_game_session_0043eaa0();
    }
    register_interrupt_005f7720(nullptr);
    destroy_game_states_0059d740();
    testStackUsageEnd(foreground_end_0074eec0, 0x14000);
}

} // namespace nr2003::server

#else

#include "task_state_exchange.h"
#include "task_update_drain.h"
#include "series_profiles.h"
#include "application.h"
#include "game_main.h"
#include "../menus/application_profile.h"
#include "../menus/audio_tick.h"
#include "../menus/application_view_session.h"
#include "../menus/button_audio_input.h"
#include "../menus/view_manager_pump.h"
#include "../menus/view_registry_finalizers.h"
#include "../menus/view_object_initialize.h"
#include "../menus/view_registry.h"
#include "../menus/window_services.h"
#include "../network/rts_ring.h"

namespace nr2003::core {

extern std::uint8_t game_foreground_ring_00c0751c[];
extern std::uint32_t game_foreground_poll_count_00ee1020;
extern std::uint8_t task_state_request_one_00c6b46c[];
extern std::uint8_t task_state_request_other_00c69194[];
void __cdecl poll_platform_input_005d0440();
void __cdecl pump_foreground_messages_0060fda0();
void __cdecl transfer_foreground_events_0061a7b0(void*);

namespace {
using menus::pump_detail::field;

// NR2003.exe 005D1100 and 00619840: update client coordinates and the pointer edge mask.
bool update_foreground_pointer(void* input) {
    if (!field<std::uint8_t>(input, 0x24) || !field<std::uint8_t>(input, 0x25)) return false;

    POINT cursor;
    GetCursorPos(&cursor);
    ScreenToClient(main_window_005f50b0(), &cursor);

    auto& x = field<std::int32_t>(input, 4);
    auto& y = field<std::int32_t>(input, 8);
    const auto old_x = x;
    const auto old_y = y;
    const auto advance = [](std::int32_t old, LONG position, std::int32_t lower, std::int32_t upper) {
        const auto delta = static_cast<std::int16_t>(static_cast<std::uint32_t>(position) - static_cast<std::uint32_t>(old));
        const auto next = static_cast<std::int32_t>(static_cast<std::uint32_t>(old) + delta);
        return next > upper ? upper : next < lower ? lower : next;
    };
    x = advance(old_x, cursor.x, field<std::int32_t>(input, 0x14), field<std::int32_t>(input, 0x1C));
    y = advance(old_y, cursor.y, field<std::int32_t>(input, 0x18), field<std::int32_t>(input, 0x20));
    auto& edges = field<std::uint32_t>(input, 0x27);
    edges = (x != old_x || y != old_y) ? 1u : 0u;
    // 005D1100 returns zero buttons, so only release edges can be produced here.
    auto& buttons = field<std::uint32_t>(input, 0xC);
    if (buttons) {
        field<std::uint32_t>(input, 0x10) = buttons;
        if (buttons & 1u) edges |= 4;
        if (buttons & 2u) edges |= 0x10;
        buttons = 0;
    }
    return edges != 0;
}

// NR2003.exe 00619A60 and 00610510: movement alone updates the overlay position.
void update_foreground_overlay_position(void* input) {
    if (field<std::uint32_t>(input, 0x2D)) return;
    *menus::registry_overlay_width_00f72874 = field<std::int32_t>(input, 4);
    *menus::registry_overlay_height_00f72878 = field<std::int32_t>(input, 8);
    if (*menus::registry_overlay_guard_007564d1) {
        menus::get_view_registry_00610890();
        menus::invalidate_primary_registry_00611930();
    }
}
}

// 0056FBC0 and 00570C40 submit distinct prebuilt requests through one queue.
std::uint32_t __cdecl enter_game_state_one_0056fbc0() {
    if (!task_update_available_005f8da0(task_state_request_one_00c6b46c)) return 0;
    submit_task_update_005f8e20(task_state_request_one_00c6b46c);
    return 1;
}

std::uint32_t __cdecl enter_game_state_other_00570c40() {
    if (!task_update_available_005f8da0(task_state_request_other_00c69194)) return 0;
    submit_task_update_005f8e20(task_state_request_other_00c69194);
    return 1;
}

// NR2003.exe 00557370: sample mode again after the platform poll.
__declspec(noinline) void __cdecl update_foreground_audio_00557370() {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) == 0) menus::update_audio_tick_004ef3f0();
}

// NR2003.exe 00619B80: collect a pointer change before the Win32 pump.
__declspec(noinline) std::uint32_t __cdecl sample_foreground_pointer_00619b80() {
    auto* input = game_foreground_view_00f75168;
    if (field<std::uint8_t>(input, 0x2C) || !update_foreground_pointer(input)) return 1;

    std::uint32_t event[5];
    event[0] = 0xB0C;
    event[1] = menus::scaled_pointer_x_00619ab0(input, nullptr);
    event[2] = menus::scaled_pointer_y_00619af0(input, nullptr);
    event[3] = menus::captured_foreground_input_005d0fd0(input, nullptr);
    event[4] = field<std::uint8_t>(input, 0x24) ? field<std::uint32_t>(input, 0x27) : 0u;
    if (event[4] == 1) update_foreground_overlay_position(input);
    auto* ring = menus::foreground_input_ring_00f75154;
    if (!field<std::uint8_t>(input, 0x2B) && ringbufAvail(ring) > 0) ringbufWrite(ring, 1, event);
    return 1;
}

// NR2003.exe 005BEA00: DEC wraps to 32 bits and JNS tests its sign bit, not overflow.
void __cdecl game_interrupt_005bea00() {
    if (static_cast<std::uint8_t>(mode_0056e2b0()) == 0) {
        poll_platform_input_005d0440();
    } else if ((--game_foreground_poll_count_00ee1020 & 0x80000000u) != 0) {
        game_foreground_poll_count_00ee1020 = 8;
        poll_platform_input_005d0440();
    }
    update_foreground_audio_00557370();
    sample_foreground_pointer_00619b80();
    pump_foreground_messages_0060fda0();
    transfer_foreground_events_0061a7b0(game_foreground_ring_00c0751c);
}

// NR2003.exe 0057E070, 100 bytes.
void __cdecl task_callback_0057e070() {
    test_stack_usage_begin_005cfda4(game_foreground_begin_text_0074fe54, 0x14000);
    initialize_game_states_0059d9d0();
    register_interrupt_005f7c10(game_interrupt_005bea00);
    game_foreground_active_00d47db0 = 1;
    prepare_game_foreground_005952b0();
    load_series_0056bd60();
    if (begin_game_session_0043e9f0()) {
        wait_game_foreground_0057e0e0();
        end_game_session_0043eaa0();
    }
    register_interrupt_005f7c10(nullptr);
    destroy_game_states_0059dc30();
    test_stack_usage_end_005cfd80(game_foreground_end_text_0074fe58, 0x14000);
}

// NR2003.exe 0057E0E0, 171 bytes. A state transition does not replace the captured state pointer.
void __cdecl wait_game_foreground_0057e0e0() {
    reset_game_view_00619970(game_foreground_view_00f75168);
    if (auto* window = foreground_window_004888f0()) {
        auto** table = *static_cast<void***>(window);
        reinterpret_cast<void (__fastcall*)(void*)>(table[18])(window);
    }
    menus::run_application_views_005fb6a0();
    acquire_task_states_005f8bb0(1, &game_foreground_request_00d47db4, nullptr);
    auto* state = static_cast<volatile std::int32_t*>(game_foreground_request_00d47db4.state);
    if (state) {
        const auto initial = *state;
        if (initial == 1) enter_game_state_one_0056fbc0();
        else if (initial != 0 && initial != 7) enter_game_state_other_00570c40();
        for (;;) {
            const auto current = *state;
            if (current == 0 || current == 7) break;
            release_task_states_005f8cb0(1, &game_foreground_request_00d47db4);
            if (foreground_action_requested_005f79f0()) service_foreground_request_005f7a00();
            acquire_task_states_005f8bb0(1, &game_foreground_request_00d47db4, nullptr);
            state = static_cast<volatile std::int32_t*>(game_foreground_request_00d47db4.state);
            if (!state) break;
        }
    }
    release_task_states_005f8cb0(1, &game_foreground_request_00d47db4);
}

}

#endif
