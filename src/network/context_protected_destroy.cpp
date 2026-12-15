#include "../platform/ptr32.h"
#include "context_protected.h"
#include "internet_client_fields.h"
#include <intrin.h>

namespace nr2003::network {
#ifndef _WIN32
std::uint32_t __cdecl destroy_protected_contexts_005c21b0() {
    using U = std::uint32_t;
    std::uint8_t* cursor = reinterpret_cast<std::uint8_t*>(socket_context_storage_00f0d698) + 0x33096u;
    for (U remaining = 44; remaining != 0; --remaining) {
        const U third = *reinterpret_cast<const volatile U*>(cursor - 0x1285u);
        cursor -= 0x128Du;
        lp64_protected_pool::free_cell(&protected_pool_00f6eafc, nr::platform::u32_to_ptr<U>(third));
        const U first = *reinterpret_cast<const volatile U*>(cursor);
        lp64_protected_pool::free_cell(&protected_pool_00f6eafc, nr::platform::u32_to_ptr<U>(first));
        const U second = *reinterpret_cast<const volatile U*>(cursor + 4u);
        lp64_protected_pool::free_cell(&protected_pool_00f6eafc, nr::platform::u32_to_ptr<U>(second));
        destroy_protected_lock_005f5880(cursor + 12u);
    }
    return 0;
}
#else
namespace {
// The cleanup inserts the bucket head before the cell link and count store.
__declspec(noinline) void return_context_cell(std::uint32_t cell) {
    using U = std::uint32_t;
    auto* pool = static_cast<volatile ProtectedPool*>(&protected_pool_00f6eafc);
    U index = 0, selected = 0, offset = 0;
    std::int32_t best = 0x600;
    std::int32_t count = pool->bucket_count;
    if (count > 0) {
        do {
            const U lock = nr::platform::ptr_to_u32(pool->buckets) + offset;
            const bool acquired = _InterlockedIncrement(reinterpret_cast<volatile long*>(lock)) == 0;
            const U base = nr::platform::ptr_to_u32(pool->buckets);
            if (acquired && client_field<std::int32_t>(reinterpret_cast<void*>(base), offset + 4u) < best) {
                best = client_field<std::int32_t>(reinterpret_cast<void*>(base), offset + 4u);
                selected = index;
            }
            _InterlockedDecrement(reinterpret_cast<volatile long*>(base + offset));
            count = pool->bucket_count;
            ++index;
            offset += 12u;
        } while (static_cast<std::int32_t>(index) < count);
    }
    for (;;) {
        const U base = nr::platform::ptr_to_u32(pool->buckets);
        offset = selected * 12u;
        if (_InterlockedIncrement(reinterpret_cast<volatile long*>(base + offset)) == 0) break;
        const U release = nr::platform::ptr_to_u32(pool->buckets) + offset;
        _InterlockedDecrement(reinterpret_cast<volatile long*>(release));
        selected = static_cast<U>(static_cast<std::int32_t>(selected + 1u) % pool->bucket_count);
    }
    auto* bucket = reinterpret_cast<void*>(nr::platform::ptr_to_u32(pool->buckets) + selected * 12u);
    const U head = client_field<U>(bucket, 8);
    client_field<U>(bucket, 8) = cell;
    const U old_count = client_field<U>(bucket, 4);
    *reinterpret_cast<volatile U*>(cell) = head;
    client_field<U>(bucket, 4) = old_count + 1u;
    _InterlockedDecrement(reinterpret_cast<volatile long*>(bucket));
}
}

// Main 005C21B0..005C245A returns each context's three cells in reverse context order.
std::uint32_t __cdecl destroy_protected_contexts_005c21b0() {
    using U = std::uint32_t;
    U address = nr::platform::ptr_to_u32(socket_context_storage_00f0d698) + 0x33096u;
    for (U remaining = 44; remaining != 0; --remaining) {
        const U third = *reinterpret_cast<const volatile U*>(address - 0x1285u);
        address -= 0x128Du;
        return_context_cell(third);
        const U first = *reinterpret_cast<const volatile U*>(address);
        return_context_cell(first);
        const U second = *reinterpret_cast<const volatile U*>(address + 4u);
        return_context_cell(second);
        destroy_protected_lock_005f5880(reinterpret_cast<void*>(address + 12u));
    }
    return 0;
}
#endif

}
