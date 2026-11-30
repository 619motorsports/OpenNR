#include "window_services.h"
#include "view_manager_pump.h"
#include "audio_backend_two.h"
#include "core/crt_startup.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "runtime/rts_startup.h"
#else
#include "application_view_session.h"
#include "wave_factory.h"
#include "core/application.h"
#include "core/task_state_exchange.h"
#endif
#include <windows.h>

#if defined(NR2003_SERVER_FOREGROUND)
#define INPUT_IMAGE(main, server) server
namespace nr2003::server {
extern std::uint8_t foreground_input_00f741d8[];
HWND __cdecl main_window_005f4bc0();
std::int32_t __cdecl register_exit_006c4a50(core::ExitFunction);
}
#else
#define INPUT_IMAGE(main, server) main
#endif

#pragma runtime_checks("", off)
#pragma optimize("gty", on)
namespace INPUT_IMAGE(nr2003::menus, nr2003::server) {
using menus::pump_detail::field;

// Main 005D1170 / Server 005D0C80: constant-one byte predicate.
__declspec(noinline) std::uint8_t __cdecl INPUT_IMAGE(input_preflight_005d1170, input_preflight_005d0c80)() {
    return 1;
}

// Main 005D1180 / Server 005D0C90: read the ready byte anew.
__declspec(noinline) std::uint8_t __fastcall INPUT_IMAGE(input_object_ready_005d1180, input_object_ready_005d0c90)(void* input, void*) {
    return field<std::uint8_t>(input, 0x24) != 0;
}

// Main 005D0FC0 / Server 005D0AD0 retain both ordered byte stores.
void __fastcall INPUT_IMAGE(clear_input_flags_005d0fc0, clear_input_flags_005d0ad0)(void* input, void*) {
    field<std::uint8_t>(input, 0x24) = 0;
    field<std::uint8_t>(input, 0x25) = 0;
}

// Main 005D0F20 / Server 005D0A30 capture dimensions before virtual setup.
std::uint32_t __fastcall INPUT_IMAGE(begin_input_object_005d0f20, begin_input_object_005d0a30)(void* input, void*,
    std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height) {
    if (!INPUT_IMAGE(input_preflight_005d1170, input_preflight_005d0c80)()) return 0;
    const auto saved_width = width;
    const auto saved_height = height;
    using Setup = void (__thiscall*)(void*, std::int32_t, std::int32_t, std::int32_t, std::int32_t);
    auto* table = field<const std::uintptr_t*>(input, 0);
    reinterpret_cast<Setup>(table[0x1C / 4])(input, x, y, saved_width, saved_height);
    field<std::uint8_t>(input, 0x24) = 1;
    field<std::uint8_t>(input, 0x25) = 1;
    if (GetSystemMetrics(0x17) != 0) field<std::uint8_t>(input, 0x26) = 1;
    field<std::int32_t>(input, 4) = saved_width / 2;
    field<std::int32_t>(input, 8) = saved_height / 2;
    field<std::uint32_t>(input, 0xC) = 0;
    field<std::uint32_t>(input, 0x10) = 0;
    if (INPUT_IMAGE(input_object_ready_005d1180, input_object_ready_005d0c90)(input, nullptr)) return 1;
    using Cleanup = void (__thiscall*)(void*);
    table = field<const std::uintptr_t*>(input, 0);
    reinterpret_cast<Cleanup>(table[0x10 / 4])(input);
    return 0;
}

namespace {

// Main 005D1100 / Server 005D0C10 sample only when both bytes are set.
// The Win32 results are ignored; signed deltas use the low coordinate words.
__declspec(noinline) std::uint8_t __fastcall INPUT_IMAGE(poll_input_cursor_005d1100, poll_input_cursor_005d0c10)(void* input, void*,
    volatile std::int16_t* dx, volatile std::int16_t* dy, volatile std::uint32_t* buttons) {
    if (!field<std::uint8_t>(input, 0x24) || !field<std::uint8_t>(input, 0x25)) return 0;
    POINT cursor;
    GetCursorPos(&cursor);
    ScreenToClient(INPUT_IMAGE(core::main_window_005f50b0, main_window_005f4bc0)(), &cursor);
    const auto delta_x = static_cast<std::int16_t>(
        static_cast<std::uint16_t>(cursor.x) - field<std::uint16_t>(input, 4));
    const auto delta_y = static_cast<std::int16_t>(
        static_cast<std::uint16_t>(cursor.y) - field<std::uint16_t>(input, 8));
    *dx = delta_x;
    *buttons = 0;
    *dy = delta_y;
    return 1;
}

std::int32_t advance_coordinate(std::int32_t prior, std::int16_t delta) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(prior) + delta);
}

