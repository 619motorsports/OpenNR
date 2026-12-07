#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "keyboard_input_messages.h"

namespace nr2003::server {

HWND __cdecl main_window_005f4bc0();
HINSTANCE __cdecl application_instance_005f4bd0();
LRESULT CALLBACK input_outer_callback_0060f920(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK input_keyboard_callback_005d0e30(HWND, UINT, WPARAM, LPARAM);
std::int32_t __cdecl compare_strings_006c6040(const char*, const char*);

volatile std::uint8_t window_input_mode_00755538 = 1;
volatile std::uint8_t window_input_ready_00755539 = 1;
volatile std::int32_t pending_view_overlay_0075553c = -1;

extern volatile LONG input_outer_previous_00f71888;
extern volatile std::uint8_t input_start_flag_00f718e0;
extern volatile std::int32_t window_input_width_00f718e4;
extern volatile std::int32_t window_input_height_00f718e8;
extern HCURSOR volatile input_idle_cursor_00f718f8;
extern HCURSOR volatile input_active_cursor_00f718fc;
extern volatile DWORD input_previous_class_cursor_00f71900;
extern volatile DWORD input_previous_class_icon_00f71904;
extern HICON volatile input_icon_00f71908;

extern volatile std::uint32_t input_key_filter_codes_00f5b9f8[];
extern volatile std::uint32_t input_key_state_00f5be00[256];
extern network::RtsRingDescriptor input_ring_00f5c204;
extern volatile std::uint8_t input_key_flag_00f5c218;
extern volatile std::uint32_t input_modifiers_00f5c21c;
extern volatile LONG input_signal_00f5c220;
extern std::uint32_t input_ring_storage_00f5c228[16];
extern volatile std::uint8_t input_keyboard_active_00f5c268;
extern volatile LONG input_keyboard_previous_00f5c564;
extern volatile std::uint32_t input_key_event_00f5c200;
extern volatile std::uint32_t input_last_key_00f5c568;
extern volatile std::uint32_t input_last_message_00f5c56c;

// Server 005CFD40 and 005CFE30 use Main's update rules on separate data.
std::uint32_t __cdecl press_input_key_005cfd40(std::uint32_t index) {
    return input::press_key(input_key_state_00f5be00, input_modifiers_00f5c21c, input_key_flag_00f5c218, index);
}

std::uint32_t __cdecl release_input_key_005cfe30(std::uint32_t index) {
    return input::release_key(input_key_state_00f5be00, input_modifiers_00f5c21c, index);
}

// Server 005D1570.
void __cdecl handle_input_key_message_005d1570(UINT message, std::uint32_t key) {
    input::handle_key_message<press_input_key_005cfd40, release_input_key_005cfe30>(message, key,
        input_modifiers_00f5c21c, input_last_key_00f5c568, input_last_message_00f5c56c);
}

// Server 005D14B0 calls its own locale comparison.
std::uint32_t __cdecl key_from_windows_name_005d14b0(WPARAM, LPARAM key_data) {
    return input::key_from_windows_name<compare_strings_006c6040>(key_data);
}

namespace {
struct ServerKeyboard {
    static constexpr auto update_key = handle_input_key_message_005d1570;
    static constexpr auto name_key = key_from_windows_name_005d14b0;
    static constexpr auto press = press_input_key_005cfd40;
    static constexpr auto release = release_input_key_005cfe30;
    static constexpr auto* keys = input_key_state_00f5be00;

    static void enqueue(std::uint32_t code) {
        input::enqueue_key_event(&input_ring_00f5c204, input_modifiers_00f5c21c, input_key_event_00f5c200, code);
    }
};
}

// Server 005D0E30.
LRESULT CALLBACK input_keyboard_callback_005d0e30(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    return input::keyboard_callback<ServerKeyboard>(window, message, wparam, lparam,
        input_keyboard_callback_005d0e30, input_keyboard_previous_00f5c564);
}

// 005D0D70. Each toggle is sampled after the preceding key transitions.
__declspec(noinline) void __cdecl install_keyboard_input_005d0d70() {
    input_keyboard_previous_00f5c564 = SetWindowLongA(
        main_window_005f4bc0(), GWL_WNDPROC, static_cast<LONG>(nr::platform::ptr_to_u32(input_keyboard_callback_005d0e30)));
    if (GetKeyState(VK_CAPITAL) & 1) {
        press_input_key_005cfd40(VK_CAPITAL);
        release_input_key_005cfe30(VK_CAPITAL);
    }
    if (GetKeyState(VK_NUMLOCK) & 1) {
        press_input_key_005cfd40(0xc3);
        release_input_key_005cfe30(0xc3);
    }
    if (GetKeyState(VK_SCROLL) & 1) {
        press_input_key_005cfd40(0xc4);
        release_input_key_005cfe30(0xc4);
    }
}

// 005D0DF0. This read is unconditional once the window is valid.
__declspec(noinline) void __cdecl restore_keyboard_input_005d0df0() {
    const HWND window = main_window_005f4bc0();
    if (window && IsWindow(window)) {
        GetWindowLongA(window, GWL_WNDPROC);
        SetWindowLongA(window, GWL_WNDPROC, input_keyboard_previous_00f5c564);
    }
}

// 005CFB00 is also called independently of setup.
__declspec(noinline) void __cdecl clear_keyboard_input_005cfb00() {
    const auto modifiers = input_modifiers_00f5c21c;
    input_key_flag_00f5c218 = 0;
    input_modifiers_00f5c21c = modifiers & 0xffc0ffffu;
    for (auto& key : input_key_state_00f5be00) key = key & 0xfe00fffdu;
}

// 005CFB40. Read the current count before advancing the tail.
void __cdecl drain_keyboard_input_005cfb40() {
    const auto used = ::ringbufUsed(&input_ring_00f5c204);
    ::ringbufAdvanceTail(&input_ring_00f5c204, used);
}

// 005CFAA0. 005F8A40 stores -1 to the signal; 005CFA10 imports ringbufInit.
__declspec(noinline) void __cdecl begin_keyboard_input_005cfaa0() {
    for (auto& key : input_key_state_00f5be00) key = 0;
    input_key_flag_00f5c218 = 0;
    input_modifiers_00f5c21c = 0;
    input_key_filter_codes_00f5b9f8[0] = 0;
    input_signal_00f5c220 = -1;
    ::ringbufInit(&input_ring_00f5c204, 16, sizeof(std::uint32_t), input_ring_storage_00f5c228);
    input_keyboard_active_00f5c268 = 1;
    install_keyboard_input_005d0d70();
    clear_keyboard_input_005cfb00();
}

// 005CFAF0.
__declspec(noinline) void __cdecl end_keyboard_input_005cfaf0() {
    input_keyboard_active_00f5c268 = 0;
    restore_keyboard_input_005d0df0();
}

// 0060DE10.
__declspec(noinline) void __cdecl configure_window_input_0060de10(
    std::uint32_t idle_cursor_id, std::uint32_t active_cursor_id, std::uint32_t icon_id) {
    POINT point;
    point.y = 240;
    window_input_height_00f718e8 = 240;
    point.x = 320;
    window_input_width_00f718e4 = 320;
    ClientToScreen(main_window_005f4bc0(), &point);
    SetCursorPos(point.x, point.y);

    input_idle_cursor_00f718f8 = LoadCursorA(application_instance_005f4bd0(), MAKEINTRESOURCEA(idle_cursor_id));
    input_active_cursor_00f718fc = LoadCursorA(application_instance_005f4bd0(), MAKEINTRESOURCEA(active_cursor_id));
    input_icon_00f71908 = LoadIconA(application_instance_005f4bd0(), MAKEINTRESOURCEA(icon_id));
    input_previous_class_cursor_00f71900 = GetClassLongA(main_window_005f4bc0(), GCL_HCURSOR);
    input_previous_class_icon_00f71904 = GetClassLongA(main_window_005f4bc0(), GCL_HICON);
    if (const HICON icon = input_icon_00f71908) {
        SetClassLongA(main_window_005f4bc0(), GCL_HICON, static_cast<LONG>(nr::platform::ptr_to_u32(icon)));
    }
    ShowCursor(window_input_mode_00755538 == 0);
    window_input_ready_00755539 = 1;
}

// 0060DDC0. Install the outer procedure before starting the keyboard layer.
void __cdecl begin_0060ddc0(std::uint8_t mode, std::uint32_t idle_cursor_id,
                            std::uint32_t active_cursor_id, std::uint32_t icon_id) {
    window_input_mode_00755538 = mode;
    input_start_flag_00f718e0 = 0;
    pending_view_overlay_0075553c = -1;
    configure_window_input_0060de10(idle_cursor_id, active_cursor_id, icon_id);
    input_outer_previous_00f71888 = SetWindowLongA(
        main_window_005f4bc0(), GWL_WNDPROC, static_cast<LONG>(nr::platform::ptr_to_u32(input_outer_callback_0060f920)));
    begin_keyboard_input_005cfaa0();
}

// 0060DF40. The previous icon and loaded icon slots are not cleared.
__declspec(noinline) void __cdecl restore_window_input_0060df40() {
    const DWORD cursor = input_previous_class_cursor_00f71900;
    SetClassLongA(main_window_005f4bc0(), GCL_HCURSOR, static_cast<LONG>(cursor));
    if (input_icon_00f71908) {
        if (const DWORD icon = input_previous_class_icon_00f71904) {
            SetClassLongA(main_window_005f4bc0(), GCL_HICON, static_cast<LONG>(icon));
        }
    }
    if (const HCURSOR idle_cursor = input_idle_cursor_00f718f8) DestroyCursor(idle_cursor);
    if (const HCURSOR active_cursor = input_active_cursor_00f718fc) DestroyCursor(active_cursor);
    if (const HICON icon = input_icon_00f71908) DestroyIcon(icon);
    input_idle_cursor_00f718f8 = nullptr;
    input_active_cursor_00f718fc = nullptr;
    input_previous_class_cursor_00f71900 = 0;
}

// 0060DF00. Remove the two subclasses in reverse order.
void __cdecl end_0060df00() {
    end_keyboard_input_005cfaf0();
    const HWND window = main_window_005f4bc0();
    if (window && IsWindow(window)) {
        GetWindowLongA(window, GWL_WNDPROC);
        SetWindowLongA(window, GWL_WNDPROC, input_outer_previous_00f71888);
    }
    restore_window_input_0060df40();
}

extern network::RtsRingDescriptor foreground_input_ring_00f741c4;
network::RtsRingDescriptor view_input_ring_00f76c90;
network::RtsRingDescriptor deferred_view_input_ring_00f76ca4;
network::RtsRingDescriptor game_foreground_ring_00c0658c;

namespace {
struct ForegroundEvent { std::uint32_t words[5]; };
NR_ASSERT_LAYOUT_32((sizeof(ForegroundEvent) == 20), "");
ForegroundEvent view_input_storage_00f74210[0x220];
ForegroundEvent deferred_view_input_storage_00f76cb8[64];
std::uint32_t game_foreground_ring_storage_00c05f68[128];

void queue_view_event(const ForegroundEvent& event) {
    if (ringbufAvail(&view_input_ring_00f76c90) > 0)
        ringbufWrite(&view_input_ring_00f76c90, 1, &event);
}
}

// Server 0061A0E0..0061A112.
std::int32_t __cdecl initialize_view_input_rings_0061a0e0() {
    ringbufInit(&view_input_ring_00f76c90, 0x220, sizeof(ForegroundEvent), view_input_storage_00f74210);
    ringbufInit(&deferred_view_input_ring_00f76ca4, 64, sizeof(ForegroundEvent), deferred_view_input_storage_00f76cb8);
    return 1;
}

// Ring setup within the Server background callback at 0055CCB6.
void __cdecl initialize_game_foreground_ring_0055ccb6() {
    ringbufInit(&game_foreground_ring_00c0658c, 128, sizeof(std::uint32_t), game_foreground_ring_storage_00c05f68);
}

// Server 005D1350..005D14B0.
bool __cdecl suppress_key_translation_005d1350(const MSG* message) {
    return input::suppress_key_translation<key_from_windows_name_005d14b0>(message, input_key_filter_codes_00f5b9f8);
}

// Server 0060F8B0..0060F914.
void __cdecl pump_foreground_messages_0060f8b0() {
    input::pump_foreground_messages<suppress_key_translation_005d1350>();
}

// Server 005CFCE0..005CFD27.
std::uint32_t __cdecl take_profile_key_005cfce0(std::uint32_t* modifiers) {
    if (ringbufUsed(&input_ring_00f5c204) <= 0) return 0;
    std::uint32_t word;
    ringbufRead(&word, 1, &input_ring_00f5c204);
    if (modifiers) *modifiers = word & 0x01ff0000u;
    return word & 0xfe00ffffu;
}

// Server 00619590..006195BF. The input object's receiver is not read.
std::uint8_t __fastcall take_foreground_pointer_00619590(void*, void*, void* event) {
    if (ringbufUsed(&foreground_input_ring_00f741c4) <= 0) return 0;
    ringbufRead(event, 1, &foreground_input_ring_00f741c4);
    return 1;
}

// Server 0061A2C0..0061A3D0. Short packets reuse the untouched words.
void __cdecl transfer_foreground_events_0061a2c0(void* gameplay_ring) {
    ForegroundEvent event;
    while (take_foreground_pointer_00619590(nullptr, nullptr, &event)) queue_view_event(event);
    std::uint32_t modifiers;
    for (auto key = take_profile_key_005cfce0(&modifiers); key; key = take_profile_key_005cfce0(&modifiers)) {
        event.words[0] = 0xb0b;
        event.words[1] = key;
        event.words[2] = modifiers;
        queue_view_event(event);
    }
    while (ringbufUsed(gameplay_ring) > 0) {
        ringbufRead(&event.words[1], 1, gameplay_ring);
        event.words[0] = 0xb0d;
        queue_view_event(event);
    }
}

}
