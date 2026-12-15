#include "../platform/ptr32.h"
#include "context_protected_values.h"
#include "internet_client_fields.h"
#include <intrin.h>

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 0051C5D0.
// The incoming cell's stack home is reused to hold atomic addresses.
namespace nr2003::network {
__declspec(noinline) void* __fastcall relocate_protected_0051c5d0(void* receiver, void*, void* old_arg) {
#ifndef _WIN32
    auto* pool = &protected_pool_00f6eafc;
    auto& ready = *static_cast<volatile std::uint8_t*>(&protected_pool_ready_00f7212a);
    if (ready == 0) {
        lp64_protected_pool::init(pool, protected_pool_storage_00f70918, 0x1800, 5, 4);
        ready = 1;
        refill_key_004f68c0(receiver, nullptr, &protected_mask_00f72118, 4);
    }
    auto* old_cell = static_cast<std::uint32_t*>(old_arg);
    const std::uint32_t value = *old_cell;
    auto* replacement = lp64_protected_pool::alloc(pool);
    lp64_protected_pool::free_cell(pool, old_cell);
    *replacement = value;
    return replacement;
#else
    (void)old_arg;
    volatile auto* pool = &protected_pool_00f6eafc;
    auto* storage = protected_pool_storage_00f70918;
    auto* ready_byte = &protected_pool_ready_00f7212a;
    auto* mask_word = &protected_mask_00f72118;
    constexpr auto refill_key = refill_key_004f68c0;
    using U = std::uint32_t;
    auto* home = reinterpret_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    volatile auto& ready = *ready_byte;
    if (ready == 0) {
        pool->cell_width = 4;
        pool->buckets = reinterpret_cast<ProtectedPoolBucket*>(storage);
        pool->bucket_count = 5;
        U index = 0, offset = 0;
        do {
            U base = nr::platform::ptr_to_u32(pool->buckets);
            ++index;
            client_field<U>(reinterpret_cast<void*>(base), offset) = 0xFFFFFFFFu;
            base = nr::platform::ptr_to_u32(pool->buckets);
            client_field<U>(reinterpret_cast<void*>(base), offset + 8u) = 0;
            base = nr::platform::ptr_to_u32(pool->buckets);
            client_field<U>(reinterpret_cast<void*>(base), offset + 4u) = 0;
            const auto count = pool->bucket_count;
            offset += 12u;
            if (static_cast<std::int32_t>(index) >= count) break;
        } while (true);
        const auto width = pool->cell_width;
        const U used = static_cast<U>(0x17C4 / width) * static_cast<U>(width);
        U cursor = nr::platform::ptr_to_u32(storage) + 0x3Cu;
        const U end = cursor + used;
        index = 0;
        while (cursor < end) {
            const U cell_offset = index * 12u;
            U base = nr::platform::ptr_to_u32(pool->buckets);
            const U head = client_field<U>(reinterpret_cast<void*>(base), cell_offset + 8u);
            *reinterpret_cast<volatile U*>(cursor) = head;
            base = nr::platform::ptr_to_u32(pool->buckets);
            client_field<U>(reinterpret_cast<void*>(base), cell_offset + 8u) = cursor;
            base = nr::platform::ptr_to_u32(pool->buckets);
            const U count = client_field<U>(reinterpret_cast<void*>(base), cell_offset + 4u);
            client_field<U>(reinterpret_cast<void*>(base), cell_offset + 4u) = count + 1u;
            const U advance = static_cast<U>(pool->cell_width);
            const U limit = static_cast<U>(pool->bucket_count);
            cursor += advance;
            ++index;
            if (index == limit) index = 0;
        }
        ready = 1;
        refill_key(receiver, nullptr, mask_word, 4);
    }
    const U old = home[0];
    const U value = *reinterpret_cast<const volatile U*>(old);
    U replacement = 0, index = 0, offset = 0;
    std::int32_t count = pool->bucket_count;
    if (count > 0) {
        do {
            home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
            const U lock = home[0];
            const bool acquired = _InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0;
            U base = nr::platform::ptr_to_u32(pool->buckets);
            if (acquired && client_field<U>(reinterpret_cast<void*>(base), offset + 8u) != 0) {
                const U selected_offset = index * 12u;
                replacement = client_field<U>(reinterpret_cast<void*>(base), selected_offset + 8u);
                const U current = client_field<U>(reinterpret_cast<void*>(base), selected_offset + 8u);
                const U next = *reinterpret_cast<const volatile U*>(current);
                client_field<U>(reinterpret_cast<void*>(base), selected_offset + 8u) = next;
                base = nr::platform::ptr_to_u32(pool->buckets);
                const U available = client_field<U>(reinterpret_cast<void*>(base), selected_offset + 4u);
                client_field<U>(reinterpret_cast<void*>(base), selected_offset + 4u) = available - 1u;
                home[0] = nr::platform::ptr_to_u32(pool->buckets) + selected_offset;
                const U release = home[0];
                _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
                break;
            }
            home[0] = base + offset;
            const U release = home[0];
            _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
            count = pool->bucket_count;
            ++index;
            offset += 12u;
        } while (static_cast<std::int32_t>(index) < count);
    }
    index = 0;
    U selected = 0;
    offset = 0;
    std::int32_t best = 0x600;
    count = pool->bucket_count;
    if (count > 0) {
        do {
            home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
            const U lock = home[0];
            const bool acquired = _InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0;
            const U base = nr::platform::ptr_to_u32(pool->buckets);
            if (acquired && client_field<std::int32_t>(reinterpret_cast<void*>(base), offset + 4u) < best) {
                best = client_field<std::int32_t>(reinterpret_cast<void*>(base), offset + 4u);
                selected = index;
            }
            home[0] = base + offset;
            const U release = home[0];
            _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
            count = pool->bucket_count;
            ++index;
            offset += 12u;
        } while (static_cast<std::int32_t>(index) < count);
    }
    for (;;) {
        offset = selected * 12u;
        home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
        const U lock = home[0];
        if (_InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0) break;
        home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
        const U release = home[0];
        _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
        selected = static_cast<U>(static_cast<std::int32_t>(selected + 1u) % pool->bucket_count);
    }
    offset = selected * 12u;
    U base = nr::platform::ptr_to_u32(pool->buckets);
    const U head = client_field<U>(reinterpret_cast<void*>(base), offset + 8u);
    *reinterpret_cast<volatile U*>(old) = head;
    base = nr::platform::ptr_to_u32(pool->buckets);
    client_field<U>(reinterpret_cast<void*>(base), offset + 8u) = old;
    base = nr::platform::ptr_to_u32(pool->buckets);
    const U available = client_field<U>(reinterpret_cast<void*>(base), offset + 4u);
    client_field<U>(reinterpret_cast<void*>(base), offset + 4u) = available + 1u;
    home[0] = nr::platform::ptr_to_u32(pool->buckets) + offset;
    const U release = home[0];
    _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
    *reinterpret_cast<volatile U*>(replacement) = value;
    return reinterpret_cast<void*>(replacement);
#endif
}

}
#endif
