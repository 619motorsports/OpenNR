#include "../platform/ptr32.h"
#include "layout_file_list_observers.h"
#include "application_profile.h"
#include <intrin.h>

namespace nr2003::menus {
// Preserve native allocator output, late public observer words, and partial results.
#pragma runtime_checks("", off)
// Main 00606530..00606601. The observer home is read only at its publication.
__declspec(noinline) std::uint32_t __fastcall add_file_list_range_observer_00606530(void* list, void*, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0x1DCu);
    const Word capacity = *reinterpret_cast<const volatile Word*>(self + 0x1E0u);
    Word address;
    if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
        const Word growth = *reinterpret_cast<const volatile Word*>(self + 0x1E4u);
        const Word next_capacity = capacity + growth;
        volatile Word allocation = 0;
        const Word status = static_cast<Word>(mem_allocate_005cfce4(
            reinterpret_cast<void**>(const_cast<Word*>(&allocation)), next_capacity * 4u));
        if (status == 0) {
            const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
            address = begin + count * 4u;
        } else {
            *reinterpret_cast<volatile Word*>(self + 0x1E0u) = next_capacity;
            if (static_cast<std::int32_t>(count) > 0) {
                Word index = 0;
                do {
                    const Word destination = allocation + index * 4u;
                    if (destination) {
                        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
                        const Word value = *reinterpret_cast<const volatile Word*>(begin + index * 4u);
                        *reinterpret_cast<volatile Word*>(destination) = value;
                    }
                    ++index;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
            }
            const Word old = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
            if (old) mem_free_005cfccc(reinterpret_cast<void*>(old));
            *reinterpret_cast<volatile Word*>(self + 0x1E8u) = allocation;
            const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
            const Word destination = begin + count * 4u;
            if (destination) {
                const Word observer = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
                *reinterpret_cast<volatile Word*>(destination) = observer;
            }
            const Word next_count = count + 1u;
            *reinterpret_cast<volatile Word*>(self + 0x1DCu) = next_count;
            address = begin + next_count * 4u - 4u;
        }
    } else {
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
        const Word destination = begin + count * 4u;
        if (destination) {
            const Word observer = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
            *reinterpret_cast<volatile Word*>(destination) = observer;
        }
        const Word next_count = count + 1u;
        *reinterpret_cast<volatile Word*>(self + 0x1DCu) = next_count;
        address = begin + next_count * 4u - 4u;
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0x1DCu);
    const Word current_begin = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
    const Word end = current_begin + current_count * 4u;
    volatile Word result = address;
    *reinterpret_cast<volatile std::uint8_t*>(&result) = static_cast<std::uint8_t>(address != end);
    return result;
}
// Main 00606610..006066E1. The observer home is read only at its publication.
__declspec(noinline) std::uint32_t __fastcall add_file_list_selection_observer_00606610(void* list, void*, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0x1ECu);
    const Word capacity = *reinterpret_cast<const volatile Word*>(self + 0x1F0u);
    Word address;
    if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
        const Word growth = *reinterpret_cast<const volatile Word*>(self + 0x1F4u);
        const Word next_capacity = capacity + growth;
        volatile Word allocation = 0;
        const Word status = static_cast<Word>(mem_allocate_005cfce4(
            reinterpret_cast<void**>(const_cast<Word*>(&allocation)), next_capacity * 4u));
        if (status == 0) {
            const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
            address = begin + count * 4u;
        } else {
            *reinterpret_cast<volatile Word*>(self + 0x1F0u) = next_capacity;
            if (static_cast<std::int32_t>(count) > 0) {
                Word index = 0;
                do {
                    const Word destination = allocation + index * 4u;
                    if (destination) {
                        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
                        const Word value = *reinterpret_cast<const volatile Word*>(begin + index * 4u);
                        *reinterpret_cast<volatile Word*>(destination) = value;
                    }
                    ++index;
                } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
            }
            const Word old = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
            if (old) mem_free_005cfccc(reinterpret_cast<void*>(old));
            *reinterpret_cast<volatile Word*>(self + 0x1F8u) = allocation;
            const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
            const Word destination = begin + count * 4u;
            if (destination) {
                const Word observer = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
                *reinterpret_cast<volatile Word*>(destination) = observer;
            }
            const Word next_count = count + 1u;
            *reinterpret_cast<volatile Word*>(self + 0x1ECu) = next_count;
            address = begin + next_count * 4u - 4u;
        }
    } else {
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
        const Word destination = begin + count * 4u;
        if (destination) {
            const Word observer = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
            *reinterpret_cast<volatile Word*>(destination) = observer;
        }
        const Word next_count = count + 1u;
        *reinterpret_cast<volatile Word*>(self + 0x1ECu) = next_count;
        address = begin + next_count * 4u - 4u;
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0x1ECu);
    const Word current_begin = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
    const Word end = current_begin + current_count * 4u;
    volatile Word result = address;
    *reinterpret_cast<volatile std::uint8_t*>(&result) = static_cast<std::uint8_t>(address != end);
    return result;
}
#pragma runtime_checks("", restore)
#pragma runtime_checks("", off)
// Main 006066F0..00606766. The compaction loop retains its captured end address.
__declspec(noinline) std::uint32_t __fastcall remove_file_list_range_observer_006066f0(void* list, void*, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0x1DCu);
    Word selected = 0;
    bool found = false;
    if (static_cast<std::int32_t>(count) > 0) {
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
        const Word observer = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
        Word cursor = begin;
        Word index = 0;
        do {
            const Word value = *reinterpret_cast<const volatile Word*>(cursor);
            if (observer == value) {
                selected = begin + index * 4u;
                found = true;
                break;
            }
            ++index;
            cursor += 4u;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    if (!found) {
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
        selected = begin + count * 4u;
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0x1DCu);
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1E8u);
    const Word current_end = begin + current_count * 4u;
    if (selected == current_end) return begin;
    const Word captured_count = *reinterpret_cast<const volatile Word*>(self + 0x1DCu);
    if (captured_count == 0) return begin;
    const Word end = begin + captured_count * 4u;
    Word next = selected + 4u;
    if (next != end) {
        const Word delta = selected - next;
        do {
            const Word value = *reinterpret_cast<const volatile Word*>(next);
            *reinterpret_cast<volatile Word*>(delta + next) = value;
            next += 4u;
        } while (next != end);
    }
    volatile Word remaining = captured_count;
    --remaining;
    *reinterpret_cast<volatile Word*>(self + 0x1DCu) = remaining;
    return next;
}
// Main 00606770..006067E6. The compaction loop retains its captured end address.
__declspec(noinline) std::uint32_t __fastcall remove_file_list_selection_observer_00606770(void* list, void*, void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(list);
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0x1ECu);
    Word selected = 0;
    bool found = false;
    if (static_cast<std::int32_t>(count) > 0) {
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
        const Word observer = *(reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1);
        Word cursor = begin;
        Word index = 0;
        do {
            const Word value = *reinterpret_cast<const volatile Word*>(cursor);
            if (observer == value) {
                selected = begin + index * 4u;
                found = true;
                break;
            }
            ++index;
            cursor += 4u;
        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
    }
    if (!found) {
        const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
        selected = begin + count * 4u;
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0x1ECu);
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x1F8u);
    const Word current_end = begin + current_count * 4u;
    if (selected == current_end) return begin;
    const Word captured_count = *reinterpret_cast<const volatile Word*>(self + 0x1ECu);
    if (captured_count == 0) return begin;
    const Word end = begin + captured_count * 4u;
    Word next = selected + 4u;
    if (next != end) {
        const Word delta = selected - next;
        do {
            const Word value = *reinterpret_cast<const volatile Word*>(next);
            *reinterpret_cast<volatile Word*>(delta + next) = value;
            next += 4u;
        } while (next != end);
    }
    volatile Word remaining = captured_count;
    --remaining;
    *reinterpret_cast<volatile Word*>(self + 0x1ECu) = remaining;
    return next;
}
#pragma runtime_checks("", restore)

}
