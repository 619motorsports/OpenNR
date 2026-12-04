#include "game_server_configuration.h"
#include "game_main.h"

namespace nr2003::core {
// Main 00544BC0..00544BD6, 23 bytes.
std::uint32_t __cdecl next_server_sequence_00544bc0() {
    auto& previous=*reinterpret_cast<volatile std::uint32_t*>(game_server_counter_00bef370);
    for (;;) {
        const auto value=static_cast<std::uint32_t>(rdtsc_005cfcfc());
        if (value && value!=previous) {previous=value;return value;}
    }
}

// Main 0056E100..0056E12C, 45 bytes. Reads stop at the first active mode.
std::uint32_t __cdecl server_mode_active_0056e100() {
    if (*reinterpret_cast<volatile std::uint8_t*>(server_mode_blocked_00c5f419)) return 0;
    return *reinterpret_cast<volatile std::uint8_t*>(server_mode_local_00c5f418)
        || *reinterpret_cast<volatile std::uint8_t*>(server_mode_second_00c5d37e)
        || *reinterpret_cast<volatile std::uint8_t*>(server_mode_first_00c5f425);
}

// Main 0056E130..0056E14A, 27 bytes.
std::uint32_t __cdecl server_configuration_limits_enabled_0056e130() {
    return server_mode_active_0056e100()!=0
        && *reinterpret_cast<volatile std::uint8_t*>(server_limits_enabled_00c5f41a)!=0;
}

// Main 0056E190..0056E1A0, 17 bytes.
std::int32_t __cdecl server_duration_limit_0056e190() {
    auto& limit=*reinterpret_cast<volatile std::int32_t*>(server_duration_limit_0074ee90);
    const auto value=limit;
    if (value>=0) return value;
    limit=0;return 0;
}

// Main 0056E1B0..0056E1C0, 17 bytes.
std::int32_t __cdecl server_slot_limit_0056e1b0() {
    auto& limit=*reinterpret_cast<volatile std::int32_t*>(server_slot_limit_0074ee94);
    const auto value=limit;
    if (value>=0) return value;
    limit=0;return 0;
}

// Main 00595670..00595691, 34 bytes.
std::uint32_t __cdecl configuration_track_kind_00595670(void* name) {
    const auto index=configuration_track_index_005954d0(name);
    if (index==UINT32_MAX) return 0;
    return *reinterpret_cast<volatile std::uint32_t*>(
        reinterpret_cast<std::uintptr_t>(configuration_track_rows_00d8c450)+index*0x120u+0x104u);
}
}
