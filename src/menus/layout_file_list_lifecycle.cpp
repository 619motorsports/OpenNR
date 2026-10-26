#include "layout_file_list_lifecycle.h"
#include "application_profile.h"
#include <intrin.h>

namespace nr2003::menus {
// Preserve native sizing packets, captured rows, fresh callback state, and raw results.
#pragma runtime_checks("", off)
// Main 00604DD0..00604EEF. Sizing callbacks preserve captured geometry and late observer reads.
__declspec(noinline) void __fastcall resize_file_list_rows_00604dd0(void* list, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(list);
    const Word previous = *reinterpret_cast<const volatile Word*>(self + 0x63u);
    const Word right = *reinterpret_cast<const volatile Word*>(self + 0x10u);
    const Word left = *reinterpret_cast<const volatile Word*>(self + 8u);
    Word desired = *reinterpret_cast<const volatile Word*>(self + 0x9Fu);
    const Word mode = *reinterpret_cast<const volatile Word*>(self + 0x97u);
    const Word width = right - left + 1u;
    if (mode == 1u) {
        Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x7Bu);
        *reinterpret_cast<volatile Word*>(self + 0x63u) = 0;
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x6Fu);
        const Word end = cursor + count * 4u;
        Word maximum = 0;
        if (cursor != end) {
            auto* font = *reinterpret_cast<BffResource* const volatile*>(self + 0x93u);
            Word index = 0;
            Word carrier = desired;
            do {
                const Word text = *reinterpret_cast<const volatile Word*>(cursor);
                const std::int32_t measured = text_width_005fa4d0(font, reinterpret_cast<void*>(carrier),
                    reinterpret_cast<const std::uint16_t*>(text), 0, 0);
                if (measured > static_cast<std::int32_t>(maximum)) maximum = static_cast<Word>(measured);
                cursor += 4u;
                ++index;
                carrier = index;
            } while (cursor != end);
            *reinterpret_cast<volatile Word*>(self + 0x63u) = index;
        }
        const Word limit = *reinterpret_cast<const volatile Word*>(self + 0xA3u);
        const Word rows = *reinterpret_cast<const volatile Word*>(self + 0x63u);
        if (static_cast<std::int32_t>(rows) > static_cast<std::int32_t>(limit))
            *reinterpret_cast<volatile Word*>(self + 0x63u) = limit;
        maximum += 21u;
        if (static_cast<std::int32_t>(maximum) <= static_cast<std::int32_t>(desired)) desired = maximum;
    } else {
        if (mode != 0u) *reinterpret_cast<volatile Word*>(self + 0x97u) = 0;
        const Word rows = *reinterpret_cast<const volatile Word*>(self + 0x9Bu);
        *reinterpret_cast<volatile Word*>(self + 0x63u) = rows;
    }
    const Word rows = *reinterpret_cast<const volatile Word*>(self + 0x63u);
    if (previous != rows || width != desired) {
        const Word step = *reinterpret_cast<const volatile Word*>(self + 0x53u);
        const Word height = step * rows + 3u;
        const Word table = *reinterpret_cast<const volatile Word*>(self);
        const Word method = *reinterpret_cast<const volatile Word*>(table + 0x24u);
        using Resize = void (__fastcall*)(void*, Word, Word, Word);
        reinterpret_cast<Resize>(method)(list, desired, desired, height);
        void* scrollbar = *reinterpret_cast<void* const volatile*>(self + 0xA7u);
        if (scrollbar) {
            const Word scrollbar_height = height - 18u;
            if (static_cast<std::int32_t>(scrollbar_height) > 20)
                resize_file_list_scrollbar_005fecf0(scrollbar, nullptr, scrollbar_height);
        }
    }
    const Word observer = *reinterpret_cast<const volatile Word*>(self + 0xCBu);
    if (observer) {
        const Word table = *reinterpret_cast<const volatile Word*>(observer);
        const Word method = *reinterpret_cast<const volatile Word*>(table);
        using Notify = void (__fastcall*)(void*, Word);
        reinterpret_cast<Notify>(method)(reinterpret_cast<void*>(observer), table);
    }
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00605510..006055E0 reloads each live vector after callbacks.
__declspec(noinline) std::uint32_t __fastcall clear_file_list_rows_00605510(void* list, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(list);
    Word count = *reinterpret_cast<const volatile Word*>(self + 0x6Fu);
    while (static_cast<std::int32_t>(count) > 0) {
        const Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x7Bu);
        const Word text = *reinterpret_cast<const volatile Word*>(cursor);
        if (text) mem_free_005cfccc(reinterpret_cast<void*>(text));
        count = *reinterpret_cast<const volatile Word*>(self + 0x6Fu);
        if (count) {
            const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0x7Bu);
            const Word end = buffer + count * 4u;
            Word source = cursor + 4u;
            if (source != end) {
                const Word delta = cursor - source;
                do {
                    const Word value = *reinterpret_cast<const volatile Word*>(source);
                    *reinterpret_cast<volatile Word*>(source + delta) = value;
                    source += 4u;
                } while (source != end);
            }
            *reinterpret_cast<volatile Word*>(self + 0x6Fu) = count - 1u;
        }
        count = *reinterpret_cast<const volatile Word*>(self + 0x6Fu);
    }
    count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    while (static_cast<std::int32_t>(count) > 0) {
        const Word cursor = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
        count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
        const Word end = cursor + count * 4u;
        if (cursor != end) {
            const Word identity = *reinterpret_cast<const volatile Word*>(cursor);
            void* view = *reinterpret_cast<void* const volatile*>(self + 0xBFu);
            unbind_view_identity_bridge_006137a0(view, reinterpret_cast<void*>(cursor), reinterpret_cast<void*>(identity));
            const Word child = *reinterpret_cast<const volatile Word*>(cursor);
            if (child) {
                const Word table = *reinterpret_cast<const volatile Word*>(child);
                const Word method = *reinterpret_cast<const volatile Word*>(table + 4u);
                using Delete = void (__fastcall*)(void*, Word, Word);
                reinterpret_cast<Delete>(method)(reinterpret_cast<void*>(child), table, 1u);
            }
            count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
            if (count) {
                const Word buffer = *reinterpret_cast<const volatile Word*>(self + 0xBBu);
                const Word live_end = buffer + count * 4u;
                Word source = cursor + 4u;
                if (source != live_end) {
                    const Word delta = cursor - source;
                    do {
                        const Word value = *reinterpret_cast<const volatile Word*>(source);
                        *reinterpret_cast<volatile Word*>(source + delta) = value;
                        source += 4u;
                    } while (source != live_end);
                }
                *reinterpret_cast<volatile Word*>(self + 0xAFu) = count - 1u;
            }
        }
        count = *reinterpret_cast<const volatile Word*>(self + 0xAFu);
    }
    resize_file_list_rows_00604dd0(list, nullptr);
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__fastcall*)(void*, Word);
    return reinterpret_cast<Invalidate>(method)(list, table);
}
#pragma runtime_checks("", restore)
__declspec(naked) std::uint32_t __fastcall resize_file_list_scrollbar_005fecf0(void*, void*, std::uint32_t) {
    __asm {
        mov	eax, dword ptr [esp + 04h]
        cmp	eax, 014h
        jle loc_005fed13
        mov	ecx, dword ptr [ecx + 01d0h]
        push	esi
        push	eax
        mov	ecx, dword ptr [ecx]
        mov	eax, dword ptr [ecx + 010h]
        mov	esi, dword ptr [ecx + 08h]
        mov	edx, dword ptr [ecx]
        sub	eax, esi
        inc	eax
        push	eax
        call	dword ptr [edx + 024h]
        pop	esi
    loc_005fed13:
        ret	04h
    }
}
#pragma runtime_checks("", off)
// Main 00606320..006063A0. Buffer fields remain live across deleting callbacks.
__declspec(noinline) void __fastcall dispose_file_list_00606320(void* list, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(list);
    const auto owned = *reinterpret_cast<const volatile std::uint8_t*>(self + 0x16u);
    *reinterpret_cast<volatile Word*>(self) = reinterpret_cast<Word>(layout_file_list_table_006f97e0);
    *reinterpret_cast<volatile Word*>(self + 0x1B2u) = reinterpret_cast<Word>(layout_file_list_link_table_006f97dc);
    if (owned != 0) {
        const Word child = *reinterpret_cast<const volatile Word*>(self + 0x12u);
        if (child != 0) {
            const Word table = *reinterpret_cast<const volatile Word*>(child);
            const Word method = *reinterpret_cast<const volatile Word*>(table + 4u);
            using Delete = void (__thiscall*)(void*, Word);
            reinterpret_cast<Delete>(method)(reinterpret_cast<void*>(child), 1u);
        }
        *reinterpret_cast<volatile Word*>(self + 0x12u) = 0;
    }
    const Word ranges = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
    if (ranges != 0) {
        mem_free_005cfccc(reinterpret_cast<void*>(ranges));
        *reinterpret_cast<volatile Word*>(self + 0x1F8u) = 0;
        *reinterpret_cast<volatile Word*>(self + 0x1ECu) = 0;
        *reinterpret_cast<volatile Word*>(self + 0x1F0u) = 0;
    }
    const Word observers = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
    if (observers != 0) {
        mem_free_005cfccc(reinterpret_cast<void*>(observers));
        *reinterpret_cast<volatile Word*>(self + 0x1E8u) = 0;
        *reinterpret_cast<volatile Word*>(self + 0x1DCu) = 0;
        *reinterpret_cast<volatile Word*>(self + 0x1E0u) = 0;
    }
    dispose_multiline_base_005fdbe0(list, nullptr);
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 006063B0..006063D0 reloads the table after clearing the child.
__declspec(noinline) std::uint32_t __fastcall clear_file_list_control_006063b0(void* list, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(list);
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B7u);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    clear_file_list_rows_00605510(reinterpret_cast<void*>(child), nullptr);
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 0x74u);
    using SetFirst = Word (__fastcall*)(void*, Word, Word);
    reinterpret_cast<SetFirst>(method)(list, table, 0);
    return refresh_file_list_range_00606020(list, nullptr);
}
// Main 00607040..0060704A. The linked list receiver remains a late DWORD read.
__declspec(noinline) std::uint32_t __fastcall clear_scroll_list_control_00607040(void* group, void*) {
    const auto list = *reinterpret_cast<const volatile std::uint32_t*>(reinterpret_cast<std::uint32_t>(group) + 0x9C9u);
    return clear_file_list_control_006063b0(reinterpret_cast<void*>(list), nullptr);
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 00607310..00607331 reads the original flag BYTE after disposal.
__declspec(noinline) void* __fastcall destroy_file_list_00607310(void* list, void*, std::uint32_t) {
    const auto* home = reinterpret_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    dispose_file_list_00606320(list, nullptr);
    if ((*home & 1u) != 0 && list) mem_free_005cfccc(list);
    return list;
}
#pragma runtime_checks("", restore)
}
