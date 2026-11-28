#pragma once
#include "track_path_file.h"
#include "track_startup.h"
#include "track_coordinates.h"

namespace nr2003::core {
std::int32_t __cdecl file_change_directory_005cfd14(const char*);
char* __cdecl file_home_directory_005cfd1a();
extern const std::uint8_t track_child_update_speed_bias_006efe48[];
extern const std::uint8_t controller_step_constant_006f21d4[];
extern std::uint8_t track_notify_rows_00749378[];
extern std::uint8_t track_pending_slots_00b8f20c[];
extern std::uint8_t model_prepare_scalar_00b8f258[];
extern std::uint8_t track_pending_short_rows_00b8f3f0[];
extern std::uint8_t track_pending_long_rows_00b8f930[];
extern std::uint8_t track_reference_00b8fa5c[];
extern std::uint8_t track_frame_row_00b8faa0[];
extern std::uint8_t server_step_selected_00b8fac5[];
extern std::uint8_t track_pending_first_00b8faf4[];
extern std::uint8_t track_pending_second_00b8faf8[];
extern std::uint8_t track_pair_default_00bd7954[];
}

namespace nr::physics {
extern const std::uint8_t track_path_divisor_006f40b0[];
extern std::uint8_t track_path_options_0071e7f4[];
extern std::uint8_t track_path_names_007493f0[];
extern std::uint8_t track_path_smooth_time_00749424[];
extern std::uint8_t track_path_selected_00749428[];
extern std::uint8_t track_path_directory_0074948c[];
extern std::uint8_t track_path_extension_00749494[];
extern std::uint8_t track_path_none_0074953c[];
extern std::uint8_t track_path_status_format_00749544[];
extern std::uint8_t track_path_status_00b8f268[];
extern std::uint8_t track_path_track_name_00b8f370[];
extern std::uint8_t track_path_density_00b8f814[];
extern std::uint8_t track_path_status_rows_00b8f830[];
extern std::uint8_t track_path_selected_status_00b8f8d0[];
extern std::uint8_t track_path_loaded_00b8fa7c[];
extern std::uint8_t track_path_field_00b8fa94[];
extern std::uint8_t track_path_field_00b8fa98[];
extern std::uint8_t track_path_field_00b8fa9c[];
extern std::uint8_t track_path_field_00b8faa4[];
extern std::uint8_t track_path_field_00b8faa8[];
extern std::uint8_t track_path_field_00b8faac[];
extern std::uint8_t track_path_field_00b8fab0[];
extern std::uint8_t track_path_field_00b8fab4[];
extern std::uint8_t track_path_field_00b8fab8[];
extern std::uint8_t track_path_field_00b8fabc[];
extern std::uint8_t track_path_field_00b8fac0[];
extern std::uint8_t track_path_field_00b8fac4[];
extern std::uint8_t track_path_field_00b8fac8[];
extern std::uint8_t track_path_field_00b8fad0[];
extern std::uint8_t track_path_field_00b8fad1[];
extern std::uint8_t track_path_field_00b8fad2[];
extern std::uint8_t track_path_field_00b8fad4[];
extern std::uint8_t track_path_field_00b8fad8[];
extern std::uint8_t track_path_field_00b8fadc[];
extern std::uint8_t track_path_field_00b8fae0[];
extern std::uint8_t track_path_field_00b8fae4[];
extern std::uint8_t track_path_field_00b8fae8[];
extern std::uint8_t track_path_field_00b8faec[];
extern std::uint8_t track_path_field_00b8faf0[];
extern std::uint8_t track_path_field_00bd7878[];
extern std::uint8_t track_path_field_00bd78a0[];
extern std::uint8_t track_path_field_00bd78bc[];
extern std::uint8_t track_path_field_00bd7988[];

struct TrackPathSpline { void __thiscall release_00526b70(); };
void __cdecl reset_track_path_status_0050d1d0();
void __cdecl initialize_track_path_scratch_0050d200();
void __cdecl release_track_path_scratch_0050d370();
void __cdecl format_track_path_status_0050ddb0();
}

namespace nr2003::server {
extern const std::uint8_t track_path_divisor_006f30b0[];
extern const std::uint8_t track_child_update_speed_bias_006eee48[];
extern std::uint8_t track_path_names_00748458[];
extern std::uint8_t track_path_directory_007484f4[];
extern std::uint8_t track_path_extension_007484fc[];
void __cdecl initialize_track_path_scratch_0050cd10();
}