void __fastcall INPUT_IMAGE(enable_input_poll_005d0f10, enable_input_poll_005d0a20)(void* input, void*) {
    field<std::uint8_t>(input, 0x25) = 1;
}

void __fastcall INPUT_IMAGE(disable_input_poll_005d0fb0, disable_input_poll_005d0ac0)(void* input, void*) {
    field<std::uint8_t>(input, 0x25) = 0;
}

// Main 005D1010 / Server 005D0B20 write coordinates, then clamp lower before upper.
std::uint8_t __fastcall INPUT_IMAGE(update_input_object_005d1010, update_input_object_005d0b20)(void* input, void*) {
    std::int16_t dx, dy;
    std::uint32_t buttons;
    if (!INPUT_IMAGE(poll_input_cursor_005d1100, poll_input_cursor_005d0c10)(input, nullptr, &dx, &dy, &buttons)) return 0;

    auto& x = field<std::int32_t>(input, 4);
    auto& y = field<std::int32_t>(input, 8);
    const auto next_x = advance_coordinate(x, dx);
    const auto next_y = advance_coordinate(y, dy);
    x = next_x;
    y = next_y;
    if (const auto min_x = field<std::int32_t>(input, 0x14); next_x < min_x) x = min_x;
    if (const auto max_x = field<std::int32_t>(input, 0x1C); x > max_x) x = max_x;
    if (const auto min_y = field<std::int32_t>(input, 0x18); next_y < min_y) y = min_y;
    if (const auto max_y = field<std::int32_t>(input, 0x20); y > max_y) y = max_y;
    const auto previous = field<std::uint32_t>(input, 0xC);
    field<std::uint32_t>(input, 0x10) = previous;
    field<std::uint32_t>(input, 0xC) = buttons;
    return 1;
}

std::uint32_t __fastcall INPUT_IMAGE(restore_input_buttons_005d10a0, restore_input_buttons_005d0bb0)(void* input, void*) {
    const auto previous = field<std::uint32_t>(input, 0x10);
    field<std::uint32_t>(input, 0xC) = previous;
    return previous;
}

}

