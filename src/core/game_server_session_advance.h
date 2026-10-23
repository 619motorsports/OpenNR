#pragma once
#include "game_server_session_engine.h"
#include "game_server_session_step.h"

namespace nr2003::core {
void __fastcall update_session_direction_005a4690(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t);
void __fastcall update_session_level_005a4b10(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t);
// Native floating results stay in ST0 without a C++ return adapter.
void __cdecl session_engine_response_005a3ba0(std::uint32_t,std::uint32_t,std::uint32_t);
void __cdecl session_engine_polynomial_005a3be0(std::uint32_t);
// These native views have no proven complete storage owner.
extern const std::uint8_t session_advance_time_scale_006ee698[];
extern const std::uint8_t session_advance_time_stride_006ee578[];
extern const std::uint8_t session_advance_sine_scale_006ee718[];
extern const std::uint8_t session_advance_cosine_scale_006ee720[];
extern const std::uint8_t session_advance_phase_scale_006f6f90[];
extern const std::uint8_t session_advance_phase_frequency_006f53c0[];
extern const std::uint8_t session_engine_polynomial_006f6f50[];
extern const std::uint8_t session_engine_response_scale_006f6f78[];
extern const std::uint8_t session_engine_response_drag_006f6f74[];
extern const std::uint8_t session_engine_response_bias_006ee350[];
extern const std::uint8_t session_engine_response_input_006f6f7c[];
extern const std::uint8_t session_engine_level_bias_006f6f84[];
}
