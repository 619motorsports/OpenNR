#pragma once
#include <cstdint>

namespace nr2003::network {
void __cdecl update_recorded_model_render_005637e0(void*, std::uint32_t);
void __cdecl update_model_render_blend_00565770(void*);
void __cdecl copy_model_render_frame_005657e0(void*);
std::uint32_t __cdecl model_render_style_00565830(std::uint32_t);
void __cdecl model_render_style_pair_00565840(void*, void*, std::uint32_t, std::uint32_t);
void* __fastcall model_render_offset_00562f50(void*);
void __cdecl update_model_render_offsets_00565c30(void*);

// Native providers and views. Their storage extents remain unresolved.
void* __cdecl model_render_configuration_004284f0(void*);
void __cdecl transform_model_render_frame_00564be0(void*, void*);
void __cdecl prepare_model_render_frame_00564df0(void*, std::uint32_t);
void __cdecl draw_model_render_frame_00563bd0(void*, std::uint32_t);
void __cdecl adjust_model_render_frame_00564b80(void*, std::uint32_t);
void __cdecl select_model_render_frame_00551990(void*);
void __cdecl model_render_binary_math_006c522a();
extern const std::uint8_t model_render_constant_006ecff8[];
extern const std::uint8_t model_render_constant_006f51f4[];
extern const std::uint8_t model_render_constant_006f5e2c[];
extern const std::uint8_t model_render_constant_006f5e28[];
extern const std::uint8_t model_render_constant_006f5950[];
extern const std::uint8_t model_render_constant_006f5dc4[];
extern const std::uint8_t model_render_constant_006ee398[];
extern const std::uint8_t model_render_table_006f5d30[];
extern const std::uint8_t model_render_table_006f5d50[];
extern const std::uint8_t model_render_table_006f5d70[];
extern const std::uint8_t model_render_table_006f5d84[];
extern std::uint8_t model_render_packet_00c7e75c[];
extern std::uint8_t sound_wind_enabled_00c53458[];
}

namespace nr2003::server {
void* __cdecl model_render_configuration_004284f0(void*);
void* __fastcall model_render_offset_00562a60(void*);
void __cdecl transform_model_render_frame_005646f0(void*, void*);
void __cdecl update_model_render_blend_00565280(void*);
void __cdecl copy_model_render_frame_005652f0(void*);
std::uint32_t __cdecl model_render_style_00565340(std::uint32_t);
void __cdecl model_render_style_pair_00565350(void*, void*, std::uint32_t, std::uint32_t);
}
