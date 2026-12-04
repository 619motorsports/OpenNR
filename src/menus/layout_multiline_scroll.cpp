#include "layout_multiline_interaction.h"

namespace nr2003::menus {
using pump_detail::field;

// NR2003.exe 005FCBB0..005FCC94.
std::uint32_t __fastcall handle_multiline_key_005fcbb0(
    void* control,
    void*,
    const std::uint32_t* event) {
    using IsHiddenFn = std::uint32_t (__fastcall*)(void*, void*);

    if (event[0] != 0xB0Bu) {
        return 0xF00Du;
    }

    auto* const vtable = *static_cast<void* const* const*>(control);
    const std::uint32_t hidden = reinterpret_cast<IsHiddenFn>(vtable[0x54 / 4])(control, nullptr);
    if (static_cast<std::uint8_t>(hidden) != 0) {
        return 0xF00Eu;
    }

    const std::uint32_t key = event[1];
    switch (key) {
    case 0x2100:
    case 0x2200:
    case 0x2300:
    case 0x2400:
    case 0x2600:
    case 0x2800:
        break;
    default:
        return 0xF00Eu;
    }

    void* const sprite = field<void*>(field<void*>(control, 0x1B2), 0);
    std::uint32_t count = 1;
    if (key == 0x2100 || key == 0x2200) {
        count = field<std::uint32_t>(sprite, 0x6B) - 1u;
    }
    if (key == 0x2300 || key == 0x2400) {
        count = field<std::uint32_t>(sprite, 0x67);
    }

    if (key == 0x2200 || key == 0x2300 || key == 0x2800) {
        scroll_multiline_forward_005fcd90(sprite, nullptr, count);
    } else {
        scroll_multiline_backward_005fcd30(sprite, nullptr, count);
    }

    const std::uint32_t row = multiline_scroll_row_005fccd0(sprite, nullptr);
    notify_multiline_selection_005fdc00(control, nullptr, row);
    return 0xF00Du;
}

// NR2003.exe 005FCCE0..005FCCEF.
std::uint32_t __fastcall multiline_max_scroll_005fcce0(void* sprite, void*) {
    const std::uint32_t count = field<std::uint32_t>(sprite, 0x67);
    const std::uint32_t visible = field<std::uint32_t>(sprite, 0x6B);
    return static_cast<std::int32_t>(count) > static_cast<std::int32_t>(visible)
        ? count - visible
        : 0u;
}

// NR2003.exe 005FCCF0..005FCD22.
std::uint32_t __fastcall set_multiline_scroll_005fccf0(
    void* sprite,
    void*,
    std::uint32_t row) {
    const std::uint32_t count = field<std::uint32_t>(sprite, 0x67);
    const std::uint32_t visible = field<std::uint32_t>(sprite, 0x6B);
    const std::uint32_t limit = count - visible;
    std::uint32_t target = row;
    if (static_cast<std::int32_t>(target) > static_cast<std::int32_t>(limit)) {
        target = limit;
    }
    if (field<std::uint32_t>(sprite, 0x5F) != target &&
        static_cast<std::int32_t>(count) > static_cast<std::int32_t>(visible)) {
        field<std::uint32_t>(sprite, 0x5F) = target;
        target += visible;
        field<std::uint32_t>(sprite, 0x63) =
            static_cast<std::int32_t>(target) > static_cast<std::int32_t>(count) ? count : target;
    }
    return target;
}

// NR2003.exe 005FCD30..005FCD83.
std::uint32_t __fastcall scroll_multiline_backward_005fcd30(
    void* sprite,
    void*,
    std::uint32_t remaining) {
    std::uint32_t result = field<std::uint32_t>(sprite, 0x5F);
    std::uint32_t boundary = field<std::uint32_t>(sprite, 0x5B);
    if (result == boundary) {
        return result;
    }

    const std::uint32_t count = field<std::uint32_t>(sprite, 0x67);
    result = field<std::uint32_t>(sprite, 0x6B);
    if (static_cast<std::int32_t>(count) <= static_cast<std::int32_t>(result)) {
        return result;
    }

    result = normalize_multiline_scroll_005fcca0(sprite, nullptr);
    if (remaining == 0) {
        return result;
    }

    boundary = field<std::uint32_t>(sprite, 0x5B);
    do {
        result = field<std::uint32_t>(sprite, 0x5F);
        remaining -= 1u;
        if (result == boundary) {
            return result;
        }
        result -= 1u;
        field<std::uint32_t>(sprite, 0x5F) = static_cast<std::int32_t>(result) < 0 ? 0u : result;
        result = field<std::uint32_t>(sprite, 0x63) - 1u;
        field<std::uint32_t>(sprite, 0x63) = static_cast<std::int32_t>(result) < 0 ? 0u : result;
    } while (remaining != 0);
    return result;
}

// NR2003.exe 005FCD90..005FCDD5.
std::uint32_t __fastcall scroll_multiline_forward_005fcd90(
    void* sprite,
    void*,
    std::uint32_t remaining) {
    std::uint32_t result = field<std::uint32_t>(sprite, 0x63);
    std::uint32_t boundary = field<std::uint32_t>(sprite, 0x57);
    if (result == boundary) {
        return result;
    }

    const std::uint32_t count = field<std::uint32_t>(sprite, 0x67);
    result = field<std::uint32_t>(sprite, 0x6B);
    if (static_cast<std::int32_t>(count) <= static_cast<std::int32_t>(result)) {
        return result;
    }

    result = normalize_multiline_scroll_005fcca0(sprite, nullptr);
    if (remaining == 0) {
        return result;
    }

    boundary = field<std::uint32_t>(sprite, 0x57);
    do {
        result = field<std::uint32_t>(sprite, 0x63);
        remaining -= 1u;
        if (result == boundary) {
            return result;
        }
        const std::uint32_t first = field<std::uint32_t>(sprite, 0x5F) + 1u;
        result += 1u;
        field<std::uint32_t>(sprite, 0x5F) = first;
        field<std::uint32_t>(sprite, 0x63) = result;
    } while (remaining != 0);
    return result;
}
}
