#pragma once

#include <cstdint>

#include <array>
#include <windows.h>

namespace nr2003::input {

inline std::uint32_t modifier_bit(std::uint32_t key) {
    switch (key) {
    case 0x10: return 0x00010000;
    case 0xc0: return 0x00020000;
    case 0x11: return 0x00040000;
    case 0xc1: return 0x00080000;
    case 0x12: return 0x00100000;
    case 0xc2: return 0x00200000;
    case 0x14: return 0x00400000;
    case 0xc3: return 0x00800000;
    case 0xc4: return 0x01000000;
    default: return 0;
    }
}

inline volatile std::uint32_t& key_word(volatile std::uint32_t* keys, std::uint32_t index) {
    return *reinterpret_cast<volatile std::uint32_t*>(reinterpret_cast<std::uintptr_t>(keys) + index * 4u);
}

inline std::uint32_t press_key(volatile std::uint32_t* keys, volatile std::uint32_t& modifiers,
    volatile std::uint8_t& changed, std::uint32_t index) {
    const auto bit = modifier_bit(index);
    if (bit) {
        const auto previous = modifiers;
        modifiers = bit >= 0x00400000 ? previous ^ bit : previous | bit;
    }
    auto& key = key_word(keys, index);
    const auto previous = key;
    const auto active_modifiers = modifiers;
    changed = 1;
    key = (previous & 0xfe00ffffu) | active_modifiers | 3;
    return index;
}

inline std::uint32_t release_key(volatile std::uint32_t* keys, volatile std::uint32_t& modifiers,
    std::uint32_t index) {
    const auto bit = modifier_bit(index);
    if (bit && bit < 0x00400000) modifiers = modifiers & ~bit;
    auto& key = key_word(keys, index);
    key = key & 0xfffffffeu;
    return index;
}

template<auto Press, auto Release>
void handle_key_message(UINT message, std::uint32_t key, const volatile std::uint32_t& modifiers,
    volatile std::uint32_t& last_key, volatile std::uint32_t& last_message) {
    const auto active = modifiers;
    const bool press = message == WM_KEYDOWN || message == WM_SYSKEYDOWN;
    bool ignore = false;
    if ((active & 0x00800000u) && key == 0xc0 && press) {
        const auto previous = last_key;
        if (previous == 0x0c || (previous >= 0xb0 && previous <= 0xb9) ||
            (previous >= 0xbd && previous <= 0xbe)) {
            const auto prior_message = last_message;
            ignore = prior_message == WM_KEYUP || prior_message == WM_SYSKEYUP;
        }
    }
    if (press) {
        if (!ignore) Press(key);
    } else if (message == WM_KEYUP || message == WM_SYSKEYUP) {
        Release(key);
    }
    last_key = key;
    last_message = message;
}

using KeyTable = std::array<std::uint8_t, 256>;

constexpr void map_range(KeyTable& table, unsigned first, unsigned last, unsigned code) {
    for (; first <= last; ++first, ++code) table[first] = static_cast<std::uint8_t>(code);
}

// A zero code defers to the ANSI key name.
inline constexpr auto virtual_key_codes = [] {
    KeyTable table{};
    for (const auto key : {VK_BACK, VK_TAB, VK_CAPITAL, VK_ESCAPE, VK_SPACE, VK_APPS}) {
        table[key] = static_cast<std::uint8_t>(key);
    }
    map_range(table, '0', '9', '0');
    map_range(table, 'A', 'Z', 'A');
    constexpr std::uint8_t keypad[] = {
        0xb8, 0xb2, 0xb7, 0xb1, 0xb4, 0x0c, 0xb6, 0xb3, 0xb5, 0xb0,
        0xbb, 0xbd, 0, 0xbc, 0xb9, 0xba,
    };
    for (unsigned i = 0; i < sizeof keypad; ++i) table[VK_NUMPAD0 + i] = keypad[i];
    map_range(table, VK_NUMLOCK, VK_SCROLL, 0xc3);
    return table;
}();

// Main 007544D8 and Server 00753540 use the same single-byte names.
inline constexpr auto name_byte_codes = [] {
    KeyTable table{};
    table[' '] = ' ';
    map_range(table, '!', '/', 0x60);
    map_range(table, '0', '9', '0');
    map_range(table, ':', '@', 0x6f);
    map_range(table, 'A', 'Z', 'A');
    map_range(table, '[', '`', 0x76);
    map_range(table, 'a', 'z', 'A');
    map_range(table, '{', '~', 0x7c);
    map_range(table, 0xa1, 0xa8, 0x80);
    table[0xaa] = 0x88;
    table[0xb0] = 0x89;
    map_range(table, 0xb2, 0xb5, 0x8a);
    table[0xba] = 0x89;
    map_range(table, 0xbf, 0xd6, 0x8e);
    map_range(table, 0xd9, 0xdd, 0xa6);
    table[0xdf] = 0xab;
    map_range(table, 0xe0, 0xf6, 0x8f);
    map_range(table, 0xf9, 0xfd, 0xa6);
    table[0xff] = 0xac;
    return table;
}();

template<auto Compare>
std::uint32_t key_from_windows_name(LPARAM key_data) {
    char name[16];
    // Native uses the name buffer, not the API result.
    GetKeyNameTextA(static_cast<LONG>(key_data), name, static_cast<int>(sizeof name));
    if (name[0] && !name[1]) return name_byte_codes[static_cast<unsigned char>(name[0])];

    if (Compare(name, "circumflex") == 0) return 0x79;
    if (Compare(name, "acute") == 0) return 0x66;
    if (Compare(name, "grave") == 0) return 0x7b;
    if (Compare(name, "umlaut") == 0) return 0x87;
    return 0;
}

template<auto KeyFromName>
bool suppress_key_translation(const MSG* message, const volatile std::uint32_t* filter) {
    if (message->message != WM_KEYDOWN) return false;

    const auto key = message->wParam;
    const auto key_data = static_cast<std::uint32_t>(message->lParam);
    const bool extended = (key_data & 0x01000000) != 0;
    std::uint32_t code;
    switch (key) {
    case VK_SHIFT:
        switch ((key_data >> 16) & 0xff) {
        case 0x2a: code = 0x10; break;
        case 0x36: code = 0xc0; break;
        default: return false;
        }
        break;
    case VK_CONTROL: code = extended ? 0xc1 : 0x11; break;
    case VK_MENU:    code = extended ? 0xc2 : 0x12; break;
    case VK_RETURN:  code = extended ? 0xbe : 0x0d; break;
    case VK_INSERT:  code = extended ? 0x12d : 0xb8; break;
    case VK_DELETE:  code = extended ? 0x12e : 0xb9; break;
    case VK_PAUSE:
    case VK_CLEAR:
    case VK_SNAPSHOT:
    case VK_LWIN:
    case VK_RWIN:
        code = static_cast<std::uint32_t>(key);
        break;
    default:
        if (key >= VK_PRIOR && key <= VK_DOWN) {
            code = extended ? static_cast<std::uint32_t>(key) : 0xb0 + static_cast<std::uint32_t>(key - VK_PRIOR);
        } else if (key >= VK_F1 && key <= VK_F16) {
            code = static_cast<std::uint32_t>(key) + 0x55;
        } else {
            code = virtual_key_codes[key & 0xff];
            if (code == 0) code = KeyFromName(key, message->lParam);
        }
        break;
    }
    if (!code) return false;

    for (;;) {
        const auto previous = *filter++;
        if (!previous) return false;
        if (previous == code) return true;
    }
}

template<auto Suppress>
void pump_foreground_messages() {
    MSG message;
    while (PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE)) {
        if (!Suppress(&message)) TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}
}
