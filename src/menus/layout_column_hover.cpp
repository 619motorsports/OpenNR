#include "layout_column_hover.h"
#include "layout_column_selection.h"
#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "view_manager_pump.h"
#include "core/task_state_exchange.h"
#include <intrin.h>

namespace nr2003::menus {
// Main 00608980..00608A02, 131 bytes. Reload the child between the row and column stages.
__declspec(noinline) std::uint32_t __fastcall update_column_hover_00608980(void* control, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    const Word mode = column_selection_enabled_00608c60(control, nullptr);
    if (mode == 0) return mode;
    const Word row_slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
    const Word row_child = *reinterpret_cast<const volatile Word*>(row_slot);
    const auto y = scaled_pointer_y_00619af0(core::game_foreground_view_00f75168, nullptr);
    const Word projected_row = column_row_at_y_006085f0(reinterpret_cast<void*>(row_child), nullptr, y);
    const Word first_row = *reinterpret_cast<const volatile Word*>(row_child + 0x7Bu);
    const Word current_row = *reinterpret_cast<const volatile Word*>(self + 0x1BBu);
    const Word row = projected_row + first_row;
    using Invalidate = Word (__fastcall*)(void*, void*);
    if (row != current_row) {
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        *reinterpret_cast<volatile Word*>(self + 0x1BBu) = row;
        *reinterpret_cast<volatile Word*>(row_child + 0x8Fu) = row;
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x70u);
        reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(table));
    }
    const Word column_slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
    const Word column_child = *reinterpret_cast<const volatile Word*>(column_slot);
    const auto x = scaled_pointer_x_00619ab0(core::game_foreground_view_00f75168, nullptr);
    const Word column = column_at_x_00608610(reinterpret_cast<void*>(column_child), nullptr, x);
    const Word current_column = *reinterpret_cast<const volatile Word*>(self + 0x1BFu);
    if (column == current_column) return column;
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    *reinterpret_cast<volatile Word*>(column_child + 0x93u) = column;
    *reinterpret_cast<volatile Word*>(self + 0x1BFu) = column;
    const Word method = *reinterpret_cast<const volatile Word*>(table + 0x70u);
    return reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(table));
}
// Main 00608A10..00608A5A, 75 bytes. Carry the captured table in EDX to the callback.
__declspec(noinline) std::uint32_t __fastcall clear_column_hover_00608a10(void* control, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    const Word mode = column_selection_enabled_00608c60(control, nullptr);
    if (mode == 0) return mode;
    const Word row = *reinterpret_cast<const volatile Word*>(self + 0x1BBu);
    if (row == 0xFFFFFFFFu &&
        *reinterpret_cast<const volatile Word*>(self + 0x1BFu) == 0xFFFFFFFFu) return row;
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    *reinterpret_cast<volatile Word*>(self + 0x1BBu) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile Word*>(self + 0x1BFu) = 0xFFFFFFFFu;
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    *reinterpret_cast<volatile Word*>(child + 0x8Fu) = 0xFFFFFFFFu;
    *reinterpret_cast<volatile Word*>(child + 0x93u) = 0xFFFFFFFFu;
    const Word method = *reinterpret_cast<const volatile Word*>(table + 0x70u);
    using Invalidate = Word (__fastcall*)(void*, void*);
    return reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(table));
}
// Main 006085F0..00608605, 22 bytes. Wrap the numerator before signed division.
__declspec(noinline) std::uint32_t __fastcall column_row_at_y_006085f0(void* control, void*, std::int32_t) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word y = home[0];
    const Word self = reinterpret_cast<Word>(control);
    const Word origin = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    const Word numerator = y - origin - 3u;
    const auto divisor = *reinterpret_cast<const volatile std::int32_t*>(self + 0x87u);
    return static_cast<Word>(static_cast<std::int32_t>(numerator) / divisor);
}
// Main 00608610..006086DC keeps per-mode captures and the late x home.
__declspec(noinline) std::uint32_t __fastcall column_at_x_00608610(void* control, void*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    void* begin_cell;
    void* end_cell;
    const Word begin = column_tree_begin_006094d0(reinterpret_cast<void*>(self + 0x47u), nullptr, &begin_cell);
    Word cursor = *reinterpret_cast<const volatile Word*>(begin);
    auto** end = column_tree_end_00609500(reinterpret_cast<void*>(self + 0x47u), nullptr, &end_cell);
    const Word sentinel = *reinterpret_cast<const volatile Word*>(end);
    Word index = 0;
    while (cursor != sentinel) {
        const Word payload = *reinterpret_cast<const volatile Word*>(cursor + 0x14u);
        const Word mode = *reinterpret_cast<const volatile Word*>(payload + 8u);
        Word left = 0;
        Word right = 0;
        if (mode == 0) {
            const Word displacement = *reinterpret_cast<const volatile Word*>(payload + 4u);
            const Word origin = *reinterpret_cast<const volatile Word*>(self + 8u);
            left = origin + displacement;
            const Word width = *reinterpret_cast<const volatile Word*>(payload);
            right = origin + displacement + width - 1u;
        } else if (mode == 1) {
            const Word origin = *reinterpret_cast<const volatile Word*>(self + 8u);
            const Word displacement = *reinterpret_cast<const volatile Word*>(payload + 4u);
            const Word width = *reinterpret_cast<const volatile Word*>(payload);
            left = origin - width + displacement;
            right = origin + displacement - 1u;
        } else if (mode == 2) {
            const Word width = *reinterpret_cast<const volatile Word*>(payload);
            const Word displacement = *reinterpret_cast<const volatile Word*>(payload + 4u);
            const Word half = static_cast<Word>(static_cast<std::int32_t>(width) / 2);
            const Word origin = *reinterpret_cast<const volatile Word*>(self + 8u);
            left = origin - half + displacement;
            right = origin + displacement + half - 1u;
        }
        const auto x = static_cast<std::int32_t>(home[0]);
        if (x >= static_cast<std::int32_t>(left) && x <= static_cast<std::int32_t>(right)) return index;
        cursor = reinterpret_cast<Word>(bff_successor_0045b280(reinterpret_cast<ResourceNodeBase*>(cursor)));
        ++index;
    }
    return 0xFFFFFFFFu;
}
// Main 006094D0..006094FD returns the captured output-cell address.
__declspec(noinline) std::uint32_t __fastcall column_tree_begin_006094d0(void* tree, void*, void**) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(tree);
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0xC);
    Word result = self + 4u;
    if (cursor) {
        for (;;) {
            const Word left = *reinterpret_cast<const volatile Word*>(cursor + 8u);
            result = cursor;
            if (!left) break;
            cursor = left;
        }
    }
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word output = home[0];
    *reinterpret_cast<volatile Word*>(output) = result;
    return output;
}

