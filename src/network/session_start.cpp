#include "session_queues.h"
#include "core/game_main.h"
#include "core/x87_integer.h"

#pragma STDC FENV_ACCESS ON

namespace nr2003::network {
namespace {
using Word = std::uint32_t;
using nr2003::core::rdtsc_005cfcfc;

#ifdef _WIN32
template<class T> struct [[gnu::packed, gnu::may_alias]] PackedField { T value; };
#else
template<class T> struct [[gnu::may_alias]] PackedField { T value; };
#endif

template<class T>
__forceinline volatile T& field(std::uint8_t* bytes, unsigned offset) {
    return reinterpret_cast<volatile PackedField<T>*>(bytes + offset)->value;
}

__forceinline Word low_cycles() {
    return static_cast<Word>(rdtsc_005cfcfc());
}

__forceinline Word interval_ticks(const volatile float& seconds) {
    const auto rate = task_rate_005f7c50();
    return static_cast<Word>(core::binding_truncate_integer(static_cast<long double>(rate) * seconds));
}

__forceinline void prepare_protected_pool(std::uint8_t* record) {
    auto& ready = static_cast<volatile std::uint8_t&>(protected_pool_ready_00f7212a);
    if (ready) return;
    initialize_protected_pool_004f6a80(&protected_pool_00f6eafc, nullptr, protected_pool_storage_00f70918, 0x1800, 5);
    ready = 1;
    refill_key_004f68c0(record, nullptr, &protected_mask_00f72118, 4);
}

__forceinline void move_protected_cell(Word* volatile& cell, Word* old_cell) {
    const Word value = *static_cast<volatile Word*>(old_cell);
    auto* replacement = allocate_protected_cell_004f6900(&protected_pool_00f6eafc);
    free_protected_cell_004f69a0(&protected_pool_00f6eafc, nullptr, old_cell);
    cell = replacement;
    *static_cast<volatile Word*>(replacement) = value;
}
} // namespace

// Main 005C2A50..005C2CDD. Keep the three task-rate reads and four clock gates separate.
void __cdecl start_context_session_005c2a50(std::uint8_t* context, float first, float second, SocketObject* socket) {
    const auto index = static_cast<Word>(context_index_005c2e10(context));
    field<SocketObject*>(context, 9) = socket;
    field<Word>(context, 0x0d) = interval_ticks(first);
    field<Word>(context, 0x11) = interval_ticks(second);
    field<Word>(context, 0x15) = interval_ticks(first);
    field<std::uint8_t>(context, 0x21) = 0;
    field<std::uint8_t>(context, 0x24) = 0;
    field<std::uint8_t>(context, 0x25) = 0;
    field<Word>(context, 0x26) = 0;
    field<Word>(context, 0x56) = 1;
    field<std::uint8_t>(context, 0x23) = 0;

    auto* const record = context + 0x5a;
    auto& plain_cell = field<Word*>(record, 0);
    auto& encoded_cell = field<Word*>(record, 4);
    auto& key_cell = field<Word*>(record, 8);
    auto& mask = static_cast<volatile Word&>(protected_mask_00f72118);
    auto* const lock = record + 12;
    lock_protected_005f5890(lock);
    const auto* encoded = static_cast<volatile Word*>(encoded_cell);
    const Word old_mask = mask;
    auto* plain = static_cast<volatile Word*>(plain_cell);
    const Word decoded = *encoded ^ old_mask;
    if (decoded != *plain) {
        auto& fault = static_cast<volatile Word&>(protected_fault_00f7212c);
        Word stamp;
        do {
            stamp = low_cycles();
            fault = stamp;
        } while (stamp == 0);
    }
    if ((low_cycles() & 0x3f) == 0) {
        auto* key = static_cast<volatile Word*>(key_cell);
        *key = low_cycles();
    }
    auto* const key = key_cell;
    const Word value = *static_cast<volatile Word*>(key);
    auto* const target = static_cast<volatile Word*>(encoded_cell);
    *plain = value;
    *target = value ^ mask;
    if ((low_cycles() & 0x3ff) == 0) {
        prepare_protected_pool(record);
        move_protected_cell(key_cell, key);
    }
    if ((low_cycles() & 0x1ff) == 0) {
        auto* const old_cell = plain_cell;
        prepare_protected_pool(record);
        move_protected_cell(plain_cell, old_cell);
    }
    if ((low_cycles() & 0x7ff) == 0) {
        auto* const old_cell = encoded_cell;
        initialize_protected_storage_004f67d0(record);
        move_protected_cell(encoded_cell, old_cell);
    }
    unlock_protected_005f58a0(lock);

    field<Word>(context, 0x1289) = 0;
    ring_init_005cff00(context + 0xa2, 0x41, 0x10, context_send_storage_00f023c8[index]);
    ring_init_005cff00(context + 0x11f9, 0xc1, 0x10, context_receive_storage_00ee10b8[index]);
    initialize_context_transfers_005c40c0(context);
    set_context_state_005c3480(context, 1);
}

}

