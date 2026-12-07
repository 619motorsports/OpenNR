#include "../platform/ptr32.h"
#include "layout_file_list_input.h"
#include "application_profile.h"
#include <intrin.h>

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 006060B0..00606312 keeps the event pointer captured across all callbacks.
__declspec(noinline) std::uint32_t __fastcall dispatch_file_list_input_006060b0(void* control, void*, const std::uint32_t*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    const Word event = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word kind = *reinterpret_cast<const volatile Word*>(event);
    using Point = Word (__fastcall*)(void*, Word, Word, Word);
    using Step = Word (__thiscall*)(void*, Word);
    using Query = Word (__thiscall*)(void*);
    if (kind == 0xB0Cu && *reinterpret_cast<const volatile std::uint8_t*>(self + 0x1D4u) == 0) {
        Word flags = *reinterpret_cast<const volatile Word*>(event + 0x10u);
        if (flags & 1u) {
            const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
            const Word child = *reinterpret_cast<const volatile Word*>(slot);
            const Word y = *reinterpret_cast<const volatile Word*>(event + 8u);
            const Word x = *reinterpret_cast<const volatile Word*>(event + 4u);
            const Word table = *reinterpret_cast<const volatile Word*>(child);
            const Word entry = *reinterpret_cast<const volatile Word*>(table + 0x6Cu);
            reinterpret_cast<Point>(entry)(reinterpret_cast<void*>(child), table, x, y);
        }
        if (flags & 4u) {
            const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
            const Word y = *reinterpret_cast<const volatile Word*>(event + 8u);
            const Word x = *reinterpret_cast<const volatile Word*>(event + 4u);
            const Word child = *reinterpret_cast<const volatile Word*>(slot);
            const Word table = *reinterpret_cast<const volatile Word*>(child);
            const Word hover = *reinterpret_cast<const volatile Word*>(table + 0x6Cu);
            reinterpret_cast<Point>(hover)(reinterpret_cast<void*>(child), table, x, y);
            const Word current_x = *reinterpret_cast<const volatile Word*>(event + 4u);
            const Word current_table = *reinterpret_cast<const volatile Word*>(child);
            const Word hit = *reinterpret_cast<const volatile Word*>(current_table + 0x68u);
            const Word row = reinterpret_cast<Point>(hit)(reinterpret_cast<void*>(child), current_table, current_x, y);
            if (static_cast<std::int32_t>(row) >= 0) {
                *reinterpret_cast<volatile Word*>(self + 0x1BBu) = row;
                refresh_file_list_range_00606020(control, nullptr);
                notify_file_list_range_observers_00605f80(control, nullptr);
            }
        }
        flags = *reinterpret_cast<const volatile Word*>(event + 0x10u);
        if (flags & 0x20u) {
            const Word table = *reinterpret_cast<const volatile Word*>(self);
            const Word step = *reinterpret_cast<const volatile Word*>(table + 0x78u);
            reinterpret_cast<Step>(step)(control, 0xFFFFFFFFu);
            const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
            const Word y = *reinterpret_cast<const volatile Word*>(event + 8u);
            const Word x = *reinterpret_cast<const volatile Word*>(event + 4u);
            const Word child = *reinterpret_cast<const volatile Word*>(slot);
            const Word child_table = *reinterpret_cast<const volatile Word*>(child);
            const Word hover = *reinterpret_cast<const volatile Word*>(child_table + 0x6Cu);
            reinterpret_cast<Point>(hover)(reinterpret_cast<void*>(child), child_table, x, y);
        }
        if (flags & 0x40u) {
            const Word table = *reinterpret_cast<const volatile Word*>(self);
            const Word step = *reinterpret_cast<const volatile Word*>(table + 0x78u);
            reinterpret_cast<Step>(step)(control, 1);
            const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
            const Word child = *reinterpret_cast<const volatile Word*>(slot);
            const Word y = *reinterpret_cast<const volatile Word*>(event + 8u);
            const Word x = *reinterpret_cast<const volatile Word*>(event + 4u);
            const Word child_table = *reinterpret_cast<const volatile Word*>(child);
            const Word hover = *reinterpret_cast<const volatile Word*>(child_table + 0x6Cu);
            reinterpret_cast<Point>(hover)(reinterpret_cast<void*>(child), child_table, x, y);
        }
        return 0xF00Du;
    }
    if (kind == 0xB0Eu) {
        if (*reinterpret_cast<const volatile std::uint8_t*>(self + 9u)) {
            if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0x1B6u) == 0) {
                const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
                const Word child = *reinterpret_cast<const volatile Word*>(slot);
                *reinterpret_cast<volatile Word*>(child + 0x47u) = 0;
            } else {
                const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
                const Word child = *reinterpret_cast<const volatile Word*>(slot);
                const Word changed = tick_file_list_rows_00604ef0(reinterpret_cast<void*>(child), nullptr);
                if ((changed & 0xFFu) != 0) {
                    const Word table = *reinterpret_cast<const volatile Word*>(self);
                    const Word query = *reinterpret_cast<const volatile Word*>(table + 0x80u);
                    const Word row = reinterpret_cast<Query>(query)(control);
                    notify_multiline_selection_005fdc00(control, nullptr, row);
                }
            }
        }
        return 0xF00Du;
    }
    if (kind != 0xB0Bu || *reinterpret_cast<const volatile std::uint8_t*>(self + 9u) == 0 ||
        *reinterpret_cast<const volatile std::uint8_t*>(self + 0x1B6u) != 0) return 0xF00Eu;
    const Word key = *reinterpret_cast<const volatile Word*>(event + 4u);
    if (key == 10u || key == 0x20u) {
        refresh_file_list_range_00606020(control, nullptr);
        notify_file_list_range_observers_00605f80(control, nullptr);
        return 0xF00Du;
    }
    if (key != 0x2100u && key != 0x2200u && key != 0x2300u && key != 0x2400u &&
        key != 0x2600u && key != 0x2800u) return 0xF00Eu;
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    Word row = 0;
    bool select = true;
    if (key == 0x2100u) {
        const Word current = *reinterpret_cast<const volatile Word*>(child + 0x57u);
        const Word visible = *reinterpret_cast<const volatile Word*>(child + 0x63u);
        row = current - visible + 1u;
        if (static_cast<std::int32_t>(row) <= 0) row = 0;
    } else if (key == 0x2200u) {
        const Word visible = *reinterpret_cast<const volatile Word*>(child + 0x63u);
        const Word current = *reinterpret_cast<const volatile Word*>(child + 0x57u);
        const Word count = *reinterpret_cast<const volatile Word*>(child + 0x6Fu);
        const Word requested = visible + current - 1u;
        row = count - 1u;
        if (static_cast<std::int32_t>(requested) < static_cast<std::int32_t>(row)) row = requested;
    } else if (key == 0x2300u) {
        row = *reinterpret_cast<const volatile Word*>(child + 0x6Fu) - 1u;
    } else if (key == 0x2800u) {
        const Word count = *reinterpret_cast<const volatile Word*>(child + 0x6Fu);
        row = *reinterpret_cast<const volatile Word*>(child + 0x57u);
        select = static_cast<std::int32_t>(row) < static_cast<std::int32_t>(count - 1u);
        ++row;
    } else if (key == 0x2600u) {
        row = *reinterpret_cast<const volatile Word*>(child + 0x57u);
        select = static_cast<std::int32_t>(row) > 0;
        --row;
    }
    if (select) select_file_list_row_00605a30(reinterpret_cast<void*>(child), nullptr, row);
    refresh_file_list_range_00606020(control, nullptr);
    return 0xF00Du;
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00604EF0..00604FC5 keeps the original captured end across recursive calls.
__declspec(noinline) std::uint8_t __fastcall tick_file_list_rows_00604ef0(void* list, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    bool changed = false;
    if (*reinterpret_cast<const volatile std::uint8_t*>(self + 0x18u) == 0) return 0;
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
    const Word end = begin + count * 4u;
    Word cursor = begin;
    while (cursor != end) {
        const Word child = *reinterpret_cast<const volatile Word*>(cursor);
        if (tick_file_list_rows_00604ef0(reinterpret_cast<void*>(child), nullptr) != 0) changed = true;
        cursor += 4u;
    }
    const Word mode = *reinterpret_cast<const volatile Word*>(self + 0x47u);
    if (mode == 1u || mode == 2u) {
        const Word previous = *reinterpret_cast<const volatile Word*>(self + 0x67u);
        const Word limit = *reinterpret_cast<const volatile Word*>(self + 0x6Bu);
        const Word next = previous + 1u;
        *reinterpret_cast<volatile Word*>(self + 0x67u) = next;
        if (static_cast<std::int32_t>(next) > static_cast<std::int32_t>(limit)) {
            *reinterpret_cast<volatile Word*>(self + 0x67u) = 0;
            const Word result = offset_file_list_rows_00605080(list, nullptr, mode == 2u ? 1u : 0xFFFFFFFFu);
            Word row;
            if (mode == 2u) {
                const Word visible = *reinterpret_cast<const volatile Word*>(self + 0x63u);
                const Word total = *reinterpret_cast<const volatile Word*>(self + 0x6Fu);
                const Word first = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
                row = visible + first - 1u;
                if (static_cast<std::int32_t>(row) >= static_cast<std::int32_t>(total)) row = total - 1u;
            } else {
                row = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
            }
            select_file_list_popup_00605b80(list, nullptr, row);
            if ((result & 0xFFu) != 0) return 1;
        }
    }
    return changed ? 1 : 0;
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00605080..006050C1. A byte store retains the callback's upper result bits and flags.
__declspec(noinline) std::uint32_t __fastcall offset_file_list_rows_00605080(void* list, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    const Word previous = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
    const Word delta = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word requested = previous + delta;
    if (static_cast<std::int32_t>(requested) < 0) {
        *reinterpret_cast<volatile Word*>(self + 0x5Fu) = 0;
    } else {
        const Word visible = *reinterpret_cast<const volatile Word*>(self + 0x63u);
        const Word end = visible + previous + delta;
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x6Fu);
        if (static_cast<std::int32_t>(end) <= static_cast<std::int32_t>(count))
            *reinterpret_cast<volatile Word*>(self + 0x5Fu) = requested;
    }
    const Word current = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
    if (current != previous) {
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
        using Invalidate = Word (__fastcall*)(void*, Word);
        volatile Word result = reinterpret_cast<Invalidate>(method)(list, current);
        *reinterpret_cast<volatile std::uint8_t*>(&result) = 1;
        return result;
    }
    volatile Word result = previous;
    *reinterpret_cast<volatile std::uint8_t*>(&result) = 0;
    return result;
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00605B80..00605C2C preserves the requested row across all child callbacks.
__declspec(noinline) void __fastcall select_file_list_popup_00605b80(void* list, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    const Word selected = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    if (selected == *reinterpret_cast<const volatile Word*>(self + 0x5Bu)) return;
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
    const Word end = begin + count * 4u;
    Word cursor = begin;
    while (cursor != end) {
        const Word child = *reinterpret_cast<const volatile Word*>(cursor);
        const Word table = *reinterpret_cast<const volatile Word*>(child);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x14u);
        using Hide = void (__fastcall*)(void*, Word);
        reinterpret_cast<Hide>(method)(reinterpret_cast<void*>(child), table);
        cursor += 4u;
    }
    Word slot;
    if (static_cast<std::int32_t>(selected) < 0 || static_cast<std::int32_t>(selected) >= static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0xAFu))) {
        const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
        const Word current_begin = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        slot = current_begin + current_count * 4u;
    } else {
        const Word current_begin = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        slot = current_begin + selected * 4u;
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    const Word current_begin = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
    if (slot != current_begin + current_count * 4u) {
        const Word first = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
        const Word top = *reinterpret_cast<const volatile Word*>(self + 0xCu);
        const Word height = *reinterpret_cast<const volatile Word*>(self + 0x53u);
        const Word child = *reinterpret_cast<const volatile Word*>(slot);
        const Word y = (selected - first) * height + top;
        const Word right = *reinterpret_cast<const volatile Word*>(self + 0x10u);
        const Word table = *reinterpret_cast<const volatile Word*>(child);
        const Word x = right + 5u;
        const Word move = *reinterpret_cast<const volatile Word*>(table + 0x1Cu);
        using Move = void (__fastcall*)(void*, Word, Word, Word);
        reinterpret_cast<Move>(move)(reinterpret_cast<void*>(child), x, x, y);
        const Word current_child = *reinterpret_cast<const volatile Word*>(slot);
        if (static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(current_child + 0x6Fu)) > 0) {
            const Word current_table = *reinterpret_cast<const volatile Word*>(current_child);
            const Word show = *reinterpret_cast<const volatile Word*>(current_table + 0x18u);
            using Show = void (__thiscall*)(void*);
            reinterpret_cast<Show>(show)(reinterpret_cast<void*>(current_child));
        }
    }
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    *reinterpret_cast<volatile Word*>(self + 0x5Bu) = selected;
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = void* (__fastcall*)(void*, void*);
    reinterpret_cast<Invalidate>(method)(list, reinterpret_cast<void*>(table));
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
// Main 00605F80..00605FC1. Selection precedes the parent gate and observer-span capture.
__declspec(noinline) std::uint32_t __fastcall notify_file_list_range_observers_00605f80(void* list, void* inherited_edx) {
    using Word = std::uint32_t;
    using Notify = Word (__fastcall*)(void*, void*, Word, Word, Word);
    using Observe = Word (__fastcall*)(void*, void*);
    const Word self = nr::platform::ptr_to_u32(list);
    const Word selected = static_cast<Word>(file_list_child_selection_00606840(list, inherited_edx));
    const Word parent = *reinterpret_cast<const volatile Word*>(self + 0xAu);
    if (parent != 0) {
        const Word table = *reinterpret_cast<const volatile Word*>(parent);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x40u);
        reinterpret_cast<Notify>(method)(reinterpret_cast<void*>(parent), reinterpret_cast<void*>(table),
            self, 0xAAA4000u, selected);
    }
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
    Word result = *reinterpret_cast<const volatile Word*>(self + 0x1DCu);
    const Word end = cursor + result * 4u;
    while (cursor != end) {
        const Word observer = *reinterpret_cast<const volatile Word*>(cursor);
        const Word table = *reinterpret_cast<const volatile Word*>(observer);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 4u);
        result = reinterpret_cast<Observe>(method)(reinterpret_cast<void*>(observer), reinterpret_cast<void*>(table));
        cursor += 4u;
    }
    return result;
}
// Main 00606940..0060694C. The child receives the original delta and inherited EDX.
__declspec(noinline) std::uint32_t __fastcall offset_file_list_child_rows_00606940(void* control, void* inherited_edx, std::uint32_t delta) {
    using Word = std::uint32_t;
    const Word slot = *reinterpret_cast<const volatile Word*>(nr::platform::ptr_to_u32(control) + 0x1B7u);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    return offset_file_list_rows_00605080(reinterpret_cast<void*>(child), inherited_edx, delta);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
