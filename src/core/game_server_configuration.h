#pragma once
#include "game_server_receive.h"
#include "game_server_transfer_dispatch.h"
#include "game_server_track_providers.h"

namespace nr2003::core {
void __cdecl apply_server_configuration_004f9780(void*,std::uint32_t*);
std::uint32_t __cdecl validate_server_configuration_004f9ec0(void*,std::uint32_t*);
std::uint32_t __cdecl next_server_sequence_00544bc0();
std::uint32_t __cdecl server_mode_active_0056e100();
std::uint32_t __cdecl server_configuration_limits_enabled_0056e130();
std::int32_t __cdecl server_duration_limit_0056e190();
std::int32_t __cdecl server_slot_limit_0056e1b0();
std::uint32_t __cdecl configuration_track_kind_00595670(void*);

// These native views have no proven complete storage extent.
extern std::uint8_t server_mode_local_00c5f418[];
extern std::uint8_t server_limits_enabled_00c5f41a[];
extern std::uint8_t server_duration_limit_0074ee90[];
extern std::uint8_t server_slot_limit_0074ee94[];
extern const float configuration_duration_weights_006f3e64[];
}
