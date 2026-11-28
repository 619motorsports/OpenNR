#include "track_material_profile.h"

namespace nr::physics {

// Main 0050F800..0050F82A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_wear_profile_0050f800() {
    auto* record = static_cast<volatile std::uint8_t*>(track_wear_profile_00ba72b8);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050F860..0050F88A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_loss_profile_0050f860() {
    auto* record = static_cast<volatile std::uint8_t*>(track_loss_profile_00bcf6fc);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050F8C0..0050F8EA, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_exponent_profile_0050f8c0() {
    auto* record = static_cast<volatile std::uint8_t*>(track_exponent_profile_00bc0bc8);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050F920..0050F94A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_heat_profile_0050f920() {
    auto* record = static_cast<volatile std::uint8_t*>(track_heat_profile_00ba7288);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050F9F0..0050FA1A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_wear_override_profile_0050f9f0() {
    auto* record = static_cast<volatile std::uint8_t*>(track_wear_override_profile_00bb3f60);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050FA50..0050FA7A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_loss_override_profile_0050fa50() {
    auto* record = static_cast<volatile std::uint8_t*>(track_loss_override_profile_00ba7250);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050FAB0..0050FADA, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_exponent_override_profile_0050fab0() {
    auto* record = static_cast<volatile std::uint8_t*>(track_exponent_override_profile_00bcf6c0);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

// Main 0050FB10..0050FB3A, 43 bytes. Publish the table before the sparse field clears.
__declspec(noinline) void __cdecl initialize_track_heat_override_profile_0050fb10() {
    auto* record = static_cast<volatile std::uint8_t*>(track_heat_override_profile_00ba721c);
    *reinterpret_cast<void** volatile*>(record) = float_profile_table_006ed6e8;
    *reinterpret_cast<volatile std::uint32_t*>(record + 8) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 12) = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 16) = 0;
    record[28] = 0;
    record[29] = 0;
    *reinterpret_cast<volatile std::uint32_t*>(record + 30) = 0;
}

}
