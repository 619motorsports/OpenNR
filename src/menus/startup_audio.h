#pragma once

#include "../core/game_main.h"
#include "../graphics/startup_window.h"

namespace nr2003::menus {

extern std::int32_t sound_flags_00c01290[40];
void __cdecl initialize_sound_flags_00557400();
std::uint8_t __cdecl begin_audio_device_004ee810(std::int32_t);
void __cdecl end_audio_device_004ee920();
std::int32_t __cdecl load_sound_banks_00556a50();
void __cdecl release_sound_banks_00556bb0();
void __cdecl begin_sound_dispatch_00453070();
void __cdecl end_sound_dispatch_00453090();
extern std::uint8_t sound_banks_00bf9810[5][0x1880];
extern std::uint8_t engine_sound_bank_00bf7268[0x1880];
extern void* sound_bank_resources_00c0150c[5];
extern const char sound_directory_0074da60[6];
extern const char engine_sound_filename_0074da68[11];
extern const char tire_asphalt_filename_0074d094[17];
extern const char tire_grass_filename_0074d0a8[15];
extern const char tire_gravel_filename_0074d0b8[16];
extern const char tire_rumble_filename_0074d0c8[16];
extern const char* const tire_bank_filenames_0074d0dc[4];
extern const void* const sound_sample_table_006ec874[];
void __cdecl initialize_sound_banks_005568f0();
void __cdecl initialize_engine_sound_bank_00556990();
void* __fastcall initialize_sound_sample_005578d0(void*, void*);
void __stdcall construct_sound_sample_array_00401fc0(void*, std::uint32_t, std::uint32_t, void*);
std::int32_t __cdecl load_sound_resource_00593ad0(std::int32_t);
void __cdecl release_sound_resource_00593cc0(std::int32_t);
void __fastcall read_sound_bank_004ea2d0(void*, void*, ::PapyFile*);
std::int32_t __fastcall load_sound_sample_004ea050(void*, void*);
void __fastcall release_sound_sample_004ea030(void*, void*);
void* __cdecl create_sound_bank_resource_004ea990(void*, std::int32_t, std::uint32_t);
void __fastcall read_sound_sample_004ea090(void*, void*, ::PapyFile*, std::uint32_t);
void __fastcall read_sound_buffer_pair_004e9f30(void*, void*, ::PapyFile*, std::uint32_t);
void __fastcall read_sound_buffer_004e9e80(void*, void*, ::PapyFile*, std::uint32_t);
void __fastcall select_sound_decoder_004e9d10(void*, void*, std::uint32_t);
void* __cdecl create_sound_sample_resource_004ed320(const char*, float, std::int32_t);
extern const void* const sound_decoder_base_table_006f38dc[];
extern const void* const sound_decoder_type_0_table_006f3864[];
extern const void* const sound_decoder_type_1_table_006f3884[];
extern const void* const sound_decoder_type_2_table_006f38b0[];
extern const void* const sound_decoder_type_4_table_006f3838[];
void check_sound_array_constructor();

}
