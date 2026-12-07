#include "../platform/ptr32.h"
#include "layout_column_row_selection.h"
#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "layout_multiline_interaction.h"
#include <intrin.h>

namespace nr2003::menus {
// Retain native callback packets and the published iterator and range outputs.
// Main 00608F80..00609046, 199 bytes. Retain the slot across clear and the child across removal.
__declspec(noinline) std::uint32_t __fastcall remove_column_control_row_00608f80(void* control, void*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    const Word initial_slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
    if (*reinterpret_cast<const volatile Word*>(initial_slot) == 0) return initial_slot;
    const Word selected = *reinterpret_cast<const volatile Word*>(self + 0x1C3u);
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word requested = home[0];
    Word next = 0xFFFFFFFFu;
    if (static_cast<std::int32_t>(requested) < static_cast<std::int32_t>(selected)) {
        next = selected - 1u;
    } else if (requested == selected) {
        next = selected;
        Word count = static_cast<Word>(column_control_row_count_006090a0(control, nullptr));
        while (static_cast<std::int32_t>(next) >= static_cast<std::int32_t>(count - 1u)) {
            --next;
            count = static_cast<Word>(column_control_row_count_006090a0(control, nullptr));
        }
    }
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
    const Word current_selection = *reinterpret_cast<const volatile Word*>(self + 0x1C3u);
    const Word before_clear = *reinterpret_cast<const volatile Word*>(slot);
    clear_column_selection_00607dd0(reinterpret_cast<void*>(before_clear), nullptr,
        static_cast<std::int32_t>(current_selection), -1);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    remove_column_row_00607c30(reinterpret_cast<void*>(child), nullptr, static_cast<std::int32_t>(requested));
    mark_column_selection_00607d00(reinterpret_cast<void*>(child), nullptr, static_cast<std::int32_t>(next), -1);
    *reinterpret_cast<volatile Word*>(self + 0x1C3u) = next;
    const Word count = static_cast<Word>(column_control_row_count_006090a0(control, nullptr));
    const Word visible = static_cast<Word>(column_control_visible_count_006090c0(control, nullptr));
    using SetFirst = Word (__fastcall*)(void*, void*, std::int32_t);
    if (static_cast<std::int32_t>(count) <= static_cast<std::int32_t>(visible)) {
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x74u);
        reinterpret_cast<SetFirst>(method)(control, reinterpret_cast<void*>(table), 0);
    } else {
        const Word difference = count - visible;
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x80u);
        using GetFirst = Word (__fastcall*)(void*, void*);
        const Word first = reinterpret_cast<GetFirst>(method)(control, nullptr);
        if (static_cast<std::int32_t>(first) >= static_cast<std::int32_t>(difference)) {
            const Word current_table = *reinterpret_cast<const volatile Word*>(self);
            const Word setter = *reinterpret_cast<const volatile Word*>(current_table + 0x74u);
            reinterpret_cast<SetFirst>(setter)(control, reinterpret_cast<void*>(current_table),
                static_cast<std::int32_t>(difference));
        }
    }
    return notify_column_row_scroll_00608ca0(control, nullptr);
}

// Main 00607D00..00607DC2, 195 bytes. Read the column home after the row callback.
__declspec(noinline) std::uint32_t __fastcall mark_column_selection_00607d00(void* control, void*, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word mode = *reinterpret_cast<const volatile Word*>(self + 0x8Bu);
    const Word payload = mode == 2u ? 0x10000u : 0u;
    const Word row_flag = mode == 1u ? 2u : 0xFFFFFFFFu;
    Word result = mode == 1u ? 0u : mode == 2u ? 1u : mode - 2u;
    using Invalidate = Word (__fastcall*)(void*, void*);
    Word row = homes[0];
    if (static_cast<std::int32_t>(row) > -1) {
        Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x67u);
        if (row != 0) {
            const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
            const Word end = cursor + count * 8u;
            do {
                if (cursor != end) cursor += 8u;
                --row;
            } while (row != 0);
        }
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x67u);
        Word carrier = begin;
        if (cursor != begin + count * 8u) {
            carrier = payload;
            *reinterpret_cast<volatile Word*>(cursor) = row_flag;
            *reinterpret_cast<volatile Word*>(cursor + 4u) = payload;
        }
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
        result = reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(carrier));
    }
    Word column = homes[1];
    if (static_cast<std::int32_t>(column) > -1) {
        Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x77u);
        if (column != 0) {
            const Word count = *reinterpret_cast<const volatile Word*>(self + 0x6Bu);
            const Word end = cursor + count * 8u;
            do {
                if (cursor != end) cursor += 8u;
                --column;
            } while (column != 0);
        }
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x6Bu);
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x77u);
        Word carrier = begin;
        if (cursor != begin + count * 8u) {
            carrier = payload;
            *reinterpret_cast<volatile Word*>(cursor) = 0xFFFFFFFFu;
            *reinterpret_cast<volatile Word*>(cursor + 4u) = payload;
        }
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
        result = reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(carrier));
    }
    return result;
}

