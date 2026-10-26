#include "layout_column_row_remove.h"
#include "bff_tree.h"
#include "view_tables.h"
#include <intrin.h>

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 006074F0..00607577, 136 bytes. Keep the captured cell across both frees.
__declspec(noinline) std::uint32_t __fastcall remove_column_cell_006074f0(void* column, void*, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = reinterpret_cast<Word>(column);
    const Word requested = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress())[1];
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x18u);
    if (static_cast<std::int32_t>(requested) > 0) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
        const Word end = cursor + count * 4u;
        Word remaining = requested;
        do {
            if (cursor != end) cursor += 4u;
        } while (--remaining != 0);
    }
    const Word first_count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    const Word first_begin = *reinterpret_cast<const volatile Word*>(self + 0x18u);
    if (cursor != first_begin + first_count * 4u) {
        const Word cell = *reinterpret_cast<const volatile Word*>(cursor);
        if (cell) {
            const Word text = *reinterpret_cast<const volatile Word*>(cell);
            if (text) mem_free_005cfccc(reinterpret_cast<void*>(text));
            mem_free_005cfccc(reinterpret_cast<void*>(cell));
        }
    }
    const Word count = *reinterpret_cast<const volatile Word*>(self + 0xCu);
    const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x18u);
    if (cursor == begin + count * 4u || count == 0) return count;
    const Word end = begin + count * 4u;
    Word source = cursor + 4u;
    if (source != end) {
        const Word delta = cursor - source;
        do {
            const Word value = *reinterpret_cast<const volatile Word*>(source);
            *reinterpret_cast<volatile Word*>(delta + source) = value;
            source += 4u;
        } while (source != end);
    }
    *reinterpret_cast<volatile Word*>(self + 0xCu) = count - 1u;
    return source;
}

// Main 00607C30..00607CFC, 205 bytes. Capture the row after the initial tree lookup.
__declspec(noinline) std::uint32_t __fastcall remove_column_row_00607c30(void* column, void*, std::int32_t) {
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
    Word remaining = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress())[1];
    const Word sentinel = self + 0x4Bu;
    if (node != sentinel) {
        do {
            const Word payload = *reinterpret_cast<const volatile Word*>(node + 0x14u);
            remove_column_cell_006074f0(reinterpret_cast<void*>(payload), nullptr, static_cast<std::int32_t>(remaining));
            node = reinterpret_cast<Word>(bff_successor_0045b280(reinterpret_cast<ResourceNodeBase*>(node)));
        } while (node != sentinel);
    }
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x67u);
    if (static_cast<std::int32_t>(remaining) > 0) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
        const Word end = cursor + count * 8u;
        do {
            if (cursor != end) cursor += 8u;
        } while (--remaining != 0);
    }
    const Word first_count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
    const Word first_begin = *reinterpret_cast<const volatile Word*>(self + 0x67u);
    if (cursor != first_begin + first_count * 8u) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
        if (count) {
            const Word begin = *reinterpret_cast<const volatile Word*>(self + 0x67u);
            const Word end = begin + count * 8u;
            Word source = cursor + 8u;
            if (source != end) {
                do {
                    const Word value = *reinterpret_cast<const volatile Word*>(source);
                    const Word destination = source - 8u;
                    *reinterpret_cast<volatile Word*>(destination) = value;
                    Word byte = source - 4u;
                    Word offset = 0;
                    do {
                        const auto value_byte = *reinterpret_cast<const volatile std::uint8_t*>(byte + 8u);
                        *reinterpret_cast<volatile std::uint8_t*>(byte) = value_byte;
                        ++byte;
                    } while (++offset < 4u);
                    source += 8u;
                } while (source != end);
            }
            const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
            *reinterpret_cast<volatile Word*>(self + 0x5Bu) = current_count - 1u;
        }
    }
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__fastcall*)(void*, void*);
    return reinterpret_cast<Invalidate>(method)(column, nullptr);
}

// Main 00609500..0060950B reads the output home before publication.
__declspec(noinline) void** __fastcall column_tree_end_00609500(void* tree, void*, void**) {
    using Word = std::uint32_t;
    auto* home = reinterpret_cast<const volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word output = home[0];
    const Word sentinel = reinterpret_cast<Word>(tree) + 4u;
    *reinterpret_cast<volatile Word*>(output) = sentinel;
    return reinterpret_cast<void**>(output);
}

#pragma runtime_checks("", restore)
}