// Main 00608580..006085EC keeps the column's upper result bits on every exit.
__declspec(noinline) std::uint32_t __fastcall query_column_hit_selection_00608580(
    void* control, void*, std::int32_t, std::int32_t, std::uint32_t*, std::uint32_t*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const auto y = static_cast<std::int32_t>(homes[1]);
    const Word local_row = column_row_at_y_006085f0(control, nullptr, y);
    const Word first_row = *reinterpret_cast<const volatile Word*>(self + 0x7Bu);
    const Word row = local_row + first_row;
    const auto x = static_cast<std::int32_t>(homes[0]);
    const Word column = column_at_x_00608610(control, nullptr, x);
    const Word mode = *reinterpret_cast<const volatile Word*>(self + 0x8Bu);
    const Word failed = column & 0xFFFFFF00u;
    if (mode != 1 && mode != 2) return failed;
    const Word selected_row = *reinterpret_cast<const volatile Word*>(self + 0x8Fu);
    if (row != selected_row) return failed;
    if (mode == 2) {
        const Word selected_column = *reinterpret_cast<const volatile Word*>(self + 0x93u);
        if (column != selected_column) return failed;
    }
    const Word row_output = homes[2];
    const Word column_output = homes[3];
    *reinterpret_cast<volatile Word*>(row_output) = row;
    *reinterpret_cast<volatile Word*>(column_output) = column;
    return failed | 1u;
}
}

