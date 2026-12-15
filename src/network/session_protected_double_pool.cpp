#include "session_protected_double.h"
#include "network/internet_client_fields.h"
#include <intrin.h>

#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
using network::ProtectedPool;
using network::ProtectedPoolBucket;
using network::client_field;
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint64_t __cdecl rdtsc_005cf80c();

// Server 0051C360 reads the same pool layout at its own addresses.
__declspec(noinline) void* __fastcall relocate_double_cell_0051c360(void*, void*, void* old_arg) {
    auto* const pool = reinterpret_cast<volatile ProtectedPool*>(server_zero_state_00760000 + 0x80e178);
    auto* const storage = server_zero_state_00760000 + 0x80e188;
    auto& ready = *static_cast<volatile std::uint8_t*>(server_zero_state_00760000 + 0x81119b);
    auto* const mask = reinterpret_cast<volatile std::uint32_t*>(server_zero_state_00760000 + 0x811190);
#else
namespace nr2003::network {
// NR2003.exe 0051C850..0051CAD5. Every atomic address uses the actual incoming word.
__declspec(noinline) void* __fastcall relocate_double_cell_0051c850(void*, void*, void* old_arg) {
    auto* const pool = static_cast<volatile ProtectedPool*>(&protected_double_pool_00f6f108);
    auto* const storage = protected_double_storage_00f6f118;
    auto& ready = static_cast<volatile std::uint8_t&>(protected_double_ready_00f7212b);
#endif
#ifndef _WIN32
    auto* const raw_pool = const_cast<ProtectedPool*>(pool);
    if (!ready) {
        network::lp64_protected_pool::init(raw_pool, storage, 0x1800, 5, 8);
        ready = 1;
#if defined(NR2003_SERVER_FOREGROUND)
        mask[0] = static_cast<std::uint32_t>(rdtsc_005cf80c());
        mask[1] = static_cast<std::uint32_t>(rdtsc_005cf80c());
#else
        fill_double_cycles_0040c050(protected_double_mask_00f72120, 8);
#endif
    }
    auto* old_cell = static_cast<std::uint32_t*>(old_arg);
    const std::uint32_t low = old_cell[0];
    const std::uint32_t high = old_cell[1];
    auto* replacement = network::lp64_protected_pool::alloc(raw_pool);
    network::lp64_protected_pool::free_cell(raw_pool, old_cell);
    replacement[1] = high;
    replacement[0] = low;
    return replacement;
#else
    (void)old_arg;
    struct Capture {
        void** incoming;
        void* old;
        std::uint8_t* buckets;
        std::uint8_t* replacement;
        std::uint8_t* next;
        std::uint32_t low, high, offset, index, selected, attempt;
        std::int32_t minimum;
    } volatile saved;
    saved.incoming = static_cast<void**>(_AddressOfReturnAddress()) + 1;
    if (!ready) {
        pool->cell_width = 8;
        pool->buckets = reinterpret_cast<ProtectedPoolBucket*>(storage);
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
        auto* cell = storage + 0x3C;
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
        ready = 1;
#if defined(NR2003_SERVER_FOREGROUND)
        mask[0] = static_cast<std::uint32_t>(rdtsc_005cf80c());
        mask[1] = static_cast<std::uint32_t>(rdtsc_005cf80c());
#else
        fill_double_cycles_0040c050(protected_double_mask_00f72120, 8);
#endif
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
#endif
}
}
