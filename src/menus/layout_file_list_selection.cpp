#include "layout_file_list_selection.h"
#include "application_profile.h"
#include <intrin.h>

namespace nr2003::menus {
// Preserve partial results and published range and observer argument homes.
#pragma runtime_checks("", off)
// Main 00605A30..00605A74. The callback keeps the native EDX value and upper result bytes.
__declspec(noinline) std::uint32_t __fastcall select_file_list_row_00605a30(void* list, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(list);
    const Word requested = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word previous = *reinterpret_cast<const volatile Word*>(self + 0x57u);
    if (requested != previous && static_cast<std::int32_t>(requested) <
        static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(self + 0x6Fu))) {
        *reinterpret_cast<volatile Word*>(self + 0x57u) = requested;
        *reinterpret_cast<volatile Word*>(self + 0x5Bu) = requested;
        Word carrier = previous;
        if (static_cast<std::int32_t>(requested) >= 0) {
            const Word first = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
            if (static_cast<std::int32_t>(requested) < static_cast<std::int32_t>(first))
                *reinterpret_cast<volatile Word*>(self + 0x5Fu) = requested;
            carrier = *reinterpret_cast<const volatile Word*>(self + 0x63u);
            const Word current = *reinterpret_cast<const volatile Word*>(self + 0x5Fu);
            const Word end = current + carrier;
            if (static_cast<std::int32_t>(requested) >= static_cast<std::int32_t>(end))
                *reinterpret_cast<volatile Word*>(self + 0x5Fu) = requested - carrier + 1u;
        }
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
        using Invalidate = Word (__fastcall*)(void*, Word);
        volatile Word result = reinterpret_cast<Invalidate>(method)(list, carrier);
        *reinterpret_cast<volatile std::uint8_t*>(&result) = 1;
        return result;
    }
    volatile Word result = requested;
    auto* const low = reinterpret_cast<volatile std::uint8_t*>(&result);
    *low ^= *low;
    return result;
}
#pragma runtime_checks("", restore)
// Main 00605FD0..0060601F. Read the parent again after selection, then retain the captured observer span.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall notify_file_list_observers_00605fd0(void* list, void* inherited_edx) {
    using Word = std::uint32_t;
    using Notify = Word (__fastcall*)(void*, void*, Word, Word, Word);
    using Observe = Word (__fastcall*)(void*, void*);
    const Word self = reinterpret_cast<Word>(list);
    if (*reinterpret_cast<const volatile Word*>(self + 0xau) != 0) {
        const Word selected = static_cast<Word>(file_list_child_selection_00606840(list, inherited_edx));
        const Word encoded = 0xfffffffeu - selected;
        const Word parent = *reinterpret_cast<const volatile Word*>(self + 0xau);
        const Word table = *reinterpret_cast<const volatile Word*>(parent);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x40u);
        reinterpret_cast<Notify>(method)(reinterpret_cast<void*>(parent), reinterpret_cast<void*>(table), self, 0xaaa4001u, encoded);
    }
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x1f8u);
    Word result = *reinterpret_cast<const volatile Word*>(self + 0x1ecu);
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
#pragma optimize("", on)
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00606020..00606060 reads the upper returned range word first.
__declspec(noinline) std::uint32_t __fastcall refresh_file_list_range_00606020(void* list, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(list);
    const Word parent = *reinterpret_cast<const volatile Word*>(self + 0xAu);
    if (parent == 0) return parent;
    struct RangeWords { Word first; Word last; } scratch;
    static_assert(sizeof(RangeWords) == 8);
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word range_method = *reinterpret_cast<const volatile Word*>(table + 0x84u);
    using Range = Word* (__thiscall*)(void*, Word*);
    const Word returned = reinterpret_cast<Word>(reinterpret_cast<Range>(range_method)(list, reinterpret_cast<Word*>(&scratch)));
    const Word last = *reinterpret_cast<const volatile Word*>(returned + 4u);
    const Word first = *reinterpret_cast<const volatile Word*>(returned);
    notify_multiline_range_005fdc20(list, nullptr, first, last);
    const Word next_table = *reinterpret_cast<const volatile Word*>(self);
    const Word selection_method = *reinterpret_cast<const volatile Word*>(next_table + 0x80u);
    using Selection = Word (__thiscall*)(void*);
    const Word row = reinterpret_cast<Selection>(selection_method)(list);
    return notify_multiline_selection_005fdc00(list, nullptr, row);
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00606850..00606911. Capture the encoded selection before publishing the mode word.
__declspec(noinline) std::uint32_t __fastcall set_file_list_selection_00606850(void* control, void*, std::uint32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(control);
    const Word requested = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    *reinterpret_cast<volatile Word*>(self + 0x1BBu) = 0;
    if (static_cast<std::int32_t>(requested) >= 0x10000) {
        const Word nested = requested & 0xFFFFu;
        const Word parent = (requested >> 16) - 1u;
        const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
        const Word list = *reinterpret_cast<const volatile Word*>(slot);
        select_file_list_row_00605a30(reinterpret_cast<void*>(list), nullptr, parent);
        Word candidate;
        if (static_cast<std::int32_t>(parent) >= 0 &&
            static_cast<std::int32_t>(parent) < static_cast<std::int32_t>(*reinterpret_cast<const volatile Word*>(list + 0xAFu))) {
            const Word buffer = *reinterpret_cast<const volatile Word*>(list + 0xBBu);
            candidate = buffer + parent * 4u;
        } else {
            const Word count = *reinterpret_cast<const volatile Word*>(list + 0xAFu);
            const Word buffer = *reinterpret_cast<const volatile Word*>(list + 0xBBu);
            candidate = buffer + count * 4u;
        }
        const Word count = *reinterpret_cast<const volatile Word*>(list + 0xAFu);
        const Word buffer = *reinterpret_cast<const volatile Word*>(list + 0xBBu);
        if (candidate != buffer + count * 4u) {
            const Word child = *reinterpret_cast<const volatile Word*>(candidate);
            if (child) select_file_list_row_00605a30(reinterpret_cast<void*>(child), nullptr, nested);
        }
        *reinterpret_cast<volatile Word*>(self + 0x1BBu) = 1;
    } else {
        const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
        const Word list = *reinterpret_cast<const volatile Word*>(slot);
        select_file_list_row_00605a30(reinterpret_cast<void*>(list), nullptr, requested);
    }
    refresh_file_list_range_00606020(control, nullptr);
    return notify_file_list_observers_00605fd0(control, nullptr);
}
#pragma optimize("", off)
// Main 006070B0..006070BA. The child receives the captured formal value, without a private-address contract.
__declspec(noinline) std::uint32_t __fastcall set_scroll_list_selection_006070b0(void* group, void*, std::uint32_t) {
    const auto child = *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uint32_t>(group) + 0x9C9u);
    const auto requested = *(reinterpret_cast<const volatile std::uint32_t*>(_AddressOfReturnAddress()) + 1);
    return set_file_list_selection_00606850(reinterpret_cast<void*>(child), nullptr, requested);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
