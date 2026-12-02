#pragma once
#include "main_model_render_update.h"

namespace nr2003::network {
// Native extended results occupy ST0.
void __cdecl model_frame_height_00551890(std::uint32_t);
void __cdecl model_frame_lateral_00551920(std::uint32_t);
void __cdecl model_frame_suspension_00560550(std::uint32_t);
std::uint8_t __cdecl model_frame_enabled_00551880();
void __cdecl update_model_render_steering_00565b70(void *);
// The native row frame takes only the ECX receiver.
struct ModelFrameCarRow {
  void __thiscall refresh_0054d610();
};

extern const std::uint32_t surface_weight_006f64b8[20];
extern const std::uint32_t surface_kind_006f6520[20];

// Genuine views. Enclosing native storage extents remain unresolved.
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
} // namespace nr2003::network

namespace nr2003::server {
void __cdecl select_model_render_frame_005514a0(void *);
std::uint32_t __cdecl selected_model_index_0055a610();
std::uint32_t __cdecl is_selected_model_0055a620(std::uint32_t index);
void *__cdecl model_render_record_00562a80(std::uint32_t index);
void *__cdecl active_model_transition_0055a120();
void *__cdecl replay_model_transition_00502f80();
std::uint32_t __cdecl recording_model_ready_00500310();
std::uint32_t __cdecl recording_model_active_00501f70();
std::uint32_t __cdecl model_draw_suppressed_00501f90();
std::uint32_t __cdecl model_camera_kind_0056b580(std::int32_t);
std::uint32_t __cdecl model_camera_kind_thunk_0056b5a0(std::int32_t);
// These cdecl entries return the native extended value in x87 ST0.
void __cdecl model_frame_height_005513a0(std::uint32_t);
void __cdecl model_frame_lateral_00551430(std::uint32_t);
void __cdecl model_frame_motion_00551460(std::uint32_t);

// Native initialized style inputs at 0074B9E0 (variant) and 0074B9E4 (style).
extern volatile std::uint32_t model_frame_styles_0074b9e0[2];

extern const std::uint32_t surface_weight_006f54b8[20];
extern const std::uint32_t surface_kind_006f5520[20];

// Server 0054D120 takes only the row receiver in ECX.
struct ModelFrameCarRow {
  void __thiscall refresh_0054d120();
};
} // namespace nr2003::server
