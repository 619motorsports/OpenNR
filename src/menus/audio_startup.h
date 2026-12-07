#pragma once
#include "../platform/msvc_alias.h"

#include "audio_root.h"

namespace nr2003::menus {

#pragma pack(push, 1)
struct AudioChannelList { void* next; void* previous; std::uint32_t count; void* pool; };
struct AudioChannelRecord {
    std::int32_t requested_voices;
    std::int32_t target_voices;
    std::int32_t buffer_bytes;
    std::int32_t sample_channels;
    AudioChannelList active;
    AudioChannelList pending;
    std::uint32_t field_30;
    std::uint8_t flag;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(AudioChannelList) == 16), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelRecord, active) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelRecord, pending) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelRecord, field_30) == 0x30), "");
NR_ASSERT_LAYOUT_32((offsetof(AudioChannelRecord, flag) == 0x34), "");
NR_ASSERT_LAYOUT_32((sizeof(AudioChannelRecord) == 53), "");
extern AudioChannelRecord audio_channels_00a68880[256];
extern std::int32_t audio_option_device_0072d82c;
extern std::int32_t audio_option_mode_0072d830;
extern std::int32_t audio_option_volume_0072d834;
extern std::int32_t audio_option_channel_volume_0072d83c;
extern std::int32_t audio_option_channel_volume_0072d840;
extern std::int32_t audio_option_channel_volume_0072d844;
extern std::int32_t audio_option_channel_volume_0072d848;
extern std::int32_t audio_option_channel_volume_0072d84c;
extern std::int32_t audio_option_channel_volume_0072d850;
extern std::int32_t audio_option_channel_volume_0072d854;
extern std::int32_t audio_option_channel_volume_0072d858;
extern std::int32_t audio_option_voices_0072d87c;
extern std::int32_t audio_option_selection_0072d880;
extern std::int32_t audio_option_flags_0072d884;
extern std::uint8_t radio_in_car_chat_0072d888;
extern float audio_relative_volumes_0072d88c[7];
extern const std::uint32_t audio_extra_voice_scale_006f4a2c;
extern std::int32_t audio_voice_capacity_00a6c254;
extern std::int32_t audio_buffer_override_00a6c258;
extern std::int32_t audio_channel_handle_00c01504;
extern std::int32_t audio_channel_handle_00c01508;
extern std::int32_t audio_special_channel_0074842c;
extern std::int32_t audio_channel_mode_00748434;
extern std::int32_t audio_selection_007325a4;
extern std::uint8_t audio_flag_0089e458;
extern std::uint8_t audio_flag_008a1a44;

void __cdecl apply_audio_options_00443fc0();
std::int32_t __cdecl audio_option_device_00443d40();
std::int32_t __cdecl audio_option_mode_00443d80();
std::int32_t __cdecl audio_option_volume_00443dc0();
std::int32_t __cdecl audio_option_channel_volume_00443e10(std::int32_t);
std::int32_t __cdecl audio_option_voices_00443e70();
std::int32_t __cdecl audio_option_selection_00443ed0();
std::int32_t __cdecl audio_option_flags_00443f30();
std::int32_t __cdecl map_audio_device_00443f90(std::int32_t);
std::int32_t __cdecl apply_audio_device_00557210(std::int32_t);
std::int32_t __cdecl apply_audio_mode_00557270(std::int32_t);
std::int32_t __cdecl configure_audio_channels_005572c0(std::int32_t);
void __cdecl apply_audio_volume_00557340(float);
void __cdecl apply_audio_flag_004531f0(std::uint32_t);
void __cdecl apply_audio_flag_00453200(std::uint32_t);
std::int32_t __cdecl set_audio_selection_00453210(std::int32_t);
std::int32_t __cdecl set_audio_requested_mode_004ef760(std::int32_t);
std::int32_t __cdecl set_audio_channel_mode_004efd10(std::int32_t);
std::int32_t __cdecl reset_audio_channel_capacity_004efc60(std::int32_t);
std::int32_t __cdecl register_audio_channel_004ef940(std::int32_t, std::uint8_t, std::int32_t, std::int32_t);
std::int32_t __cdecl register_audio_special_channel_004ef9e0(std::int32_t, std::uint8_t, std::int32_t, std::int32_t);
void __cdecl set_audio_volume_bridge_006c4aa0(float);
void __cdecl set_audio_flag_004548d0(std::uint32_t);
void __cdecl set_audio_flag_004548e0(std::uint32_t);
void __cdecl set_audio_volume_004f37c0(float);

}
