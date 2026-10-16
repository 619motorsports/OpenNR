#pragma once
#include "game_server_track_response.h"
#include "game_server_track_notify_gates.h"
#include "game_server_model_updates.h"
#include "task_clock_math.h"
#include "../network/context_protocol.h"
#include "../menus/audio_buffer_layout.h"

namespace nr2003::core {

// ABI-only receivers. These tags define no host object or storage extent.
struct TrackFrameModel {
    void __thiscall update_passive_0052d030();
    void __thiscall rewind_segment_0052d340();
    void __thiscall advance_segment_0052d470();
    void __thiscall activate_bank_0052e0a0(std::uint32_t);
    void __thiscall detach_bank_0052e0d0();
    void __thiscall read_rules_00401ab0();
};
struct TrackFrameController {
    void __thiscall configure_0051a830(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
    void __thiscall query_0051a870(void*, std::uint32_t, std::uint32_t);
    void __thiscall step_0051aac0(std::uint32_t);
};
struct TrackFrameDamage {
    std::uint8_t __thiscall accumulate_0054b4f0(std::uint32_t);
    void __thiscall copy_accumulator_0054b550(void*);
    void __thiscall total_0054ba90();
};
void __cdecl initialize_track_frame_0052c120();
void __cdecl track_frame_spacing_0051eff0(void*, void*);
void __cdecl finish_track_frame_0051f9b0();
extern std::uint8_t track_frame_count_00bdaa24[];
extern std::uint8_t track_frame_row_00b8faa0[];
extern std::uint8_t track_frame_origin_00e0b840[];
extern std::uint8_t track_frame_environment_00e0bb40[];
extern std::uint8_t track_frame_environment_00e0bb5c[];
extern std::uint8_t track_frame_radius_0074b0c8[];
extern std::uint8_t track_frame_margin_0074b140[];
extern std::uint8_t track_frame_rate_0074b650[];
extern std::uint8_t track_frame_gain_0074b668[];
extern std::uint8_t track_frame_gain_0074b680[];
extern std::uint8_t track_frame_gain_0074b698[];
extern std::uint8_t track_frame_gain_0074b6b0[];
extern std::uint8_t track_frame_gain_0074b6c8[];
extern std::uint8_t track_frame_gain_0074b6e0[];
extern std::uint8_t track_frame_gain_0074b6f8[];
extern std::uint8_t track_frame_gain_0074b710[];
extern std::uint8_t track_frame_gain_0074b728[];
extern std::uint8_t track_frame_gain_0074b740[];
extern std::uint8_t track_frame_gain_0074b758[];
extern std::uint8_t track_frame_gain_0074b770[];
extern std::uint8_t track_frame_gain_0074b788[];
extern const std::uint8_t track_frame_height_bias_006f5134[];
extern const std::uint8_t track_frame_speed_scale_006f51d4[];
extern const std::uint8_t track_frame_angle_scale_006f51d8[];
extern const std::uint8_t track_frame_damage_limit_006f5878[];
extern const std::uint8_t track_frame_damage_scale_006f587c[];
extern const std::uint8_t track_child_update_speed_bias_006efe48[];
extern const std::uint8_t track_finish_limit_006ef678[];
}