// Main 00607DD0..00607E5D. Both native callers discard the EAX residue.
__declspec(noinline) void __fastcall clear_column_selection_00607dd0(void* control, void*, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    using Invalidate = Word (__fastcall*)(void*, void*);
    Word row = homes[0];
    if (static_cast<std::int32_t>(row) > -1) {
        Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x67u);
        if (row != 0) {
            const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
            const Word end = cursor + count * 8u;
            do {
                if (cursor != end) cursor += 8u;
                --row;
            } while (row != 0);
        }
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x67u);
        if (cursor != begin + count * 8u) {
            *reinterpret_cast<volatile Word*>(cursor) = 0;
            *reinterpret_cast<volatile Word*>(cursor + 4u) = 0;
        }
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
        reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(table));
    }
    Word column = homes[1];
    if (static_cast<std::int32_t>(column) > -1) {
        Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x77u);
        if (column != 0) {
            const Word count = *reinterpret_cast<const volatile Word*>(self + 0x6Bu);
            const Word end = cursor + count * 8u;
            do {
                if (cursor != end) cursor += 8u;
                --column;
            } while (column != 0);
        }
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x6Bu);
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x77u);
        if (cursor != begin + count * 8u) {
            *reinterpret_cast<volatile Word*>(cursor) = 0;
            *reinterpret_cast<volatile Word*>(cursor + 4u) = 0;
        }
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
        reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(table));
    }
}

// Main 00607AC0..00607AFC, 61 bytes. Keep the genuine minimum and end calls.
__declspec(noinline) std::int32_t __fastcall column_row_count_00607ac0(void* column, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(column);
    const Word root = *reinterpret_cast<const volatile Word*>(self + 0x53u);
    Word cursor;
    if (root) {
        cursor = nr::platform::ptr_to_u32(bff_minimum_0045b2b0(reinterpret_cast<ResourceNodeBase*>(root)));
    } else {
        volatile Word output = self;
        column_tree_end_00609500(reinterpret_cast<void*>(self + 0x47u), nullptr,
            reinterpret_cast<void**>(const_cast<Word*>(&output)));
        cursor = output;
    }
    if (cursor == self + 0x4Bu) return 0;
    const Word payload = *reinterpret_cast<const volatile Word*>(cursor + 0x14u);
    return static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(payload + 0xCu));
}
// Main 006090A0..006090B3, 20 bytes. The null child returns full zero.
__declspec(noinline) std::int32_t __fastcall column_control_row_count_006090a0(void* control, void*) {
    using Word = std::uint32_t;
    const Word slot = *reinterpret_cast<const volatile Word*>(nr::platform::ptr_to_u32(control) + 0x1B6u);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    return child ? column_row_count_00607ac0(reinterpret_cast<void*>(child), nullptr) : 0;
}
// Main 00608CA0..00608CE0, 65 bytes. Reload the table after range notification.
__declspec(noinline) std::uint32_t __fastcall notify_column_row_scroll_00608ca0(void* control, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    const Word sink = *reinterpret_cast<const volatile Word*>(self + 0xAu);
    if (!sink) return sink;
    Word scratch[2];
    const Word first_table = *reinterpret_cast<const volatile Word*>(self);
    const Word range_method = *reinterpret_cast<const volatile Word*>(first_table + 0x84u);
    using Range = Word* (__thiscall*)(void*, Word*);
    const Word returned = nr::platform::ptr_to_u32(reinterpret_cast<Range>(range_method)(control, scratch));
    const Word last = *reinterpret_cast<const volatile Word*>(returned + 4u);
    const Word first = *reinterpret_cast<const volatile Word*>(returned);
    notify_multiline_range_005fdc20(control, nullptr, first, last);
    const Word next_table = *reinterpret_cast<const volatile Word*>(self);
    const Word selection_method = *reinterpret_cast<const volatile Word*>(next_table + 0x80u);
    using Selection = Word (__thiscall*)(void*);
    const Word row = reinterpret_cast<Selection>(selection_method)(control);
    return notify_multiline_selection_005fdc00(control, nullptr, row);
}
// Main 006088E0..006088EC. Forward to the linked column child.
std::uint32_t __fastcall set_column_control_first_row_006088e0(void* control, void*, std::int32_t row) {
    auto* const slot = *reinterpret_cast<void* const volatile*>(static_cast<std::uint8_t*>(control) + 0x1B6u);
    auto* const child = *static_cast<void* const volatile*>(slot);
    return set_column_first_row_00607920(child, nullptr, row);
}

