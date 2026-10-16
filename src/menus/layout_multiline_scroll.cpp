#include "layout_multiline_interaction.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FCBB0..005FCC94.
__declspec(noinline) std::uint32_t __fastcall handle_multiline_key_005fcbb0(void* control, void*, const std::uint32_t* event) {
    struct Capture { void* control; const std::uint32_t* event; void* child; std::uint32_t result, key, count; }; volatile Capture saved;
    saved.control = control;
    saved.event = event;
    if (field<std::uint32_t>(const_cast<std::uint32_t*>(saved.event), 0) != 0xB0B) return 0xF00D;
    __asm {
        mov ecx, saved.control
        mov eax, dword ptr [ecx]
        call dword ptr [eax+54h]
        mov saved.result, eax
    }
    if (static_cast<std::uint8_t>(saved.result)) return 0xF00E;
    saved.key = field<std::uint32_t>(const_cast<std::uint32_t*>(saved.event), 4);
    switch (saved.key) {
    case 0x2100: case 0x2200: case 0x2300: case 0x2400: case 0x2600: case 0x2800: break;
    default: return 0xF00E;
    }
    saved.child = field<void*>(field<void*>(saved.control, 0x1B2), 0);
    saved.count = 1;
    if (saved.key == 0x2100 || saved.key == 0x2200) saved.count = field<std::uint32_t>(saved.child, 0x6B) - 1u;
    if (saved.key == 0x2300 || saved.key == 0x2400) saved.count = field<std::uint32_t>(saved.child, 0x67);
    if (saved.key == 0x2200 || saved.key == 0x2300 || saved.key == 0x2800) scroll_multiline_forward_005fcd90(saved.child, nullptr, saved.count);
    else scroll_multiline_backward_005fcd30(saved.child, nullptr, saved.count);
    saved.result = multiline_scroll_row_005fccd0(saved.child, nullptr);
    notify_multiline_selection_005fdc00(saved.control, nullptr, saved.result);
    return 0xF00D;
}

// NR2003.exe 005FCCE0..005FCCEF.
__declspec(noinline) std::uint32_t __fastcall multiline_max_scroll_005fcce0(void* sprite, void*) {
    struct Capture { std::uint32_t count, visible; }; volatile Capture saved;
    saved.count = field<std::uint32_t>(sprite, 0x67);
    saved.visible = field<std::uint32_t>(sprite, 0x6B);
    return static_cast<std::int32_t>(saved.count) > static_cast<std::int32_t>(saved.visible) ? saved.count - saved.visible : 0;
}

// NR2003.exe 005FCCF0..005FCD22.
__declspec(noinline) std::uint32_t __fastcall set_multiline_scroll_005fccf0(void* sprite, void*, std::uint32_t row) {
    struct Capture { void* sprite; std::uint32_t count, visible, limit, result; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.count = field<std::uint32_t>(saved.sprite, 0x67);
    saved.result = row;
    saved.visible = field<std::uint32_t>(saved.sprite, 0x6B);
    saved.limit = saved.count - saved.visible;
    if (static_cast<std::int32_t>(saved.result) > static_cast<std::int32_t>(saved.limit)) saved.result = saved.limit;
    if (field<std::uint32_t>(saved.sprite, 0x5F) != saved.result && static_cast<std::int32_t>(saved.count) > static_cast<std::int32_t>(saved.visible)) {
        field<std::uint32_t>(saved.sprite, 0x5F) = saved.result;
        saved.result += saved.visible;
        field<std::uint32_t>(saved.sprite, 0x63) = saved.result;
        if (static_cast<std::int32_t>(saved.result) > static_cast<std::int32_t>(saved.count)) field<std::uint32_t>(saved.sprite, 0x63) = saved.count;
    }
    return saved.result;
}

// NR2003.exe 005FCD30..005FCD83.
__declspec(noinline) std::uint32_t __fastcall scroll_multiline_backward_005fcd30(void* sprite, void*, std::uint32_t) {
    struct Capture { void* sprite; std::uint32_t result, boundary, count, remaining; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.result = field<std::uint32_t>(saved.sprite, 0x5F);
    saved.boundary = field<std::uint32_t>(saved.sprite, 0x5B);
    if (saved.result == saved.boundary) return saved.result;
    saved.count = field<std::uint32_t>(saved.sprite, 0x67);
    saved.result = field<std::uint32_t>(saved.sprite, 0x6B);
    if (static_cast<std::int32_t>(saved.count) <= static_cast<std::int32_t>(saved.result)) return saved.result;
    saved.result = normalize_multiline_scroll_005fcca0(saved.sprite, nullptr);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.remaining, eax
    }
    if (!saved.remaining) return saved.result;
    saved.boundary = field<std::uint32_t>(saved.sprite, 0x5B);
    do {
        saved.result = field<std::uint32_t>(saved.sprite, 0x5F);
        saved.remaining -= 1u;
        if (saved.result == saved.boundary) return saved.result;
        saved.result -= 1u;
        field<std::uint32_t>(saved.sprite, 0x5F) = saved.result;
        if (static_cast<std::int32_t>(saved.result) < 0) field<std::uint32_t>(saved.sprite, 0x5F) = 0;
        saved.result = field<std::uint32_t>(saved.sprite, 0x63) - 1u;
        field<std::uint32_t>(saved.sprite, 0x63) = saved.result;
        if (static_cast<std::int32_t>(saved.result) < 0) field<std::uint32_t>(saved.sprite, 0x63) = 0;
    } while (saved.remaining);
    return saved.result;
}

// NR2003.exe 005FCD90..005FCDD5.
__declspec(noinline) std::uint32_t __fastcall scroll_multiline_forward_005fcd90(void* sprite, void*, std::uint32_t) {
    struct Capture { void* sprite; std::uint32_t result, boundary, count, remaining, first; }; volatile Capture saved;
    saved.sprite = sprite;
    saved.result = field<std::uint32_t>(saved.sprite, 0x63);
    saved.boundary = field<std::uint32_t>(saved.sprite, 0x57);
    if (saved.result == saved.boundary) return saved.result;
    saved.count = field<std::uint32_t>(saved.sprite, 0x67);
    saved.result = field<std::uint32_t>(saved.sprite, 0x6B);
    if (static_cast<std::int32_t>(saved.count) <= static_cast<std::int32_t>(saved.result)) return saved.result;
    saved.result = normalize_multiline_scroll_005fcca0(saved.sprite, nullptr);
    __asm {
        mov eax, dword ptr [ebp+8]
        mov saved.remaining, eax
    }
    if (!saved.remaining) return saved.result;
    saved.boundary = field<std::uint32_t>(saved.sprite, 0x57);
    do {
        saved.result = field<std::uint32_t>(saved.sprite, 0x63);
        saved.remaining -= 1u;
        if (saved.result == saved.boundary) return saved.result;
        saved.first = field<std::uint32_t>(saved.sprite, 0x5F) + 1u;
        saved.result += 1u;
        field<std::uint32_t>(saved.sprite, 0x5F) = saved.first;
        field<std::uint32_t>(saved.sprite, 0x63) = saved.result;
    } while (saved.remaining);
    return saved.result;
}
}
