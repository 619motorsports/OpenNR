#include "../platform/ptr32.h"
#include "context_protected_values.h"
#include "internet_client_fields.h"
#include "core/game_main.h"
#include <intrin.h>

#if !defined(NR2003_SERVER_FOREGROUND)
// Main 0051C3F0 (476 bytes).
// Keep the cached input pointer and live relocation home distinct.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
namespace nr2003::network {
__declspec(noinline) double __fastcall store_protected_float_0051c3f0(void* receiver, void*, const float* input_arg) {
    auto* pool = &protected_pool_00f6eafc;
    auto* storage = protected_pool_storage_00f70918;
    auto* mask_word = &protected_mask_00f72118;
    volatile auto& ready_byte = protected_pool_ready_00f7212a;
    volatile auto& fault = protected_fault_00f7212c;
    constexpr auto timestamp = core::rdtsc_005cfcfc;
    constexpr auto refill_key = refill_key_004f68c0;
    constexpr auto enter_lock = lock_protected_005f5890;
    constexpr auto leave_lock = unlock_protected_005f58a0;
    using U = std::uint32_t;
#ifndef _WIN32
    auto* lock = static_cast<std::uint8_t*>(receiver) + 12u;
    enter_lock(lock);
    auto* encoded = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 4));
    volatile auto& live_mask = *mask_word;
    U mask = live_mask;
    auto* plain = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 0));
    if ((*encoded ^ mask) != *plain) {
        U stamp;
        do {
            stamp = static_cast<U>(timestamp());
            fault = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<U>(timestamp()) & 0x3fu) == 0) {
        *nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 8)) = static_cast<U>(timestamp());
    }
    auto* key = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 8));
    plain = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 0));
    const U input_value = *reinterpret_cast<const U*>(input_arg);
    *plain = (*key) ^ input_value;
    mask = live_mask;
    encoded = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, 4));
    *encoded = (*plain) ^ mask;
    auto relocate_slot = [&](std::size_t off, bool use_refill) {
        auto* old_cell = nr::platform::u32_to_ptr<U>(client_field<U>(receiver, off));
        if (!ready_byte) {
            initialize_protected_pool_004f6a80(pool, nullptr, storage, 0x1800, 5);
            ready_byte = 1;
            if (use_refill) refill_key(receiver, nullptr, mask_word, 4);
            else live_mask = static_cast<U>(timestamp());
        }
        const U saved = *old_cell;
        auto* replacement = allocate_protected_cell_004f6900(pool);
        free_protected_cell_004f69a0(pool, nullptr, old_cell);
        *replacement = saved;
        client_field<U>(receiver, off) = nr::platform::ptr_to_u32(replacement);
    };
    if ((static_cast<U>(timestamp()) & 0x3ffu) == 0) relocate_slot(8, true);
    if ((static_cast<U>(timestamp()) & 0x1ffu) == 0) relocate_slot(0, true);
    if ((static_cast<U>(timestamp()) & 0x7ffu) == 0) relocate_slot(4, false);
    leave_lock(lock);
    return *input_arg;
#else
    (void)input_arg;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U self = nr::platform::ptr_to_u32(receiver);
    auto* lock = reinterpret_cast<void*>(self + 12u);
    enter_lock(lock);
    U encoded = client_field<U>(receiver, 4);
    volatile auto& live_mask = *mask_word;
    U mask = live_mask;
    U plain = client_field<U>(receiver, 0);
    volatile U decoded = client_field<U>(reinterpret_cast<void*>(encoded), 0) ^ mask;
    if (decoded != client_field<U>(reinterpret_cast<void*>(plain), 0)) {
        U stamp;
        do {
            stamp = static_cast<U>(timestamp());
            fault = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<U>(timestamp()) & 0x3fu) == 0) {
        const U key = client_field<U>(receiver, 8);
        const U stamp = static_cast<U>(timestamp());
        client_field<U>(reinterpret_cast<void*>(key), 0) = stamp;
    }
    const U key = client_field<U>(receiver, 8);
    const U input = home[0];
    plain = client_field<U>(receiver, 0);
    const U key_value = client_field<U>(reinterpret_cast<void*>(key), 0);
    const U input_value = client_field<U>(reinterpret_cast<void*>(input), 0);
    client_field<U>(reinterpret_cast<void*>(plain), 0) = key_value ^ input_value;
    plain = client_field<U>(receiver, 0);
    mask = live_mask;
    encoded = client_field<U>(receiver, 4);
    const U current = client_field<U>(reinterpret_cast<void*>(plain), 0);
    client_field<U>(reinterpret_cast<void*>(encoded), 0) = current ^ mask;
    if ((static_cast<U>(timestamp()) & 0x3ffu) == 0) {
        const auto ready = ready_byte;
        const U old = client_field<U>(receiver, 8);
        if (!ready) {
            initialize_protected_pool_004f6a80(pool, nullptr, storage, 0x1800, 5);
            ready_byte = 1;
            refill_key(receiver, nullptr, mask_word, 4);
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6900(pool);
        free_protected_cell_004f69a0(pool, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 8) = replacement;
    }
    if ((static_cast<U>(timestamp()) & 0x1ffu) == 0) {
        const auto ready = ready_byte;
        const U old = client_field<U>(receiver, 0);
        if (!ready) {
            initialize_protected_pool_004f6a80(pool, nullptr, storage, 0x1800, 5);
            ready_byte = 1;
            refill_key(receiver, nullptr, mask_word, 4);
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6900(pool);
        free_protected_cell_004f69a0(pool, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 0) = replacement;
    }
    if ((static_cast<U>(timestamp()) & 0x7ffu) == 0) {
        const auto ready = ready_byte;
        const U old = client_field<U>(receiver, 4);
        if (!ready) {
            initialize_protected_pool_004f6a80(pool, nullptr, storage, 0x1800, 5);
            ready_byte = 1;
            live_mask = static_cast<U>(timestamp());
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6900(pool);
        free_protected_cell_004f69a0(pool, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 4) = replacement;
    }
    leave_lock(lock);
    return *reinterpret_cast<const volatile float*>(input);
#endif
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
#endif
