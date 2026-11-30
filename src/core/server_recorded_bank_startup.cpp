#include "game_main.h"
#include "game_server_track_initialize.h"
#include "recorded_model_activation.h"
#include "graphics/main_model_render_selection.h"
#include "network/context_protected_values.h"
#include "network/context_protocol.h"

namespace nr2003::server {

std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
struct ProtectedRecord {
  std::uint8_t *__thiscall construct_float_record_004f5e30();
  std::uint8_t *__thiscall construct_double_record_004f6070();
  void __thiscall initialize_float_pool_004f62e0();
};

void destroy_float_record_0054f390(std::uint8_t*);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

constexpr Word bank_count = 4;
constexpr Word bank_stride = 0xa39;
constexpr Word float_stride = 0x2c;
constexpr Word vector_count = 3;
constexpr auto* banks = server_zero_state_00760000 + (0x00bf2a90u - 0x00760000u);

#pragma pack(push, 1)
template<class T> struct PackedField { T value; };
#pragma pack(pop)

template<class T>
volatile T& field(void* object, Word offset = 0) {
    return reinterpret_cast<volatile PackedField<T>*>(static_cast<Byte*>(object) + offset)->value;
}

template<bool key_before_check_store>
void allocate_and_refill_float(Byte* record) {
    auto* const pool = protected_values::pool();
    field<Word*>(record, 8) = network::allocate_protected_cell_004f6900(pool);
    field<Word*>(record) = network::allocate_protected_cell_004f6900(pool);
    auto* const check = network::allocate_protected_cell_004f6900(pool);
    if constexpr (key_before_check_store) {
        auto* const key = field<Word*>(record, 8);
        field<Word*>(record, 4) = check;
        refill_key_004f63d0(record, nullptr, key, 4);
    } else {
        field<Word*>(record, 4) = check;
        refill_key_004f63d0(record, nullptr, field<Word*>(record, 8), 4);
    }
    const auto* const key = field<Word*>(record, 8);
    auto* encoded = field<Word*>(record);
    field<Word>(encoded) = *static_cast<const volatile Word*>(key);
    encoded = field<Word*>(record);
    auto* const checked = field<Word*>(record, 4);
    network::xor_bytes_00425e80(record, nullptr, checked, encoded, protected_values::mask(), 4);
    // Server 005F5380 and Main 005F5870 differ only in the Win32 IAT address.
    network::initialize_protected_lock_005f5870(record + 0xc, 0x20u);
}

template<bool key_before_check_store>
void construct_refilled_float(Byte* record) {
    auto& ready = field<Byte>(protected_values::ready());
    if (ready == 0) {
        network::initialize_protected_pool_004f6a80(
            protected_values::pool(), nullptr, protected_values::storage(), 0x1800, 5);
        ready = 1;
        refill_key_004f63d0(record, nullptr, protected_values::mask(), 4);
    }
    allocate_and_refill_float<key_before_check_store>(record);
}

void destroy_pooled_float(Byte* record) {
    auto* const pool = protected_values::pool();
    // Server 004F64B0 uses the same pool algorithm as Main 004F69A0.
    network::free_protected_cell_004f69a0(pool, nullptr, field<Word*>(record, 8));
    network::free_protected_cell_004f69a0(pool, nullptr, field<Word*>(record));
    network::free_protected_cell_004f69a0(pool, nullptr, field<Word*>(record, 4));
    network::destroy_protected_lock_005f5880(record + 0xc);
}

// The fixed-count vectors preserve the 00401FC0/00401F80 traversal order.
void construct_float_vector(Byte* first) {
    for (Word index = 0; index != vector_count; ++index)
        reinterpret_cast<ProtectedRecord*>(first + index * float_stride)->construct_float_record_004f5e30();
}

void destroy_float_vector(Byte* first) {
    for (Word count = vector_count; count != 0; --count)
        destroy_float_record_0054f390(first + (count - 1) * float_stride);
}
} // namespace

// Server 0054B8F0..0054BAEE. Each record has three refilled float fields.
void __cdecl construct_recorded_banks_0054b8f0() {
    for (Word index = 0; index != bank_count; ++index) {
        auto* const record = banks + index * bank_stride;
        // 0054B9ED and 0054BA56 read the key before publishing the check cell.
        construct_refilled_float<false>(record + 0x74);
        construct_refilled_float<true>(record + 0xa0);
        auto* const third = record + 0xdc;
        reinterpret_cast<ProtectedRecord*>(third)->initialize_float_pool_004f62e0();
        allocate_and_refill_float<true>(third);
        reinterpret_cast<ProtectedRecord*>(record + 0x108)->construct_float_record_004f5e30();
        reinterpret_cast<ProtectedRecord*>(record + 0x134)->construct_float_record_004f5e30();
        construct_float_vector(record + 0x160);
        construct_float_vector(record + 0x1e4);
        reinterpret_cast<ProtectedRecord*>(record + 0x26c)->construct_float_record_004f5e30();
    }
}

// Server 0054BB00..0054BCC7. Only the two vectors use the inline-return destructor.
void __cdecl destroy_recorded_banks_0054bb00() {
    for (Word count = bank_count; count != 0; --count) {
        auto* const record = banks + (count - 1) * bank_stride;
        destroy_pooled_float(record + 0x26c);
        destroy_float_vector(record + 0x1e4);
        destroy_float_vector(record + 0x160);
        destroy_pooled_float(record + 0x134);
        destroy_pooled_float(record + 0x108);
        destroy_pooled_float(record + 0xdc);
        destroy_pooled_float(record + 0xa0);
        destroy_pooled_float(record + 0x74);
    }
}

std::int32_t __cdecl register_recorded_banks_exit_0054baf0() {
    return register_exit_006c4a50(destroy_recorded_banks_0054bb00);
}

// Server CRT slot 2421. The tail jump preserves the registration result.
std::int32_t __cdecl cpp_initializer_0054b8e0() {
    construct_recorded_banks_0054b8f0();
    return register_recorded_banks_exit_0054baf0();
}

// Server 005506D0..0055074F leaves the second argument unused.
void __cdecl configure_selected_recorded_banks_005506d0(void* object, const void*) {
    const Word model = field<Word>(object, 0x5b2);
    if (model != selected_model_index_0055a610()) return;

    for (Word slot = 0; slot != bank_count; ++slot) {
        auto* const geometry = field<TrackInitialGeometry*>(object, 0x58a);
        const Word bank = geometry->bank_0056e870(slot);
        configure_recorded_bank_0054bcd0(banks + slot * bank_stride, nullptr, slot, bank);
    }
}

} // namespace nr2003::server
