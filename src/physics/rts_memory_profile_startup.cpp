#include "rts_memory_profiles.h"

namespace nr::physics {
using namespace nr2003::core;

// RTS 10025320. The thirteen slots are read-only pointers.
static_assert(sizeof(RtsUnsignedProfileTable) == 13 * sizeof(void*));
extern "C" const RtsUnsignedProfileTable rts_unsigned_profile_table_10025320{
    &rts_unsigned_delete_1000cd40,
    &SeriesProfileValue::initialize_rts_100127b0,
    &SeriesProfileValue::uninitialize_rts_10012800,
    &rts_unsigned_set_1000cc10,
    &rts_unsigned_restore_1000cc50,
    &rts_unsigned_equals_default_1000cc60,
    &rts_unsigned_value_string_1000cc80,
    &rts_unsigned_default_string_1000ccb0,
    &rts_unsigned_parsed_string_1000cce0,
    &SeriesProfileValue::set_found_in_file_rts_10002ea0,
    &SeriesProfileValue::set_found_on_command_line_rts_10002eb0,
    &rts_unsigned_initialize_1000cbc0,
    &rts_unsigned_reset_default_1000cc00,
};

// RTS 1000AF70: 10 bytes.
void __cdecl rts_initializer_1000af70() {
    rts_construct_pool_size_profile_1000af80();
    rts_register_pool_size_exit_1000afd0();
}

// RTS 1000AF80: 67 bytes.
void __cdecl rts_construct_pool_size_profile_1000af80() {
    rts_ProfileValue_construct(&rts_pool_size_profile_1003efe0.value, nullptr, 0,
        rts_pool_size_section_1002b4c8, rts_pool_size_key_1002b4bc,
        rts_pool_size_description_1002b4a8, 2, 2);
    const auto value = *static_cast<const volatile std::uint32_t*>(&rts_custom_region_bytes_1002b49c);
    auto* profile = static_cast<volatile RtsUnsignedProfile*>(&rts_pool_size_profile_1003efe0);
    profile->destination = &rts_custom_region_bytes_1002b49c;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
}

// RTS 1000AFD0: 12 bytes.
void __cdecl rts_register_pool_size_exit_1000afd0() {
    rts_register_exit_100167b9(rts_pool_size_exit_1000afe0);
}

// RTS 1000AFE0: 10 bytes.
void __cdecl rts_pool_size_exit_1000afe0() {
    rts_pool_size_profile_1003efe0.value.destroy_rts_10012810();
}

// RTS 1000AFF0: 10 bytes.
void __cdecl rts_initializer_1000aff0() {
    rts_construct_empty_pools_profile_1000b000();
    rts_register_empty_pools_exit_1000b050();
}

// RTS 1000B000: 67 bytes.
void __cdecl rts_construct_empty_pools_profile_1000b000() {
    rts_ProfileValue_construct(&rts_empty_pools_profile_1003ef80.value, nullptr, 0,
        rts_empty_pools_section_1002b500, rts_empty_pools_key_1002b4f0,
        rts_empty_pools_description_1002b4d0, 2, 2);
    const auto value = *static_cast<const volatile std::uint32_t*>(&rts_custom_empty_region_limit_1002b4a0);
    auto* profile = static_cast<volatile RtsUnsignedProfile*>(&rts_empty_pools_profile_1003ef80);
    profile->destination = &rts_custom_empty_region_limit_1002b4a0;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
}

// RTS 1000B050: 12 bytes.
void __cdecl rts_register_empty_pools_exit_1000b050() {
    rts_register_exit_100167b9(rts_empty_pools_exit_1000b060);
}

// RTS 1000B060: 10 bytes.
void __cdecl rts_empty_pools_exit_1000b060() {
    rts_empty_pools_profile_1003ef80.value.destroy_rts_10012810();
}

// RTS 1000B070: 10 bytes.
void __cdecl rts_initializer_1000b070() {
    rts_construct_block_size_profile_1000b080();
    rts_register_block_size_exit_1000b0d0();
}

// RTS 1000B080: 67 bytes.
void __cdecl rts_construct_block_size_profile_1000b080() {
    rts_ProfileValue_construct(&rts_block_size_profile_1003efb0.value, nullptr, 0,
        rts_block_size_section_1002b544, rts_block_size_key_1002b534,
        rts_block_size_description_1002b508, 2, 2);
    const auto value = *static_cast<const volatile std::uint32_t*>(&rts_custom_large_threshold_1002b4a4);
    auto* profile = static_cast<volatile RtsUnsignedProfile*>(&rts_block_size_profile_1003efb0);
    profile->destination = &rts_custom_large_threshold_1002b4a4;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
}

// RTS 1000B0D0: 12 bytes.
void __cdecl rts_register_block_size_exit_1000b0d0() {
    rts_register_exit_100167b9(rts_block_size_exit_1000b0e0);
}

// RTS 1000B0E0: 10 bytes.
void __cdecl rts_block_size_exit_1000b0e0() {
    rts_block_size_profile_1003efb0.value.destroy_rts_10012810();
}

// RTS 1000B170: 10 bytes.
void __cdecl rts_initializer_1000b170() {
    rts_construct_reserved_memory_profile_1000b180();
    rts_register_reserved_memory_exit_1000b1d0();
}

// RTS 1000B180: 67 bytes.
void __cdecl rts_construct_reserved_memory_profile_1000b180() {
    rts_ProfileValue_construct(&rts_reserved_memory_profile_1003df00.value, nullptr, 0,
        rts_reserved_memory_section_1002b5cc, rts_reserved_memory_key_1002b5b8,
        rts_reserved_memory_description_1002b584, 2, 2);
    const auto value = *static_cast<const volatile std::uint32_t*>(&rts_custom_reserved_bytes_10045114);
    auto* profile = static_cast<volatile RtsUnsignedProfile*>(&rts_reserved_memory_profile_1003df00);
    profile->destination = &rts_custom_reserved_bytes_10045114;
    profile->default_value = value;
    profile->current_value = value;
    profile->value.table = rts_profile_table_address(rts_unsigned_profile_table_10025320);
}

// RTS 1000B1D0: 12 bytes.
void __cdecl rts_register_reserved_memory_exit_1000b1d0() {
    rts_register_exit_100167b9(rts_reserved_memory_exit_1000b1e0);
}

// RTS 1000B1E0: 10 bytes.
void __cdecl rts_reserved_memory_exit_1000b1e0() {
    rts_reserved_memory_profile_1003df00.value.destroy_rts_10012810();
}
}
