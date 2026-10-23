#pragma once
#include "main_model_render_update.h"

namespace nr2003::network {
// Native extended results occupy ST0.
void __cdecl model_frame_height_00551890(std::uint32_t);
void __cdecl model_frame_lateral_00551920(std::uint32_t);
void __cdecl model_frame_suspension_00560550(std::uint32_t);
std::uint8_t __cdecl model_frame_enabled_00551880();
void __cdecl update_model_render_steering_00565b70(void*);
// The native row frame takes only the ECX receiver.
struct ModelFrameCarRow { void __thiscall refresh_0054d610(); };
// Genuine views. Enclosing native storage extents remain unresolved.
extern std::uint8_t model_frame_view_006f64b8[];
extern std::uint8_t model_frame_view_0074c978[];
extern std::uint8_t model_frame_view_007636e4[];
extern std::uint8_t model_render_configuration_bank_008726f8[];
extern std::uint8_t model_frame_view_00bf3a00[];
extern std::uint8_t model_frame_view_00bf3d00[];
extern std::uint8_t model_frame_view_00bf6384[];
extern std::uint8_t model_frame_view_00bf6398[];
extern std::uint8_t model_frame_view_00bf6d74[];
extern std::uint8_t model_frame_view_00bf6d7c[];
extern std::uint8_t model_frame_view_00bf6d84[];
extern std::uint8_t model_frame_view_00bf6d8c[];
extern std::uint8_t model_frame_view_00bf6d94[];
extern std::uint8_t model_frame_view_00bf6d9c[];
extern std::uint8_t model_frame_view_00bf6da4[];
extern std::uint8_t model_frame_view_00bf6dac[];
extern std::uint8_t model_frame_view_00bf6db4[];
extern std::uint8_t model_frame_view_00bf6dbc[];
extern std::uint8_t model_frame_view_00bf6ddc[];
extern std::uint8_t model_frame_view_00bf6de4[];
extern std::uint8_t model_frame_view_00bf6dec[];
extern std::uint8_t model_frame_view_00bf6df4[];
extern std::uint8_t model_frame_view_00bf6e0c[];
extern std::uint8_t model_frame_view_00bf6e10[];
extern std::uint8_t model_frame_view_00bf6e60[];
extern std::uint8_t model_frame_view_00bf6e64[];
extern std::uint8_t model_frame_view_00bf6e98[];
extern std::uint8_t model_frame_view_00bf6ea8[];
extern std::uint8_t model_frame_view_00c08254[];
extern std::uint8_t model_frame_view_00c08310[];
extern std::uint8_t model_frame_view_00c0839c[];
extern std::uint8_t model_frame_view_00c084b4[];
extern std::uint8_t model_frame_view_00c084b8[];
extern std::uint8_t model_frame_view_00c084c0[];
extern std::uint8_t model_frame_view_00c0869c[];
}
