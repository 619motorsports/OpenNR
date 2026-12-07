#include "../platform/ptr32.h"
#include "layout_row_pointer_events.h"
#include <intrin.h>
namespace nr2003::menus {
// Preserve captured coordinates, public callback words, signed division, and partial results.
#pragma runtime_checks("", off)
// Main 00605A80..00605B71. Capture Y before X, then retain both through the child query.
__declspec(noinline) std::int32_t __fastcall hit_row_list_00605a80(void* rows, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(rows);
    Word selected = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
    Word candidate;
    if (static_cast<std::int32_t>(selected) >= 0 &&
        static_cast<std::int32_t>(selected) < static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0xAFu))) {
        const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        candidate = buffer + selected * 4u;
    } else {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
        const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        candidate = buffer + count * 4u;
    }
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
    const auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word y = home[1];
    const Word x = home[0];
    if (candidate != buffer + count * 4u) {
        const Word child = *reinterpret_cast<const volatile Word*>(candidate);
        const Word table = *reinterpret_cast<const volatile Word*>(child);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x68u);
        using Query = Word (__fastcall*)(void*, Word, Word, Word);
        const Word result = reinterpret_cast<Query>(method)(reinterpret_cast<void*>(child), table, x, y);
        if (static_cast<std::int32_t>(result) >= 0) {
            selected = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
            select_file_list_row_00605a30(rows, nullptr, selected);
            return static_cast<std::int32_t>(result + 1u);
        }
    }
    if (static_cast<std::int32_t>(x) < static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 8u))) return -1;
    if (static_cast<std::int32_t>(x) > static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0x10u))) return -1;
    const Word top = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    if (static_cast<std::int32_t>(y) < static_cast<std::int32_t>(top)) return -1;
    if (static_cast<std::int32_t>(y) > static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0x14u))) return -1;
    const Word first = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
    const Word height = *reinterpret_cast<const volatile Word*>(self + 0x53u);
    const Word quotient = static_cast<Word>(static_cast<std::int32_t>(y - top - 1u) / static_cast<std::int32_t>(height));
    const Word row = quotient + first;
    if (static_cast<std::int32_t>(row) >= 0 &&
        static_cast<std::int32_t>(row) < static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0xAFu))) {
        const Word current = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        candidate = current + row * 4u;
    } else {
        const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
        const Word current = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        candidate = current + current_count * 4u;
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    const Word current = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
    if (candidate != current + current_count * 4u) {
        const Word child = *reinterpret_cast<const volatile Word*>(candidate);
        if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(child + 0x6Fu)) > 0) return -1;
    }
    if (row != *reinterpret_cast<const volatile Word*>(self + 0x57u)) select_file_list_row_00605a30(rows, nullptr, row);
    return 0;
}
#pragma runtime_checks("", restore)
// Main 00605C30..00605D52 updates hovered popup selection and edge auto-scroll speed.
std::uint32_t __fastcall hover_row_list_00605c30(
    void* rows, void*, std::uint32_t x, std::uint32_t y) {
    using pump_detail::field;
    if (!field<std::uint8_t>(rows, 0x18)) return 0;

    const auto selected = field<std::int32_t>(rows, 0x5B);
    const auto child_count = field<std::int32_t>(rows, 0xAF);
    auto** children = field<void**>(rows, 0xBB);
    void** candidate = (selected >= 0 && selected < child_count)
        ? (children + selected)
        : (children + child_count);
    if (candidate != children + child_count) {
        void* child = *candidate;
        auto* table = field<const volatile std::uintptr_t*>(child, 0);
        reinterpret_cast<void(__thiscall*)(void*, std::uint32_t, std::uint32_t)>(
            table[0x6C / 4])(child, x, y);
    }

    const auto sx = static_cast<std::int32_t>(x);
    const auto sy = static_cast<std::int32_t>(y);
    if (sx < field<std::int32_t>(rows, 0x8) || sx > field<std::int32_t>(rows, 0x10)) {
        return 0;
    }

    const auto top = field<std::int32_t>(rows, 0xC);
    const auto row_height = field<std::int32_t>(rows, 0x53);
    field<std::uint32_t>(rows, 0x47) = 0;
    std::int32_t row = (sy - top - 1) / row_height;

    if (sy - 1 < top) {
        row = 0;
        field<std::uint32_t>(rows, 0x47) = 1;
        std::int32_t speed = 5 - (top - sy + 1) / 25;
        if (speed < 1) speed = 1;
        field<std::int32_t>(rows, 0x6B) = speed;
    }

    const auto visible_rows = field<std::int32_t>(rows, 0x63);
    if (row >= visible_rows) {
        row = visible_rows - 1;
        field<std::uint32_t>(rows, 0x47) = 2;
        std::int32_t speed = 5 - (sy - visible_rows * row_height - top - 1) / 25;
        if (speed < 1) speed = 1;
        field<std::int32_t>(rows, 0x6B) = speed;
    }

    row += field<std::int32_t>(rows, 0x5F);
    const auto total_rows = field<std::int32_t>(rows, 0x6F);
    if (row >= total_rows) {
        row = total_rows - 1;
    }
    select_file_list_popup_00605b80(rows, nullptr, static_cast<std::uint32_t>(row));
    return 0;
}
}
