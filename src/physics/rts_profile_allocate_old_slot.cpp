#include "rts_profile_heap_backends.h"
#include <intrin.h>

namespace nr::physics {

// RTS 1001E2C5..1001E3E8, 292 bytes. Keep both original argument homes live during the scans.
__declspec(noinline) void* __cdecl rts_profile_allocate_old_slot_1001e2c5(void*, std::uint32_t, std::uint32_t) {
    using Word = std::uint32_t;
    auto* homes = reinterpret_cast<volatile Word*>(_AddressOfReturnAddress()) + 1;
    const Word page = homes[0];
    const Word requested = homes[2];
    const Word cached_free = *reinterpret_cast<const volatile Word*>(page + 4u);
    const Word original = *reinterpret_cast<const volatile Word*>(page);
    const Word end = page + 0xF8u;
    homes[0] = end;
    if (cached_free >= requested) {
        const Word next = original + requested;
        *reinterpret_cast<volatile std::uint8_t*>(original) = static_cast<std::uint8_t>(requested);
        if (next < end) {
            auto* cursor_field = reinterpret_cast<volatile Word*>(page);
            *cursor_field = *cursor_field + requested;
            auto* free_field = reinterpret_cast<volatile Word*>(page + 4u);
            *free_field = *free_field - requested;
        } else {
            auto* free_field = reinterpret_cast<volatile Word*>(page + 4u);
            const Word previous = *free_field;
            *free_field = previous & 0u;
            *reinterpret_cast<volatile Word*>(page) = page + 8u;
        }
        return reinterpret_cast<void*>((original + 8u) * 16u - page * 15u);
    }
    Word cursor = original;
    const Word tail = cached_free + original;
    if (*reinterpret_cast<const volatile std::uint8_t*>(tail) != 0) cursor = tail;
    if (cursor + requested < end) {
        do {
            const auto marker = *reinterpret_cast<const volatile std::uint8_t*>(cursor);
            if (marker == 0) {
                Word scan = cursor + 1u;
                Word length = 1;
                while (*reinterpret_cast<const volatile std::uint8_t*>(scan) == 0) {
                    ++scan;
                    ++length;
                }
                if (length >= requested) {
                    const Word next = cursor + requested;
                    if (next < homes[0]) {
                        *reinterpret_cast<volatile Word*>(page) = next;
                        *reinterpret_cast<volatile Word*>(page + 4u) = length - requested;
                    } else {
                        auto* free_field = reinterpret_cast<volatile Word*>(page + 4u);
                        const Word previous = *free_field;
                        *free_field = previous & 0u;
                        *reinterpret_cast<volatile Word*>(page) = page + 8u;
                    }
                    *reinterpret_cast<volatile std::uint8_t*>(cursor) = static_cast<std::uint8_t>(requested);
                    return reinterpret_cast<void*>((cursor + 8u) * 16u - page * 15u);
                }
                if (cursor == original) {
                    *reinterpret_cast<volatile Word*>(page + 4u) = length;
                } else {
                    homes[1] = homes[1] - length;
                    if (homes[1] < requested) return nullptr;
                }
                cursor = scan;
            } else {
                cursor += marker;
            }
        } while (cursor + requested < homes[0]);
    }
    Word wrapped = page + 8u;
    while (wrapped < original) {
        if (wrapped + requested >= homes[0]) return nullptr;
        const auto marker = *reinterpret_cast<const volatile std::uint8_t*>(wrapped);
        if (marker == 0) {
            Word scan = wrapped + 1u;
            Word length = 1;
            while (*reinterpret_cast<const volatile std::uint8_t*>(scan) == 0) {
                ++scan;
                ++length;
            }
            if (length >= requested) {
                const Word next = wrapped + requested;
                if (next < homes[0]) {
                    *reinterpret_cast<volatile Word*>(page) = next;
                    *reinterpret_cast<volatile Word*>(page + 4u) = length - requested;
                } else {
                    auto* free_field = reinterpret_cast<volatile Word*>(page + 4u);
                    const Word previous = *free_field;
                    *free_field = previous & 0u;
                    *reinterpret_cast<volatile Word*>(page) = page + 8u;
                }
                *reinterpret_cast<volatile std::uint8_t*>(wrapped) = static_cast<std::uint8_t>(requested);
                return reinterpret_cast<void*>((wrapped + 8u) * 16u - page * 15u);
            }
            homes[1] = homes[1] - length;
            if (homes[1] < requested) return nullptr;
            wrapped = scan;
        } else {
            wrapped += marker;
        }
    }
    return nullptr;
}

}
