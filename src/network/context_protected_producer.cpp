#include "../platform/ptr32.h"
#include "context_protected.h"
#include "internet_client_fields.h"
#include "core/game_main.h"
#include <intrin.h>

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

namespace nr2003::network {

// Main 005C2060..005C2199, 314 bytes. Keep the inline allocator's own bucket epochs.
std::uint32_t __cdecl initialize_protected_contexts_005c2060() {
    using U = std::uint32_t;
    auto& ready = *static_cast<volatile std::uint8_t*>(&protected_pool_ready_00f7212a);
#ifndef _WIN32
    std::uint8_t* record = reinterpret_cast<std::uint8_t*>(socket_context_storage_00f0d698) + 0x5Au;
    for (U remaining = 44; remaining != 0; --remaining, record += 0x128Du) {
        if (ready == 0) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            ready = 1;
            refill_key_004f68c0(record, nullptr, &protected_mask_00f72118, 4);
        }
        auto* key_cell = lp64_protected_pool::alloc(&protected_pool_00f6eafc);
        client_field<U>(record, 8) = nr::platform::ptr_to_u32(key_cell);
        auto* plain = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        client_field<U>(record, 0) = nr::platform::ptr_to_u32(plain);
        auto* encoded = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        client_field<U>(record, 4) = nr::platform::ptr_to_u32(encoded);
        const U stamp = static_cast<U>(nr2003::core::rdtsc_005cfcfc());
        *reinterpret_cast<volatile U*>(key_cell) = stamp;
        *reinterpret_cast<volatile U*>(plain) = *reinterpret_cast<const volatile U*>(key_cell);
        xor_bytes_00425e80(record, nullptr, encoded, plain, &protected_mask_00f72118, 4);
        initialize_protected_lock_005f5870(record + 12u, 0x20u);
        client_field<U>(record, 0x2C) = 0;
        client_field<U>(record, 0x30) = 0;
    }
    return 0;
#else
    auto* pool = static_cast<volatile ProtectedPool*>(&protected_pool_00f6eafc);
    U address = nr::platform::ptr_to_u32(socket_context_storage_00f0d698) + 0x5Au;
    for (U remaining = 44; remaining != 0; --remaining, address += 0x128Du) {
        auto* record = reinterpret_cast<void*>(address);
        if (ready == 0) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            ready = 1;
            refill_key_004f68c0(record, nullptr, &protected_mask_00f72118, 4);
        }
        U result = 0;
        U index = 0, offset = 0;
        std::int32_t count = pool->bucket_count;
        if (count > 0) {
            do {
                const U lock = nr::platform::ptr_to_u32(pool->buckets) + offset;
                const bool acquired = _InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0;
                const U base = nr::platform::ptr_to_u32(pool->buckets);
                if (acquired && client_field<U>(reinterpret_cast<void*>(base), offset + 8u) != 0) {
                    auto* bucket = reinterpret_cast<volatile ProtectedPoolBucket*>(base + index * 12u);
                    result = nr::platform::ptr_to_u32(bucket->first);
                    const U current = nr::platform::ptr_to_u32(bucket->first);
                    const U next = *reinterpret_cast<const volatile U*>(current);
                    bucket->first = reinterpret_cast<U*>(next);
                    const U available = static_cast<U>(bucket->free_count) - 1u;
                    bucket->free_count = static_cast<std::int32_t>(available);
                    _InterlockedDecrement(&bucket->lock);
                    break;
                }
                _InterlockedDecrement(reinterpret_cast<volatile long*>(base + offset));
                count = pool->bucket_count;
                ++index;
                offset += 12u;
            } while (static_cast<std::int32_t>(index) < count);
        }
        client_field<U>(record, 8) = result;
        auto* first = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        client_field<U*>(record, 0) = first;
        auto* second = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        auto* target = client_field<U*>(record, 8);
        client_field<U*>(record, 4) = second;
        const U stamp = static_cast<U>(nr2003::core::rdtsc_005cfcfc());
        auto* source = client_field<U*>(record, 8);
        *reinterpret_cast<volatile U*>(target) = stamp;
        auto* plain = client_field<U*>(record, 0);
        const U value = *reinterpret_cast<const volatile U*>(source);
        *reinterpret_cast<volatile U*>(plain) = value;
        auto* encoded = client_field<U*>(record, 4);
        xor_bytes_00425e80(record, nullptr, encoded, plain, &protected_mask_00f72118, 4);
        // Keep the observed second cdecl word at the lock entry.
        initialize_protected_lock_005f5870(reinterpret_cast<void*>(address + 12u), 0x20u);
        client_field<U>(record, 0x2C) = 0;
        client_field<U>(record, 0x30) = 0;
    }
    return 0;
#endif
}

}
