#include "../platform/ptr32.h"
#include "context_protected.h"
#include "internet_client_fields.h"
#include "core/game_main.h"

namespace nr2003::network {

// Main 004F67D0..004F68B1 keeps this lazy initializer's own pool read epochs.
__declspec(noinline) void __fastcall initialize_protected_storage_004f67d0(void*) {
    using U = std::uint32_t;
    auto& ready = *static_cast<volatile std::uint8_t*>(&protected_pool_ready_00f7212a);
    if (ready != 0) return;
#ifndef _WIN32
    lp64_protected_pool::init(&protected_pool_00f6eafc, protected_pool_storage_00f70918,
                              0x1800, 5, 4);
    ready = 1;
    const U stamp = static_cast<U>(nr2003::core::rdtsc_005cfcfc());
    *static_cast<volatile U*>(&protected_mask_00f72118) = stamp;
#else
    auto* pool = static_cast<volatile ProtectedPool*>(&protected_pool_00f6eafc);
    pool->cell_width = 4;
    pool->buckets = reinterpret_cast<ProtectedPoolBucket*>(protected_pool_storage_00f70918);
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
    U cursor = nr::platform::ptr_to_u32(protected_pool_storage_00f70918) + 0x3Cu;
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
    const U stamp = static_cast<U>(nr2003::core::rdtsc_005cfcfc());
    *static_cast<volatile U*>(&protected_mask_00f72118) = stamp;
#endif
}

}
