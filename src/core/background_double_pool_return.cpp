#include "../platform/ptr32.h"
#include "background_double_pool_return.h"
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)
namespace nr2003::core {
namespace {
using U = std::uint32_t;
template<class T = U> volatile T& field(void* p, U offset = 0) {
    return *reinterpret_cast<volatile T*>(nr::platform::ptr_to_u32(p) + offset);
}
bool acquire(U address) {
    return _InterlockedIncrement(reinterpret_cast<volatile LONG*>(address)) == 0;
}
void release(U address) {
    _InterlockedDecrement(reinterpret_cast<volatile LONG*>(address));
}
}

// The final insertion overwrites the actual incoming cell word.
__declspec(noinline) void* __fastcall return_background_double_cell_0040c120(
    network::ProtectedPool* pool, void*, std::uint32_t* cell_arg) {
#ifndef _WIN32
    network::lp64_protected_pool::free_cell(pool, cell_arg);
    return nullptr;
#else
    (void)cell_arg;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    U selected = 0, index = 0, offset = 0;
    std::int32_t minimum = 0x300;
    if (field<std::int32_t>(pool, 4) > 0) {
        do {
            if (acquire(field(pool, 8) + offset)) {
                const auto count_address = field(pool, 8) + offset + 4u;
                if (field<std::int32_t>(reinterpret_cast<void*>(count_address)) < minimum) {
                    minimum = field<std::int32_t>(reinterpret_cast<void*>(count_address));
                    selected = index;
                }
            }
            release(field(pool, 8) + offset);
            const auto count = field<std::int32_t>(pool, 4);
            ++index;
            offset += 12;
            if (static_cast<std::int32_t>(index) >= count) break;
        } while (true);
    }
    U buckets;
    for (;;) {
        offset = selected * 12u;
        const auto acquired = acquire(field(pool, 8) + offset);
        buckets = field(pool, 8);
        if (acquired) break;
        release(buckets + offset);
        const auto count = field<std::int32_t>(pool, 4);
        // Native signed IDIV retains zero-divisor and overflow faults.
        selected = static_cast<U>(static_cast<std::int32_t>(selected + 1u) % count);
    }
    const auto cell = home[0];
    const auto bucket = buckets + selected * 12u;
    home[0] = bucket;
    const auto next = field(reinterpret_cast<void*>(bucket), 8);
    field(reinterpret_cast<void*>(bucket), 8) = cell;
    field(reinterpret_cast<void*>(cell)) = next;
    const auto count = field(reinterpret_cast<void*>(bucket), 4);
    field(reinterpret_cast<void*>(bucket), 4) = count + 1u;
    const auto result = home[0];
    release(result);
    return reinterpret_cast<void*>(result);
#endif
}
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
