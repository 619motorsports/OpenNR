#include "session_protected_double.h"
#include "network/internet_client_fields.h"
#include <intrin.h>

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

namespace nr2003::network {
// NR2003.exe 0051C850..0051CAD5. Every atomic address uses the actual incoming word.
__declspec(noinline) void* __fastcall relocate_double_cell_0051c850(void*, void*, void*) {
    struct Capture {
        void** incoming;
        void* old;
        std::uint8_t* buckets;
        std::uint8_t* replacement;
        std::uint8_t* next;
        std::uint32_t low, high, offset, index, selected, attempt;
        std::int32_t minimum;
    } volatile saved;
    auto* pool = static_cast<volatile ProtectedPool*>(&protected_double_pool_00f6f108);
    __asm {
        lea eax, [ebp + 8]
        mov saved.incoming, eax
    }
    if (*static_cast<volatile std::uint8_t*>(&protected_double_ready_00f7212b) == 0) {
        pool->cell_width = 8;
        pool->buckets = reinterpret_cast<ProtectedPoolBucket*>(protected_double_storage_00f6f118);
        pool->bucket_count = 5;
        saved.index = 0;
        saved.offset = 0;
        do {
            ++saved.index;
            client_field<std::uint32_t>(pool->buckets, saved.offset) = 0xFFFFFFFFu;
            client_field<std::uint32_t>(pool->buckets, saved.offset + 8) = 0;
            client_field<std::uint32_t>(pool->buckets, saved.offset + 4) = 0;
            saved.offset += 12;
        } while (static_cast<std::int32_t>(saved.index) < pool->bucket_count);
        const auto width = pool->cell_width;
        const auto used = static_cast<std::uint32_t>((0x17C4 / width) * width);
        auto* cell = protected_double_storage_00f6f118 + 0x3C;
        const auto end = reinterpret_cast<std::uintptr_t>(cell) + used;
        saved.index = 0;
        while (reinterpret_cast<std::uintptr_t>(cell) < end) {
            saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
            saved.offset = saved.index * 12u;
            const auto head = client_field<void*>(saved.buckets, saved.offset + 8);
            client_field<void*>(cell, 0) = head;
            client_field<void*>(pool->buckets, saved.offset + 8) = cell;
            saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
            const auto count = client_field<std::uint32_t>(saved.buckets, saved.offset + 4);
            client_field<std::uint32_t>(saved.buckets, saved.offset + 4) = count + 1u;
            const auto advance = static_cast<std::uint32_t>(pool->cell_width);
            const auto buckets = pool->bucket_count;
            cell = reinterpret_cast<std::uint8_t*>(reinterpret_cast<std::uintptr_t>(cell) + advance);
            ++saved.index;
            if (saved.index == static_cast<std::uint32_t>(buckets)) saved.index = 0;
        }
        *static_cast<volatile std::uint8_t*>(&protected_double_ready_00f7212b) = 1;
        fill_double_cycles_0040c050(protected_double_mask_00f72120, 8);
    }
    saved.old = client_field<void*>(saved.incoming, 0);
    saved.index = 0;
    saved.replacement = nullptr;
    saved.low = client_field<std::uint32_t>(saved.old, 0);
    saved.high = client_field<std::uint32_t>(saved.old, 4);
    if (pool->bucket_count > 0) {
        saved.offset = 0;
        do {
            saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
            client_field<void*>(saved.incoming, 0) = saved.buckets + saved.offset;
            saved.attempt = _InterlockedIncrement(static_cast<volatile LONG*>(client_field<void*>(saved.incoming, 0))) == 0 ? 1u : 0u;
            saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
            if (saved.attempt != 0 && client_field<std::uint32_t>(saved.buckets, saved.offset + 8) != 0) {
                saved.offset = saved.index * 12u;
                saved.replacement = client_field<std::uint8_t*>(saved.buckets, saved.offset + 8);
                saved.next = client_field<std::uint8_t*>(saved.buckets, saved.offset + 8);
                const auto next = client_field<void*>(saved.next, 0);
                client_field<void*>(saved.buckets, saved.offset + 8) = next;
                saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
                const auto count = client_field<std::uint32_t>(saved.buckets, saved.offset + 4);
                client_field<std::uint32_t>(saved.buckets, saved.offset + 4) = count - 1u;
                saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
                client_field<void*>(saved.incoming, 0) = saved.buckets + saved.offset;
                _InterlockedDecrement(static_cast<volatile LONG*>(client_field<void*>(saved.incoming, 0)));
                break;
            }
            client_field<void*>(saved.incoming, 0) = saved.buckets + saved.offset;
            _InterlockedDecrement(static_cast<volatile LONG*>(client_field<void*>(saved.incoming, 0)));
            const auto buckets = pool->bucket_count;
            ++saved.index;
            saved.offset += 12;
            if (static_cast<std::int32_t>(saved.index) >= buckets) break;
        } while (true);
    }
    const auto buckets = pool->bucket_count;
    saved.index = 0;
    saved.selected = 0;
    saved.minimum = 0x300;
    if (buckets > 0) {
        saved.offset = 0;
        do {
            saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
            client_field<void*>(saved.incoming, 0) = saved.buckets + saved.offset;
            saved.attempt = _InterlockedIncrement(static_cast<volatile LONG*>(client_field<void*>(saved.incoming, 0))) == 0 ? 1u : 0u;
            saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
            if (saved.attempt != 0 && client_field<std::int32_t>(saved.buckets, saved.offset + 4) < saved.minimum) {
                saved.minimum = client_field<std::int32_t>(saved.buckets, saved.offset + 4);
                saved.selected = saved.index;
            }
            client_field<void*>(saved.incoming, 0) = saved.buckets + saved.offset;
            _InterlockedDecrement(static_cast<volatile LONG*>(client_field<void*>(saved.incoming, 0)));
            const auto count = pool->bucket_count;
            ++saved.index;
            saved.offset += 12;
            if (static_cast<std::int32_t>(saved.index) >= count) break;
        } while (true);
    }
    do {
        saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
        saved.offset = saved.selected * 12u;
        client_field<void*>(saved.incoming, 0) = saved.buckets + saved.offset;
        saved.attempt = _InterlockedIncrement(static_cast<volatile LONG*>(client_field<void*>(saved.incoming, 0))) == 0 ? 1u : 0u;
        if (saved.attempt != 0) break;
        saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
        client_field<void*>(saved.incoming, 0) = saved.buckets + saved.offset;
        _InterlockedDecrement(static_cast<volatile LONG*>(client_field<void*>(saved.incoming, 0)));
        saved.selected = static_cast<std::int32_t>(saved.selected + 1u) % pool->bucket_count;
    } while (true);
    saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
    saved.offset = saved.selected * 12u;
    const auto next = client_field<void*>(saved.buckets, saved.offset + 8);
    client_field<void*>(saved.old, 0) = next;
    client_field<void*>(pool->buckets, saved.offset + 8) = saved.old;
    saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
    const auto count = client_field<std::uint32_t>(saved.buckets, saved.offset + 4);
    client_field<std::uint32_t>(saved.buckets, saved.offset + 4) = count + 1u;
    saved.buckets = reinterpret_cast<std::uint8_t*>(pool->buckets);
    client_field<void*>(saved.incoming, 0) = saved.buckets + saved.offset;
    _InterlockedDecrement(static_cast<volatile LONG*>(client_field<void*>(saved.incoming, 0)));
    client_field<std::uint32_t>(saved.replacement, 4) = saved.high;
    client_field<std::uint32_t>(saved.replacement, 0) = saved.low;
    return saved.replacement;
}
}
