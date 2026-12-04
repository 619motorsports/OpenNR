#include "track_model_group_profile.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
namespace {
char names[][20] = {
    "jack_guy", "fuel_guy", "catchcan_guy", "f_wheel_changer_guy", "f_wheel_carrier_guy",
    "r_wheel_changer_guy", "r_wheel_carrier_guy", "helper1_guy", "helper2_guy", "official_guy", "war_wagon",
};
char actions[][13] = {"show_pole", "show_tire", "show_gas_can"};
}
const char* volatile track_model_group_names_0071e8d0[11] = {
    names[0], names[1], names[2], names[3], names[4], names[5], names[6], names[7], names[8], names[9], names[10],
};
const char* volatile track_model_action_names_0074ab20[3] = {actions[0], actions[1], actions[2]};
char track_model_directory_0074ab54[] = "objs";
char track_model_time_key_0074ab5c[] = "timeValue";
char track_model_paint_key_0074ab68[] = "paintjob";
char track_model_time_key_0074ab74[] = "timeValue";
char track_model_paint_key_0074ab80[] = "paintjob";
}
#else
namespace nr::physics {
char track_model_group_name_0071f824[] = "jack_guy";
char track_model_group_name_0071f830[] = "fuel_guy";
char track_model_group_name_0071f83c[] = "catchcan_guy";
char track_model_group_name_0071f84c[] = "f_wheel_changer_guy";
char track_model_group_name_0071f860[] = "f_wheel_carrier_guy";
char track_model_group_name_0071f874[] = "r_wheel_changer_guy";
char track_model_group_name_0071f888[] = "r_wheel_carrier_guy";
char track_model_group_name_0071f89c[] = "helper1_guy";
char track_model_group_name_0071f8a8[] = "helper2_guy";
char track_model_group_name_0071f8b4[] = "official_guy";
char track_model_group_name_0071f8c4[] = "war_wagon";
const char* volatile track_model_group_names_0071f8d0[11] = {
    track_model_group_name_0071f824, track_model_group_name_0071f830,
    track_model_group_name_0071f83c, track_model_group_name_0071f84c,
    track_model_group_name_0071f860, track_model_group_name_0071f874,
    track_model_group_name_0071f888, track_model_group_name_0071f89c,
    track_model_group_name_0071f8a8, track_model_group_name_0071f8b4,
    track_model_group_name_0071f8c4
};
char track_model_action_name_0074ba90[] = "show_pole";
char track_model_action_name_0074ba9c[] = "show_tire";
char track_model_action_name_0074baa8[] = "show_gas_can";
const char* volatile track_model_action_names_0074bab8[3] = {
    track_model_action_name_0074ba90, track_model_action_name_0074ba9c, track_model_action_name_0074baa8
};
char track_model_profile_key_0074bac4[] = "file_l";
char track_model_profile_key_0074bacc[] = "file_r";
char track_model_profile_key_0074bad4[] = "frame_size";
const char* volatile track_model_profile_keys_0074bae0[3] = {
    track_model_profile_key_0074bac4, track_model_profile_key_0074bacc, track_model_profile_key_0074bad4
};
char track_model_directory_0074baec[] = "objs";
char track_model_time_key_0074baf4[] = "timeValue";
char track_model_paint_key_0074bb00[] = "paintjob";
char track_model_time_key_0074bb0c[] = "timeValue";
char track_model_paint_key_0074bb18[] = "paintjob";
char track_model_action_format_0074bb24[] = "action_%d";
char track_model_profile_file_0074bb30[] = "pitcrew.ini";
volatile std::uint32_t track_model_left_suffix_0074bb3c = 0x6f64332e;
volatile std::uint8_t track_model_left_suffix_0074bb40 = 0;
volatile std::uint32_t track_model_right_suffix_0074bb44 = 0x6f64332e;
volatile std::uint8_t track_model_right_suffix_0074bb48 = 0;
char track_model_scale_format_0074bb4c[] = "%f";
char track_model_pair_format_0074bb50[] = "%d %d";
}
#endif