// Main 00619840 / Server 00619350 clear edges before storing coordinates, then
// check upper before lower. Button edges use fresh mask reads after the history stores.
std::uint8_t __fastcall INPUT_IMAGE(update_foreground_input_00619840, update_foreground_input_00619350)(void* input, void*) {
    std::int16_t dx, dy;
    std::uint32_t buttons;
    if (!INPUT_IMAGE(poll_input_cursor_005d1100, poll_input_cursor_005d0c10)(input, nullptr, &dx, &dy, &buttons)) return 0;

    auto& x = field<std::int32_t>(input, 4);
    auto& y = field<std::int32_t>(input, 8);
    auto& edges = field<std::uint32_t>(input, 0x27);
    const auto max_x = field<std::int32_t>(input, 0x1C);
    const auto old_y = y;
    const auto old_x = x;
    const auto next_x = advance_coordinate(old_x, dx);
    const auto next_y = advance_coordinate(old_y, dy);
    edges = 0;
    x = next_x;
    y = next_y;
    if (next_x > max_x) x = max_x;
    else if (const auto min_x = field<std::int32_t>(input, 0x14); next_x < min_x) x = min_x;
    if (const auto max_y = field<std::int32_t>(input, 0x20); next_y > max_y) y = max_y;
    else if (const auto min_y = field<std::int32_t>(input, 0x18); next_y < min_y) y = min_y;
    if (x != old_x || y != old_y) edges = 1;

    const auto old_buttons = field<std::uint32_t>(input, 0xC);
    if (old_buttons != buttons) {
        field<std::uint32_t>(input, 0x10) = old_buttons;
        field<std::uint32_t>(input, 0xC) = buttons;
        const auto changed = old_buttons ^ buttons;
        if (changed & 1u) edges = edges | (buttons & 1u ? 2u : 4u);
        if (changed & 2u) edges = edges | (buttons & 2u ? 8u : 0x10u);
    }
    return edges != 0;
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace {

// Server 005D0BC0 writes each origin first, selecting its bound by the signed extent.
__declspec(noinline) void __fastcall set_input_rectangle_005d0bc0(void* input, void*,
    std::uint32_t left, std::uint32_t top, std::uint32_t width, std::uint32_t height) {
    if (static_cast<std::int32_t>(width) >= 0) {
        field<std::uint32_t>(input, 0x14) = left;
        field<std::uint32_t>(input, 0x1C) = left + width - 1u;
    } else {
        field<std::uint32_t>(input, 0x1C) = left;
        field<std::uint32_t>(input, 0x14) = left + width;
    }
    if (static_cast<std::int32_t>(height) >= 0) {
        field<std::uint32_t>(input, 0x18) = top;
        field<std::uint32_t>(input, 0x20) = top + height - 1u;
    } else {
        field<std::uint32_t>(input, 0x20) = top;
        field<std::uint32_t>(input, 0x18) = top + height;
    }
}

}

__declspec(noinline) void __fastcall set_foreground_rectangle_00619540(void* input, void*,
    std::uint32_t left, std::uint32_t top, std::uint32_t right, std::uint32_t bottom) {
    const auto height = bottom - top + 1u;
    const auto width = right - left + 1u;
    set_input_rectangle_005d0bc0(input, nullptr, left, top, width, height);
    // 00619540 uses a fresh call frame, then pops its own four arguments.
    __asm { nop }
}
#endif

namespace {

__declspec(noinline) void __fastcall INPUT_IMAGE(dispose_input_object_005d0f00, dispose_input_object_005d0a10)(void*, void*);
__declspec(noinline) void __fastcall INPUT_IMAGE(dispose_foreground_input_006197c0, dispose_foreground_input_006192d0)(void*, void*);

void* __fastcall INPUT_IMAGE(delete_input_object_005d1240, delete_input_object_005d0d50)(void* input, void*, std::uint32_t flags) {
    INPUT_IMAGE(dispose_input_object_005d0f00, dispose_input_object_005d0a10)(input, nullptr);
    if (*reinterpret_cast<const volatile std::uint8_t*>(&flags) & 1u) menus::delete_no_track_object_00401cf0(input);
    return input;
}

void* __fastcall INPUT_IMAGE(delete_foreground_input_00619c60, delete_foreground_input_00619770)(void* input, void*, std::uint32_t flags) {
    INPUT_IMAGE(dispose_foreground_input_006197c0, dispose_foreground_input_006192d0)(input, nullptr);
    if ((*reinterpret_cast<const volatile std::uint8_t*>(&flags) & 1u) && input)
        INPUT_IMAGE(mem_free_005cfccc, ::_memFree)(input);
    return input;
}

void* const INPUT_IMAGE(input_object_table_006f85a8, input_object_table_006f75a8)[] = {
    reinterpret_cast<void*>(INPUT_IMAGE(delete_input_object_005d1240, delete_input_object_005d0d50)),
    reinterpret_cast<void*>(INPUT_IMAGE(enable_input_poll_005d0f10, enable_input_poll_005d0a20)),
    reinterpret_cast<void*>(INPUT_IMAGE(begin_input_object_005d0f20, begin_input_object_005d0a30)),
    reinterpret_cast<void*>(INPUT_IMAGE(disable_input_poll_005d0fb0, disable_input_poll_005d0ac0)),
    reinterpret_cast<void*>(INPUT_IMAGE(clear_input_flags_005d0fc0, clear_input_flags_005d0ad0)),
    reinterpret_cast<void*>(INPUT_IMAGE(update_input_object_005d1010, update_input_object_005d0b20)),
    reinterpret_cast<void*>(INPUT_IMAGE(restore_input_buttons_005d10a0, restore_input_buttons_005d0bb0)),
    reinterpret_cast<void*>(INPUT_IMAGE(set_input_rectangle_005d10b0, set_input_rectangle_005d0bc0))
};

void* const INPUT_IMAGE(foreground_input_table_006fa884, foreground_input_table_006f9884)[] = {
    reinterpret_cast<void*>(INPUT_IMAGE(delete_foreground_input_00619c60, delete_foreground_input_00619770)),
    reinterpret_cast<void*>(INPUT_IMAGE(enable_input_poll_005d0f10, enable_input_poll_005d0a20)),
    reinterpret_cast<void*>(INPUT_IMAGE(begin_input_object_005d0f20, begin_input_object_005d0a30)),
    reinterpret_cast<void*>(INPUT_IMAGE(disable_input_poll_005d0fb0, disable_input_poll_005d0ac0)),
    reinterpret_cast<void*>(INPUT_IMAGE(end_foreground_input_00619830, end_foreground_input_00619340)),
    reinterpret_cast<void*>(INPUT_IMAGE(update_foreground_input_00619840, update_foreground_input_00619350)),
    reinterpret_cast<void*>(INPUT_IMAGE(restore_input_buttons_005d10a0, restore_input_buttons_005d0bb0)),
    reinterpret_cast<void*>(INPUT_IMAGE(set_input_rectangle_005d10b0, set_input_rectangle_005d0bc0)),
    reinterpret_cast<void*>(INPUT_IMAGE(begin_foreground_input_006197d0, begin_foreground_input_006192e0)),
    reinterpret_cast<void*>(INPUT_IMAGE(set_foreground_rectangle_00619a30, set_foreground_rectangle_00619540))
};
static_assert(sizeof(INPUT_IMAGE(input_object_table_006f85a8, input_object_table_006f75a8)) == 0x20);
static_assert(sizeof(INPUT_IMAGE(foreground_input_table_006fa884, foreground_input_table_006f9884)) == 0x28);

__declspec(noinline) void* __fastcall INPUT_IMAGE(initialize_input_object_005d0ee0, initialize_input_object_005d09f0)(void* input, void*) {
    field<void* const*>(input, 0) = INPUT_IMAGE(input_object_table_006f85a8, input_object_table_006f75a8);
    field<std::uint8_t>(input, 0x24) = 0;
    field<std::uint8_t>(input, 0x25) = 0;
    field<std::uint8_t>(input, 0x26) = 0;
    field<std::uint32_t>(input, 0xC) = 0;
    field<std::uint32_t>(input, 0x10) = 0;
    field<std::uint32_t>(input, 4) = 0;
    field<std::uint32_t>(input, 8) = 0;
    return input;
}

__declspec(noinline) void* __fastcall INPUT_IMAGE(initialize_foreground_input_00619790, initialize_foreground_input_006192a0)(void* input, void*) {
    INPUT_IMAGE(initialize_input_object_005d0ee0, initialize_input_object_005d09f0)(input, nullptr);
    field<void* const*>(input, 0) = INPUT_IMAGE(foreground_input_table_006fa884, foreground_input_table_006f9884);
    field<std::uint32_t>(input, 0x27) = 0;
    field<std::uint32_t>(input, 0x2D) = 0;
    field<std::uint8_t>(input, 0x2B) = 1;
    field<std::uint8_t>(input, 0x2C) = 1;
    return input;
}

void __fastcall INPUT_IMAGE(dispose_input_object_005d0f00, dispose_input_object_005d0a10)(void* input, void*) {
    field<void* const*>(input, 0) = INPUT_IMAGE(input_object_table_006f85a8, input_object_table_006f75a8);
}

void __fastcall INPUT_IMAGE(dispose_foreground_input_006197c0, dispose_foreground_input_006192d0)(void* input, void*) {
    field<void* const*>(input, 0) = INPUT_IMAGE(foreground_input_table_006fa884, foreground_input_table_006f9884);
    INPUT_IMAGE(dispose_input_object_005d0f00, dispose_input_object_005d0a10)(input, nullptr);
}

void __cdecl INPUT_IMAGE(exit_foreground_input_00619780, exit_foreground_input_00619290)() {
    INPUT_IMAGE(dispose_foreground_input_006197c0, dispose_foreground_input_006192d0)(
        INPUT_IMAGE(core::game_foreground_view_00f75168, foreground_input_00f741d8), nullptr);
}

}
}

namespace INPUT_IMAGE(nr2003::core, nr2003::server) {

// CRT row 3494 constructs the existing image record before registering its exit.
void __cdecl INPUT_IMAGE(cpp_initializer_00619750, cpp_initializer_00619260)() {
    INPUT_IMAGE(menus::initialize_foreground_input_00619790, initialize_foreground_input_006192a0)(
        INPUT_IMAGE(game_foreground_view_00f75168, foreground_input_00f741d8), nullptr);
    INPUT_IMAGE(register_exit_006c4f40, register_exit_006c4a50)(
        INPUT_IMAGE(menus::exit_foreground_input_00619780, exit_foreground_input_00619290));
}

}
#undef INPUT_IMAGE
#pragma optimize("", on)
#pragma runtime_checks("", restore)
