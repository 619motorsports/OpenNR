#pragma once
#include "physics/track_model_resources.h"

namespace nr::physics {
extern std::uint8_t track_model_profile_text_00bd5828[];
extern std::uint8_t track_model_profiles_00bd2388[51 * 0xa6];
extern void* const track_model_profile_table_006efa4c[13];
extern char track_model_action_keys_00bd1cf8[];
extern const char* volatile track_model_profile_keys_0074bae0[3];
extern char track_model_action_format_0074bb24[];
extern char track_model_profile_file_0074bb30[];
extern volatile std::uint32_t track_model_left_suffix_0074bb3c;
extern volatile std::uint8_t track_model_left_suffix_0074bb40;
extern volatile std::uint32_t track_model_right_suffix_0074bb44;
extern volatile std::uint8_t track_model_right_suffix_0074bb48;
extern char track_model_scale_format_0074bb4c[];
extern char track_model_pair_format_0074bb50[];
void __cdecl clear_track_model_profile_text_00525bb0();
void __cdecl initialize_track_model_profiles_00525b50();
void __cdecl destroy_track_model_profiles_00525b90();
std::int32_t __cdecl register_track_model_profiles_00525b80();
std::int32_t __cdecl start_track_model_profiles_00525b40();
}
