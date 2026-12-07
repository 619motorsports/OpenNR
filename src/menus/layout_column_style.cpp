#include "../platform/ptr32.h"
#include "layout_column_style.h"
#include "layout_column_selection.h"
#include <intrin.h>

namespace nr2003::menus {
#pragma runtime_checks("", off)
// Main 00608840..006088C1. Indexed writes can reach original public homes.
__declspec(noinline) __declspec(safebuffers) std::uint32_t __fastcall set_column_style_00608840(
    void* control, void*, std::int32_t, std::int32_t, std::int32_t) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    const Word entry = nr::platform::ptr_to_u32(_AddressOfReturnAddress());
    auto* homes = reinterpret_cast<const volatile Word*>(entry + 4u);
    volatile Word record[4];
    record[0] = 0xFFFFFFFFu;
    record[1] = 0;
    record[2] = 0xFFFFFFFFu;
    record[3] = 0;
    const Word mode = column_selection_enabled_00608c60(control, nullptr);
    if (mode == 1) {
        record[0] = homes[2];
    } else if (mode == 2) {
        const Word index = homes[2];
        Word target = entry - 12u + index;
        for (Word remaining = 2; remaining != 0; --remaining, target += 8u) {
            const Word offset = target - (entry - 16u);
            if (offset < sizeof(record)) {
                reinterpret_cast<volatile std::uint8_t*>(record)[offset] = 1;
            } else {
                *reinterpret_cast<volatile std::uint8_t*>(target) = 1;
            }
        }
    }
    const Word row = homes[0];
    if (static_cast<std::int32_t>(row) >= 0) {
        const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
        const Word child = *reinterpret_cast<const volatile Word*>(slot);
        set_column_row_style_00607f90(reinterpret_cast<void*>(child), nullptr,
            static_cast<std::int32_t>(row), const_cast<const Word*>(record));
    }
    const Word column = homes[1];
    if (static_cast<std::int32_t>(column) < 0) return column;
    const Word slot = *reinterpret_cast<const volatile Word*>(self + 0x1B6u);
    const Word child = *reinterpret_cast<const volatile Word*>(slot);
    return set_column_column_style_00608050(reinterpret_cast<void*>(child), nullptr,
        static_cast<std::int32_t>(column), const_cast<const Word*>(record + 2));
}
#pragma runtime_checks("", restore)
// Main 00607F90, 184 bytes. Capture the first source word and reload the index after stores.
__declspec(noinline) std::uint32_t __fastcall set_column_row_style_00607f90(void* control, void*, std::int32_t, const void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[0];
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x67u);
    if (static_cast<std::int32_t>(remaining) > 0) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
        const Word end = cursor + count * 8u;
        do {
            if (cursor != end) cursor += 8u;
            --remaining;
        } while (remaining != 0);
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0x5Bu);
    const Word current_begin = *reinterpret_cast<const volatile Word*>(self + 0x67u);
    if (cursor == current_begin + current_count * 8u) return cursor;
    const Word source = homes[1];
    const Word previous = *reinterpret_cast<const volatile Word*>(cursor);
    const Word first = *reinterpret_cast<const volatile Word*>(source);
    bool equal = first == previous;
    homes[1] = cursor - source;
    for (Word offset = 4; offset != 8; ++offset) {
        const Word delta = homes[1];
        const auto source_byte = *reinterpret_cast<const volatile std::uint8_t*>(source + offset);
        const auto destination_byte = *reinterpret_cast<const volatile std::uint8_t*>(delta + source + offset);
        if (source_byte != destination_byte) equal = false;
    }
    if (equal) return cursor;
    const Word second = *reinterpret_cast<const volatile Word*>(source + 4u);
    *reinterpret_cast<volatile Word*>(cursor) = first;
    *reinterpret_cast<volatile Word*>(cursor + 4u) = second;
    const Word first_row = *reinterpret_cast<const volatile Word*>(self + 0x7Bu);
    const Word index = homes[0];
    if (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(first_row)) return first_row;
    const Word visible = *reinterpret_cast<const volatile Word*>(self + 0x83u);
    const Word end_row = first_row + visible;
    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(end_row)) return first_row;
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__fastcall*)(void*, void*);
    return reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(end_row));
}
// Main 00608050, 184 bytes. Capture the first source word and reload the index after stores.
__declspec(noinline) std::uint32_t __fastcall set_column_column_style_00608050(void* control, void*, std::int32_t, const void*) {
    using Word = std::uint32_t;
    const Word self = nr::platform::ptr_to_u32(control);
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    Word remaining = homes[0];
    Word cursor = *reinterpret_cast<const volatile Word*>(self + 0x77u);
    if (static_cast<std::int32_t>(remaining) > 0) {
        const Word count = *reinterpret_cast<const volatile Word*>(self + 0x6Bu);
        const Word end = cursor + count * 8u;
        do {
            if (cursor != end) cursor += 8u;
            --remaining;
        } while (remaining != 0);
    }
    const Word current_count = *reinterpret_cast<const volatile Word*>(self + 0x6Bu);
    const Word current_begin = *reinterpret_cast<const volatile Word*>(self + 0x77u);
    if (cursor == current_begin + current_count * 8u) return cursor;
    const Word source = homes[1];
    const Word previous = *reinterpret_cast<const volatile Word*>(cursor);
    const Word first = *reinterpret_cast<const volatile Word*>(source);
    bool equal = first == previous;
    homes[1] = cursor - source;
    for (Word offset = 4; offset != 8; ++offset) {
        const Word delta = homes[1];
        const auto source_byte = *reinterpret_cast<const volatile std::uint8_t*>(source + offset);
        const auto destination_byte = *reinterpret_cast<const volatile std::uint8_t*>(delta + source + offset);
        if (source_byte != destination_byte) equal = false;
    }
    if (equal) return cursor;
    const Word second = *reinterpret_cast<const volatile Word*>(source + 4u);
    *reinterpret_cast<volatile Word*>(cursor) = first;
    *reinterpret_cast<volatile Word*>(cursor + 4u) = second;
    const Word first_row = *reinterpret_cast<const volatile Word*>(self + 0x7Bu);
    const Word index = homes[0];
    if (static_cast<std::int32_t>(index) < static_cast<std::int32_t>(first_row)) return first_row;
    const Word visible = *reinterpret_cast<const volatile Word*>(self + 0x83u);
    const Word end_row = first_row + visible;
    if (static_cast<std::int32_t>(index) >= static_cast<std::int32_t>(end_row)) return first_row;
    const Word table = *reinterpret_cast<const volatile Word*>(self);
    const Word method = *reinterpret_cast<const volatile Word*>(table + 8u);
    using Invalidate = Word (__fastcall*)(void*, void*);
    return reinterpret_cast<Invalidate>(method)(control, reinterpret_cast<void*>(end_row));
}
}
