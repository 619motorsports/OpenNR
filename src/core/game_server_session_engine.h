#pragma once
#include "game_server_session_transition.h"

namespace nr2003::core {
void __cdecl session_normal_value_005a4670(std::uint32_t,std::uint32_t,std::uint32_t);
void* __fastcall session_xor_bytes_005a5820(void*,void*,void*,const void*,const void*,std::uint32_t);
struct SessionEngineInteger { std::uint32_t __thiscall store_005a5620(const std::uint32_t*); };
// These native data views have no proven complete storage owner.
extern std::uint8_t session_engine_track_value_00bdbcf8[];
extern const std::uint8_t session_engine_scale_006ee728[];
extern const std::uint8_t session_engine_scale_006ef808[];
extern const std::uint8_t session_engine_scale_006ef640[];
extern const std::uint8_t session_engine_probability_006f6f88[];
extern const std::uint8_t session_engine_values_006f6f64[];
}