// Main 00607920..00607973, 84 bytes. Read the requested row after the count call.
__declspec(noinline) std::uint32_t __fastcall set_column_first_row_00607920(void* column, void*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(column);
    const Word visible = *reinterpret_cast<const volatile Word*>(self + 0x83u);
    const Word count = static_cast<Word>(column_row_count_00607ac0(column, nullptr));
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word selected = home[0];
    if (static_cast<std::int32_t>(selected) > static_cast<std::int32_t>(count - visible)) {
        const Word current_visible = *reinterpret_cast<const volatile Word*>(self + 0x83u);
        const Word current_count = static_cast<Word>(column_row_count_00607ac0(column, nullptr));
        selected = current_count - current_visible;
    }
    if (static_cast<std::int32_t>(selected) < 0) selected = 0;
    const Word first = *reinterpret_cast<const volatile Word*>(self + 0x7Bu);
    if (selected == first) return selected & 0xFFFFFF00u;
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    *reinterpret_cast<volatile Word*>(self + 0x7Bu) = selected;
    *reinterpret_cast<volatile Word*>(self + 0x7Fu) = 0;
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__thiscall*)(void*);
    const Word result = reinterpret_cast<Invalidate>(method)(column);
    return (result & 0xFFFFFF00u) | 1u;
}

// Main 00608940..0060896E, 47 bytes. Capture visible rows before the count call.
__declspec(noinline) std::uint32_t* __fastcall column_control_scroll_range_00608940(void* control, void*, std::uint32_t*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    const Word visible = *reinterpret_cast<const volatile Word*>(child + 0x83u);
    const Word count = static_cast<Word>(column_row_count_00607ac0(reinterpret_cast<void*>(child), nullptr));
    const Word difference = count - visible;
    const Word maximum = static_cast<std::int32_t>(difference) > 0 ? difference : 0u;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word output = home[0];
    *reinterpret_cast<volatile Word*>(output) = 0;
    *reinterpret_cast<volatile Word*>(output + 4u) = maximum;
    return reinterpret_cast<Word*>(output);
}

std::int32_t __fastcall column_control_visible_count_006090c0(void* control, void*) {
    auto* slot = *reinterpret_cast<void* volatile*>(static_cast<unsigned char*>(control) + 0x1B6);
    auto* child = *reinterpret_cast<void* volatile*>(slot);
    if (!child) return 0;
    return *reinterpret_cast<volatile std::int32_t*>(static_cast<unsigned char*>(child) + 0x83);
}
std::int32_t __fastcall column_control_first_row_00608930(void* control, void*) {
    auto* slot = *reinterpret_cast<void* volatile*>(static_cast<unsigned char*>(control) + 0x1B6);
    auto* child = *reinterpret_cast<void* volatile*>(slot);
    return *reinterpret_cast<volatile std::int32_t*>(static_cast<unsigned char*>(child) + 0x7B);
}
}
