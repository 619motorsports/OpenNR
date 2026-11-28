#include "layout_scroll_interface.h"
#include "layout_radio_group.h"
#include "layout_selection_group.h"
#include "layout_file_list_selection.h"
#include "layout_scroll_notifications.h"
#include <intrin.h>
namespace nr2003::menus {
// Public packets, partial EAX results, and native tail receivers remain observable.
// Main 00607360..00607381 reads the original delete flag only after disposal.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) void* __fastcall destroy_scroll_group_00607360(void* group, void*, std::uint32_t) {
    const auto address = reinterpret_cast<std::uint32_t>(group);
    const auto* const flag = static_cast<const volatile std::uint8_t*>(_AddressOfReturnAddress()) + 4;
    dispose_layout_group_0060a0b0(group, nullptr);
    if ((*flag & 1u) != 0 && address != 0) mem_free_005cfccc(reinterpret_cast<void*>(address));
    return reinterpret_cast<void*>(address);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
// Main 006072A0..006072B7. Read the table before the child, then pass the native packet.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall configure_scroll_group_child_006072a0(void* group, void*) {
    using Word = std::uint32_t;
    using Configure = Word (__fastcall*)(void*, void*, Word, Word, Word);
    const Word self = reinterpret_cast<Word>(group);
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word child = *reinterpret_cast<const volatile Word*>(self + 0x1adu);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 0x90u);
    return reinterpret_cast<Configure>(method)(group, nullptr, child, 0, 0);
}

// Main 00607350..00607354. Both compiler configurations retain the original tail transfer.
__declspec(noinline) std::uint32_t __fastcall forward_scroll_group_selection_00607350(void* group, void* inherited_edx, std::uint32_t selection) {
    return set_scroll_list_selection_006070b0(group, inherited_edx, selection);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
std::int32_t __fastcall read_scroll_group_selection_00607160(void* group, void*, std::int32_t* output) {
    const auto value = file_list_selection_006070a0(group, nullptr);
    *static_cast<volatile std::int32_t*>(output) = value;
    return value;
}
__declspec(naked) std::uint32_t __fastcall clear_scroll_group_if_enabled_00607210(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 09cfh]
        test	al, al
        jne loc_0060721f
        jmp clear_file_list_group_state_00607200
    loc_0060721f:
        _emit 0xC3
    }
}
__declspec(naked) std::uint32_t __fastcall enable_scroll_group_if_enabled_00607250(void*, void*) {
    __asm {
        mov	al, byte ptr [ecx + 09cfh]
        test	al, al
        jne loc_0060725f
        jmp enable_scroll_group_state_00607220
    loc_0060725f:
        _emit 0xC3
    }
}
// Main 00607120..00607156 forwards only the configured sender's event.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall forward_scroll_group_event_00607120(
    void* group, void*, std::uint32_t, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Notify = Word (__fastcall*)(void*, Word, Word, Word, Word);
    const Word self = reinterpret_cast<Word>(group);
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word sender = homes[1];
    const Word configured = *reinterpret_cast<const volatile Word*>(self + 0x9c9u);
    if (sender != configured) return self;
    const Word payload = homes[3];
    const Word parent = *reinterpret_cast<const volatile Word*>(self + 0xau);
    const Word table = *reinterpret_cast<const volatile Word*>(parent);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 0x40u);
    const Word event = static_cast<std::int32_t>(payload) < 0 ? 0xaaa4001u : 0xaaa4000u;
    return reinterpret_cast<Notify>(method)(reinterpret_cast<void*>(parent), payload, self, event, payload);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
__declspec(naked) std::uint32_t __fastcall ignore_scroll_group_word_00607340(void*, void*, std::uint32_t) {
    __asm {
        ret	04h
    }
}
// Main 00607170..006071F2. Keep early range words and late child state in their native order.
#pragma runtime_checks("", off)
#pragma optimize("gty", on)
__declspec(noinline) std::uint32_t __fastcall propagate_scroll_group_range_00607170(void* group, void* inherited_edx, void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    using Propagate = std::uint64_t (__fastcall*)(void*, void*, void*, Word, Word);
    using Notify = std::uint64_t (__fastcall*)(void*, void*);
    union Registers {
        std::uint64_t value;
        struct { Word eax, edx; } words;
    } output;
    const Word self = reinterpret_cast<Word>(group);
    const auto* const homes = static_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word context = homes[0];
    const Word first = homes[1];
    const Word last = homes[2];
    // shortcut: This checked MSVC x86 carrier captures EDX; recheck compiler or flag changes.
    output.value = reinterpret_cast<Propagate>(&propagate_multiline_range_005fdf00)(group, inherited_edx, reinterpret_cast<void*>(context), first, last);
    Word result = output.words.eax;
    Word live_edx = output.words.edx;
    const bool equal = first == last;
    bool visit = equal;
    if (!equal) {
        const Word flag = *reinterpret_cast<const volatile std::uint8_t*>(self + 0x9cdu);
        result = (result & 0xffffff00u) | flag;
        visit = flag != 0;
    }
    if (visit) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5adu);
        result = count;
        if (static_cast<std::int32_t>(count) > 1) {
            Word child_slot = self + 0x1b1u;
            Word remaining = count - 1u;
            do {
                const Word child = *reinterpret_cast<const volatile Word*>(child_slot);
                const Word table = *reinterpret_cast<const volatile Word*>(child);
                const Word method = *reinterpret_cast<const volatile Word*>(table + (equal ? 0x4cu : 0x50u));
                output.value = reinterpret_cast<Notify>(method)(reinterpret_cast<void*>(child), reinterpret_cast<void*>(equal ? table : live_edx));
                result = output.words.eax;
                live_edx = output.words.edx;
                child_slot += 4u;
            } while (--remaining != 0);
        }
    }
    *reinterpret_cast<volatile std::uint8_t*>(self + 0x9ceu) = equal;
    return result;
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
