#include "context_protected.h"
#include "context_protocol_internal.h"
#include "core/game_main.h"

namespace nr2003::network {

void __fastcall initialize_context_record_005c2610(std::uint8_t* context) {
    auto* protected_record = context + 0x5A;
    context[0] = 0;
    for (std::size_t offset = 1; offset <= 0x1D; offset += 4)
        context_store(context, offset, std::uint32_t{0});
    for (std::size_t offset = 0x21; offset <= 0x25; ++offset) context[offset] = 0;
    for (std::size_t offset = 0x26; offset <= 0x36; offset += 4)
        context_store(context, offset, std::uint32_t{0});
    for (std::size_t offset = 0x42; offset <= 0x56; offset += 4)
        context_store(context, offset, std::uint32_t{0});
    auto* lock = context + 0x66;
    lock_protected_005f5890(lock);
    auto* encoded = context_load<std::uint32_t*>(context, 0x5E);
    const auto mask = protected_mask_00f72118;
    auto* plain = context_load<std::uint32_t*>(context, 0x5A);
    const auto decoded = *encoded ^ mask;
    if (decoded != *plain) {
        std::uint32_t stamp;
        do {
            stamp = static_cast<std::uint32_t>(core::rdtsc_005cfcfc());
            protected_fault_00f7212c = stamp;
        } while (stamp == 0);
    }
    if ((core::rdtsc_005cfcfc() & 0x3FULL) == 0) {
        const auto bits = static_cast<std::uint32_t>(core::rdtsc_005cfcfc());
        *context_load<std::uint32_t*>(context, 0x62) = bits;
    }
    auto* raw = context_load<std::uint32_t*>(context, 0x62);
    const auto current_mask = protected_mask_00f72118;
    const auto value = *raw;
    *plain = value;
    *context_load<std::uint32_t*>(context, 0x5E) = value ^ current_mask;
    if ((core::rdtsc_005cfcfc() & 0x3FFULL) == 0) {
        if (protected_pool_ready_00f7212a == 0) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            protected_pool_ready_00f7212a = 1;
            refill_key_004f68c0(protected_record, nullptr, &protected_mask_00f72118, 4);
        }
        const auto saved = *raw;
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, raw);
        context_store(context, 0x62, replacement);
        *replacement = saved;
    }
    if ((core::rdtsc_005cfcfc() & 0x1FFULL) == 0) {
        plain = context_load<std::uint32_t*>(context, 0x5A);
        if (protected_pool_ready_00f7212a == 0) {
            initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr,
                protected_pool_storage_00f70918, 0x1800, 5);
            protected_pool_ready_00f7212a = 1;
            refill_key_004f68c0(protected_record, nullptr, &protected_mask_00f72118, 4);
        }
        const auto saved = *plain;
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, plain);
        context_store(context, 0x5A, replacement);
        *replacement = saved;
    }
    if ((core::rdtsc_005cfcfc() & 0x7FFULL) == 0) {
        encoded = context_load<std::uint32_t*>(context, 0x5E);
        initialize_protected_storage_004f67d0(protected_record);
        const auto saved = *encoded;
        auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
        free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, encoded);
        context_store(context, 0x5E, replacement);
        *replacement = saved;
    }
    unlock_protected_005f58a0(lock);
    for (std::size_t word = 0; word < 0x45A; ++word)
        context_store(context, 0xA2 + word * 4, std::uint32_t{0});
    context_store(context, 0x120A, std::uint16_t{0});
    context[0x120C] = 0;
    for (std::size_t word = 0; word < 0x1F; ++word)
        context_store(context, 0x120D + word * 4, std::uint32_t{0});
    context_store(context, 0x1289, std::uint32_t{0});
}

}
