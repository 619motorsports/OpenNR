#pragma once
#include <array>
#include <cstdint>
#include "main_model_draw_banks.h"

namespace nr2003::menus {
void __cdecl snapshot_model_bank_group_004f03f0(void*, SoundBankResource**, std::int32_t);
void __cdecl restore_model_bank_group_004f0410(void*, SoundBankResource**, std::int32_t);
void __fastcall snapshot_model_bank_parent_004f0430(SoundBankParent*, void*, void*);
void __fastcall restore_model_bank_parent_004f0490(SoundBankParent*, void*, const void*);
void __fastcall set_model_voice_pitch_004f07e0(void*, void*, std::uint32_t);
void __fastcall set_model_voice_holder_pitch_004ed1d0(void**, void*, std::uint32_t);
void __fastcall set_model_voice_spatial_004f0920(void*, void*, const void*, const void*, std::uint32_t);
void __fastcall set_model_voice_blend_004f0aa0(void*, void*, std::uint32_t);
std::int32_t __cdecl collect_model_bank_keys_004ea9f0(void*, std::uint32_t, std::uint32_t*, std::int32_t);
std::int32_t __cdecl build_model_bank_resources_004eab20(void*, SoundBankResource**, std::int32_t);
}
namespace nr2003::graphics {
bool __cdecl query_model_sound_banks_00412050(std::uint32_t, void*, void*, std::int32_t, std::uint32_t);
void __cdecl load_model_sound_banks_004120f0(void*, void*);
void __cdecl release_model_sound_banks_00412020(void*, void*);
void __cdecl complete_model_voice_00564a80(void*);
std::uint32_t __cdecl model_draw_suppressed_00502480();
void* __cdecl model_draw_state_0051c2d0();
std::uint32_t __cdecl model_draw_feature_00548a00(std::uint32_t);
void* __cdecl model_listener_source_005568b0(std::uint32_t);
void* __cdecl model_sample_resource_00556e20(std::uint32_t);
std::uint32_t __cdecl model_voice_kind_005632c0(void*, std::int32_t);
std::uint32_t __cdecl model_camera_kind_0056ba70(std::int32_t);
std::uint32_t __cdecl model_camera_kind_thunk_0056ba90(std::int32_t);
std::int32_t __cdecl model_listener_mode_00557260();
void __cdecl record_model_draw_samples_005acd70(void*);
// Source integration entry; no native-body credit. Both pointers refer to the real caller's storage.
std::uint32_t __cdecl query_model_sound_banks_in_frame(volatile std::uint32_t*, volatile std::uint32_t*);

extern std::uint8_t model_bank_descriptors_007216d8[];
extern const char model_bank_directory_00721734[];
extern std::uint8_t model_bank_loading_enabled_007668d8[];
extern std::uint8_t model_draw_state_00bcf760[];
extern std::array<void*, 41> model_listener_sources_0074cd58;
extern std::array<std::uint32_t, 41> model_draw_kind_modes_0074ca88;
extern std::uint8_t model_draw_kind_spatial_0074cb2c[41];
extern float model_draw_listener_vector_0074cb58[3];
}

namespace nr2003::server {
bool __cdecl query_model_sound_banks_00412050(std::uint32_t, void*, void*, std::int32_t, std::uint32_t);
void __cdecl load_model_sound_banks_004120f0(void*, void*);
void __cdecl release_model_sound_banks_00412020(void*, void*);
std::uint32_t __cdecl query_model_sound_banks_in_frame(volatile std::uint32_t*, volatile std::uint32_t*);
std::int32_t __cdecl build_model_bank_resources_004ea630(void*, menus::SoundBankResource**, std::int32_t);
extern std::uint8_t* model_bank_descriptors_007206d8[16];
extern char model_bank_directory_00720734[6];
extern volatile std::uint8_t& model_bank_loading_enabled_00765948;

void* __cdecl model_draw_state_0051bde0();
std::uint32_t __cdecl model_draw_feature_00548510(std::uint32_t);
void __cdecl record_model_draw_samples_005ac880(void*);
void* __cdecl model_listener_source_005563c0(std::uint32_t);
extern std::array<void*, 41> model_listener_sources_0074bdc0;
extern std::array<std::uint32_t, 41> model_draw_kind_modes_0074baf0;
extern std::uint8_t model_draw_kind_spatial_0074bb94[41];
extern float model_draw_listener_vector_0074bbc0[3];
extern const float model_draw_pitch_scale_006f4e30;
extern const float model_draw_trigger_scale_006f4e34;
void* __cdecl model_sample_resource_00556930(std::uint32_t);
std::uint32_t __cdecl model_voice_kind_00562dd0(void*, std::int32_t);
void __cdecl snapshot_model_bank_group_004eff00(void*, menus::SoundBankResource**, std::int32_t);
void __cdecl restore_model_bank_group_004eff20(void*, menus::SoundBankResource**, std::int32_t);
void __fastcall snapshot_model_bank_parent_004eff40(menus::SoundBankParent*, void*, void*);
void __fastcall restore_model_bank_parent_004effa0(menus::SoundBankParent*, void*, const void*);
void __fastcall set_model_voice_spatial_004f0430(void*, void*, const void*, const void*, std::uint32_t);
void __cdecl complete_model_voice_00564590(void*);
}
