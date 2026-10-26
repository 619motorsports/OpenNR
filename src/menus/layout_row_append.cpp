#include "layout_row_append.h"
#include <intrin.h>
namespace nr2003::menus {
// Preserve published allocation words, partial growth state, and the native child packets.
#pragma runtime_checks("", off)
// Main 00605640..0060588A keeps the original text home as later allocation output.
__declspec(noinline) std::int32_t __fastcall append_row_list_text_00605640(void* list, void*, const std::uint16_t*) {
    using Word = std::uint32_t;
    using pump_detail::field;
    const Word self = reinterpret_cast<Word>(list);
    auto* const home = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word text = home[0];
    if (text == 0) return static_cast<std::int32_t>(field<Word>(list, 0x6F) - 1u);
    const Word length = layout_text_length_005fa9d0(reinterpret_cast<const std::uint16_t*>(text));
    volatile Word copied;
    const Word copied_status = static_cast<Word>(mem_allocate_005cfce4(
        reinterpret_cast<void**>(const_cast<Word*>(&copied)), length * 2u + 2u));
    if (copied_status == 0) return -1;
    const Word text_buffer = copied;
    if (text_buffer == 0) return -1;
    copy_layout_text_005fa9f0(reinterpret_cast<std::uint16_t*>(text_buffer),
        reinterpret_cast<const std::uint16_t*>(text));
    const Word count = field<Word>(list, 0x6F);
    const Word capacity = field<Word>(list, 0x73);
    if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
        const Word growth = field<Word>(list, 0x77);
        const Word next_capacity = growth + capacity;
        home[0] = 0;
        const Word status = static_cast<Word>(mem_allocate_005cfce4(
            reinterpret_cast<void**>(const_cast<Word*>(home)), next_capacity * 4u));
        if (status == 0) {
            void* ignored;
            row_text_end_00607390(reinterpret_cast<void*>(self + 0x6Fu), nullptr, &ignored);
            goto allocate_child;
        }
        field<Word>(list, 0x73) = next_capacity;
        if (static_cast<std::int32_t>(count) > 0) {
            Word index = 0;
            do {
                const Word destination = home[0] + index * 4u;
                if (destination != 0) {
                    const Word begin = field<Word>(list, 0x7B);
                    const Word value = field<Word>(reinterpret_cast<void*>(begin + index * 4u), 0);
                    field<Word>(reinterpret_cast<void*>(destination), 0) = value;
                }
                ++index;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
        }
        const Word old = field<Word>(list, 0x7B);
        if (old != 0) mem_free_005cfccc(reinterpret_cast<void*>(old));
        field<Word>(list, 0x7B) = home[0];
    }
    {
        const Word begin = field<Word>(list, 0x7B);
        const Word destination = begin + count * 4u;
        if (destination != 0) field<Word>(reinterpret_cast<void*>(destination), 0) = copied;
        field<Word>(list, 0x6F) = count + 1u;
    }
allocate_child:
    const Word child_status = static_cast<Word>(mem_allocate_005cfce4(
        reinterpret_cast<void**>(const_cast<Word*>(home)), 0xCFu));
    if (child_status != 0) {
        const Word allocated = home[0];
        if (allocated != 0) {
            const Word view = field<Word>(list, 0xBF);
            const Word bottom = field<Word>(list, 0x4F);
            const Word right = field<Word>(list, 0x4B);
            const Word child = reinterpret_cast<Word>(initialize_row_list_00604b10(
                reinterpret_cast<void*>(allocated), reinterpret_cast<void*>(right), 0, 0,
                static_cast<std::int32_t>(right), static_cast<std::int32_t>(bottom),
                reinterpret_cast<const Word*>(self + 0x7Fu), 1, reinterpret_cast<void*>(view)));
            if (child != 0) {
                const Word parent_table = field<Word>(list, 0);
                const Word child_table = field<Word>(reinterpret_cast<void*>(child), 0);
                const Word getter = field<Word>(reinterpret_cast<void*>(parent_table), 0x10);
                using Order = std::int32_t (__thiscall*)(void*);
                const auto order = reinterpret_cast<Order>(getter)(list);
                const Word setter = field<Word>(reinterpret_cast<void*>(child_table), 0xC);
                using SetOrder = void (__thiscall*)(void*, std::int32_t);
                reinterpret_cast<SetOrder>(setter)(reinterpret_cast<void*>(child), order);
                const Word child_capacity = field<Word>(list, 0xB3);
                const Word children = field<Word>(list, 0xAF);
                if (static_cast<std::int32_t>(children) >= static_cast<std::int32_t>(child_capacity)) {
                    const Word growth = field<Word>(list, 0xB7);
                    const Word next_capacity = growth + child_capacity;
                    home[0] = 0;
                    const Word status = static_cast<Word>(mem_allocate_005cfce4(
                        reinterpret_cast<void**>(const_cast<Word*>(home)), next_capacity * 4u));
                    if (status == 0) {
                        void* ignored;
                        row_child_end_006073b0(reinterpret_cast<void*>(self + 0xAFu), nullptr, &ignored);
                        goto bind_child;
                    }
                    field<Word>(list, 0xB3) = next_capacity;
                    if (static_cast<std::int32_t>(children) > 0) {
                        Word index = 0;
                        do {
                            const Word destination = home[0] + index * 4u;
                            if (destination != 0) {
                                const Word begin = field<Word>(list, 0xBB);
                                const Word value = field<Word>(reinterpret_cast<void*>(begin + index * 4u), 0);
                                field<Word>(reinterpret_cast<void*>(destination), 0) = value;
                            }
                            ++index;
                        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(children));
                    }
                    const Word discarded = field<Word>(list, 0xBB);
                    discard_row_elements_006073d0(reinterpret_cast<void*>(self + 0xAFu), nullptr,
                        reinterpret_cast<void*>(discarded), children);
                    const Word old = field<Word>(list, 0xBB);
                    if (old != 0) mem_free_005cfccc(reinterpret_cast<void*>(old));
                    field<Word>(list, 0xBB) = home[0];
                }
                {
                    const Word current = field<Word>(list, 0xAF);
                    const Word begin = field<Word>(list, 0xBB);
                    const Word destination = begin + current * 4u;
                    if (destination != 0) field<Word>(reinterpret_cast<void*>(destination), 0) = child;
                    field<Word>(list, 0xAF) = current + 1u;
                }
bind_child:
                const Word current_view = field<Word>(list, 0xBF);
                if (current_view != 0) {
                    const Word identity = field<Word>(list, 0x43);
                    bind_view_identity_00613780(reinterpret_cast<void*>(current_view), reinterpret_cast<void*>(identity),
                        reinterpret_cast<void*>(child), reinterpret_cast<void*>(identity));
                }
                const Word identity = field<Word>(list, 0x43);
                const Word table = field<Word>(reinterpret_cast<void*>(child), 0);
                field<Word>(reinterpret_cast<void*>(child), 0x43) = identity;
                const Word method = field<Word>(reinterpret_cast<void*>(table), 0x14);
                using Hide = Word (__fastcall*)(void*, Word);
                reinterpret_cast<Hide>(method)(reinterpret_cast<void*>(child), table);
            }
        }
    }
    resize_file_list_rows_00604dd0(list, nullptr);
    const Word table = field<Word>(list, 0);
    const Word method = field<Word>(reinterpret_cast<void*>(table), 8);
    using Invalidate = void* (__thiscall*)(void*);
    reinterpret_cast<Invalidate>(method)(list);
    return static_cast<std::int32_t>(field<Word>(list, 0x6F) - 1u);
}
#pragma runtime_checks("", restore)

__declspec(naked) void* __fastcall row_text_end_00607390(void*, void*, void**) {
    __asm {
        mov	eax, dword ptr [ecx]
        mov	ecx, dword ptr [ecx + 0ch]
        lea	edx, [ecx + 4*eax]
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [eax], edx
        ret	04h
    }
}
__declspec(naked) void* __fastcall row_child_end_006073b0(void*, void*, void**) {
    __asm {
        mov	eax, dword ptr [ecx]
        mov	ecx, dword ptr [ecx + 0ch]
        lea	edx, [ecx + 4*eax]
        mov	eax, dword ptr [esp + 04h]
        mov	dword ptr [eax], edx
        ret	04h
    }
}
__declspec(naked) void __fastcall discard_row_elements_006073d0(void*, void*, void*, std::uint32_t) {
    __asm {
        ret	08h
    }
}
#pragma runtime_checks("", off)
// Main 00606460..00606497 returns a full zero or one after the child append.
__declspec(noinline) std::uint32_t __fastcall append_file_list_text_00606460(void* list, void*, const std::uint16_t*) {
    using Word = std::uint32_t;
    using pump_detail::field;
    const Word text = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
    const Word slot = field<Word>(list, 0x1B7);
    const Word child = field<Word>(reinterpret_cast<void*>(slot), 0);
    const auto result = append_row_list_text_00605640(reinterpret_cast<void*>(child), nullptr,
        reinterpret_cast<const std::uint16_t*>(text));
    if (result == -1) return 0;
    refresh_file_list_range_00606020(list, nullptr);
    const Word parent = field<Word>(list, 0xA);
    refresh_cached_layout_005fbca0(reinterpret_cast<void*>(parent), nullptr);
    return 1;
}
#pragma runtime_checks("", restore)
__declspec(naked) void __fastcall refresh_cached_layout_005fbca0(void*, void*) {
    __asm {
        mov	eax, dword ptr [ecx + 029h]
        push	ecx
        push	eax
        call position_layout_0060d4d0
        add	esp, 08h
        _emit 0c3h
    }
}
}
