#include "layout_column_selection.h"
#include "layout_column_row_selection.h"
#include <intrin.h>

namespace nr2003::menus {
// Native public outputs, pending calls, and saved selection scratch can alias.
// Main 00608B70..00608B9B returns the late column-output pointer.
__declspec(noinline) std::uint32_t __fastcall column_control_selection_00608b70(
    void* control, void*, std::uint32_t*, std::uint32_t*) {
    using Word = std::uint32_t;
    const Word mode = column_selection_enabled_00608c60(control, nullptr);
    if (!mode) return mode;
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word row_output = homes[0];
    const Word self = reinterpret_cast<Word>(control);
    const Word row = *reinterpret_cast<const volatile Word*>(self + 0x1C3u);
    *reinterpret_cast<volatile Word*>(row_output) = row;
    const Word column_output = homes[1];
    if (column_output) {
        const Word column = *reinterpret_cast<const volatile Word*>(self + 0x1C7u);
        *reinterpret_cast<volatile Word*>(column_output) = column;
    }
    return column_output;
}
#pragma runtime_checks("", off)
// Main 00608BA0..00608C5D. Retain full words on paths that replace only AL.
__declspec(noinline) std::uint32_t __fastcall set_column_control_selection_00608ba0(
    void* control, void*, std::int32_t, std::int32_t, std::uint32_t) {
    using Word = std::uint32_t;
    Word result = column_selection_enabled_00608c60(control, nullptr);
    if (!result) return result;
    const Word self = reinterpret_cast<Word>(control);
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    result = static_cast<Word>(column_row_count_00607ac0(reinterpret_cast<void*>(child), nullptr));
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word row = homes[0];
    bool changed = false;
    if (static_cast<std::int32_t>(row) < static_cast<std::int32_t>(result)) {
        const Word previous = *reinterpret_cast<const volatile Word*>(self + 0x1C3u);
        const Word column = homes[1];
        result = previous;
        if (previous != row || *reinterpret_cast<const volatile Word*>(self + 0x1C7u) != column) {
            if (previous != 0xFFFFFFFFu || *reinterpret_cast<const volatile Word*>(self + 0x1C7u) != previous) {
                const Word previous_column = *reinterpret_cast<const volatile Word*>(self + 0x1C7u);
                clear_column_selection_00607dd0(reinterpret_cast<void*>(child), nullptr,
                    static_cast<std::int32_t>(previous), static_cast<std::int32_t>(previous_column));
            }
            *reinterpret_cast<volatile Word*>(self + 0x1C3u) = row;
            *reinterpret_cast<volatile Word*>(self + 0x1C7u) = column;
            if (row != 0xFFFFFFFFu || column != row) {
                mark_column_selection_00607d00(reinterpret_cast<void*>(child), nullptr,
                    static_cast<std::int32_t>(row), static_cast<std::int32_t>(column));
            }
            changed = true;
        }
    }
    const auto reveal = *reinterpret_cast<const volatile std::uint8_t*>(homes + 2);
    if (reveal != 0) {
        result = *reinterpret_cast<const volatile Word*>(self + 0x1C3u);
        if (result != 0xFFFFFFFFu) {
            result = ensure_column_row_visible_00608520(reinterpret_cast<void*>(child), nullptr,
                static_cast<std::int32_t>(result));
        }
    }
    if (changed) {
        const Word notified = notify_column_row_scroll_00608ca0(control, nullptr);
        column_selection_hook_00608d70(control, nullptr);
        return notified;
    }
    return result & 0xFFFFFF00u;
}
#pragma runtime_checks("", restore)
// Main 00608520..0060857B, 92 bytes. Keep each branch's table-read order.
__declspec(noinline) std::uint32_t __fastcall ensure_column_row_visible_00608520(void* column, void*, std::int32_t) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word requested = home[0];
    const Word self = reinterpret_cast<Word>(column);
    const Word first = *reinterpret_cast<const volatile Word*>(self + 0x7Bu);
    if (static_cast<std::int32_t>(requested) >= static_cast<std::int32_t>(first)) {
        const Word visible = *reinterpret_cast<const volatile Word*>(self + 0x83u);
        if (static_cast<std::int32_t>(requested) < static_cast<std::int32_t>(first + visible)) return first;
    }
    const Word visible = *reinterpret_cast<const volatile Word*>(self + 0x83u);
    const Word count = static_cast<Word>(column_row_count_00607ac0(column, nullptr));
    *reinterpret_cast<volatile Word*>(self + 0x7Fu) = 0;
    Word table;
    if (static_cast<std::int32_t>(visible - count + requested) > 0) {
        *reinterpret_cast<volatile Word*>(self + 0x7Bu) = count - visible;
        table = *reinterpret_cast<const volatile Word*>(self);
    } else {
        table = *reinterpret_cast<const volatile Word*>(self);
        *reinterpret_cast<volatile Word*>(self + 0x7Bu) = requested;
    }
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__thiscall*)(void*);
    return reinterpret_cast<Invalidate>(method)(column);
}
__declspec(naked) std::uint32_t __fastcall column_selection_hook_00608d70(void*, void*) {
    __asm {
        _emit 0xC3
    }
}

__declspec(noinline) std::uint32_t __fastcall column_selection_enabled_00608c60(void* object, void*) {
    auto* slot = *reinterpret_cast<void* volatile*>(static_cast<std::uint8_t*>(object) + 0x1B6);
    auto* child = *reinterpret_cast<void* volatile*>(slot);
    return child ? *reinterpret_cast<volatile std::uint32_t*>(static_cast<std::uint8_t*>(child) + 0x8B) : 0;
}
}
