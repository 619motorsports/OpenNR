#include "layout_column_row_insert.h"
#include "layout_column_row_selection.h"
#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "view_tables.h"
#include <intrin.h>

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Preserve published allocation outputs, pending state words and native failure publication.
__declspec(naked) std::uint32_t __fastcall append_column_control_row_00608f60(void*, void*) {
    __asm {
        push	esi
        mov	esi, ecx
        mov	eax, dword ptr [esi + 1b6h]
        mov	ecx, dword ptr [eax]
        test	ecx, ecx
        je loc_00608f7c
        call append_column_row_00607b00
        mov	ecx, esi
        pop	esi
        jmp notify_column_row_scroll_00608ca0
    loc_00608f7c:
        pop	esi
        ret
    }
}

// Main 00607B00..00607C27, 296 bytes. The native scalar result is entry ESP minus 12.
__declspec(noinline) std::uint32_t __fastcall append_column_row_00607b00(void* column, void*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(column);
    const Word root = *reinterpret_cast<const volatile Word*>(self + 0x53u);
    Word node;
    if (root) {
        node = reinterpret_cast<Word>(bff_minimum_0045b2b0(reinterpret_cast<ResourceNodeBase*>(root)));
    } else {
        volatile Word output;
        column_tree_end_00609500(reinterpret_cast<void*>(self + 0x47u), nullptr,
            reinterpret_cast<void**>(const_cast<Word*>(&output)));
        node = output;
    }
    volatile Word allocation;
    if (node != self + 0x4Bu) {
        do {
            const Word payload = *reinterpret_cast<const volatile Word*>(node + 0x14u);
            const Word vector = payload + 0xCu;
            const Word count = *reinterpret_cast<const volatile Word*>(vector);
            const Word capacity = *reinterpret_cast<const volatile Word*>(vector + 4u);
            bool append = true;
            if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
                const Word growth = *reinterpret_cast<const volatile Word*>(vector + 8u);
                allocation = 0;
                const Word next_capacity = growth + capacity;
                const Word status = static_cast<Word>(mem_allocate_005cfce4(
                    reinterpret_cast<void**>(const_cast<Word*>(&allocation)), next_capacity * 4u));
                if (status) {
                    *reinterpret_cast<volatile Word*>(vector + 4u) = next_capacity;
                    if (static_cast<std::int32_t>(count) > 0) {
                        Word index = 0;
                        do {
                            const Word destination = allocation + index * 4u;
                            if (destination) {
                                const Word begin = *reinterpret_cast<const volatile Word*>(vector + 0xCu);
                                const Word value = *reinterpret_cast<const volatile Word*>(begin + index * 4u);
                                *reinterpret_cast<volatile Word*>(destination) = value;
                            }
                            ++index;
                        } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
                    }
                    const Word old = *reinterpret_cast<const volatile Word*>(vector + 0xCu);
                    if (old) mem_free_005cfccc(reinterpret_cast<void*>(old));
                    *reinterpret_cast<volatile Word*>(vector + 0xCu) = allocation;
                } else {
                    append = false;
                }
            }
            if (append) {
                const Word begin = *reinterpret_cast<const volatile Word*>(vector + 0xCu);
                const Word destination = begin + count * 4u;
                if (destination) *reinterpret_cast<volatile Word*>(destination) = 0;
                *reinterpret_cast<volatile Word*>(vector) = count + 1u;
            }
            const Word table = *reinterpret_cast<const volatile Word*>(self);
            const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
            using Invalidate = Word (__fastcall*)(void*, void*);
            reinterpret_cast<Invalidate>(method)(column, reinterpret_cast<void*>(table));
            const Word right = *reinterpret_cast<const volatile Word*>(node + 0xCu);
            if (right) {
                node = reinterpret_cast<Word>(bff_minimum_004712e0(reinterpret_cast<ResourceNodeBase*>(right)));
            } else {
                Word parent = *reinterpret_cast<const volatile Word*>(node + 4u);
                if (node == *reinterpret_cast<const volatile Word*>(parent + 0xCu)) {
                    do {
                        const Word previous = parent;
                        parent = *reinterpret_cast<const volatile Word*>(parent + 4u);
                        if (previous != *reinterpret_cast<const volatile Word*>(parent + 0xCu)) break;
                    } while (true);
                }
                node = parent;
            }
        } while (node != self + 0x4Bu);
    }
    volatile Word output = self;
    volatile Word state[2] = {0xFFFFFFFFu, 0};
    append_column_row_state_006093e0(reinterpret_cast<void*>(self + 0x5Bu), nullptr,
        reinterpret_cast<void**>(const_cast<Word*>(&output)), const_cast<const Word*>(state));
    // Preserve the native address-valued word, not a current output-cell address.
    return reinterpret_cast<Word>(_AddressOfReturnAddress()) - 12u;
}

// Main 006093E0..006094BC, 221 bytes. Publish the output after the final count store.
__declspec(noinline) void** __fastcall append_column_row_state_006093e0(void* vector, void*, void**, const std::uint32_t*) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(vector);
    const Word count = *reinterpret_cast<const volatile Word*>(self);
    const Word capacity = *reinterpret_cast<const volatile Word*>(self + 4u);
    auto* homes = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    if (static_cast<std::int32_t>(count) >= static_cast<std::int32_t>(capacity)) {
        const Word growth = *reinterpret_cast<const volatile Word*>(self + 8u);
        const Word next_capacity = growth + capacity;
        volatile Word allocation = 0;
        const Word status = static_cast<Word>(mem_allocate_005cfce4(
            reinterpret_cast<void**>(const_cast<Word*>(&allocation)), next_capacity * 8u));
        if (status == 0) {
            const Word begin = *reinterpret_cast<const volatile Word*>(self + 0xCu);
            const Word output = homes[0];
            *reinterpret_cast<volatile Word*>(output) = begin + count * 8u;
            return reinterpret_cast<void**>(output);
        }
        *reinterpret_cast<volatile Word*>(self + 4u) = next_capacity;
        if (static_cast<std::int32_t>(count) > 0) {
            Word index = 0;
            do {
                const Word destination = allocation + index * 8u;
                if (destination) {
                    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0xCu);
                    const Word source = begin + index * 8u;
                    const Word value = *reinterpret_cast<const volatile Word*>(source);
                    *reinterpret_cast<volatile Word*>(destination) = value;
                    Word offset = 0;
                    do {
                        const auto byte = *reinterpret_cast<const volatile std::uint8_t*>(source + 4u + offset);
                        *reinterpret_cast<volatile std::uint8_t*>(destination + 4u + offset) = byte;
                    } while (++offset < 4u);
                }
                ++index;
            } while (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(count));
        }
        const Word old = *reinterpret_cast<const volatile Word*>(self + 0xCu);
        if (old) mem_free_005cfccc(reinterpret_cast<void*>(old));
        *reinterpret_cast<volatile Word*>(self + 0xCu) = allocation;
    }
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    const Word destination = begin + count * 8u;
    if (destination) {
        const Word source = homes[1];
        const Word first = *reinterpret_cast<const volatile Word*>(source);
        *reinterpret_cast<volatile Word*>(destination) = first;
        const Word second = *reinterpret_cast<const volatile Word*>(source + 4u);
        *reinterpret_cast<volatile Word*>(destination + 4u) = second;
    }
    *reinterpret_cast<volatile Word*>(self) = count + 1u;
    const Word output = homes[0];
    *reinterpret_cast<volatile Word*>(output) = destination;
    return reinterpret_cast<void**>(output);
}

#pragma runtime_checks("", restore)
}
