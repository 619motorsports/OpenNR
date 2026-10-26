#include "context_protected_values.h"
#include "internet_client_fields.h"
#include "core/game_main.h"
#include <intrin.h>

namespace nr2003::network {
using nr2003::core::rdtsc_005cfcfc;

// Main 0051C3F0, 476 bytes. Keep the cached input pointer and live relocation home distinct.
#pragma runtime_checks("", off)
#pragma optimize("gt", on)
__declspec(noinline) double __fastcall store_protected_float_0051c3f0(void* receiver, void*, const float*) {
    using U = std::uint32_t;
    auto* home = static_cast<volatile U*>(_AddressOfReturnAddress()) + 1;
    const U self = reinterpret_cast<U>(receiver);
    auto* lock = reinterpret_cast<void*>(self + 12u);
    lock_protected_005f5890(lock);
    U encoded = client_field<U>(receiver, 4);
    U mask = *static_cast<const volatile U*>(&protected_mask_00f72118);
    U plain = client_field<U>(receiver, 0);
    volatile U decoded = client_field<U>(reinterpret_cast<void*>(encoded), 0) ^ mask;
    if (decoded != client_field<U>(reinterpret_cast<void*>(plain), 0)) {
        U stamp;
        do {
            stamp = static_cast<U>(rdtsc_005cfcfc());
            *static_cast<volatile U*>(&protected_fault_00f7212c) = stamp;
        } while (stamp == 0);
    }
    if ((static_cast<U>(rdtsc_005cfcfc()) & 0x3fu) == 0) {
        const U key = client_field<U>(receiver, 8);
        const U stamp = static_cast<U>(rdtsc_005cfcfc());
        client_field<U>(reinterpret_cast<void*>(key), 0) = stamp;
    }
    const U key = client_field<U>(receiver, 8);
    const U input = home[0];
    plain = client_field<U>(receiver, 0);
    const U key_value = client_field<U>(reinterpret_cast<void*>(key), 0);
    const U input_value = client_field<U>(reinterpret_cast<void*>(input), 0);
    client_field<U>(reinterpret_cast<void*>(plain), 0) = key_value ^ input_value;
    plain = client_field<U>(receiver, 0);
    mask = *static_cast<const volatile U*>(&protected_mask_00f72118);
    encoded = client_field<U>(receiver, 4);
    const U current = client_field<U>(reinterpret_cast<void*>(plain), 0);
    client_field<U>(reinterpret_cast<void*>(encoded), 0) = current ^ mask;
    if ((static_cast<U>(rdtsc_005cfcfc()) & 0x3ffu) == 0) {
        const auto ready = *static_cast<const volatile std::uint8_t*>(&protected_pool_ready_00f7212a);
        const U old = client_field<U>(receiver, 8);
        if (!ready) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            *static_cast<volatile std::uint8_t*>(&protected_pool_ready_00f7212a) = 1;
            refill_key_004f68c0(receiver, nullptr, &protected_mask_00f72118, 4);
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 8) = replacement;
    }
    if ((static_cast<U>(rdtsc_005cfcfc()) & 0x1ffu) == 0) {
        const auto ready = *static_cast<const volatile std::uint8_t*>(&protected_pool_ready_00f7212a);
        const U old = client_field<U>(receiver, 0);
        if (!ready) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            *static_cast<volatile std::uint8_t*>(&protected_pool_ready_00f7212a) = 1;
            refill_key_004f68c0(receiver, nullptr, &protected_mask_00f72118, 4);
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 0) = replacement;
    }
    if ((static_cast<U>(rdtsc_005cfcfc()) & 0x7ffu) == 0) {
        const auto ready = *static_cast<const volatile std::uint8_t*>(&protected_pool_ready_00f7212a);
        const U old = client_field<U>(receiver, 4);
        if (!ready) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            *static_cast<volatile std::uint8_t*>(&protected_pool_ready_00f7212a) = 1;
            const U stamp = static_cast<U>(rdtsc_005cfcfc());
            *static_cast<volatile U*>(&protected_mask_00f72118) = stamp;
        }
        home[0] = client_field<U>(reinterpret_cast<void*>(old), 0);
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, reinterpret_cast<U*>(old));
        const U saved = home[0];
        client_field<U>(replacement, 0) = saved;
        client_field<U*>(receiver, 4) = replacement;
    }
    unlock_protected_005f58a0(lock);
    return *reinterpret_cast<const volatile float*>(input);
}
#pragma optimize("", on)
#pragma runtime_checks("", restore)
}
