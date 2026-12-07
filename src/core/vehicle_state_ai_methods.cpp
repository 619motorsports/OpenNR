#include "../platform/ptr32.h"
// Recovered AI vehicle state methods (states 32..71) and method tables:
// Main:   NR2003.exe 0x006E9900..0x006EA3F8 (40 x 18-slot tables), methods 0x004038D0..0x00409290, 0x0051CE70..0x0051D550
// Server: server.exe 0x006E8900..0x006E93F8 (40 x 18-slot tables), methods 0x004038D0..0x00409290, 0x0051C980..0x0051D060

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include "../physics/ai_blowover_aero.h"
#include "../physics/coefficient_table.h"
#include "../physics/damage_update.h"
#if !defined(NR2003_SERVER_FOREGROUND)
#include "../physics/pit_lane_query.h"
#endif

namespace nr2003::core {
extern std::uint8_t track_initial_first_0074bc0c[];
extern std::uint8_t track_initial_second_0074bc10[];
std::uint8_t __cdecl track_pair_notify_gate_0052a860(void*, void*);
}

#if defined(NR2003_SERVER_FOREGROUND)
#define VS_EDITION(main_sym, server_sym) server_sym
namespace nr2003::server {
#else
#define VS_EDITION(main_sym, server_sym) main_sym
namespace nr2003::core {
#endif

using Byte = std::uint8_t;
using Word = std::uint32_t;

std::uint8_t *__cdecl full_model_pit_crew_row(std::uint32_t model,
                                              std::uint32_t group);

#if defined(NR2003_SERVER_FOREGROUND)
extern Byte server_zero_prefix_0075fba0[0x460];
extern Byte server_zero_state_00760000[0x84f000];
extern Word employ_roof_flaps_0071e904;
#else
extern Byte main_zero_prefix_00760b30[0x4d0];
extern Byte main_zero_state_00761000[0x84f000];
extern Word employ_roof_flaps_0071f904;
#endif

// Bindings strictly to existing recovered symbols in nr2003_recovered.lib.
// Every single vs_raw_* below is bound via /alternatename (0 unmapped externals).
extern "C" {
void* __cdecl vs_raw_00413e20();
void* __cdecl vs_raw_00415210();
Word __fastcall vs_raw_00415a30(void* self, void*, Word arg);
std::int32_t __fastcall vs_raw_00417fc0(void* self, void*);
void __cdecl vs_raw_00434780(Word car_idx, Word active);
std::int32_t __cdecl vs_raw_0040ecf0();
float __cdecl vs_raw_00410a90(const void* obj, float arg);
float __cdecl vs_raw_00410ae0(const void* obj, float arg);
float __fastcall vs_raw_004fff80(void* self, void*);
Byte __fastcall vs_raw_004fffa0(void* self, void*);
std::int32_t __cdecl vs_raw_005099b0();
double __cdecl vs_raw_00509a20();
std::int32_t __cdecl vs_raw_00509b60(std::int32_t idx);
float __cdecl vs_raw_0050a170(float arg);
float __cdecl vs_raw_0050a1b0(float arg);
float __cdecl vs_raw_0050a1f0(float arg);
float __cdecl vs_raw_005100c0(Word surface_id);
float __cdecl vs_raw_00516d3a(Word a, Word b);
float __cdecl vs_raw_00516daa(Word a, Word b);
float __cdecl vs_raw_00516e1a();
float __cdecl vs_raw_0051700a(Word s);
void __fastcall vs_raw_0051ce70(void* self, void*, Byte* car);
void __cdecl vs_raw_0051db70(Byte* car);
void __cdecl vs_raw_0051dc10(Byte* car);
Word __cdecl vs_raw_0051dd90(Byte* car, Word flag);
Byte __cdecl vs_raw_0051f7f0(Byte* car);
void __fastcall vs_raw_00521bc0(void* self, void*);
void __fastcall vs_raw_00521fe0(void* self, void*);
void __fastcall vs_raw_00523b00(void* self, void*, void* dst, Word idx, Byte flag);
float __fastcall vs_raw_00527560(void* self, void*, void* car, Word arg);
void __fastcall vs_raw_0052b4c0(void* self, void*);
void __fastcall vs_raw_0052e0a0(void* self, void*, Word bits);
bool __cdecl vs_raw_0052f2c0(float s, float start_s, float end_s);
void __fastcall vs_raw_0052f7d0(void* self, void*);
void* __fastcall vs_raw_00536280(void* self, void*, std::int32_t idx);
void* __cdecl vs_raw_00538ab0();
void* __cdecl vs_raw_00538ac0();
void* __cdecl vs_raw_00538ae0();
void* __cdecl vs_raw_00538b20();
Word __fastcall vs_raw_0053b6a0(void* self, void*, Word car_idx);
std::int32_t __fastcall vs_raw_005443c0(void* self, void*, std::int32_t idx);
void* __cdecl vs_raw_00544bf0();
Word __cdecl vs_raw_00546840();
void __cdecl vs_raw_005500b0(Byte flag);
void* __cdecl vs_raw_00567610(std::int32_t car_idx);
Word __fastcall vs_raw_005a02b0(void* self, void*, Word car_idx, const void* a2, Word a3, Word a4);
double __cdecl vs_raw_005f56b0(Word arg);
void __cdecl vs_raw_005f5890(void* lock);
void __cdecl vs_raw_005f58a0(void* lock);
Word __cdecl vs_raw_005f5ac0(Word a1, const void* a2, const void* a3);
Word __cdecl vs_raw_005f74c0(void* a1, void* a2, void* a3, const void* a4);
std::int32_t __cdecl vs_raw_005f7c50();
std::int32_t __cdecl vs_raw_006c4f81(char* buf, const char* fmt, ...);
#if defined(NR2003_SERVER_FOREGROUND)
std::int32_t __fastcall vs_raw_00535c90(void* self, void*, std::int32_t idx, std::int32_t* out_slot);
Byte __fastcall vs_raw_00536270(void* self, void*, const void* pose, const void* pos, std::int32_t idx, Byte* longitudinal);
void __fastcall vs_raw_0051fe40(void* self, void*, Byte flag);
bool __fastcall vs_raw_00520a50(void* self, void*);
Byte __fastcall vs_raw_00520e50(void* self, void*);
double __fastcall vs_raw_00520fb0(void* self, void*);
double __fastcall vs_raw_0051ce80(void* self, void*, Byte* car, Byte* other);
void __fastcall vs_raw_0051cf70(void* self, void*, Byte* car, Byte* other);
void __fastcall vs_raw_0051cfa0(void* self, void*, Byte* car, Byte* other);
void __fastcall vs_raw_0051d080(void* self, void*, Byte* car, Byte* other);
void __fastcall vs_raw_0051d0d0(void* self, void*, Byte* car, Byte* other);
#else
std::int32_t __cdecl vs_raw_004fabc0(Word level, const char* msg);
void* __cdecl vs_raw_004fff50(std::int32_t idx);
void __fastcall vs_raw_0051a870(void* self, void*, float* out, Word blend_bits, Word input_bits);
void __fastcall vs_raw_00520170(void* self, void*);
void __fastcall vs_raw_00520260(void* self, void*);
Byte __fastcall vs_raw_00520e50(void* self, void*);
Byte __fastcall vs_raw_00520f40(void* self, void*);
double __fastcall vs_raw_00520fb0(void* self, void*);
void __fastcall vs_raw_005215c0(void* self, void*);
void __fastcall vs_raw_00521950(void* self, void*);
Word __fastcall vs_raw_00521ee0(void* self, void*, Byte flag);
void __fastcall vs_raw_00522320(void* self, void*);
void __fastcall vs_raw_005234b0(void* self, void*, Byte a, Byte b);
void __fastcall vs_raw_00523520(void* self, void*, Byte a, Byte b);
void __fastcall vs_raw_005237b0(void* self, void*, Byte arg);
void __fastcall vs_raw_00523ac0(void* self, void*, void* dst);
void __fastcall vs_raw_0052b930(void* self, void*);
void* __cdecl vs_raw_00538b40();
std::int32_t __cdecl vs_raw_00567280();
std::int32_t __cdecl vs_raw_005672e0();
void __cdecl vs_raw_005f5a30(void* a1, const void* a2);
void* __cdecl vs_raw_005f5a60(void* a1, const void* a2);
void* __cdecl vs_raw_005f60c0(void* body, Word dt_bits);
void* __cdecl vs_raw_005f6320(void* body, Word dt_bits);
#endif
}

#if defined(NR2003_SERVER_FOREGROUND)
#pragma comment(linker, "/alternatename:_vs_raw_0040ecf0=?track_model_group_count_0040ecf0@physics@nr@@YAHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00410a90=?interpolate_track_path_front_00410a90@server@nr2003@@YAOPBXM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00410ae0=?interpolate_track_path_rear_00410ae0@server@nr2003@@YAOPBXM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00413e20=?get_track_model_rules_00413e20@server@nr2003@@YAPAEXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00415210=?track_session_rules_00415210@core@nr2003@@YAPAUTrackSessionRules@12@XZ")
#pragma comment(linker, "/alternatename:@vs_raw_00415a30@12=?restrict_lap_count_00415a30@StageTrackRules@server@nr2003@@QAEII@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00417fc0@8=?mode_00417fc0@TrackSessionRules@core@nr2003@@QAEHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00434780=?activate_session_model_00434780@server@nr2003@@YAXIE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_004fff80@8=?pit_lane_speed_004ffa90@server@nr2003@@YEOPAE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_004fffa0@8=?pit_lane_flag_004ffab0@server@nr2003@@YEEPAE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005099b0=?race_mode_005094c0@server@nr2003@@YAHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00509a20=?race_clock_00509530@server@nr2003@@YAOXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00509b60=?game_server_model_mode_00509670@server@nr2003@@YAHH@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0050a170=?evaluate_track_path_drag_00509c80@server@nr2003@@YAOM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0050a1b0=?evaluate_track_path_rear_00509cc0@server@nr2003@@YAOM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0050a1f0=?evaluate_track_path_front_00509d00@server@nr2003@@YAOM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005100c0=?track_material_grip_0050fbd0@server@nr2003@@YAOI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00516d3a=?track_pair_wrap_0051684a@server@nr2003@@YAOII@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00516daa=?track_pair_forward_wrap_005168ba@server@nr2003@@YAOII@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00516e1a=?track_length_0051692a@server@nr2003@@YAMXZ")
#pragma comment(linker, "/alternatename:_vs_raw_0051700a=?track_position_wrap_00516b1a@server@nr2003@@YAOI@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051ce70@12=?update_track_surface_pose_slot_0051c980@server@nr2003@@YEXPAXPAE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051ce80@16=?neighbor_priority_0051c990@server@nr2003@@YEOPAXPAE1@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051cf70@16=?report_neighbor_0051ca80@server@nr2003@@YEXPAXPAE1@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051cfa0@16=?classify_neighbor_0051cab0@server@nr2003@@YEXPAXPAE1@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051d080@16=?report_short_neighbor_0051cb90@server@nr2003@@YEXPAXPAE1@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051d0d0@16=?report_neighbor_pair_0051cbe0@server@nr2003@@YEXPAXPAE1@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0051db70=?apply_pit_motion_correction_0051d680@server@nr2003@@YAXPAE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0051dc10=?counter_rotate_pit_car_motion_0051d720@server@nr2003@@YAXPAE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0051dd90=?update_pit_motion_tail_0051d8a0@server@nr2003@@YAIPAEI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0051f7f0=?dispatch_crash_if_pit_motion_cannot_continue_0051f300@server@nr2003@@YAEPAE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051fe40@12=?activate_switches_0051fe40@server@nr2003@@YIXPAX0E@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00520a50@8=?auxiliary_switches_active_00520a50@server@nr2003@@YI_NPAX@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00520e50@8=?any_switch_activity_00520960@server@nr2003@@YIEPAX@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00520fb0@8=?sum_switch_value_loss_00520ac0@server@nr2003@@YIOPBX@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00521bc0@8=?start_garage_auxiliary_005216d0@server@nr2003@@YIXPAE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00521fe0@8=?reset_stage_auxiliary_mode_00521af0@server@nr2003@@YIXPAX@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00523b00@20=?write_group_00523610@StageAuxiliaryControl@server@nr2003@@QAEXPAXIE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00527560@16=?path_segment_speed_00527070@server@nr2003@@YEOPAE0I@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0052b4c0@8=?reset_garage_neighbor_events_0052afd0@server@nr2003@@YIXPAE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0052e0a0@12=?activate_bank_0052dbb0@CrashTrackModel@server@nr2003@@QAEXI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0052f2c0=?compare_track_path_range_0052edd0@server@nr2003@@YA_NMMM@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0052f7d0@8=?refresh_pace_car_garage_0052f2e0@server@nr2003@@YIIPAE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00535c90@16=?select_track_range_segment_00535c90@server@nr2003@@YEHPAUTrackRangeDirectory@12@HPAH@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00536270@24=?test_track_range_point_00536270@server@nr2003@@YEEPAUTrackRangeDirectory@12@PBXPBUTrackRangePoint@12@HPAE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00536280@12=?resolve_stage_range_point_00535d90@server@nr2003@@YIPBUTrackRangePoint@12@PAUTrackRangeDirectory@12@PAXH@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00538ab0=?model_interface_005385c0@server@nr2003@@YAPAUStartupModel@12@XZ")
#pragma comment(linker, "/alternatename:_vs_raw_00538ac0=?server_session_interface_005385d0@server@nr2003@@YAPAUStartupSession@12@XZ")
#pragma comment(linker, "/alternatename:_vs_raw_00538ae0=?race_interface_005385f0@server@nr2003@@YAPAUStartupTrackRules@12@XZ")
#pragma comment(linker, "/alternatename:_vs_raw_00538b20=?background_recorder_00538630@server@nr2003@@YAPAEXZ")
#pragma comment(linker, "/alternatename:@vs_raw_0053b6a0@12=?query_session_lane_0053b1b0@server@nr2003@@YIIPAUStartupSession@12@PAXI@Z")
#pragma comment(linker, "/alternatename:@vs_raw_005443c0@12=?lap_count_00543ed0@server@nr2003@@YEHPBUStartupLapRecords@12@H@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00544bf0=?race_configuration_00544700@server@nr2003@@YAPAEXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00546840=?server_simulation_tick_00546350@server@nr2003@@YAIXZ")
#pragma comment(linker, "/alternatename:_vs_raw_005500b0=?set_control_pair_override_0054fbc0@server@nr2003@@YAXE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00567610=?get_model_damage_00567120@server@nr2003@@YAPAEH@Z")
#pragma comment(linker, "/alternatename:@vs_raw_005a02b0@24=?capture_0059fdc0@CrashFrameAuxiliary@server@nr2003@@QAEIIPBXII@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f56b0=?server_random_uniform_005f51c0@core@nr2003@@YANI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f5890=?lock_protected_005f53a0@server@nr2003@@YAXPAX@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f58a0=?unlock_protected_005f53b0@server@nr2003@@YAXPAX@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f5ac0=?set_track_velocity_005f55d0@server@nr2003@@YAIIPBX0@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f74c0=?extract_track_frame_angles_005f6fd0@server@nr2003@@YAIPAX00PBX@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f7c50=?task_get_rate_005f7760@server@nr2003@@YAHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_006c4f81=?format_006c4a91@server@nr2003@@YAHPADPBDZZ")
#else
#pragma comment(linker, "/alternatename:_vs_raw_0040ecf0=?track_model_group_count_0040ecf0@physics@nr@@YAHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00410a90=?interpolate_track_path_front_00410a90@physics@nr@@YAOPBXM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00410ae0=?interpolate_track_path_rear_00410ae0@physics@nr@@YAOPBXM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00413e20=?get_track_model_rules_00413e20@core@nr2003@@YAPAEXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00415210=?track_session_rules_00415210@core@nr2003@@YAPAUTrackSessionRules@12@XZ")
#pragma comment(linker, "/alternatename:@vs_raw_00415a30@12=?restrict_lap_count_00415a30@StageTrackRules@core@nr2003@@QAEII@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00417fc0@8=?mode_00417fc0@TrackSessionRules@core@nr2003@@QAEHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00434780=?activate_session_model_00434780@core@nr2003@@YAXIE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_004fabc0=?write_game_server_report_004fabc0@core@nr2003@@YAHKPBD@Z")
#pragma comment(linker, "/alternatename:_vs_raw_004fff50=?pit_lane_record_004fff50@physics@nr@@YAPAUPitLaneRecord@12@H@Z")
#pragma comment(linker, "/alternatename:@vs_raw_004fff80@8=?speed_004fff80@TrackPitSelection@core@nr2003@@QAENXZ")
#pragma comment(linker, "/alternatename:@vs_raw_004fffa0@8=?flag_004fffa0@TrackPitSelection@core@nr2003@@QAEEXZ")
#pragma comment(linker, "/alternatename:_vs_raw_005099b0=?race_mode_005099b0@physics@nr@@YAHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00509a20=?model_time_00509a20@physics@nr@@YAXXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00509b60=?game_server_model_mode_00509b60@core@nr2003@@YAHH@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0050a170=?evaluate_track_path_drag_0050a170@physics@nr@@YAOM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0050a1b0=?evaluate_track_path_rear_0050a1b0@physics@nr@@YAOM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0050a1f0=?evaluate_track_path_front_0050a1f0@physics@nr@@YAOM@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005100c0=?track_material_grip_005100c0@physics@nr@@YAXI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00516d3a=?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00516daa=?track_pair_forward_wrap_00516daa@core@nr2003@@YAXII@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00516e1a=?track_length_00516e1a@physics@nr@@YAMXZ")
#pragma comment(linker, "/alternatename:_vs_raw_0051700a=?track_position_wrap_0051700a@core@nr2003@@YAXI@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051a870@20=?query_0051a870@TrackFrameController@core@nr2003@@QAEXPAXII@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0051ce70@12=?update_track_surface_pose_slot_0051ce70@core@nr2003@@YEXPAXPAE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0051db70=?apply_pit_motion_correction_0051db70@core@nr2003@@YAXPAE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0051dc10=?counter_rotate_pit_car_motion_0051dc10@core@nr2003@@YAXPAE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0051dd90=?update_pit_motion_tail_0051dd90@core@nr2003@@YAIPAEI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0051f7f0=?dispatch_crash_if_pit_motion_cannot_continue_0051f7f0@core@nr2003@@YAEPAE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00520170@8=?update_00520170@VehicleAuxiliarySwitches@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00520260@8=?start_00520260@VehicleAuxiliarySwitches@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00520e50@8=?any_active_00520e50@VehicleAuxiliarySwitches@core@nr2003@@QAEEXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00520f40@8=?active_00520f40@VehicleAuxiliarySwitches@core@nr2003@@QAEEXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00520fb0@8=?sum_switch_value_loss_00520fb0@VehicleAuxiliarySwitches@core@nr2003@@QAEOXZ")
#pragma comment(linker, "/alternatename:@vs_raw_005215c0@8=?update_contact_flags_005215c0@VehicleAuxiliaryControl@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00521950@8=?refresh_binding_00521950@VehicleAuxiliaryControl@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00521bc0@8=?start_auxiliary_00521bc0@VehicleAuxiliaryControl@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00521ee0@12=?set_enabled_00521ee0@VehicleAuxiliaryControl@core@nr2003@@QAEIE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00521fe0@8=?reset_mode_00521fe0@VehicleAuxiliaryControl@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00522320@8=?finish_mode_00522320@VehicleAuxiliaryControl@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_005234b0@16=?set_first_005234b0@VehicleAuxiliaryControl@core@nr2003@@QAEXEE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00523520@16=?set_second_00523520@VehicleAuxiliaryControl@core@nr2003@@QAEXEE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_005237b0@12=?activate_005237b0@VehicleAuxiliaryControl@core@nr2003@@QAEXE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00523ac0@12=?snapshot_mode_00523ac0@VehicleAuxiliaryControl@core@nr2003@@QAEXPAX@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00523b00@20=?write_group_00523b00@VehicleAuxiliaryControl@core@nr2003@@QAEXPAXIE@Z")
#pragma comment(linker, "/alternatename:@vs_raw_00527560@16=?limit_00527560@TrackPairDefault@core@nr2003@@QAENPAXI@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0052b4c0@8=?reset_children_0052b4c0@ModelPreparation@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_0052b930@8=?update_0052b930@SessionTrackModel@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_0052e0a0@12=?activate_bank_0052e0a0@TrackFrameModel@core@nr2003@@QAEXI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_0052f2c0=?compare_track_path_range_0052f2c0@physics@nr@@YA_NMMM@Z")
#pragma comment(linker, "/alternatename:@vs_raw_0052f7d0@8=?refresh_0052f7d0@VehicleGarageModel@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_00536280@12=?entry_00536280@PitLaneMap@physics@nr@@QAEPAMH@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00538ab0=?model_interface_00538ab0@physics@nr@@YAPAXXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00538ac0=?server_session_interface_00538ac0@core@nr2003@@YAPAXXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00538ae0=?race_interface_00538ae0@physics@nr@@YAPAXXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00538b20=?server_background_interface_00538b20@core@nr2003@@YAPAXXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00538b40=?background_model_interface_00538b40@core@nr2003@@YAPAXXZ")
#pragma comment(linker, "/alternatename:@vs_raw_0053b6a0@12=?query_0053b6a0@SessionResetAccess@core@nr2003@@QAEII@Z")
#pragma comment(linker, "/alternatename:@vs_raw_005443c0@12=?lap_count_005443c0@ModelLapRecords@physics@nr@@QAEHH@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00544bf0=?race_configuration_00544bf0@physics@nr@@YAPAXXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00546840=?server_simulation_tick_00546840@core@nr2003@@YAIXZ")
#pragma comment(linker, "/alternatename:_vs_raw_005500b0=?set_control_pair_override_005500b0@core@nr2003@@YAXE@Z")
#pragma comment(linker, "/alternatename:_vs_raw_00567280=?selected_session_kind_00567280@network@nr2003@@YAHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_005672e0=?controller_stage_thunk_005672e0@network@nr2003@@YAHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_00567610=?get_model_damage_00567610@physics@nr@@YAPAEH@Z")
#pragma comment(linker, "/alternatename:@vs_raw_005a02b0@24=?capture_005a02b0@CrashFrameAuxiliary@core@nr2003@@QAEIIPBXII@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f56b0=?random_uniform_005f56b0@core@nr2003@@YAXI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f5890=?lock_protected_005f5890@network@nr2003@@YAXPAX@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f58a0=?unlock_protected_005f58a0@network@nr2003@@YAXPAX@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f5a30=?forward_track_position_005f5a30@core@nr2003@@YAXPAXPBX@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f5a60=?write_track_quaternion_005f5a60@core@nr2003@@YAPAXPAXPBX@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f5ac0=?set_track_velocity_005f5ac0@core@nr2003@@YAIIPBX0@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f60c0=?advance_car_samples_005f60c0@core@nr2003@@YAPAXPAXI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f6320=?apply_car_samples_005f6320@core@nr2003@@YAPAXPAXI@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f74c0=?extract_track_frame_angles_005f74c0@core@nr2003@@YAIPAX00PBX@Z")
#pragma comment(linker, "/alternatename:_vs_raw_005f7c50=?task_rate_005f7c50@network@nr2003@@YAHXZ")
#pragma comment(linker, "/alternatename:_vs_raw_006c4f81=?format_006c4f81@core@nr2003@@YAHPADPBDZZ")
#endif

namespace {

template <class T> inline T& field(void* obj, std::size_t off) {
    return *reinterpret_cast<T*>(static_cast<Byte*>(obj) + off);
}

template <class T> inline const T& field(const void* obj, std::size_t off) {
    return *reinterpret_cast<const T*>(static_cast<const Byte*>(obj) + off);
}

// Stock NR2003.exe 0071E8A8..0071E8BF: 6-entry pace-lap deceleration table (track types 0..5).
static const Word kPaceDecelBits_0071e8a8[6] = {
    0xbb238adfu, // -0.00249546f
    0xbaede144u, // -0.00181488f
    0xbac63bb9u, // -0.00151240f
    0xbaa87f90u, // -0.00128554f
    0xba94accbu, // -0.00113430f
    0xbaf7caa7u, // -0.00189050f
};

inline Byte* state_ptr(Word main_address) {
    if (main_address == 0x0071e8a8u) {
        return reinterpret_cast<Byte*>(const_cast<Word*>(kPaceDecelBits_0071e8a8));
    }
    if (main_address >= 0x0074aa70u && main_address < 0x0074b7f0u) {
#if defined(NR2003_SERVER_FOREGROUND)
        return reinterpret_cast<Byte*>(nr2003::server::coefficient_records_00749ad8) +
               (main_address - 0x0074aa70u);
#else
        return reinterpret_cast<Byte*>(nr::physics::coefficient_records_0074aa70) +
               (main_address - 0x0074aa70u);
#endif
    }
    if (main_address == 0x0074bc0cu) {
        return nr2003::core::track_initial_first_0074bc0c;
    }
    if (main_address == 0x0074bc10u) {
        return nr2003::core::track_initial_second_0074bc10;
    }
#if defined(NR2003_SERVER_FOREGROUND)
    const Word address = main_address - 0xf90u;
    return address < 0x00760000u
               ? server_zero_prefix_0075fba0 + (address - 0x0075fba0u)
               : server_zero_state_00760000 + (address - 0x00760000u);
#else
    return main_address < 0x00761000u
               ? main_zero_prefix_00760b30 + (main_address - 0x00760b30u)
               : main_zero_state_00761000 + (main_address - 0x00761000u);
#endif
}

template <class T> inline T& state_var(Word main_address) {
    return field<T>(state_ptr(main_address), 0);
}

template <class F> inline F vcall(void* obj, std::size_t vtable_off) {
    return field<F>(field<void*>(obj, 0), vtable_off);
}

inline Word float_bits(float v) {
    Word bits = 0;
    std::memcpy(&bits, &v, sizeof(bits));
    return bits;
}

// Stock 0071F580 holds 84 (start_fn, update_fn) pairs pointing to pit-crew
// animation callbacks (0040C600..0040E740). Keep them null (0) until those
// callbacks are recovered so ext_0040e780 never dispatches raw stock VAs.
static const Word kCrewTable_0071f580[168] = {};

// Stock 006EC5A8 is a 62-entry table of pointers to 19-byte null-terminated
// pit-crew command sequences (006EA6B0..006EC5A7). ext_00520030 (via 0051FDA0)
// stores &kCrewSeqTable_006ec5a8[seq_idx] in queue slot[0].
alignas(4) static const Byte kCrewEmptySeq_006ea6b0[0x13] = {};
static const void* const kCrewSeqTable_006ec5a8[62] = {
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
    kCrewEmptySeq_006ea6b0, kCrewEmptySeq_006ea6b0,
};

// Forward declarations for inline-recovered helpers.
inline float ext_00516d3a(float a, float b);
inline float ext_00516daa(float a, float b);
inline float ext_00516e1a();
inline float ext_0051700a(float s);
inline void* ext_00536280(void* self, std::int32_t idx);
inline void ext_0052a220(void* self, std::int32_t a, void* b, void* c, float d);
inline void* ext_005319c0(std::int32_t mode, void* a, void* b);
void __cdecl ext_0051d9d0(void* car);
void ext_00522500(void* self, double t);

// Unified external wrappers (0 unmapped vs_raw_* externals in both Main and Server).
inline void* ext_00413e20() { return vs_raw_00413e20(); }
inline void* ext_00415210() { return vs_raw_00415210(); }
inline Byte ext_00415a30(void* self, std::int32_t car_idx) {
    return static_cast<Byte>(vs_raw_00415a30(self, nullptr, static_cast<Word>(car_idx)));
}
inline Byte ext_00416850(void* self) {
    return field<std::int32_t>(self, 0x3f54) < 6 ? 1 : 0;
}
inline std::int32_t ext_00417fc0(void* self) { return vs_raw_00417fc0(self, nullptr); }
inline std::int32_t ext_0041aad0(void* self) { return field<std::int32_t>(self, 0x9cc); }
inline void* ext_004f5970(std::int32_t idx) {
    return state_ptr(0x00acca30) + static_cast<std::ptrdiff_t>(idx) * 0x2214;
}
inline void ext_004f7680(void* self, float v) { field<Word>(self, 0x14c) = float_bits(v); }
inline std::int32_t ext_004fabc0(std::int32_t level, const char* msg) {
#if defined(NR2003_SERVER_FOREGROUND)
    (void)level;
    (void)msg;
    return 0;
#else
    return vs_raw_004fabc0(static_cast<Word>(level), msg);
#endif
}
inline std::int32_t ext_004fff50(std::int32_t idx) {
#if defined(NR2003_SERVER_FOREGROUND)
    std::int32_t slot = 0;
    const std::int32_t seg = vs_raw_00535c90(state_ptr(0x00bdbd98), nullptr, idx, &slot);
    return static_cast<std::int32_t>(
        reinterpret_cast<std::uintptr_t>(state_ptr(0x00b6f480) + static_cast<std::ptrdiff_t>(seg) * 64));
#else
    return static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(vs_raw_004fff50(idx)));
#endif
}
inline float ext_004fff80(void* self) { return vs_raw_004fff80(self, nullptr); }
inline Byte ext_004fffa0(void* self) { return vs_raw_004fffa0(self, nullptr); }
inline std::int32_t ext_005099b0() { return vs_raw_005099b0(); }
inline double ext_00509a20() { return vs_raw_00509a20(); }
inline std::int32_t ext_00509b60(std::int32_t idx) { return vs_raw_00509b60(idx); }
inline float ext_00516d3a(float a, float b) { return vs_raw_00516d3a(float_bits(a), float_bits(b)); }
inline float ext_00516daa(float a, float b) { return vs_raw_00516daa(float_bits(a), float_bits(b)); }
inline float ext_00516e1a() { return vs_raw_00516e1a(); }
inline float ext_0051700a(float s) { return vs_raw_0051700a(float_bits(s)); }
inline void ext_0051a7d0(void* self, std::int32_t flag) {
    Word& w = field<Word>(self, 0x548);
    w = (w & ~2u) | ((static_cast<Byte>(flag) == 1) ? 2u : 0u);
}
inline void ext_0051a800(void* self, std::int32_t flag) {
    Word& w = field<Word>(self, 0x548);
    w = (w & ~0x20u) | ((static_cast<Byte>(flag) != 0) ? 0x20u : 0u);
    field<float>(self, 0x550) = 0.25f;
}
inline void ext_0051d0d0(void*, void* car, void* other) {
    ext_0052a220(car, 2, nullptr, other, 0.0f);
}
inline void ext_0051d2d0(void*, void* car) {
    vs_raw_00434780(field<Word>(car, 0x5b2), 1u);
    field<Word>(car, 0x18ba) = 0;
    field<Word>(car, 0x18be) = 0;
    field<Word>(car, 0x1b0e) = 0;
}
inline void ext_0051d5c0(void*, void* car) {
    field<Word>(car, 0x139f) &= ~0x200u;
    field<Word>(car, 0x1b16) = 0;
    vs_raw_00434780(field<Word>(car, 0x5b2), 0u);
    vs_raw_0052e0a0(car, nullptr, 0x42900000u);
    field<Byte>(car, 0x1b32) = 0;
}
// 0052E0F0 / 0052DC00: can_restore_previous_state
inline bool can_restore_previous_state(void* car) {
    if (field<Word>(car, 4) == 0 || car == state_var<void*>(0x00760b38) ||
        field<std::int32_t>(car, 0x1b1e) > 0) {
        return true;
    }
    if (field<std::int32_t>(car, 0x1b1a) > 0) {
        return false;
    }
    void* pose = field<void*>(car, 0x5ae);
    if (pose == nullptr) pose = field<void*>(car, 0x1a76);
    const float alignment = field<float>(pose, 0x78) * field<float>(pose, 0x2c) +
                            field<float>(pose, 0x6c) * field<float>(pose, 0x28) +
                            field<float>(pose, 0x60) * field<float>(pose, 0x24);
    if (std::fabs(field<float>(car, 0x197e)) >= state_var<float>(0x0074aff0) &&
        field<float>(car, 0x1862) >= 0.12408f) {
        return false;
    }
    if (std::fabs(field<float>(car, 0x18ae)) >= state_var<float>(0x0074b008)) {
        return false;
    }
    if (alignment < state_var<float>(0x0074b020)) {
        return false;
    }
    return field<float>(car, 0x18b6) < state_var<float>(0x0074b038);
}
// 0052A1B0 / 00529CC0: change_vehicle_state
inline void change_vehicle_state(void* car, void* next_state) {
    void* cur = field<void*>(car, 0x13a7);
    const Word cur_id = field<Word>(cur, 8);
    if (cur_id != 1u && cur_id != 2u) {
        field<void*>(car, 0x13ab) = cur;
        const Word next_id = field<Word>(next_state, 8);
        field<void*>(car, 0x13af) = (next_id == 1u || next_id == 2u) ? field<void*>(car, 0x13b3) : nullptr;
    }
    if (field<Word>(cur, 8) != field<Word>(next_state, 8)) {
        using StateFn = void(__thiscall*)(void*, void*);
        vcall<StateFn>(cur, 4)(cur, car);
        field<void*>(car, 0x13a7) = next_state;
        vcall<StateFn>(next_state, 0)(next_state, car);
    }
}
// 0051D610 / 0051D120: update crashed/stopped state and restore if moving
inline void ext_0051d610(void*, void* car) {
    field<Word>(car, 0x1b12) = 0x48u;
    ++field<Word>(car, 0x1b0e);
    void* phys = field<void*>(car, 0x1a76);
    const float v_sq = field<float>(phys, 0x94) * field<float>(phys, 0x94) +
                       field<float>(phys, 0x90) * field<float>(phys, 0x90) +
                       field<float>(phys, 0x8c) * field<float>(phys, 0x8c) +
                       field<float>(phys, 0x14) * field<float>(phys, 0x14) +
                       field<float>(phys, 0x10) * field<float>(phys, 0x10) +
                       field<float>(phys, 0x0c) * field<float>(phys, 0x0c);
    if (v_sq < 0.01f) {
        ++field<Word>(car, 0x1b16);
    } else {
        field<Word>(car, 0x1b16) = 0;
    }
    if (can_restore_previous_state(car)) {
        void* stage = field<void*>(car, 0x13a3);
        using StageFn = void(__thiscall*)(void*, void*);
        vcall<StageFn>(stage, 4)(stage, car);
    }
    if (field<Word>(car, 0x1b16) == 0) {
        change_vehicle_state(car, state_ptr(0x00bcf80c));
    }
}
inline Byte ext_00521550(void* self) {
    return (field<std::int32_t>(self, 0x93) == 2 && field<Byte>(self, 0x10e) == 0) ? 1 : 0;
}
inline void ext_00521bc0(void* self) { vs_raw_00521bc0(self, nullptr); }
inline void ext_005237b0(void* self, std::int32_t arg) {
#if defined(NR2003_SERVER_FOREGROUND)
    vs_raw_0051fe40(static_cast<Byte*>(self) + 0x114, nullptr, static_cast<Byte>(arg));
#else
    vs_raw_005237b0(self, nullptr, static_cast<Byte>(arg));
#endif
}
inline void ext_005267a0(void* self, void* a1, float* a2, float* a3, void* veh2) {
    using Fn = void(__thiscall*)(void*, void*, float*, float*, Word, float);
    vcall<Fn>(self, 0x0c)(self, a1, a2, a3, field<Word>(veh2, 0x186e), field<float>(veh2, 0x1886));
}
inline void ext_005267d0(void* self, void* a1, float* a2, float* a3, void* veh2) {
    using Fn = void(__thiscall*)(void*, void*, float*, float*, Word, float);
    vcall<Fn>(self, 0x10)(self, a1, a2, a3, field<Word>(veh2, 0x186e), field<float>(veh2, 0x1886));
}
// 005273A0 / 00526EB0: path_forward_distances
inline void ext_005273a0(void* path, void* car, float position, float* first, float* second, float* third) {
    const float scale = state_var<float>(0x00bd7914);
    const auto dest = static_cast<Word>(std::lrintf(scale * position)) + 1u;
    const Word origin = field<Word>(car, 0x186e) + 1u;
    const Word count = state_var<Word>(0x00b8faa0);
    auto delta = [&](Byte* rows) -> float {
        float d = field<float>(rows, dest * 0x1cu) - field<float>(rows, origin * 0x1cu);
        if (d < 0.0f) d += field<float>(rows, count * 0x1cu);
        return d;
    };
    *first = delta(field<Byte*>(path, 0x10));
    *second = delta(field<Byte*>(path, 0x0c));
    *third = delta(field<Byte*>(path, 0x14));
}
// 005274A0 / 00526FB0: path_lateral
inline float ext_005274a0(void* path, void*, std::int32_t index, std::int32_t w1_bits, std::int32_t w2_bits) {
    float w1 = 0.0f;
    float w2 = 0.0f;
    std::memcpy(&w1, &w1_bits, sizeof(w1));
    std::memcpy(&w2, &w2_bits, sizeof(w2));
    auto* geom = field<Byte*>(path, 0x18) + (static_cast<std::size_t>(index) << 6);
    auto* center = field<Byte*>(path, 0x0c) + static_cast<std::size_t>(index) * 0x1cu;
    float lat = field<float>(center, 0x14) + field<float>(geom, 4) * w1 + field<float>(geom, 0x0c) * w2;
    if (lat > 1000.0f) return 1000.0f;
    if (lat < -1000.0f) return -1000.0f;
    return lat;
}
inline float ext_00527560(void* self, void* car, Word index) {
    return vs_raw_00527560(self, nullptr, car, index);
}
// 0052A220 / 00529D30: publish_neighbor
inline void ext_0052a220(void* car, std::int32_t kind, void* code, void* neighbor, float extra) {
    if (field<Byte>(car, 0x59b) == 0) return;
    auto write_entry = [&](Byte* entry) {
        if (kind == 6 && (field<Word>(entry, 0x10) != 6u || field<void*>(entry, 0x1c) != neighbor)) {
            field<Word>(entry, 0x18) = 0;
        }
        field<Word>(entry, 0x10) = static_cast<Word>(kind);
        field<void*>(entry, 0x14) = code;
        field<void*>(entry, 0x1c) = neighbor;
        field<float>(entry, 0x0c) = extra;
        field<Byte>(entry, 0x48) &= ~0x10u;
    };
    Byte* entries = static_cast<Byte*>(car) + 0x13c3;
    for (unsigned i = 0; i < 8; ++i) {
        Byte* e = entries + i * 0x5du;
        if (field<void*>(e, 0x1c) == neighbor) {
            if (kind > field<std::int32_t>(e, 0x10)) write_entry(e);
            return;
        }
    }
    for (unsigned i = 0; i < 8; ++i) {
        Byte* e = entries + i * 0x5du;
        if (field<Word>(e, 0x10) == 0) {
            write_entry(e);
            return;
        }
    }
    using PrioFn = long double(__thiscall*)(void*, void*, void*);
    void* recv = field<void*>(car, 0x13a7);
    float best = static_cast<float>(vcall<PrioFn>(recv, 0x14)(recv, car, neighbor));
    Byte* replacement = nullptr;
    for (unsigned i = 0; i < 8; ++i) {
        Byte* e = entries + i * 0x5du;
        void* r = field<void*>(car, 0x13a7);
        const float score = static_cast<float>(vcall<PrioFn>(r, 0x14)(r, car, field<void*>(e, 0x1c)));
        if (score > best) {
            best = score;
            replacement = e;
        }
    }
    if (replacement != nullptr) write_entry(replacement);
}
inline Byte ext_0052a650(void* a, void* b, std::int32_t opt_dist_ptr) {
    const float d = opt_dist_ptr != 0
                        ? *reinterpret_cast<const float*>(static_cast<std::uintptr_t>(opt_dist_ptr))
                        : ext_00516d3a(field<float>(b, 0x186a), field<float>(a, 0x186a));
    return d > 6.0f ? 1 : 0;
}
inline float ext_0052b070(void* a, void* b) {
    const float len = ext_00516e1a();
    const std::int32_t lap_diff = field<std::int32_t>(b, 0x1a8a) - field<std::int32_t>(a, 0x1a8a);
    const float dist = len * static_cast<float>(lap_diff) + field<float>(b, 0x186a) - field<float>(a, 0x186a);
    const float adist = std::fabs(dist);
    float w = 1.0f;
    if (adist <= 20.0f) w = 0.0f;
    else if (adist <= 150.0f) w = (adist - 20.0f) * (1.0f / 130.0f);
    const float speed_avg = (field<float>(a, 0x1ac2) + field<float>(b, 0x1ac2)) * (1.0f - w) * 0.5f;
    return (speed_avg + w) * dist;
}
inline void ext_0052b4c0(void* self) { vs_raw_0052b4c0(self, nullptr); }
inline void ext_0052b930(void* self) {
#if defined(NR2003_SERVER_FOREGROUND)
    void* cur = field<void*>(self, 0x13b3);
    void* next = field<void*>(self, 0x13b7);
    if (next != cur) {
        using CtrlFn = void(__thiscall*)(void*, void*);
        vcall<CtrlFn>(cur, 4)(cur, self);
        field<void*>(self, 0x13b3) = next;
        if (field<Word>(next, 8) != 8u) {
            field<void*>(self, 0x1b91) = next;
        }
        vcall<CtrlFn>(next, 0)(next, self);
    }
#else
    vs_raw_0052b930(self, nullptr);
#endif
}
inline Byte ext_0052be80(void* self) { return field<Byte>(self, 0x16b7); }
inline Byte ext_0052be90(void* self) { return field<Byte>(self, 0x16b8); }
inline void ext_0052bea0(void* self, std::int32_t flag) {
    field<Word>(self, 0x16ba) |= (1u << (flag & 31));
}
inline void ext_0052bec0(void* self, std::int32_t flag) {
    field<Word>(self, 0x16ba) &= ~(1u << (flag & 31));
}
// Stock Main 0x0052C0A0 -> 0x00536690 -> PitLaneMap::contains_entry_00536760
// (Server 0x0052BBB0 -> 0x005361A0 -> test_track_range_point_00536270).
inline Byte ext_0052c0a0(void* self) {
    float pos[3] = {};
    void* stage = field<void*>(self, 0x13a3);
    using PosFn = void(__thiscall*)(void*, void*, float*, float*, float*);
    vcall<PosFn>(stage, 0x10)(stage, self, &pos[0], &pos[1], &pos[2]);
    void* pose = field<void*>(self, 0x5ae);
    if (pose == nullptr) {
        return 0;
    }
    void* const pit_map = state_ptr(0x00bdbd98);
    const std::int32_t total = field<std::int32_t>(pit_map, 0x04);
    std::int32_t best_idx = -1;
    float best_dist_sq = 10.0f; // stock 0x41200000
    for (std::int32_t i = 0; i < total; ++i) {
        const auto* stall = static_cast<const float*>(vs_raw_00536280(pit_map, nullptr, i));
        const float ds = ext_00516d3a(stall[0], pos[0]);
        const float dd = stall[1] - pos[1];
        const float dist_sq = ds * ds + dd * dd;
        if (dist_sq < best_dist_sq) {
            best_dist_sq = dist_sq;
            best_idx = i;
            if (dist_sq < 1.0f) { // stock 0x006E97D8
                break;
            }
        }
    }
    const std::int32_t query_idx = (best_idx < 0) ? -5000 : best_idx; // stock 0xFFFFEC78 at 0x00536749
#if defined(NR2003_SERVER_FOREGROUND)
    return vs_raw_00536270(pit_map, nullptr, pose, pos, query_idx, nullptr);
#else
    return nr::physics::pit_lane_map_00bdbd98.contains_entry_00536760(
        pose, pos, query_idx, nullptr);
#endif
}
inline Byte ext_0052f2c0(float s, float start_s, float end_s) {
    return vs_raw_0052f2c0(s, start_s, end_s) ? 1 : 0;
}
inline void ext_0052f7d0(void* self) { vs_raw_0052f7d0(self, nullptr); }
inline void* ext_00531820(std::int32_t mode, void* a, void* b) {
    const std::int32_t code = mode + (field<float>(a, 0x1886) > field<float>(b, 0x1886) ? 1 : 0);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(code));
}
// 005319C0 / 005314D0: neighbor_edge_code
inline void* ext_005319c0(std::int32_t base, void* car, void* neighbor) {
    auto refresh_cache = [&](void* target, void* owner) {
        using PathFn = void*(__thiscall*)(void*, void*);
        void* ctrl = field<void*>(owner, 0x13b3);
        void* path = vcall<PathFn>(ctrl, 0x4c)(ctrl, owner);
        if (path == field<void*>(target, 0x1bce)) return;
        field<void*>(target, 0x1bce) = path;
#if defined(NR2003_SERVER_FOREGROUND)
        const float long_lookahead = nr2003::server::coefficient_records_00749ad8[91].value;
        const float lat_lookahead = nr2003::server::coefficient_records_00749ad8[92].value;
#else
        const float long_lookahead = nr::physics::coefficient_records_0074aa70[91].value;
        const float lat_lookahead = nr::physics::coefficient_records_0074aa70[92].value;
#endif
        const float wrapped = ext_0051700a(
            field<float>(target, 0x186a) + field<float>(target, 0x1872) * long_lookahead);
        const float sample = state_var<float>(0x00bd79d0u) * wrapped;
        const std::int32_t row_idx = static_cast<std::int32_t>(std::lrintf(sample));
        const float lat = field<float>(target, 0x1886) + field<float>(target, 0x188a) * lat_lookahead;
        using LimFn = void(__thiscall*)(void*, void*, void*, void*, std::int32_t, float);
        vcall<LimFn>(path, 0x10)(path, owner, static_cast<Byte*>(target) + 0x1bd2,
                                 static_cast<Byte*>(target) + 0x1bd6, row_idx, lat);
    };
    refresh_cache(neighbor, car);
    const float n_width = field<float>(neighbor, 0x1bd6) - field<float>(neighbor, 0x1bd2);
    refresh_cache(car, car);
    const float c_width = field<float>(car, 0x1bd6) - field<float>(car, 0x1bd2);
    const std::int32_t code = base + (c_width > n_width ? 1 : 0);
    return reinterpret_cast<void*>(static_cast<std::uintptr_t>(code));
}
inline Byte ext_00535410(void* car) {
    void* p = field<void*>(car, 0x5ae);
    if (p == nullptr) return 0;
    const Word m = field<Word>(p, 0x50);
    return (m == 2u || m == 4u) ? 1 : 0;
}
inline Byte ext_00535440(void* car) {
    void* p = field<void*>(car, 0x5ae);
    return (p != nullptr && field<Word>(p, 0x50) == 5u) ? 1 : 0;
}
inline Byte ext_00535490(void* car) {
    void* p = field<void*>(car, 0x5ae);
    return (p != nullptr && field<Word>(p, 0x50) == 1u) ? 1 : 0;
}
inline void* ext_00536280(void* self, std::int32_t idx) { return vs_raw_00536280(self, nullptr, idx); }
inline void* ext_00538ab0() { return vs_raw_00538ab0(); }
inline void* ext_00538ac0() { return vs_raw_00538ac0(); }
inline void* ext_00538ad0() { return state_var<void*>(0x00be0e30); }
inline void* ext_00538ae0() { return vs_raw_00538ae0(); }
inline void* ext_0053d5d0(void* self, void* out_buf) {
    *static_cast<std::uint16_t*>(out_buf) = field<std::uint16_t>(self, 0xc9);
    return out_buf;
}
// 005417D0 / 005412E0: reset lap history buffers
inline void ext_005417d0(void*, void* car) {
    auto reset_hist = [](Byte* h) {
        field<Word>(h, 0x00) = 0xde7ad7e3u;
        field<Word>(h, 0x04) = 0x71c33234u;
        field<Word>(h, 0x08) = 0;
        field<Word>(h, 0x0c) = 0;
        field<Word>(h, 0x10) = 0;
        field<Word>(h, 0x14) = 0;
        field<Word>(h, 0x18) = 0;
        for (int i = 0; i < 6; ++i) {
            Byte* slot = h + 0x1c + i * 0x19;
            field<Word>(slot, 0) = 0;
            field<Word>(slot, 4) = 0xbff00000u;
            field<Word>(slot, 8) = 0;
            field<Word>(slot, 12) = 0x3ff00000u;
        }
    };
    Byte* c = static_cast<Byte*>(car);
    c[0x1fb5] = 0;
    c[0x1fb6] = 0;
    c[0x1fb7] = 0;
    c[0x1fb8] = 0;
    reset_hist(c + 0x1f03);
    reset_hist(c + 0x1e51);
    Byte* h3 = c + 0x1d9f;
    std::memmove(h3 + 0x1c, h3 + 0x35, 0x7d);
    std::int32_t cnt = field<std::int32_t>(h3, 0x18) - 1;
    field<std::int32_t>(h3, 0x18) = cnt < 0 ? 0 : cnt;
    field<Word>(h3, 0x99) = 0;
    field<Word>(h3, 0x9d) = 0xbff00000u;
    field<Word>(h3, 0xa1) = 0;
    field<Word>(h3, 0xa5) = 0x3ff00000u;
}
inline std::int32_t ext_005443c0(void* self, std::int32_t idx = 0) {
    return vs_raw_005443c0(self, nullptr, idx);
}
inline void* ext_00544bf0() { return vs_raw_00544bf0(); }
inline Word ext_00546840() { return vs_raw_00546840(); }
inline void ext_005a02b0(void* self, std::int32_t car_idx, void* a2, Word a3, Word a4) {
    vs_raw_005a02b0(self, nullptr, static_cast<Word>(car_idx), a2, a3, a4);
}
inline double ext_005f56b0(std::int32_t arg) {
    return vs_raw_005f56b0(static_cast<Word>(arg));
}
inline void ext_005f5890(void* lock) { vs_raw_005f5890(lock); }
inline void ext_005f58a0(void* lock) { vs_raw_005f58a0(lock); }
inline void ext_005f5a30(void* a1, void* a2) {
#if defined(NR2003_SERVER_FOREGROUND)
    std::memcpy(a1, a2, 12);
    std::memcpy(static_cast<Byte*>(a1) + 0x98, a2, 12);
#else
    vs_raw_005f5a30(a1, a2);
#endif
}
inline void ext_005f5a60(void* a1, void* a2) {
#if defined(NR2003_SERVER_FOREGROUND)
    Byte* base = static_cast<Byte*>(a1) + 0x58;
    const float* q = static_cast<const float*>(a2);
    std::memcpy(base + 0x24, q, 16);
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    float* m = reinterpret_cast<float*>(base);
    m[0] = 1.0f - 2.0f * (y * y + z * z);
    m[1] = 2.0f * (x * y - w * z);
    m[2] = 2.0f * (x * z + w * y);
    m[3] = 2.0f * (x * y + w * z);
    m[4] = 1.0f - 2.0f * (x * x + z * z);
    m[5] = 2.0f * (y * z - w * x);
    m[6] = 2.0f * (x * z - w * y);
    m[7] = 2.0f * (y * z + w * x);
    m[8] = 1.0f - 2.0f * (x * x + y * y);
#else
    vs_raw_005f5a60(a1, a2);
#endif
}
inline void ext_005f5ac0(void* a1, void* a2, void* a3) {
    vs_raw_005f5ac0(static_cast<Word>(reinterpret_cast<std::uintptr_t>(a1)), a2, a3);
}
inline void ext_005f60c0(void* body, float dt) {
#if defined(NR2003_SERVER_FOREGROUND)
    Byte* c = static_cast<Byte*>(body);
    for (int i = 0; i < 3; ++i) {
        field<float>(c, 0x13c + i * 4) = field<float>(c, 0x130 + i * 4) + field<float>(c, 0x160 + i * 4) * dt;
        field<float>(c, 0x154 + i * 4) = field<float>(c, 0x148 + i * 4) + field<float>(c, 0x16c + i * 4) * dt;
        field<float>(c, 0x098 + i * 4) = field<float>(c, 0x000 + i * 4) + field<float>(c, 0x00c + i * 4) * dt;
        field<float>(c, 0x0a4 + i * 4) = field<float>(c, 0x188) * field<float>(c, 0x13c + i * 4);
        field<float>(c, 0x160 + i * 4) = 0.0f;
        field<float>(c, 0x16c + i * 4) = 0.0f;
    }
#else
    vs_raw_005f60c0(body, float_bits(dt));
#endif
}
inline void ext_005f6320(void* body, float dt) {
#if defined(NR2003_SERVER_FOREGROUND)
    const float h = dt * 0.5f;
    Byte* c = static_cast<Byte*>(body);
    for (int i = 0; i < 3; ++i) {
        field<float>(c, 0x13c + i * 4) = field<float>(c, 0x130 + i * 4) + field<float>(c, 0x160 + i * 4) * h;
        field<float>(c, 0x154 + i * 4) = field<float>(c, 0x148 + i * 4) + field<float>(c, 0x16c + i * 4) * h;
        field<float>(c, 0x098 + i * 4) = field<float>(c, 0x000 + i * 4) + (field<float>(c, 0x00c + i * 4) + field<float>(c, 0x0a4 + i * 4)) * h;
        field<float>(c, 0x0a4 + i * 4) = field<float>(c, 0x188) * field<float>(c, 0x13c + i * 4);
        field<float>(c, 0x160 + i * 4) = 0.0f;
        field<float>(c, 0x16c + i * 4) = 0.0f;
    }
#else
    vs_raw_005f6320(body, float_bits(dt));
#endif
}
inline void ext_005f74c0(void* a1, void* a2, void* a3, void* a4) {
    vs_raw_005f74c0(a1, a2, a3, a4);
}
#define ext_006c4f81 vs_raw_006c4f81

// Inner helpers for sub_motion / sub_aux / mot2 / aux2.
inline std::int32_t sub_ext_0040ecf0() { return vs_raw_0040ecf0(); }
inline float sub_ext_00410a90(void* obj, float arg) { return vs_raw_00410a90(obj, arg); }
inline float sub_ext_00410ae0(void* obj, float arg) { return vs_raw_00410ae0(obj, arg); }
inline float sub_ext_0050a170(float arg) { return vs_raw_0050a170(arg); }
inline float sub_ext_0050a1b0(float arg) { return vs_raw_0050a1b0(arg); }
inline float sub_ext_0050a1f0(float arg) { return vs_raw_0050a1f0(arg); }
inline float sub_ext_005100c0(std::int32_t surface_id) { return vs_raw_005100c0(static_cast<Word>(surface_id)); }
inline Byte sub_ext_0051f7f0(void* car) { return vs_raw_0051f7f0(static_cast<Byte*>(car)); }
// 0051F8D0 / 0051F3E0: yaw-adjusted lateral grip factor.
inline float sub_ext_0051f8d0(void* car) {
    const float yaw_norm = static_cast<float>(static_cast<double>(field<float>(car, 0x197e)) * 1.2732395447351628);
    float scale = 1.0f;
    if (field<Word>(car, 0x1d1a) != 0x3f800000u) {
        scale = field<float>(car, 0x1d1a) + state_var<float>(0x0074ad08) * yaw_norm;
    }
    if (field<Word>(car, 0x1d1e) != 0x3f800000u) {
        scale *= field<float>(car, 0x1d1e) - state_var<float>(0x0074ad08) * yaw_norm;
    }
    if (field<Word>(car, 0x1cfe) != 0x3f800000u) {
        scale *= field<float>(car, 0x1cfe) + state_var<float>(0x0074ad68) * yaw_norm;
    }
    if (field<Word>(car, 0x1d02) != 0x3f800000u) {
        scale *= field<float>(car, 0x1d02) - state_var<float>(0x0074ad68) * yaw_norm;
    }
    field<float>(car, 0x1d56) = scale;
    const float grip = field<float>(car, 0x1cfa) * field<float>(car, 0x1a86) * scale;
    return grip < 0.25f ? 0.25f : grip;
}
inline void sub_ext_0051db70(void* car) { vs_raw_0051db70(static_cast<Byte*>(car)); }
inline void sub_ext_0051dc10(void* car) { vs_raw_0051dc10(static_cast<Byte*>(car)); }
inline Word sub_ext_0051dd90(void* car, Byte flag) {
    return vs_raw_0051dd90(static_cast<Byte*>(car), static_cast<Word>(flag));
}
inline float* sub_ext_00557d60(void* self, std::int32_t idx) {
    return &field<float>(self, static_cast<std::size_t>(idx) * 4u);
}
inline void* sub_ext_00567610(std::int32_t car_idx) { return vs_raw_00567610(car_idx); }
inline std::int32_t sub_ext_006c5bf8() { return std::rand(); }
inline Byte sub_ext_00401bc0(void* car) {
    const std::int32_t m = ext_00509b60(-1);
    if (m >= 2) {
        if (ext_00509b60(-1) != 2 || field<std::int32_t>(car, 0x1b0a) <= 0) {
            return 0;
        }
    }
    field<Word>(car, 0x18fe) = 0;
    field<Word>(car, 0x1906) = 0;
    field<Word>(car, 0x1902) = 0;
    return 1;
}
inline float sub_ext_0051f0a0(float x) {
    if (x >= 1.0f) return 3.0f;
    if (x < 0.0f) return -sub_ext_0051f0a0(-x);
    return static_cast<float>(3.0 - std::pow(static_cast<double>((1.0f - x) * 27.0f), 1.0 / 3.0));
}
inline void sub_ext_0051a870(void* self, float* out, float throttle, float rpm) {
#if defined(NR2003_SERVER_FOREGROUND)
    if (self == nullptr || out == nullptr)
        return;
    auto eval_curve = [](const Byte* tbl, float x) -> float {
        const float x_min = field<float>(tbl, 0);
        const float inv_step = field<float>(tbl, 4);
        const std::int32_t max_idx = field<std::int32_t>(tbl, 8);
        const float scaled = (x - x_min) * inv_step;
        std::int32_t idx = static_cast<std::int32_t>(std::floor(scaled));
        float base_idx = 0.0f;
        if (idx < 0) {
            idx = 0;
            base_idx = 0.0f;
        } else if (idx > max_idx) {
            idx = max_idx;
            base_idx = static_cast<float>(max_idx);
        } else {
            base_idx = static_cast<float>(idx);
        }
        const float frac = scaled - base_idx;
        const float y0 = field<float>(tbl, 0x0cu + static_cast<std::size_t>(idx) * 4u);
        const float y1 = field<float>(tbl, 0x10u + static_cast<std::size_t>(idx) * 4u);
        return y0 + (y1 - y0) * frac;
    };
    auto* const base = static_cast<Byte*>(self);
    const float clamped_input = (rpm < 0.0f) ? 0.0f : rpm;
    field<float>(base, 0x484) = clamped_input;
    const float weight = (field<float>(base, 0x550) > 0.0f) ? 0.0f : throttle;
    field<float>(base, 0x488) = weight;
    const float scale_554 = field<float>(base, 0x554);
    const float first_curve = eval_curve(base + 0x10, clamped_input) * scale_554;
    field<float>(base, 0x48c) = first_curve;
    constexpr float prep_limit = 1000.0f;
    constexpr float query_scale = 65.0f;
    const float denom = (rpm < prep_limit) ? prep_limit : rpm;
    const double penalty = (static_cast<double>(prep_limit) / static_cast<double>(denom)) *
                           static_cast<double>(scale_554) * static_cast<double>(query_scale);
    const double adjusted = static_cast<double>(first_curve) - penalty;
    const float clamped_adjusted = (adjusted < 0.0) ? 0.0f : static_cast<float>(adjusted);
    field<float>(base, 0x48c) =
        static_cast<float>(static_cast<double>(clamped_adjusted) * static_cast<double>(weight) + penalty);
    float second_value = eval_curve(base + 0x224, field<float>(base, 0x484));
    const float bias_560 = field<float>(base, 0x560);
    if (bias_560 > 0.0f)
        second_value += bias_560;
    if (rpm < 0.0f)
        second_value = -second_value;
    field<float>(base, 0x490) = second_value;
    *out = field<float>(base, 0x48c) - second_value;
#else
    vs_raw_0051a870(self, nullptr, out, float_bits(throttle), float_bits(rpm));
#endif
}
inline void* sub_ext_00538b20() { return vs_raw_00538b20(); }
inline void* sub_ext_00538b40() {
#if defined(NR2003_SERVER_FOREGROUND)
    return state_var<void*>(0x00be0e48);
#else
    return vs_raw_00538b40();
#endif
}
inline void sub_ext_005500b0(Byte flag) { vs_raw_005500b0(flag); }
inline std::int32_t sub_ext_00567280() {
#if defined(NR2003_SERVER_FOREGROUND)
    return 0;
#else
    return vs_raw_00567280();
#endif
}
inline std::int32_t sub_ext_005672e0() {
#if defined(NR2003_SERVER_FOREGROUND)
    return 0;
#else
    return vs_raw_005672e0();
#endif
}
inline std::int32_t sub_ext_005f7c50() { return vs_raw_005f7c50(); }
inline void sub_ext_00520170(void* self) {
#if defined(NR2003_SERVER_FOREGROUND)
    (void)self;
#else
    vs_raw_00520170(self, nullptr);
#endif
}
inline Byte sub_ext_00520f40(void* self) {
#if defined(NR2003_SERVER_FOREGROUND)
    return vs_raw_00520a50(self, nullptr) ? 1 : 0;
#else
    return vs_raw_00520f40(self, nullptr);
#endif
}
inline void sub_ext_005215c0(void* self) {
#if defined(NR2003_SERVER_FOREGROUND)
    (void)self;
#else
    vs_raw_005215c0(self, nullptr);
#endif
}
inline void sub_ext_00521950(void* self) {
#if defined(NR2003_SERVER_FOREGROUND)
    (void)self;
#else
    vs_raw_00521950(self, nullptr);
#endif
}
inline void sub_ext_00521ee0(void* self, Byte flag) {
#if defined(NR2003_SERVER_FOREGROUND)
    field<Byte>(self, 0xfc) = flag;
#else
    vs_raw_00521ee0(self, nullptr, flag);
#endif
}
inline void sub_ext_00521fe0(void* self) { vs_raw_00521fe0(self, nullptr); }
inline void sub_ext_00522320(void* self) {
#if defined(NR2003_SERVER_FOREGROUND)
    field<Word>(self, 0x93) = 0;
#else
    vs_raw_00522320(self, nullptr);
#endif
}
inline void sub_ext_005234b0(void* self, Byte a, Byte b) {
#if defined(NR2003_SERVER_FOREGROUND)
    (void)b;
    if (field<Byte>(self, 0xfc) != 0) field<Byte>(self, 0xd2) = a;
#else
    vs_raw_005234b0(self, nullptr, a, b);
#endif
}
inline void sub_ext_00523520(void* self, Byte a, Byte b) {
#if defined(NR2003_SERVER_FOREGROUND)
    (void)b;
    if (field<Byte>(self, 0xfc) != 0) field<Byte>(self, 0xd3) = a;
#else
    vs_raw_00523520(self, nullptr, a, b);
#endif
}
inline void sub_ext_00523ac0(void* self, void* dst) {
#if defined(NR2003_SERVER_FOREGROUND)
    std::memcpy(dst, static_cast<Byte*>(self) + 0x93, 4);
#else
    vs_raw_00523ac0(self, nullptr, dst);
#endif
}
inline void sub_ext_00523b00(void* self, void* dst, std::int32_t idx, Byte flag) {
    vs_raw_00523b00(self, nullptr, dst, static_cast<Word>(idx), flag);
}
inline Byte sub_ext_0053b6a0(void* session, std::int32_t car_idx) {
    return static_cast<Byte>(vs_raw_0053b6a0(session, nullptr, static_cast<Word>(car_idx)));
}
inline Byte sub_ext_0053e360(void* obj) { return field<Byte>(obj, 0x2ac); }
inline void sub_ext_00540880(void*) {}

// Extra leaf helpers used by aux2.inc.
inline Byte ext_0040e780(void* self, std::int32_t idx) {
    field<std::int32_t>(self, 8) = idx;
    if (idx <= 0 || idx >= 0x54) {
        field<Word>(self, 0) = 0;
        field<Word>(self, 4) = 0;
        return 0;
    }
    const Word start_fn = kCrewTable_0071f580[idx * 2];
    const Word update_fn = kCrewTable_0071f580[idx * 2 + 1];
    field<Word>(self, 0) = start_fn;
    field<Word>(self, 4) = update_fn;
    if (start_fn == 0 && update_fn == 0) {
        return 0;
    }
    return 1;
}
inline std::int32_t ext_0040ece0(void*) { return 0x27; }
inline void ext_0040ed00(void*) { state_var<Word>(0x00898f37) = 0; }
inline void ext_0040ed10(void*) { state_var<Word>(0x00898f37) = 1; }
inline void ext_0040ed70(void*) { state_var<Byte>(0x00898f52) = 1; }
inline void ext_0040eed0(void*) {}
inline void ext_0040f620(void*) {}
// M=0x00520030 -> 0x0051FDA0: stores &kCrewSeqTable_006ec5a8[a] (pointer to
// sequence pointer, NOT raw integer a) in slot[0] and b in slot[4].
inline void ext_00520030(void* self, std::int32_t a, std::int32_t b) {
    std::int32_t idx = field<std::int32_t>(self, 0x6a);
    Byte* slot = static_cast<Byte*>(self) + 0x6e + idx * 8;
    const std::int32_t clamped = (a >= 0 && a < 62) ? a : 0;
    field<const void*>(slot, 0) = &kCrewSeqTable_006ec5a8[clamped];
    field<std::int32_t>(slot, 4) = b;
    field<std::int32_t>(self, 0x6a) = (idx + 1) % 10;
}
inline void ext_00520260(void* self) {
#if defined(NR2003_SERVER_FOREGROUND)
    field<Byte>(self, 9) = 1;
#else
    vs_raw_00520260(self, nullptr);
#endif
}
inline Byte ext_00520e50(void* self) { return vs_raw_00520e50(self, nullptr); }
inline float ext_00520fb0(void* self) { return static_cast<float>(vs_raw_00520fb0(self, nullptr)); }
inline void ext_00521ee0(void* self, std::int32_t flag) { sub_ext_00521ee0(self, static_cast<Byte>(flag)); }
inline std::int32_t ext_00548b90(void* ptr, std::int32_t idx) {
    return static_cast<std::int32_t>((field<std::uint16_t>(ptr, 2) & 0xfffu) >> ((idx & 15) * 2)) & 3;
}
inline Byte ext_00523450(void* self) {
    void* obj = field<void*>(self, 0x89);
    using GetFn = void*(__thiscall*)(void*);
    void* dmg = vcall<GetFn>(obj, 4)(obj);
    for (std::int32_t i = 0; i < 4; ++i) {
        if (field<float>(state_ptr(0x00bf3cc0) + i * 0xa39, 0) <= 0.1f) return 1;
        if (ext_00548b90(dmg, i) > 1) return 1;
    }
    return 0;
}
inline void ext_005234b0(void* self, std::int32_t a, std::int32_t b) {
    sub_ext_005234b0(self, static_cast<Byte>(a), static_cast<Byte>(b));
}
inline void ext_00523520(void* self, std::int32_t a, std::int32_t b) {
    sub_ext_00523520(self, static_cast<Byte>(a), static_cast<Byte>(b));
}
inline float ext_005361e0(void* self, std::int32_t idx) { return field<float>(ext_00536280(self, idx), 0); }
inline float ext_005361f0(void* self, std::int32_t idx) { return field<float>(ext_00536280(self, idx), 4); }
inline void* ext_00538b20() { return sub_ext_00538b20(); }
inline void* ext_00538b40() { return sub_ext_00538b40(); }
inline Byte ext_0053e360(void* obj) { return sub_ext_0053e360(obj); }
inline void ext_00540870(void*) {}
inline std::int32_t ext_005672e0() { return sub_ext_005672e0(); }

// Shared high vtable slots (Main 0051CE70..0051D1A0 / Server 0051C980..0051CCB0).
void __fastcall ai_fn_0051ce70(void* self, void*, Byte* car) {
    vs_raw_0051ce70(self, nullptr, car);
}
#if !defined(NR2003_SERVER_FOREGROUND)
// Stock Main 0x0052A450: neighbor closing/curvature distance gate used by 0x0051CFA0.
inline bool ai_distance_gate_0052a450(Byte* neighbor, Byte* car) {
    auto bits_f32 = [](Word bits) -> float {
        float v = 0.0f;
        std::memcpy(&v, &bits, sizeof(v));
        return v;
    };
    const float gap = ext_00516d3a(field<float>(car, 0x186a), field<float>(neighbor, 0x186a));
    const float adjusted = gap - bits_f32(0x40a8d91au);
    const Word neighbor_seg = field<Word>(neighbor, 0x186e);
    const Word car_seg = field<Word>(car, 0x186e);
    Byte* path = nullptr;
    float reference = 0.0f;
    if (field<Byte>(car, 0x59b) != 0) {
        void* ctrl = field<void*>(car, 0x13b3);
        using LimitFn = double(__thiscall*)(void*, Byte*, Word);
        using RatioFn = double(__thiscall*)(void*, Byte*);
        using PathFn = Byte*(__thiscall*)(void*, Byte*);
        const float limit = static_cast<float>(vcall<LimitFn>(ctrl, 0x20)(ctrl, car, neighbor_seg));
        reference = static_cast<float>(vcall<RatioFn>(ctrl, 0x34)(ctrl, car) * static_cast<double>(limit));
        ctrl = field<void*>(car, 0x13b3);
        path = vcall<PathFn>(ctrl, 0x4c)(ctrl, car);
    } else {
        path = state_ptr(0x00bd7954);
        const float limit = vs_raw_00527560(path, nullptr, car, neighbor_seg);
        Byte* rows = field<Byte*>(path, 0x0c);
        const double scale = static_cast<double>(field<float>(car, 0x1872)) /
                             static_cast<double>(field<float>(rows + car_seg * 0x1cu, 0x18));
        reference = static_cast<float>(scale * static_cast<double>(limit));
    }
    const float car_speed = field<float>(car, 0x1872);
    const float curvature = field<float>(field<Byte*>(path, 0x0c) + car_seg * 0x1cu, 0x10);
    const float curved_speed_sq = curvature * car_speed * car_speed;
    const float distance_limit = bits_f32(0x40a0cec4u);
    double weight = 0.0;
    if (!(adjusted < distance_limit)) {
        const double beyond = static_cast<double>(adjusted) - static_cast<double>(distance_limit);
        if (!(car_speed < bits_f32(0x3f6e3bcdu))) {
            weight = (static_cast<double>(bits_f32(0x3ecccccd)) / static_cast<double>(car_speed)) * beyond;
        } else {
            weight = beyond * static_cast<double>(bits_f32(0x3edc12b5u));
        }
        if (weight > 1.0) {
            weight = 1.0;
        }
    }
    const double target = (1.0 - weight) * static_cast<double>(car_speed) +
                          weight * static_cast<double>(reference);
    const float delta = static_cast<float>(target - static_cast<double>(field<float>(neighbor, 0x1872)));
    const float abs_curved = std::fabs(curved_speed_sq);
    constexpr std::uint64_t exp_scale_bits = 0xc00357a4e3c68f99ull;
    double exp_scale = 0.0;
    std::memcpy(&exp_scale, &exp_scale_bits, sizeof(exp_scale));
    const double first_power = std::pow(2.0, static_cast<double>(delta) * exp_scale);
    const double second_power = std::pow(4.0, static_cast<double>(delta) * static_cast<double>(bits_f32(0x42a12fb3u)));
    const float second_power_f = static_cast<float>(second_power);
    const double curv_weight = static_cast<double>(abs_curved) * static_cast<double>(bits_f32(0x41d39591u)) + 1.0;
    const double denom = (first_power * second_power) * curv_weight * 0.25;
    const double result = (static_cast<double>(second_power_f) / denom) * static_cast<double>(bits_f32(0x3f18d41au));
    return delta < 0.0f || result > 1.0;
}
#endif

long double __fastcall ai_fn_0051ce80(void* self, void*, Byte* car, Byte* neighbor) {
#if defined(NR2003_SERVER_FOREGROUND)
    return static_cast<long double>(vs_raw_0051ce80(self, nullptr, car, neighbor));
#else
    if (neighbor == state_var<void*>(0x00760b38)) return 0.0L;
    float distance = ext_00516d3a(field<float>(car, 0x186a), field<float>(neighbor, 0x186a));
    if (distance > 0.0f) {
        const float speed = field<float>(car, 0x1872);
        const float speed_sq = speed * speed;
        const float ratio = distance / (259.2f * speed_sq + distance);
        const float n_speed = field<float>(neighbor, 0x1872);
        const float pos_speed = n_speed > 0.0f ? n_speed : 0.0f;
        const float gap = std::fabs(field<float>(car, 0x1886) - field<float>(neighbor, 0x1886));
        const float weight = (1.0f - ratio) / speed_sq;
        return ((pos_speed * pos_speed * weight) + ratio) * distance + gap;
    }
    if (distance < -7.035336f) {
        distance += (distance + 7.035336f) * 4.0f;
    }
    const float gap = std::fabs(field<float>(car, 0x1886) - field<float>(neighbor, 0x1886));
    const float diff = field<float>(car, 0x1872) - field<float>(neighbor, 0x1872);
    return (diff * 36.0f - distance) + gap;
#endif
}
void __fastcall ai_fn_0051cf70(void* self, void*, Byte* car, Byte* neighbor) {
#if defined(NR2003_SERVER_FOREGROUND)
    vs_raw_0051cf70(self, nullptr, car, neighbor);
#else
    ext_0052a220(car, 6, ext_005319c0(9, car, neighbor), neighbor, 0.0f);
#endif
}
void __fastcall ai_fn_0051cfa0(void* self, void*, Byte* car, Byte* neighbor) {
#if defined(NR2003_SERVER_FOREGROUND)
    vs_raw_0051cfa0(self, nullptr, car, neighbor);
#else
    if (nr2003::core::track_pair_notify_gate_0052a860(car, neighbor) != 0) {
        ext_0052a220(car, 6, ext_005319c0(9, car, neighbor), neighbor, 0.0f);
        return;
    }
    if (field<float>(neighbor, 0x1872) + 0.024815999f < field<float>(car, 0x1872)) {
        ext_0052a220(car, 4, nullptr, neighbor, 0.0f);
    } else if (ext_00516d3a(field<float>(car, 0x186a), field<float>(neighbor, 0x186a)) > 25.0f) {
        ext_0052a220(car, 3, nullptr, neighbor, 0.0f);
    } else if (ai_distance_gate_0052a450(neighbor, car)) {
        ext_0052a220(car, 4, nullptr, neighbor, 0.0f);
    } else {
        const float dist = ext_00516d3a(field<float>(car, 0x186a), field<float>(neighbor, 0x186a));
        void* code = dist > 6.0f ? ext_005319c0(9, car, neighbor) : ext_00531820(7, car, neighbor);
        ext_0052a220(car, 4, code, neighbor, 0.0f);
    }
#endif
}
void __fastcall ai_fn_0051d080(void* self, void*, Byte* car, Byte* neighbor) {
#if defined(NR2003_SERVER_FOREGROUND)
    vs_raw_0051d080(self, nullptr, car, neighbor);
#else
    const float dist = ext_00516d3a(field<float>(neighbor, 0x186a), field<float>(car, 0x186a));
    void* code = dist > 6.0f ? nullptr : ext_00531820(5, car, neighbor);
    ext_0052a220(car, 1, code, neighbor, 0.0f);
#endif
}
void __fastcall ai_fn_0051d0d0(void* self, void*, Byte* car, Byte* neighbor) {
#if defined(NR2003_SERVER_FOREGROUND)
    vs_raw_0051d0d0(self, nullptr, car, neighbor);
#else
    ext_0052a220(car, 2, nullptr, neighbor, 0.0f);
#endif
}
Word __fastcall ai_fn_0051d0f0(void*, void*, Byte* car) {
    void* ctrl = field<void*>(car, 0x13b3);
    using RatioFn = double(__thiscall*)(void*, Byte*);
    const double ratio = vcall<RatioFn>(ctrl, 0x34)(ctrl, car);
    return (ratio < 0.75 || (field<Word>(car, 0x139f) & 0x200u) != 0) ? 1u : 0u;
}
Word __fastcall ai_fn_0051d130(void*, void*, Byte* car) {
    void* ctrl = field<void*>(car, 0x13b3);
    using RatioFn = double(__thiscall*)(void*, Byte*);
    const double ratio = vcall<RatioFn>(ctrl, 0x34)(ctrl, car);
    const double limit = state_var<Word>(0x00bdbd00) == 5u ? 0.2 : 0.4;
    return (field<Word>(field<void*>(car, 0x5ae), 0x50) == 1u && ratio < limit) ? 1u : 0u;
}
Byte __fastcall ai_fn_0051d190(void*, void*, Word, Word, Word, Byte* out) {
    if (out != nullptr) *out = 0;
    return 1;
}
Byte __fastcall ai_fn_0051d1a0(void*, void*, Word, Word, Word) { return 0; }

// 00408180
Byte __cdecl ai_fn_00408180(void* vehicle, void* target) {
    Byte* next_link = field<Byte*>(vehicle, 4);
    Byte* cur = next_link != nullptr ? next_link - 4 : nullptr;
    void* my_lane = field<void*>(vehicle, 0x5ae);
    if (my_lane == nullptr) {
        return 0;
    }
    while (cur != nullptr && cur != vehicle && cur != target) {
        void* cur_lane = field<void*>(cur, 0x5ae);
        if (cur_lane != nullptr && field<Word>(my_lane, 0x50) == field<Word>(cur_lane, 0x50)) {
            return 1;
        }
        Byte* link = field<Byte*>(cur, 4);
        cur = link != nullptr ? link - 4 : nullptr;
    }
    return 0;
}

// --- Motion & auxiliary inner helpers ---
// Recovered AI vehicle motion helper functions (mot2).
// Addresses recorded as Main (NR2003.exe) / Server (server.exe).

// Main: 0x0051f860, Server: 0x0051f370
inline void sub_ext_0051f860(void* car, float* out1, float* out2) {
    void* obj = field<void*>(car, 0x5ae);
    if (obj == nullptr) {
        *out1 = 0.0f;
        *out2 = 0.0f;
        return;
    }
    constexpr float kInv36 = 0.027777778f;  // 0x006efe48 (0x3ce38e39)
    const float g50 = state_var<float>(0x00e0bb50);
    const float g54 = state_var<float>(0x00e0bb54);
    const float f34 = field<float>(obj, 0x34);
    const float f38 = field<float>(obj, 0x38);
    *out1 = (g54 * f38 + g50 * f34) * kInv36;
    *out2 = (g54 * f34 - g50 * f38) * kInv36;
}

// Main: 0x0051ef60, Server: 0x0051ea70
inline void sub_ext_0051ef60(void* car) {
    const float pos = field<float>(car, 0x18b6);
    const float limit = field<float>(car, 0x1af2);
    if (pos > limit) {
        field<float>(car, 0x18be) = field<float>(car, 0x1ad6);
    } else {
        field<float>(car, 0x18be) =
            (limit - pos) * field<float>(car, 0x18c2) +
            field<float>(car, 0x18c6) * field<float>(car, 0x18ba) +
            field<float>(car, 0x1ad6);
    }
    const float accel = field<float>(car, 0x18be);
    const float vel = field<float>(car, 0x18ba);
    field<float>(car, 0x18b6) = accel * 0.5f + vel + pos;
    field<float>(car, 0x18ba) = accel + vel;
}

// Main: 0x0051f110, Server: 0x0051ec20
inline float sub_ext_0051f110(void* car) {
    float target_d = 0.0f;
    float slope = 0.0f;
    float curvature = 0.0f;
    void* ctrl = field<void*>(car, 0x13b3);
    using QueryFn = void(__thiscall*)(void*, void*, float*, float*, float*);
    vcall<QueryFn>(ctrl, 0x28)(ctrl, car, &target_d, &slope, &curvature);

    const float speed = field<float>(car, 0x1872);
    const float target_vd = slope * speed;
    const float ff_accel = speed * speed * curvature;
    const float err = target_d - field<float>(car, 0x1886);
    const float abs_err = std::fabs(err);

    void* const player_car = state_var<void*>(0x00760b38);
    ctrl = field<void*>(car, 0x13b3);
    using TauFn = float(__thiscall*)(void*, void*);
    float tau = vcall<TauFn>(ctrl, 0x44)(ctrl, car);
    if (car != player_car) {
        const double decay = std::pow(2.0, static_cast<double>(abs_err) * -0.2);
        tau *= static_cast<float>(decay + static_cast<double>(abs_err * 0.12f));
    }

    // Stock CRT initializers 0x0051D950 / 0x0051D980 compute the AI lateral PD gains
    // from damping ratio zeta = 0.82f (0x006F4980 = 0x3F51EB85).
    if (state_var<float>(0x00bcf854) == 0.0f) {
        state_var<float>(0x00bcf83c) = 0.6724f;      // zeta^2
        state_var<float>(0x00bcf82c) = 0.5723635f;   // sqrt(1 - zeta^2)
        state_var<float>(0x00bcf854) = 7.53174925f;  // pi^2 / (4*(1 - zeta^2)), 0x40F1040B
        state_var<float>(0x00bcf850) = 4.50082254f;  // (zeta*pi) / sqrt(1 - zeta^2), 0x409006BD
    }

    const float inv_tau = 1.0f / tau;
    const std::int32_t mode = field<std::int32_t>(field<void*>(car, 0x13b3), 8);
    float kp = state_var<float>(0x00bcf854) * inv_tau * inv_tau;
    float kd = state_var<float>(0x00bcf850) * inv_tau;

    if (mode == 0 || mode == 1) {
        const float vd = field<float>(car, 0x188a);
        if ((vd > 0.0f && err < 0.0f) || (vd < 0.0f && err > 0.0f)) {
            kd += kd;
        }
        if (car != state_var<void*>(0x00760b38)) {
            const float abs_dv = std::fabs(target_vd - field<float>(car, 0x188a));
            float scale_p = 72.0f * abs_dv + 4.0f * abs_err;
            if (scale_p > 5.0f) {
                scale_p = 5.0f;
            } else if (scale_p < 1.0f) {
                scale_p = 1.0f;
            }
            kp *= scale_p;

            float near_weight = (2.0f - abs_err) * 2.0f + 1.0f;
            if (near_weight < 1.0f) {
                near_weight = 1.0f;
            }
            float scale_d = abs_dv * near_weight * 72.0f;
            if (scale_d > 10.0f) {
                scale_d = 10.0f;
            } else if (scale_d < 1.0f) {
                scale_d = 1.0f;
            }
            kd *= scale_d;
        }
    }

    const float fb_accel = (target_vd - field<float>(car, 0x188a)) * kd + kp * err;
    field<float>(car, 0x1892) = fb_accel;
    return fb_accel + ff_accel;
}

// Main: 0x0051f340, Server: 0x0051ee50
inline float sub_ext_0051f340(void* car) {
    const float neg_grip = -field<float>(car, 0x1972);
    field<float>(car, 0x189a) = neg_grip;

    float target_speed = 0.0f;
    void* ctrl = field<void*>(car, 0x13b3);
    using SpeedFn = void(__thiscall*)(void*, void*, float*);
    vcall<SpeedFn>(ctrl, 0x2c)(ctrl, car, &target_speed);

    field<float>(car, 0x1896) = field<float>(car, 0x189a);
    const float accel = (target_speed - field<float>(car, 0x1872)) * 0.33333334f;  // 0x006f49d0 (0x3eaaaaab)
    field<float>(car, 0x1952) = accel;
    return accel;
}

// Main: 0x0051f440, Server: 0x0051ef50
inline void sub_ext_0051f440(void* car) {
    const float v = field<float>(car, 0x1862);
    const float f1972 = field<float>(car, 0x1972);
    const float v2_02 = v * v * 0.2f;
    float max_lat = (v2_02 < f1972) ? v2_02 : f1972;

    float clamped_lat = field<float>(car, 0x195a);
    if (clamped_lat < -max_lat) {
        clamped_lat = -max_lat;
    } else if (clamped_lat > max_lat) {
        clamped_lat = max_lat;
    }
    const float ratio_lat = clamped_lat / f1972;

    const float abs_199e = std::fabs(field<float>(car, 0x199e));
    const float inv_1972 = 1.0f / f1972;
    float dscale = 1.0f - abs_199e * inv_1972 * 0.5f;
    if (dscale < 0.5f) {
        dscale = 0.5f;
    }

    const float grip_raw = state_var<float>(0x0074ac00) * field<float>(car, 0x1af6);  // 0x0074ac00
    const float grip_clamped = (grip_raw < 0.4f) ? grip_raw : 0.4f;
    float slip_term = inv_1972 * grip_clamped * field<float>(car, 0x197e);

    const float speed = field<float>(car, 0x1872);
    if (speed < 0.37224f) {  // 0x006f4994 (0x3ebe963e)
        slip_term = 0.0f;
    } else if (speed < 0.6204f) {  // 0x006f49e4 (0x3f1ed289)
        slip_term = (speed - 0.37224f) * slip_term * 4.029658f;  // 0x006f49e0 (0x4080f2f6)
    }

    const float control_angle = state_var<float>(0x0074aab0);
    const float abs_slip = std::fabs(slip_term);
    if (abs_slip > control_angle) {  // 0x0074aab0
        const float excess = abs_slip - control_angle;
        const float wear = (field<float>(car, 0x176e) + field<float>(car, 0x1702)) * 0.25f;
        const float num = 0.85f - 0.15f * wear;
        const float denom = 1.0f + (1.0f - 0.5f * wear) * state_var<float>(0x0074aac8) * excess * excess * excess;
        const float factor = num / denom + (wear + 1.0f) * 0.15f;
        dscale *= factor;
    }

    float target_slip = (f1972 / grip_raw) * sub_ext_0051f0a0(ratio_lat);
    const float max_slip = (1.1f / grip_clamped) * f1972 * control_angle;
    if (target_slip < 0.0f) {
        if (target_slip < -max_slip) {
            target_slip = -max_slip;
        }
    } else if (target_slip > 0.0f) {
        if (target_slip > max_slip) {
            target_slip = max_slip;
        }
    }

    float yaw_target = 0.0f;
    if (ext_004fff80(field<void*>(car, 0x21e8)) + 0.06204f < v) {  // 0x006ea450 (0x3d7e1da8)
        const float inv_v = 1.0f / v;
        yaw_target = inv_v * field<float>(car, 0x188e);
        max_lat = inv_v * max_lat;
    } else if (v > 1.0e-5f) {  // 0x006ea480 (0x3727c5ac)
        const float inv_v = 1.0f / v;
        yaw_target = inv_v * clamped_lat;
        max_lat = inv_v * max_lat;
    } else {
        yaw_target = 0.0f;
        max_lat = 0.0f;
    }

    const float delta_yaw =
        (target_slip - field<float>(car, 0x197e)) * (state_var<float>(0x0074aa80) * dscale) +  // 0x0074aa80
        (yaw_target - field<float>(car, 0x18ae)) * (state_var<float>(0x0074aa98) * dscale);    // 0x0074aa98
    field<float>(car, 0x18b2) = delta_yaw;

    if (field<float>(car, 0x1862) < 0.24816f) {  // 0x006f49d8 (0x3e7e1da8)
        const float next_yaw = delta_yaw + field<float>(car, 0x18ae);
        if (std::fabs(next_yaw) > max_lat) {
            const float sign = (next_yaw < 0.0f) ? -1.0f : 1.0f;
            field<float>(car, 0x18b2) = sign * max_lat - field<float>(car, 0x18ae);
        }
    }

    field<float>(car, 0x195a) = clamped_lat;
    field<float>(car, 0x18ae) = field<float>(car, 0x18b2) + field<float>(car, 0x18ae);
    field<float>(car, 0x1982) = (grip_raw / field<float>(car, 0x1972)) * field<float>(car, 0x197e);
}

// Main: 0x0051f030, Server: 0x0051eb40
inline float sub_ext_0051f030(float arg) {
    if (arg >= 3.0f) {
        return 1.0f;
    }
    if (arg < 0.0f) {
        return -sub_ext_0051f030(-arg);
    }
    const double cube = std::pow(static_cast<double>(3.0f - arg), 3.0);
    return 1.0f - static_cast<float>(cube) * 0.037037037f;  // 0x006f49b8 (0x3d17b426)
}

// Main: 0x0052dc70, Server: 0x0052d780
inline void sub_ext_0052dc70(void* car) {
    if (sub_ext_00401bc0(car) != 0) {
        return;
    }

    if (field<std::int32_t>(car, 0x18fa) > 0 && field<std::int32_t>(car, 0x1b26) <= 0) {
        const float rpm_drop = state_var<float>(0x0074abe8);
        const float rpm_min = state_var<float>(0x0074abd0);
        float r1 = field<float>(car, 0x1902) - rpm_drop;  // 0x0074abe8
        if (r1 <= rpm_min) {  // 0x0074abd0
            r1 = rpm_min;
        }
        field<float>(car, 0x1902) = r1;

        float r2 = field<float>(car, 0x1906) - rpm_drop;
        if (r2 <= rpm_min) {
            r2 = rpm_min;
        }
        field<float>(car, 0x1906) = r2;
        return;
    }

    if (field<std::int32_t>(car, 0x1b26) > 0) {
        field<std::int32_t>(car, 0x1b4c) = 0;
        field<Word>(car, 0x139f) |= 1u;
        field<std::int32_t>(car, 0x1b48) = 1;
        field<float>(car, 0x1b40) = 0.0f;
    }

    const std::int32_t gear = field<std::int32_t>(car, 0x18f6);
    Byte* const sub_obj = static_cast<Byte*>(car) + 0xc;
    const float gear_ratio = field<float>(sub_obj, 0x448 + static_cast<std::size_t>(gear) * 4);
    const float final_drive = field<float>(sub_obj, 0x468);
    field<float>(car, 0x1906) =
        (field<float>(car, 0x19aa) * 0.1f + 1.0f) *
        gear_ratio *
        field<float>(car, 0x187e) *
        final_drive *
        1003.2f;  // 0x006f5208 (0x447acccd)

    Word flags = field<Word>(car, 0x139f);
    if ((flags & 1u) != 0) {
        field<float>(car, 0x18fe) = 0.4f;
    } else if ((flags & 2u) != 0) {
        const std::int32_t delay = field<std::int32_t>(car, 0x1b4c) - 1;
        field<std::int32_t>(car, 0x1b4c) = delay;
        if (delay < 0) {
            float throttle = field<float>(car, 0x18fe) + 0.05f;
            if (throttle >= 0.45f) {
                throttle = 0.45f;
            }
            field<float>(car, 0x18fe) = throttle;
            if (field<float>(car, 0x1902) > 6000.0f) {
                field<Word>(car, 0x139f) = (flags & ~2u) | 4u;
            } else {
                const std::int32_t hold = field<std::int32_t>(car, 0x1b48) - 1;
                field<std::int32_t>(car, 0x1b48) = hold;
                if (hold < 0) {
                    field<Word>(car, 0x139f) = (flags & ~2u) | 4u;
                }
            }
        }
    } else if ((flags & 4u) != 0) {
        const float throttle = field<float>(car, 0x18fe) - 0.08f;
        field<float>(car, 0x18fe) = throttle;
        if (throttle < 0.05f) {
            field<float>(car, 0x18fe) = 0.05f;
            const double r1 = ext_005f56b0(0);
            field<std::int32_t>(car, 0x1b4c) += static_cast<std::int32_t>((r1 * 0.75 + 0.3) * 36.0);
            const double r2 = ext_005f56b0(0);
            field<std::int32_t>(car, 0x1b48) = static_cast<std::int32_t>((r2 * 0.3 + 0.1) * 36.0);
            field<Word>(car, 0x139f) = (field<Word>(car, 0x139f) & ~4u) | 2u;
        }
    } else if ((flags & 8u) != 0) {
        field<float>(car, 0x18fe) = 0.0f;
        field<Word>(car, 0x139f) = flags & ~8u;
    }

    const float prev_rpm = field<float>(car, 0x1902);
    float query_out = 0.0f;
    sub_ext_0051a870(sub_obj, &query_out, field<float>(car, 0x18fe), prev_rpm);
    const float step_rpm = query_out * 3.3680556f + prev_rpm;  // 0x006f51fc (0x40578e39)

    if ((field<Byte>(car, 0x139f) & 7u) != 0) {
        field<float>(car, 0x1902) = step_rpm;
    } else if (field<float>(car, 0x1b40) > 0.0f) {
        const float blend = field<float>(car, 0x1b40);
        field<float>(car, 0x1902) = (1.0f - blend) * field<float>(car, 0x1906) + step_rpm * blend;
        while (field<float>(car, 0x1902) < 5700.0f) {
            field<float>(car, 0x1902) += static_cast<float>(sub_ext_006c5bf8() % 500);
        }
        float next_blend = field<float>(car, 0x1b40) - field<float>(car, 0x1b44);
        if (next_blend < 0.0f) {
            next_blend = 0.0f;
        }
        field<float>(car, 0x1b40) = next_blend;
    } else {
        field<float>(car, 0x1902) = field<float>(car, 0x1906);
    }

    float rpm = field<float>(car, 0x1902);
    const float rpm_floor = state_var<float>(0x0074abd0);
    if (rpm < rpm_floor) {
        rpm = rpm_floor;
    }
    if (rpm > 32000.0f) {
        rpm = 32000.0f;
    }
    field<float>(car, 0x1902) = rpm;

    const std::int32_t rev_cnt = field<std::int32_t>(car, 0x1b26);
    if (rev_cnt > 0) {
        field<std::int32_t>(car, 0x1b26) = rev_cnt - 1;
        field<Word>(car, 0x139f) &= ~1u;
    }
}

// Main: 0x0051e930, Server: 0x0051e440
inline float sub_ext_0051e930(void* car) {
    if (field<float>(car, 0x560) <= 0.001f) {  // 0x006ea67c (0x3a83126f)
        return 0.0f;
    }

    const std::int32_t gear = field<std::int32_t>(car, 0x18f6);
    Byte* const sub_obj = static_cast<Byte*>(car) + 0xc;
    const float ratio =
        field<float>(sub_obj, 0x448 + static_cast<std::size_t>(gear) * 4) *
        field<float>(sub_obj, 0x468);

    float query_out = 0.0f;
    sub_ext_0051a870(sub_obj, &query_out, 1.0f, field<float>(car, 0x1906));

    const float drive =
        (1.0f / field<float>(car, 0x190e)) *
        query_out *
        ratio *
        0.002253087f *  // 0x006f49a4 (0x3b13a885)
        field<float>(car, 0x17ee);
    const float drag =
        state_var<float>(0x0074ac18) *  // 0x0074ac18 (0x3e800000)
        1.8e-08f *     // 0x006f49a0 (0x329a9e6b)
        field<float>(car, 0x1902) *
        ratio;
    const float accel = drive - drag;

    if ((field<Word>(car, 0x139f) & 0x400u) == 0) {
        return accel;
    }

    float scale = 0.3f;
    if (ext_00535490(car) != 0) {
        float t = 1.0f - field<float>(car, 0x186a) / ext_00516e1a();
        t *= t;
        t *= t;
        scale = (t < 0.3f) ? 0.3f : t;
    }
    return scale * accel;
}

// Recovered AI motion update pipeline:
// - 0051ECA0 (S=0051E7B0): update_ai_aero_loads_0051eca0 - aerodynamic drag/downforce & normal load
// - 0051EA30 (S=0051E540): update_ai_tire_grip_0051ea30 - tire grip & lateral/longitudinal traction capacity
// - 0051DA70 (S=0051D580): clamp_ai_target_forces_0051da70 - target lateral/longitudinal force clamping
// - 0051F390 (S=0051EEA0): update_ai_lateral_accel_0051f390 - lateral acceleration update
// - 0051E2A0 (S=0051DDB0): update_ai_drivetrain_and_throttle_0051e2a0 - gear shifting, engine/brake accel, friction circle, throttle & filters
// - 0051D9D0 (S=0051D4E0): ext_0051d9d0 - AI motion update entry point

// Main 0x0051ECA0 / Server 0x0051E7B0
static void __cdecl update_ai_aero_loads_0051eca0(void* car) {
    float out1 = 0.0f;
    float out2 = 0.0f;
    Byte* surface = static_cast<Byte*>(field<void*>(car, 0x1a76)) + 0x24;
    sub_ext_0051f860(car, &out1, &out2);

    const float v_eff = field<float>(car, 0x5aa) - out1 * 0.5f;
    const float q = v_eff * v_eff * state_var<float>(0x00e0bb5c) * 0.5f;

    float aero_3d = 0.0f;
    float aero_3b = 0.0f;
    if ((state_var<Byte>(0x00bebd9c) & 1u) != 0) {
        aero_3d = *sub_ext_00557d60(state_ptr(0x00c055c0), 0x3d);
        aero_3b = *sub_ext_00557d60(state_ptr(0x00c055c0), 0x3b);
    } else {
        aero_3d = *sub_ext_00557d60(state_ptr(0x00c03350), 0x3d);
        aero_3b = *sub_ext_00557d60(state_ptr(0x00c03350), 0x3b);
        if (ext_005099b0() == 5) {
            aero_3b = 1.0f;
        }
    }

    void* car_info = sub_ext_00567610(field<std::int32_t>(car, 0x5b2));
    if (field<float>(car_info, 0x14) > 1.0f) {
        aero_3b = 0.0f;
    }

    void* chassis = field<void*>(car, 0x58a);
    float drag_accel = field<float>(car, 0x17ea);
    const float drag_base = sub_ext_00410a90(chassis, field<float>(chassis, 0xe4));
    const float drag_coeff = drag_base
        + field<float>(chassis, 0xc4) * field<float>(car, 0x5a6) * aero_3d
        + aero_3b * field<float>(chassis, 0xb8)
        - field<float>(chassis, 0xa8)
        + field<float>(car, 0x1d5a);
    drag_accel = drag_coeff * (q / field<float>(car, 0x190e))
        * field<float>(chassis, 0xa0)
        * field<float>(car, 0x59e)
        * drag_accel
        * state_var<float>(0x0074bc10);

    if ((state_var<Byte>(0x00bebd9c) & 1u) != 0) {
        aero_3d = *sub_ext_00557d60(state_ptr(0x00c055c0), 0x3d);
        aero_3b = *sub_ext_00557d60(state_ptr(0x00c055c0), 0x3b);
    } else {
        aero_3d = *sub_ext_00557d60(state_ptr(0x00c03350), 0x3d);
        aero_3b = *sub_ext_00557d60(state_ptr(0x00c03350), 0x3b);
        if (ext_005099b0() == 5) {
            aero_3b = 1.0f;
        }
    }

    chassis = field<void*>(car, 0x58a);
    const float df_base = sub_ext_00410ae0(chassis, field<float>(chassis, 0xe8));
    const float df_coeff = df_base
        + (1.0f - field<float>(car, 0x59e)) * field<float>(chassis, 0xd8)
        + field<float>(car, 0x5a2) * field<float>(chassis, 0xbc) * aero_3b
        + field<float>(chassis, 0xc8) * field<float>(car, 0x5a6) * aero_3d
        + field<float>(car, 0x1d5e)
        + field<float>(chassis, 0xac);
    const float df_accel = df_coeff * (q / field<float>(car, 0x190e)) * field<float>(chassis, 0xa0);
    field<float>(car, 0x1ad6) = df_accel + field<float>(surface, 8) * -0.007562f;

    sub_ext_0051ef60(car);

    float normal_load = field<float>(car, 0x18be) - field<float>(car, 0x1ad6);
    if (normal_load <= 0.0f) {
        normal_load = 0.0f;
    }
    field<float>(car, 0x1ad2) = normal_load;

    field<float>(car, 0x1afa) = drag_accel;
    field<float>(car, 0x1ace) = field<float>(car, 0x1aba) * -0.007562f;
    field<float>(car, 0x1aca) = field<float>(car, 0x1aae) * -0.007562f + drag_accel;

    if (field<float>(car, 0x1862) < 0.12408f) {
        field<float>(car, 0x1ace) = 0.0f;
        field<float>(car, 0x1aca) = 0.0f;
    }
}

// Main 0x0051EA30 / Server 0x0051E540
static void __cdecl update_ai_tire_grip_0051ea30(void* car) {
    const float half_load = field<float>(car, 0x1ad2) * 0.5f;
    const float load_shift = field<float>(car, 0x18b6) * 0.6566851f * field<float>(car, 0x195a);

    float total_load = field<float>(car, 0x1ad2);
    float inner_load = half_load - load_shift;
    float outer_load = half_load + load_shift;

    if (inner_load < 0.0f) {
        inner_load = 0.0f;
    }
    if (outer_load < 0.0f) {
        outer_load = 0.0f;
    }
    if (total_load < 1e-9f) {
        total_load = 1e-9f;
    }

    const float scaled_load = total_load * 132.2402f;
    const float mu_left = sub_ext_0050a1f0(scaled_load);
    const float mu_right = sub_ext_0050a1b0(scaled_load);
    const float avg_mu = (mu_right + mu_left) * 0.5f;

    const float outer_grip = sub_ext_0050a1b0(outer_load * 264.4803f) * outer_load;
    const float inner_grip = sub_ext_0050a1f0(inner_load * 264.4803f) * inner_load;
    const float transfer_factor = (inner_grip + outer_grip) / total_load / avg_mu;

    const float speed_decay = std::exp(field<float>(car, 0x1862) * -0.01139241f);
    field<float>(car, 0x1ae2) = speed_decay * field<float>(car, 0x196e) * avg_mu * 132.2402f;

    void* track_node = field<void*>(car, 0x1a76);
    const float surface_grip = sub_ext_005100c0(field<std::int32_t>(track_node, 0x4c));

    const float wear_grip = sub_ext_0051f8d0(car);
    const float wear_grip_adj = (wear_grip < 1.0f)
        ? static_cast<float>(std::pow(static_cast<double>(wear_grip), 0.75))
        : wear_grip;

    const float combined_mu = field<float>(car, 0x17f2)
        * field<float>(car, 0x1ae2)
        * state_var<float>(0x0074bc0c)
        * wear_grip_adj
        * surface_grip
        * transfer_factor;
    field<float>(car, 0x1ae2) = combined_mu;
    field<float>(car, 0x1972) = combined_mu * field<float>(car, 0x1ad2);

    const float grip_187a = field<float>(car, 0x17fa)
        * field<float>(car, 0x17f6)
        * state_var<float>(0x0074bc0c)
        * wear_grip
        * transfer_factor;
    field<float>(car, 0x187a) = grip_187a;

    const float grip_ratio = field<float>(car, 0x17f2) / field<float>(car, 0x17f6);
    if (grip_ratio > 1.0f) {
        field<float>(car, 0x187a) = grip_187a * grip_ratio;
    }

    if (field<float>(car, 0x1b40) > 0.0f) {
        const float c = state_var<float>(0x0074ac30);
        field<float>(car, 0x1972) *= ((1.0f - field<float>(car, 0x1b40)) * (1.0f - c) + c);
    }

    if (field<std::int32_t>(car, 0x1b22) > 0) {
        field<float>(car, 0x1972) *= 0.8f;
    }

    if (field<float>(car, 0x1972) < 0.0f) {
        field<float>(car, 0x1972) = 0.0f;
    }
}

// Main 0x0051DA70 / Server 0x0051D580
static void __cdecl clamp_ai_target_forces_0051da70(void* car) {
    const float lat_target = sub_ext_0051f110(car);
    field<float>(car, 0x188e) = lat_target;
    field<float>(car, 0x194e) = lat_target - field<float>(car, 0x1ace);

    const float lon_target = sub_ext_0051f340(car) - field<float>(car, 0x1aca);
    field<float>(car, 0x194a) = lon_target;

    const float lat_limit = field<float>(car, 0x1972);
    const float neg_lat_limit = -lat_limit;
    float lat_clamped = (field<float>(car, 0x194e) < neg_lat_limit)
        ? neg_lat_limit
        : field<float>(car, 0x194e);
    if (lat_clamped > lat_limit) {
        lat_clamped = lat_limit;
    }
    field<float>(car, 0x194e) = lat_clamped;

    const float lon_limit = field<float>(car, 0x196a) * field<float>(car, 0x1972);
    const float neg_lon_limit = -lon_limit;
    float lon_clamped = (lon_target < neg_lon_limit) ? neg_lon_limit : lon_target;
    if (lon_clamped > lon_limit) {
        lon_clamped = lon_limit;
    }
    field<float>(car, 0x194a) = lon_clamped;
}

// Main 0x0051F390 / Server 0x0051EEA0
static void __cdecl update_ai_lateral_accel_0051f390(void* car) {
    if (field<float>(car, 0x1972) <= 1e-7f) {
        field<float>(car, 0x195a) = 0.0f;
        field<float>(car, 0x18b2) = 0.0f;
        field<float>(car, 0x1982) = 0.0f;
        field<float>(car, 0x18a2) = field<float>(car, 0x195a);
        return;
    }

    const std::int32_t mode = field<std::int32_t>(field<void*>(car, 0x13b3), 8);
    if (mode == 0 || mode == 1) {
        field<float>(car, 0x18b2) = 0.0f;
        field<float>(car, 0x1982) = 0.0f;
        field<float>(car, 0x18a2) = field<float>(car, 0x195a);
        return;
    }

    sub_ext_0051f440(car);

    const float speed_thresh = state_var<float>(0x0074b080) * 0.012408f + 0.06204f;
    if (speed_thresh < field<float>(car, 0x1862) && (field<Byte>(car, 0x1d9b) & 2u) == 0) {
        field<float>(car, 0x195a) = sub_ext_0051f030(field<float>(car, 0x1982)) * field<float>(car, 0x1972);
    }

    field<float>(car, 0x18a2) = field<float>(car, 0x195a);
}

// Main 0x0051E2A0 / Server 0x0051DDB0
static void __cdecl update_ai_drivetrain_and_throttle_0051e2a0(void* car) {
    sub_ext_0052dc70(car);

    if (field<std::int32_t>(car, 0x18fa) > 0) {
        field<float>(car, 0x1ada) = 0.0f;
    } else {
        bool shifted = false;
        if (field<float>(car, 0x444) - 100.0f < field<float>(car, 0x1906)) {
            const std::int32_t max_gear = field<std::int32_t>(car, 0x450) + 1;
            const std::int32_t gear = field<std::int32_t>(car, 0x18f6);
            if (gear < max_gear) {
                field<std::int32_t>(car, 0x18f6) = gear + 1;
                shifted = true;
            }
        }

        if (!shifted) {
            const std::int32_t gear = field<std::int32_t>(car, 0x18f6);
            if (gear > 2) {
                bool should_downshift = false;
                const std::size_t prev_gear_off = 0x450u + static_cast<std::size_t>(gear) * 4u;
                const std::size_t cur_gear_off = 0x454u + static_cast<std::size_t>(gear) * 4u;
                const float final_drive = field<float>(car, 0x474);

                if (field<Byte>(car, 0x1b32) != 0) {
                    const float shifted_rpm =
                        (field<float>(car, prev_gear_off) * final_drive * field<float>(car, 0x1906))
                        / (field<float>(car, cur_gear_off) * final_drive);
                    should_downshift = (field<float>(car, 0x444) * 0.8f > shifted_rpm);
                } else {
                    const float factor = (state_var<std::int32_t>(0x00bdbd00) == 5) ? 0.7f : 0.48f;
                    float rpm_thresh = 0.0f;
                    if (gear > 3) {
                        rpm_thresh =
                            ((field<float>(car, cur_gear_off) * final_drive)
                             / (field<float>(car, prev_gear_off) * final_drive))
                            * (field<float>(car, 0x444) - 100.0f)
                            * factor;
                    } else if (gear == 3) {
                        rpm_thresh = (field<float>(car, 0x444) - 100.0f) * 0.4f;
                    }
                    should_downshift = (rpm_thresh > field<float>(car, 0x1906));
                }

                if (should_downshift) {
                    field<std::int32_t>(car, 0x1b26) = 6;
                    field<std::int32_t>(car, 0x18f6) = gear - 1;
                    shifted = true;
                }
            }
        }

        if (shifted) {
            const std::int32_t shift_ticks = static_cast<std::int32_t>(state_var<float>(0x0074afd8));
            field<std::int32_t>(car, 0x18fa) = shift_ticks;
            Word flags = field<Word>(car, 0x139f);
            if ((flags & 0x80u) != 0) {
                field<std::int32_t>(car, 0x18fa) = shift_ticks * 2;
                field<Word>(car, 0x139f) = flags & ~0x80u;
            }
            field<float>(car, 0x19c2) = state_var<float>(0x0074abb8);
            field<float>(car, 0x1992) = 0.0f;
        }

        const float base_accel = sub_ext_0051e930(car);
        field<float>(car, 0x1aea) = base_accel;
        const float accel = base_accel * field<float>(car, 0x1d36);
        field<float>(car, 0x1ada) = accel;

        if (field<float>(car, 0x1d06) != 1.0f) {
            field<float>(car, 0x1ada) =
                ((field<float>(car, 0x1d06) - 1.0f) * state_var<float>(0x0074adb0) + 1.0f) * accel;
        }
        if (field<float>(car, 0x1d26) != 1.0f) {
            field<float>(car, 0x1ada) *=
                ((field<float>(car, 0x1d26) - 1.0f) * state_var<float>(0x0074adc8) + 1.0f);
        }
    }

    const float lat_accel = field<float>(car, 0x195a);
    const float lat_sq = lat_accel * lat_accel;
    if (std::fabs(lat_accel) + 1e-9f >= field<float>(car, 0x1972)) {
        field<float>(car, 0x1976) = 0.0f;
    } else {
        const float ratio = lat_accel / field<float>(car, 0x1972);
        if (field<float>(car, 0x1956) > 0.0f) {
            field<float>(car, 0x1976) =
                std::sqrt(1.0f - ratio * ratio) * field<float>(car, 0x196a) * field<float>(car, 0x1972);
        } else {
            field<float>(car, 0x1976) =
                (1.0f - ratio * ratio) * field<float>(car, 0x196a) * field<float>(car, 0x1972);
        }
    }

    float max_accel = field<float>(car, 0x1ada)
        - (field<float>(car, 0x1afa) + field<float>(car, 0x1ada)) * state_var<float>(0x0074ab70);
    if (field<float>(car, 0x1b40) > 0.0f) {
        const float c = state_var<float>(0x0074ac30);
        max_accel *= ((1.0f - c) * (1.0f - field<float>(car, 0x1b40)) + c);
    }

    const std::int32_t spin_timer = field<std::int32_t>(car, 0x1b22);
    if (spin_timer > 0) {
        if (field<float>(car, 0x1956) > 0.0f) {
            field<std::int32_t>(car, 0x1b22) = 0;
        } else {
            field<std::int32_t>(car, 0x1b22) = spin_timer - 1;
        }
    }

    const std::int32_t mode = field<std::int32_t>(field<void*>(car, 0x13b3), 8);
    if (mode != 0 && mode != 1) {
        if (field<float>(car, 0x1956) > 0.0f) {
            const float traction_cap = sub_ext_0050a170(field<float>(car, 0x1ae2))
                * field<float>(car, 0x196a)
                * field<float>(car, 0x1972);
            if (max_accel > traction_cap) {
                max_accel = traction_cap;
            }
            if (field<float>(car, 0x1956) > max_accel) {
                field<float>(car, 0x1956) = max_accel;
            }
        } else {
            float max_brake = -(field<float>(car, 0x1d3e)
                * field<float>(car, 0x196a)
                * field<float>(car, 0x1972)
                * state_var<float>(0x0074b0b0));
            if (field<std::int32_t>(car, 0x1b22) > 0) {
                max_brake *= 0.75f;
            }
            if (max_brake > field<float>(car, 0x1956)) {
                field<float>(car, 0x1956) = max_brake;
            }
        }
    }

    const float aero_drag_adj = field<float>(car, 0x1afa) / field<float>(car, 0x59e);
    const float draft_drag = aero_drag_adj * 0.75f;

    float accel_cap = field<float>(car, 0x1896);
    if (accel_cap >= max_accel) {
        accel_cap = max_accel;
    }
    if (field<float>(car, 0x1976) < accel_cap) {
        accel_cap = field<float>(car, 0x1976);
    }

    field<float>(car, 0x195e) = aero_drag_adj * -0.15f;
    field<float>(car, 0x1962) = draft_drag + accel_cap;
    field<float>(car, 0x1966) = accel_cap + aero_drag_adj;

    const float rem_traction = field<float>(car, 0x1976) - std::fabs(field<float>(car, 0x1956));
    field<float>(car, 0x1976) = rem_traction;
    if (rem_traction < 0.0f) {
        if (field<float>(car, 0x1872) > 0.37224f) {
            field<float>(car, 0x1956) -= field<float>(car, 0x1892) * field<float>(car, 0x195a) * 26.44803f;
        }
        const float lon_scaled = field<float>(car, 0x1956) / field<float>(car, 0x196a);
        field<float>(car, 0x1976) = 0.0f;
        const float scale = field<float>(car, 0x1972) / std::sqrt(lon_scaled * lon_scaled + lat_sq);
        field<float>(car, 0x1956) *= scale;
        field<float>(car, 0x195a) *= scale;
    }

    if ((field<Byte>(car, 0x139f) & 7u) == 0) {
        float throttle = 0.0f;
        if (field<float>(car, 0x1aea) > 0.0f) {
            throttle = field<float>(car, 0x1956) / field<float>(car, 0x1aea) + 0.35f;
            if (throttle > 1.0f) {
                throttle = 1.0f;
            }
        }
        if (field<float>(car, 0x1b40) > 0.0f) {
            field<float>(car, 0x18fe) =
                (1.0f - field<float>(car, 0x1b40)) * throttle
                + field<float>(car, 0x18fe) * field<float>(car, 0x1b40);
        } else {
            field<float>(car, 0x18fe) = throttle;
        }
        if (field<float>(car, 0x18fe) <= 0.0f) {
            field<float>(car, 0x18fe) = 0.0f;
        }
    }

    field<float>(car, 0x1882) = field<float>(car, 0x1956) - field<float>(car, 0x1d4e);
    field<float>(car, 0x1992) =
        (field<float>(car, 0x1956) - field<float>(car, 0x1992)) * field<float>(car, 0x198e)
        + field<float>(car, 0x1992);
    field<float>(car, 0x199e) =
        (field<float>(car, 0x195a) - field<float>(car, 0x199e)) * field<float>(car, 0x199a)
        + field<float>(car, 0x199e);

    if ((field<Byte>(car, 0x139f) & 0x40u) != 0 && field<float>(car, 0x1992) < 0.0f) {
        field<std::int32_t>(car, 0x1b22) = (sub_ext_006c5bf8() % 27) + 9;
        field<Word>(car, 0x139f) &= ~0x40u;
    }

    float target_19aa = 0.0f;
    if (field<float>(car, 0x1956) > 0.0f && field<float>(car, 0x1972) > 0.0f) {
        target_19aa = field<float>(car, 0x1956) / (field<float>(car, 0x196a) * field<float>(car, 0x1972));
    }
    field<float>(car, 0x19aa) =
        (target_19aa - field<float>(car, 0x19aa)) * field<float>(car, 0x19a6)
        + field<float>(car, 0x19aa);
}

// Main 0x0051D9D0 / Server 0x0051D4E0
void __cdecl ext_0051d9d0(void* car) {
    if ((field<Byte>(car, 0x139f) & 0x10u) == 0) {
        if (sub_ext_0051f7f0(car) != 0) {
            return;
        }
        update_ai_aero_loads_0051eca0(car);
        update_ai_tire_grip_0051ea30(car);
        clamp_ai_target_forces_0051da70(car);
        sub_ext_0051db70(car);
        update_ai_lateral_accel_0051f390(car);
        update_ai_drivetrain_and_throttle_0051e2a0(car);
        sub_ext_0051dc10(car);
        field<float>(car, 0x1876) += field<float>(car, 0x1aca);
        field<float>(car, 0x188e) += field<float>(car, 0x1ace);
    }

    const std::int32_t mode = field<std::int32_t>(field<void*>(car, 0x13b3), 8);
    const Byte flag = (mode == 0 || mode == 1) ? 1u : 0u;
    sub_ext_0051dd90(car, flag);
}

// Recovered auxiliary functions from aux2.txt (19 requested functions + 1 inline helper sub_ext_0051ff60).
// Conventions: Byte, Word, field<T>(ptr, off), state_ptr(M), state_var<T>(M), vcall<Fn>(obj, off)
// are in scope from vehicle_state_ai_methods.cpp.

// M=0x005354d0 S=0x00534fe0
Byte sub_ext_005354d0(void* car_phys) {
    if (car_phys != nullptr && field<std::int32_t>(car_phys, 0x50) == 4) {
        return 1;
    }
    return 0;
}

// M=0x0040ed20 S=0x0040ed20
void sub_ext_0040ed20(void* self) {
    (void)self;
    state_var<std::int32_t>(0x00898f37) = 2;
}

// M=0x0040ed30 S=0x0040ed30
void sub_ext_0040ed30(void* self) {
    (void)self;
    state_var<std::int32_t>(0x00898f37) = 3;
}

// M=0x0040ed40 S=0x0040ed40
void sub_ext_0040ed40(void* self) {
    (void)self;
    state_var<std::int32_t>(0x00898f37) = 4;
}

// M=0x0040ed50 S=0x0040ed50
void sub_ext_0040ed50(void* self) {
    (void)self;
    state_var<std::int32_t>(0x00898f37) = 5;
}

// M=0x0040ed60 S=0x0040ed60
void sub_ext_0040ed60(void* self) {
    (void)self;
    state_var<std::int32_t>(0x00898f37) = 6;
}

// M=0x0040ed80 S=0x0040ed80
void sub_ext_0040ed80(void* self) {
    (void)self;
    state_var<Byte>(0x00898f6e) = 1;
}

// M=0x0040ed90 S=0x0040ed90
Byte sub_ext_0040ed90(void* self) {
    if (field<Byte>(self, 0x8d) != 0) {
        void* obj = ext_00538b40();
        return vcall<Byte(__thiscall*)(void*)>(obj, 0x3c)(obj);
    }
    void* car = field<void*>(self, 0x89);
    void* mgr = state_var<void*>(0x00bdb9d8);
    const std::int32_t car_idx = field<std::int32_t>(car, 0x5b2);
    return vcall<Byte(__thiscall*)(void*, std::int32_t)>(mgr, 0x20)(mgr, car_idx);
}

// M=0x0040ee80 S=0x0040ee80
void sub_ext_0040ee80(void* self) {
    if (field<Byte>(self, 0x8d) != 0) {
        void* obj = ext_00538b40();
        (void)vcall<float(__thiscall*)(void*, Byte*)>(obj, 0x38)(
            obj, &field<Byte>(self, 0x10d));
    } else {
        void* mgr = state_var<void*>(0x00bdb9d8);
        void* car = field<void*>(self, 0x89);
        const std::int32_t car_idx = field<std::int32_t>(car, 0x5b2);
        (void)vcall<float(__thiscall*)(void*, std::int32_t, Byte*)>(mgr, 0x1c)(
            mgr, car_idx, &field<Byte>(self, 0x10d));
    }
}

// M=0x0040f090 S=0x0040f090
void sub_ext_0040f090(void* self) {
    Byte* base = static_cast<Byte*>(self);
    if (field<Byte>(self, 0xb41) != 0) {
        ext_00520030(base + 0x282, 3, 0);
        ext_00520030(base + 0x4e3, 3, 0);
        ext_00520030(base + 0x5ae, 3, 0);
        ext_00520030(base + 0x679, 3, 0);
        ext_00520030(base + 0x744, 3, 0);
    }
    ext_00520030(base + 0x80f, 0x11, 0);
}

// M=0x0040f100 S=0x0040f100
void sub_ext_0040f100(void* self) {
    Byte* base = static_cast<Byte*>(self);
    Byte flag = 1;
    float time_val = 0.0f;
    if (field<Byte>(self, 0x8d) != 0) {
        void* obj = ext_00538b40();
        time_val = vcall<float(__thiscall*)(void*, Byte*)>(obj, 0x38)(obj, &flag);
    } else {
        void* mgr = state_var<void*>(0x00bdb9d8);
        void* car = field<void*>(self, 0x89);
        const std::int32_t car_idx = field<std::int32_t>(car, 0x5b2);
        time_val = vcall<float(__thiscall*)(void*, std::int32_t, Byte*)>(mgr, 0x1c)(
            mgr, car_idx, &flag);
    }
    field<float>(self, 0x109) = time_val;

    if (field<Byte>(self, 0x10f) == 0 || field<Byte>(self, 0x10d) != 0) {
        field<Byte>(self, 0x10d) = flag;
    }

    if (ext_00520e50(base + 0x114) != 0 || ext_00523450(self) != 0) {
        field<Byte>(self, 0x10d) = 1;
    }

    if (field<Byte>(self, 0x10d) != 0 && field<Byte>(self, 0x111) != 0) {
        field<Byte>(self, 0xf6) = field<Byte>(self, 0xd4);
        field<Byte>(self, 0xf7) = field<Byte>(self, 0xd5);
        field<std::int32_t>(self, 0xf8) = field<std::int32_t>(self, 0xd6);
    } else {
        const Byte prev_b41 = field<Byte>(self, 0xb41);
        field<Byte>(self, 0xf6) = 0;
        field<Byte>(self, 0xf7) = 0;
        field<std::int32_t>(self, 0xf8) = 0;
        if (prev_b41 != 0) {
            ext_00520030(base + 0x282, 3, 0);
            ext_00520030(base + 0x4e3, 3, 0);
            ext_00520030(base + 0x5ae, 3, 0);
            ext_00520030(base + 0x679, 3, 0);
            ext_00520030(base + 0x744, 3, 0);
            --field<Byte>(self, 0xb41);
        }
    }

    if (field<Byte>(self, 0xf6) == 0 && field<Byte>(self, 0xf7) == 0) {
        if (field<Byte>(self, 0xb41) != 0) {
            ext_00520030(base + 0x282, 3, 0);
            ext_00520030(base + 0x4e3, 3, 0);
            ext_00520030(base + 0x5ae, 3, 0);
            ext_00520030(base + 0x679, 3, 0);
            ext_00520030(base + 0x744, 3, 0);
        }
    } else {
        if (field<Byte>(self, 0xb41) == 0) {
            ext_00520030(base + 0x282, 2, 0);
            ext_00520030(base + 0x4e3, 2, 0);
            ext_00520030(base + 0x5ae, 2, 2);
            ext_00520030(base + 0x679, 2, 0);
            ext_00520030(base + 0x744, 2, 2);
            ++field<Byte>(self, 0xb41);
        }
        ext_00520030(base + 0x5ae, 0, 0);
        ext_00520030(base + 0x744, 0, 0);
        if (field<Byte>(self, 0xf7) != 0) {
            ext_00520030(base + 0x282, 4, 0);
            ext_00520030(base + 0x4e3, 4, 0);
            ext_00520030(base + 0x5ae, 4, 0);
        } else {
            ext_00520030(base + 0x282, 5, 0);
            ext_00520030(base + 0x4e3, 5, 0);
            ext_00520030(base + 0x5ae, 5, 0);
            ext_00520030(base + 0x679, 5, 0);
            ext_00520030(base + 0x744, 5, 0);
        }
        ++field<Byte>(self, 0xb42);
    }

    if (field<std::int32_t>(self, 0xf8) > 0) {
        ext_00520030(base + 0x34d, 6, 4);
        ext_00520030(base + 0x418, 6, 0);
        ++field<Byte>(self, 0xb44);
    }

    if (field<Byte>(self, 0xb60) == 0 &&
        (field<Byte>(self, 0xf6) != 0 ||
         field<Byte>(self, 0xf7) != 0 ||
         field<std::int32_t>(self, 0xf8) > 0 ||
         field<float>(self, 0x109) > 0.0f)) {
        ext_00520030(base + 0x9a5, 6, 0);
        ++field<Byte>(self, 0xb60);
    }

    if (field<Byte>(self, 0xb61) == 0 &&
        field<Byte>(self, 0xf6) == 0 &&
        field<Byte>(self, 0xf7) == 0 &&
        (field<std::int32_t>(self, 0xf8) > 0 ||
         field<float>(self, 0x109) > 0.0f)) {
        ext_00520030(base + 0x9a5, 0x33, 0);
        ++field<Byte>(self, 0xb61);
    }

    ext_00520030(base + 0x80f, 0xf, 0);
}

// M=0x0040f490 S=0x0040f490
void sub_ext_0040f490(void* self) {
    if (field<Byte>(self, 0xf7) != 0 && field<Byte>(self, 0xb42) != 0) {
        Byte* base = static_cast<Byte*>(self);
        ext_00520030(base + 0x679, 4, 0);
        ext_00520030(base + 0x744, 4, 0);
        ++field<Byte>(self, 0xb43);
    }
}

// M=0x0040f4d0 S=0x0040f4d0
void sub_ext_0040f4d0(void* self) {
    Byte* base = static_cast<Byte*>(self);
    if (field<Byte>(self, 0xb42) != 0) {
        if (field<Byte>(self, 0xf7) != 0) {
            ext_00520030(base + 0x282, 7, 0);
            ext_00520030(base + 0x282, 8, 0);
            ext_00520030(base + 0x4e3, 7, 0);
            ext_00520030(base + 0x4e3, 8, 0);
            ext_00520030(base + 0x5ae, 7, 0);
            ext_00520030(base + 0x5ae, 8, 0);
            if (field<Byte>(self, 0xb43) != 0) {
                ext_00520030(base + 0x679, 7, 0);
                ext_00520030(base + 0x679, 8, 0);
                ext_00520030(base + 0x744, 7, 0);
                ext_00520030(base + 0x744, 8, 0);
            } else {
                ext_00520030(base + 0x679, 3, 0);
                ext_00520030(base + 0x744, 3, 0);
            }
        } else {
            ext_00520030(base + 0x282, 9, 0);
            ext_00520030(base + 0x4e3, 9, 0);
            ext_00520030(base + 0x5ae, 9, 0);
            ext_00520030(base + 0x679, 9, 0);
            ext_00520030(base + 0x744, 9, 0);
        }
    }

    if (field<Byte>(self, 0xb44) != 0) {
        ext_00520030(base + 0x34d, 9, 0);
        ext_00520030(base + 0x418, 9, 0);
    }

    ext_00520030(base + 0x80f, 0x10, 0);
}

// M=0x0051ff60 S=0x0051fa70 (helper called by sub_ext_0051fe50)
void sub_ext_0051ff60(void* crew_member) {
    using StartFn = void(__cdecl*)(void*, float, void*, void*, void*);
    Byte* base = static_cast<Byte*>(crew_member);
    if (field<Byte>(crew_member, 0x4d) == 0) {
        return;
    }

    for (;;) {
        const std::int32_t step = field<std::int32_t>(crew_member, 0x62) + 1;
        const std::int32_t head = field<std::int32_t>(crew_member, 0x66);
        field<std::int32_t>(crew_member, 0x62) = step;

        void* seq_holder = field<void*>(crew_member, 0x6e + static_cast<std::size_t>(head) * 8);
        if (seq_holder == nullptr) {
            field<std::int32_t>(crew_member, 0x2d) = 0;
            field<std::int32_t>(crew_member, 0x66) = (head + 1) % 10;
            return;
        }
        Byte* seq_base = field<Byte*>(seq_holder, 0);
        if (seq_base == nullptr) {
            field<std::int32_t>(crew_member, 0x2d) = 0;
            field<std::int32_t>(crew_member, 0x66) = (head + 1) % 10;
            return;
        }
        Byte* entry = seq_base + static_cast<std::size_t>(step) * 0x13;

        if (field<std::int32_t>(entry, 0) == 0) {
            const std::int32_t next_head = (head + 1) % 10;
            field<std::int32_t>(crew_member, 0x62) = 0;
            field<std::int32_t>(crew_member, 0x66) = next_head;
            if (next_head == field<std::int32_t>(crew_member, 0x6a)) {
                field<std::int32_t>(crew_member, 0x2d) = 0;
                return;
            }
            void* next_holder =
                field<void*>(crew_member, 0x6e + static_cast<std::size_t>(next_head) * 8);
            if (next_holder == nullptr || field<Byte*>(next_holder, 0) == nullptr) {
                field<std::int32_t>(crew_member, 0x2d) = 0;
                return;
            }
            entry = field<Byte*>(next_holder, 0);
        }

        void* fsm = base + 0x25;
        if (ext_0040e780(fsm, field<std::int32_t>(entry, 0)) == 0) {
            field<Byte>(crew_member, 0x4d) = 1;
            continue;
        }

        StartFn start_fn = field<StartFn>(fsm, 0);
        if (start_fn != nullptr) {
            const std::int32_t cur_head = field<std::int32_t>(crew_member, 0x66);
            start_fn(fsm,
                     field<float>(crew_member, 0x21),
                     entry,
                     base + 0x6e + static_cast<std::size_t>(cur_head) * 8,
                     field<void*>(crew_member, 0xbe));
        }

        if (field<Byte>(crew_member, 0x4d) == 0) {
            return;
        }
    }
}

// M=0x0051fe50 S=0x0051f960
std::int32_t sub_ext_0051fe50(void* crew_member, float dt) {
    using StartFn = void(__cdecl*)(void*, float, void*, void*, void*);
    using UpdateFn = float(__cdecl*)(void*, float);
    Byte* base = static_cast<Byte*>(crew_member);

    if (field<std::int32_t>(crew_member, 0x2d) == 0) {
        field<float>(crew_member, 0x21) += dt;
        const std::int32_t head = field<std::int32_t>(crew_member, 0x66);
        if (head == field<std::int32_t>(crew_member, 0x6a)) {
            return field<std::int32_t>(crew_member, 0x2d) != 0 ? 1 : 0;
        }

        field<std::int32_t>(crew_member, 0x62) = 0;
        void* seq_holder = field<void*>(crew_member, 0x6e + static_cast<std::size_t>(head) * 8);
        void* entry = (seq_holder != nullptr) ? field<void*>(seq_holder, 0) : nullptr;
        void* fsm = base + 0x25;

        if (entry == nullptr || ext_0040e780(fsm, field<std::int32_t>(entry, 0)) == 0) {
            field<std::int32_t>(crew_member, 0x2d) = 0;
            field<std::int32_t>(crew_member, 0x66) = (head + 1) % 10;
            return field<std::int32_t>(crew_member, 0x2d) != 0 ? 1 : 0;
        }

        StartFn start_fn = field<StartFn>(fsm, 0);
        if (start_fn != nullptr) {
            const std::int32_t cur_head = field<std::int32_t>(crew_member, 0x66);
            start_fn(fsm,
                     field<float>(crew_member, 0x21),
                     entry,
                     base + 0x6e + static_cast<std::size_t>(cur_head) * 8,
                     field<void*>(crew_member, 0xbe));
        }
        sub_ext_0051ff60(crew_member);
        return field<std::int32_t>(crew_member, 0x2d) != 0 ? 1 : 0;
    }

    void* fsm = base + 0x25;
    do {
        UpdateFn update_fn = field<UpdateFn>(fsm, 4);
        const float consumed = (update_fn != nullptr) ? update_fn(fsm, dt) : dt;
        field<float>(crew_member, 0x21) += consumed;
        dt -= consumed;
        sub_ext_0051ff60(crew_member);
    } while (dt > 1.0e-6f && field<std::int32_t>(crew_member, 0x2d) != 0);

    return field<std::int32_t>(crew_member, 0x2d) != 0 ? 1 : 0;
}

// M=0x00521540 S=0x00521050
Byte sub_ext_00521540(void* self) {
    return field<Byte>(self, 0xb3b) != 0 ? 1 : 0;
}

// M=0x00521720 S=0x00521230
Byte sub_ext_00521720(void* self) {
    void* car = field<void*>(self, 0x89);
    void* pos = field<void*>(car, 0x5ae);
    if (pos == nullptr || field<Byte>(self, 0x64) == 0) {
        return 0;
    }
    const float cross =
        (field<float>(pos, 4) - field<float>(self, 4)) * field<float>(self, 0x58) -
        (field<float>(pos, 0) - field<float>(self, 0)) * field<float>(self, 0x5c);
    if (field<Byte>(self, 0xfe) != 0) {
        return cross < 0.75f ? 1 : 0;
    }
    return cross > -0.75f ? 1 : 0;
}

// M=0x00521990 S=0x005214a0
Byte sub_ext_00521990(void* self) {
    if (field<Byte>(self, 0x64) == 0) {
        return 1;
    }
    void* car = field<void*>(self, 0x89);
    const std::int32_t stall_idx = field<std::int32_t>(self, 0x65);
    void* rec = ext_004f5970(field<std::int32_t>(car, 0x5b2));
    if (stall_idx != field<std::int32_t>(rec, 0x1397)) {
        return 1;
    }
    if (ext_005361e0(state_ptr(0x00bdbd98), stall_idx) != field<float>(self, 0x3c)) {
        return 1;
    }
    if (ext_005361f0(state_ptr(0x00bdbd98), field<std::int32_t>(self, 0x65)) !=
        field<float>(self, 0x40)) {
        return 1;
    }
    return 0;
}

// M=0x00521f90 S=0x00521aa0
void sub_ext_00521f90(void* self) {
    for (std::int32_t i = 0; i < ext_0040ece0(self); ++i) {
        field<Byte>(self, 0xb3b + static_cast<std::size_t>(i)) = 0;
    }
    ext_0040eed0(self);
    field<std::int32_t>(self, 0x8f) = 1;
    field<std::int32_t>(self, 0x93) = 0;
}

// M=0x00522130 S=0x00521c40
void sub_ext_00522130(void* self) {
    if (field<Byte>(self, 0x8d) != 0) {
        void* obj = ext_00538b40();
        vcall<void(__thiscall*)(void*)>(obj, 0x30)(obj);
        void* obj2 = ext_00538b20();
        ext_00540870(obj2);
    }

    if (field<Byte>(self, 0xd4) != 0 && sub_ext_00521720(self) == 0) {
        Byte has_severe_tire = 0;
        void* car = field<void*>(self, 0x89);
        void* tire_info = vcall<void*(__thiscall*)(void*)>(car, 4)(car);
        if (field<Byte>(self, 0xfe) != 0) {
            if (ext_00548b90(tire_info, 0) > 1 || ext_00548b90(tire_info, 2) > 1) {
                has_severe_tire = 1;
            }
        } else {
            if (ext_00548b90(tire_info, 1) > 1 || ext_00548b90(tire_info, 3) > 1) {
                has_severe_tire = 1;
            }
        }

        Byte flag = 1;
        if (field<Byte>(self, 0x8d) != 0) {
            void* obj = ext_00538b40();
            (void)vcall<float(__thiscall*)(void*, Byte*)>(obj, 0x38)(obj, &flag);
        } else {
            void* mgr = state_var<void*>(0x00bdb9d8);
            const std::int32_t car_idx = field<std::int32_t>(field<void*>(self, 0x89), 0x5b2);
            (void)vcall<float(__thiscall*)(void*, std::int32_t, Byte*)>(mgr, 0x1c)(
                mgr, car_idx, &flag);
        }

        if (flag != 0 && has_severe_tire == 0) {
            if (field<Byte>(self, 0xfe) != 0) {
                ext_005234b0(self, 0, 1);
            } else {
                ext_00523520(self, 0, 1);
            }
            if (field<Byte>(self, 0x8d) != 0 &&
                field<Byte>(self, 0x10d) != 0 &&
                field<Byte>(self, 0x111) != 0) {
                if (field<Byte>(self, 0xfe) != 0) {
                    ext_0040ed00(self);
                } else {
                    ext_0040ed10(self);
                }
            }
        }
    }

    void* repair = static_cast<Byte*>(self) + 0x114;
    ext_00520260(repair);
    if (field<Byte>(self, 0x8d) != 0) {
        if (ext_005672e0() < 4 || ext_0053e360(ext_00538b40()) != 0) {
            if (ext_00520fb0(repair) > 300.0f) {
                ext_0040ed70(self);
            }
        }
    }

    ext_0040f620(self);
    field<Byte>(self, 0x8e) = 1;
    ext_00521ee0(self, 0);
    field<std::int32_t>(self, 0x93) = 1;
    field<Byte>(self, 0xfc) = 0;
    field<Byte>(self, 0xfd) = 0;
    ++field<Byte>(self, 0xb3c);
    field<Byte>(self, 0x100) = 0;
    field<Byte>(self, 0x101) = 0;
    field<Byte>(self, 0x102) = 0;
    field<Byte>(self, 0x103) = 0;
    field<Byte>(self, 0x87) = 0;
}

// Recovered pit-crew / vehicle auxiliary update:
// Main:   NR2003.exe 0x00522500..0x00523445
// Server: server.exe 0x00522010..0x00522f55
inline void ext_00522500(void* self, double t) {
    auto sync_crew_visuals = [&]() {
        if (field<Byte>(self, 0x8d) != 0) {
            sub_ext_00523ac0(self, state_ptr(0x00bd2318u));
            const std::int32_t count = sub_ext_0040ecf0();
            for (std::int32_t i = 0; i < count; ++i) {
                sub_ext_00523b00(
                    self,
                    state_ptr(0x00bd0ef0u) + static_cast<std::size_t>(i) * 0x34u,
                    i,
                    0);
            }
        } else {
            static constexpr std::int32_t k_crew_ids[2] = {10, 7};
            const std::int32_t car_idx =
                field<std::int32_t>(field<void*>(self, 0x89), 0x5b2);
            sub_ext_00523ac0(
                self,
                state_ptr(0x00bd64e8u) + static_cast<std::size_t>(car_idx) * 0x68u);
            for (std::int32_t i = 0; i < 2; ++i) {
                const std::int32_t slot_car_idx =
                    field<std::int32_t>(field<void*>(self, 0x89), 0x5b2);
                sub_ext_00523b00(
                    self,
                    state_ptr(0x00bd44a8u) +
                        static_cast<std::size_t>(slot_car_idx * 2 + i) * 0x34u,
                    k_crew_ids[i],
                    0);
            }
            const std::int32_t slot_car_idx =
                field<std::int32_t>(field<void*>(self, 0x89), 0x5b2);
            const std::int32_t full_count = sub_ext_0040ecf0();
            for (std::int32_t g = 0; g < full_count; ++g) {
                if (auto* const full_dst = full_model_pit_crew_row(
                        static_cast<std::uint32_t>(slot_car_idx),
                        static_cast<std::uint32_t>(g))) {
                    sub_ext_00523b00(self, full_dst, g, 0);
                }
            }
        }
    };

    sub_ext_005215c0(self);
    sub_ext_00520170(static_cast<Byte*>(self) + 0x114u);
    const std::int32_t tick_rate = sub_ext_005f7c50();
    field<double>(self, 0xbd) = t;
    const float dt = 1.0f / static_cast<float>(tick_rate);
    field<float>(self, 0xaf) = dt;

    if (field<float>(self, 0xc5) > 0.0f) {
        field<float>(self, 0xc5) -= dt;
        void* car_owner = field<void*>(self, 0x89);
        void* car_phys = field<void*>(car_owner, 0x5ae);
        if (car_phys != nullptr) {
            const double dist = std::fabs(static_cast<double>(
                ext_00516d3a(field<float>(car_phys, 0x3c), field<float>(self, 0x3c))));
            if (static_cast<double>(ext_00516e1a() * 0.25f) < dist) {
                field<float>(self, 0xc5) = 0.0f;
            }
        }
    }

    if (field<Byte>(self, 0x8d) != 0) {
        sub_ext_005500b0(field<Byte>(self, 0x8e));
        void* car_owner = field<void*>(self, 0x89);
        using GetStatusFn = void*(__thiscall*)(void*);
        void* status_ptr = vcall<GetStatusFn>(car_owner, 0x04)(car_owner);
        for (std::int32_t i = 0; i < 4; ++i) {
            const float wear = field<float>(
                state_ptr(0x00bf3cc0u), static_cast<std::size_t>(i) * 0xa39u);
            const std::uint16_t flags =
                static_cast<std::uint16_t>(field<std::uint16_t>(status_ptr, 2) & 0x0fffu);
            if (wear < 0.1f || (((flags >> (i * 2)) & 3u) != 0u)) {
                if (i == 0 || i == 2) {
                    sub_ext_005234b0(self, 1, 0);
                } else {
                    sub_ext_00523520(self, 1, 0);
                }
            }
        }
    }

    if (field<Byte>(field<void*>(self, 0x89), 0x59b) != 0 && sub_ext_00521990(self) != 0) {
        sub_ext_00521950(self);
    }

    if (field<std::int32_t>(self, 0x8f) == 0) {
        const std::int32_t mode =
            (field<Byte>(self, 0x8d) != 0) ? sub_ext_005672e0() : ext_00509b60(-1);
        if (mode > 0 && mode <= 2) {
            return;
        }
        field<Byte>(self, 0x111) = (mode == 6) ? 0 : 1;
    }

    if (field<std::int32_t>(self, 0x93) != 1) {
        if (field<Byte>(self, 0x8d) != 0) {
            if (sub_ext_005672e0() >= 4 && sub_ext_0053e360(sub_ext_00538b40()) == 0) {
                field<Byte>(self, 0x111) = 0;
            }
        } else {
            if (ext_00509b60(-1) >= 4) {
                const std::int32_t car_idx =
                    field<std::int32_t>(field<void*>(self, 0x89), 0x5b2);
                if (sub_ext_0053b6a0(ext_00538ac0(), car_idx) == 0) {
                    field<Byte>(self, 0x111) = 0;
                }
            }
        }
        if (sub_ext_00520f40(static_cast<Byte*>(self) + 0x114u) != 0) {
            field<Byte>(self, 0x111) = 0;
        }
    }

    if (field<float>(self, 0xb3) > 0.0f) {
        field<float>(self, 0xb3) -= field<float>(self, 0xaf);
        if (field<Byte>(self, 0xb7) != 0 && field<float>(self, 0xb3) < 5.0f) {
            if (field<Byte>(self, 0x8d) != 0) {
                void* obj = sub_ext_00538b20();
                using Fn = void(__thiscall*)(void*, Byte);
                vcall<Fn>(obj, 0x40)(obj, field<Byte>(self, 0xb8));
            } else {
                Byte msg = field<Byte>(self, 0xb8);
                const std::int32_t car_idx =
                    field<std::int32_t>(field<void*>(self, 0x89), 0x5b2);
                void* obj = ext_00538ad0();
                using Fn = void(__thiscall*)(void*, std::int32_t, Byte*);
                vcall<Fn>(obj, 0x3c)(obj, car_idx, &msg);
            }
            field<Byte>(self, 0xb7) = 0;
            field<Byte>(self, 0xb8) = 0;
        }
        if (field<float>(self, 0xb3) <= 0.0f) {
            field<float>(self, 0xb3) = 0.0f;
            field<Byte>(self, 0x8e) = 0;
            sub_ext_00521ee0(self, 1);
            sub_ext_00521f90(self);
            sub_ext_0040f100(self);
            field<std::int32_t>(self, 0x8f) = 2;
            field<Byte>(self, 0xfc) = 0;
            field<Byte>(self, 0xfd) = 0;
        }
        return;
    }

    if (field<Byte>(self, 0x10e) != 0) {
        field<float>(self, 0xb9) -= field<float>(self, 0xaf);
        if (field<float>(self, 0xb9) < 0.0f) {
            field<float>(self, 0xb9) = 0.0f;
        }
        bool expired = false;
        Byte dummy_flag = 0;
        double rem_time = 0.0;
        if (field<Byte>(self, 0x8d) != 0) {
            void* obj = sub_ext_00538b40();
            using Fn = double(__thiscall*)(void*, Byte*);
            rem_time = vcall<Fn>(obj, 0x38)(obj, &dummy_flag);
        } else {
            const std::int32_t car_idx =
                field<std::int32_t>(field<void*>(self, 0x89), 0x5b2);
            void* obj = state_var<void*>(0x00bdb9d8u);
            using Fn = double(__thiscall*)(void*, std::int32_t, Byte*);
            rem_time = vcall<Fn>(obj, 0x1c)(obj, car_idx, &dummy_flag);
        }
        if (rem_time < 0.1) {
            expired = true;
        }

        bool pit_closed = false;
        if (field<Byte>(self, 0x8d) != 0) {
            if (sub_ext_005672e0() >= 4 && sub_ext_0053e360(sub_ext_00538b40()) == 0) {
                pit_closed = true;
            }
        } else {
            if (ext_00509b60(-1) >= 4) {
                const std::int32_t car_idx =
                    field<std::int32_t>(field<void*>(self, 0x89), 0x5b2);
                if (sub_ext_0053b6a0(ext_00538ac0(), car_idx) == 0) {
                    pit_closed = true;
                }
            }
        }

        if (pit_closed || expired) {
            field<Byte>(self, 0x10e) = 0;
            if (sub_ext_00520f40(static_cast<Byte*>(self) + 0x114u) == 0) {
                field<Byte>(self, 0x8e) = 0;
                sub_ext_00521ee0(self, 1);
                field<float>(self, 0xc5) = ext_00516e1a() * 0.06666667f;
                if (field<Byte>(self, 0x8d) != 0) {
                    void* obj = sub_ext_00538b40();
                    using Fn = void(__thiscall*)(void*, std::int32_t, std::int32_t);
                    vcall<Fn>(obj, 0x2c)(obj, 0, 1);
                    sub_ext_00540880(sub_ext_00538b20());
                }
            }
            ++field<Byte>(self, 0xb3e);
        }
    }

    if (field<Byte>(self, 0x88) != 0) {
        const std::int32_t race_mode =
            (field<Byte>(self, 0x8d) != 0) ? sub_ext_00567280() : ext_005099b0();
        void* car_owner = field<void*>(self, 0x89);
        if (race_mode != 7 || field<void*>(car_owner, 0x5ae) == nullptr ||
            ext_00535410(car_owner) != 0 || ext_00535440(car_owner) != 0) {
            sync_crew_visuals();
            return;
        }
        field<Byte>(self, 0x88) = 0;
    }

    void* car_owner = field<void*>(self, 0x89);
    field<Byte>(self, 0x81) = 0;
    float car_speed = 0.0f;
    float dist_sq_cur = 0.0f;
    float proj_time = 1000000.0f;
    float dist_sq_proj = 1000000.0f;
    float heading_diff = 0.0f;
    float check_metric = 0.0f;
    void* car_phys = field<void*>(car_owner, 0x5ae);
    field<void*>(self, 0x69) = car_phys;
    if (car_phys == nullptr) {
        return;
    }

    if (field<Byte>(self, 0x86) == 0) {
        void* phys = field<void*>(car_owner, 0x5ae);
        void* phys2 = field<void*>(self, 0x69);
        const float yaw =
            std::atan2(field<float>(phys, 0x64), field<float>(phys, 0x58));
        field<float>(self, 0x6d) = yaw;
        field<float>(self, 0x71) = std::cos(yaw);
        field<float>(self, 0x75) = std::sin(yaw);
        field<float>(self, 0x79) = field<float>(phys2, 0x00);
        field<float>(self, 0x7d) = field<float>(phys2, 0x04);
    }

    const Byte prev_110 = field<Byte>(self, 0x110);
    field<Byte>(self, 0x81) = 1;
    field<Byte>(self, 0x110) = ext_00535440(car_owner);
    const Byte cur_10f = ext_00535410(field<void*>(self, 0x89));
    field<Byte>(self, 0x10f) = cur_10f;
    if (prev_110 != 0 && cur_10f != 0) {
        sub_ext_0040ee80(self);
    }

    if (field<std::int32_t>(self, 0x93) != 1 &&
        (field<Byte>(self, 0x10f) != 0 || field<Byte>(self, 0x110) != 0)) {
        field<float>(self, 0x82) = (field<Byte>(self, 0x86) != 0) ? 1.0f : 0.0f;
        void* phys = field<void*>(self, 0x69);
        const float dx = field<float>(phys, 0x00) - field<float>(self, 0x00);
        const float dy = field<float>(phys, 0x04) - field<float>(self, 0x04);
        const float dz = field<float>(phys, 0x08) - field<float>(self, 0x08);
        dist_sq_cur = dx * dx + dy * dy + dz * dz;
        if (dist_sq_cur < 6400.0f) {
            const float vx = field<float>(phys, 0x0c);
            const float vy = field<float>(phys, 0x10);
            const float vz = field<float>(phys, 0x14);
            car_speed = std::sqrt(vx * vx + vy * vy + vz * vz);
            proj_time = car_speed * 0.11111111f;
            const float half_t = proj_time * 0.5f;
            float px = field<float>(phys, 0x00) + half_t * vx;
            float py = field<float>(phys, 0x04) + half_t * vy;
            float pz = field<float>(phys, 0x08) + half_t * vz;

            if (car_speed > 0.05f) {
                void* p2 = field<void*>(self, 0x69);
                const float rx = field<float>(self, 0x00) - px;
                const float ry = field<float>(self, 0x04) - py;
                const float rz = field<float>(self, 0x08) - pz;
                const float inv_speed = 1.0f / car_speed;
                const float pvx = field<float>(p2, 0x0c);
                const float pvy = field<float>(p2, 0x10);
                const float pvz = field<float>(p2, 0x14);
                const float dot = (rx * pvx + ry * pvy + rz * pvz) * inv_speed;
                if (dot > 0.0f) {
                    const float extra_t = dot * inv_speed;
                    proj_time += extra_t;
                    px += extra_t * pvx;
                    py += extra_t * pvy;
                    pz += extra_t * pvz;
                }
                check_metric = proj_time;
            } else {
                check_metric = dist_sq_cur;
            }

            if (field<float>(self, 0x104) > 0.0f) {
                float diff = field<float>(self, 0x6d) - field<float>(self, 0x60);
                while (diff > 3.1415927f) {
                    diff -= 6.2831855f;
                }
                while (diff < -3.1415927f) {
                    diff += 6.2831855f;
                }
                heading_diff = std::fabs(diff);
            }

            const float pdx = field<float>(self, 0x00) - px;
            const float pdy = field<float>(self, 0x04) - py;
            const float pdz = field<float>(self, 0x08) - pz;
            dist_sq_proj = pdx * pdx + pdy * pdy + pdz * pdz;

            if (field<Byte>(self, 0x86) == 0) {
                field<float>(self, 0x79) = px;
                field<float>(self, 0x7d) = py;
                if (field<float>(self, 0x104) > 0.0f) {
                    float weight = 1.0f - car_speed * 0.2f;
                    if (weight < 0.0f) {
                        weight = 0.0f;
                    }
                    field<float>(self, 0x82) = weight;
                    if (heading_diff > 0.87266463f) {
                        if (heading_diff < 1.3089969f) {
                            field<float>(self, 0x82) =
                                (1.3089969f - heading_diff) * field<float>(self, 0x82) *
                                2.2918312f;
                        } else {
                            field<float>(self, 0x82) = 0.0f;
                        }
                    }
                }
            }

            if (field<Byte>(self, 0x112) == 0 && sub_ext_0040ed90(self) != 0) {
                field<Byte>(self, 0x112) = 1;
                field<Byte>(self, 0x113) = 1;
            }
            if (field<Byte>(self, 0x113) != 0) {
                if (sub_ext_005354d0(field<void*>(self, 0x69)) != 0 ||
                    sub_ext_0040ed90(self) == 0) {
                    field<Byte>(self, 0x113) = 0;
                }
            }

            if (ext_00516d3a(
                    field<float>(field<void*>(self, 0x69), 0x3c),
                    field<float>(self, 0x3c)) > 0.0f &&
                dist_sq_proj < dist_sq_cur && field<std::int32_t>(self, 0x8f) == 0 &&
                check_metric < 10.0f &&
                (field<Byte>(self, 0x112) != 0 || dist_sq_cur > 25.0f) &&
                field<Byte>(self, 0x113) == 0) {
                sub_ext_00521f90(self);
            }
        }
    }

    std::int32_t active_crew_count = 0;
    const std::int32_t state_8f = field<std::int32_t>(self, 0x8f);
    if (state_8f != 0) {
        if (field<std::int32_t>(self, 0x93) == 0 && dist_sq_proj > dist_sq_cur &&
            dist_sq_proj > 400.0f) {
            if (state_8f == 1) {
                sub_ext_0040f090(self);
            } else {
                sub_ext_0040f4d0(self);
            }
            field<Byte>(self, 0xfc) = 1;
            field<std::int32_t>(self, 0x8f) = 2;
            field<std::int32_t>(self, 0x93) = 2;
            field<Byte>(self, 0xfd) = 1;
        }
        for (std::int32_t i = 0; i < sub_ext_0040ecf0(); ++i) {
            active_crew_count += sub_ext_0051fe50(
                static_cast<Byte*>(self) + 0x282u + static_cast<std::size_t>(i) * 0xcbu,
                field<float>(self, 0xaf));
        }
    }

    if (field<std::int32_t>(self, 0x8f) == 1 && dist_sq_proj < 25.0f &&
        proj_time < 1.5f) {
        sub_ext_0040f100(self);
        field<Byte>(self, 0xfc) = 0;
        field<std::int32_t>(self, 0x8f) = 2;
        field<Byte>(self, 0xff) = 0;
    }

    if (field<std::int32_t>(self, 0x8f) == 2) {
        const std::int32_t stage = field<std::int32_t>(self, 0x93);
        if (stage == 0) {
            field<double>(self, 0x97) = t;
            field<float>(self, 0xab) = 0.0f;
        } else {
            field<float>(self, 0xab) += field<float>(self, 0xaf);
        }
        if (stage == 1) {
            field<float>(self, 0xa7) = field<float>(self, 0xab);
        }
        if (stage != 2) {
            field<double>(self, 0x9f) = t;
        }
        if (stage == 1 && sub_ext_00521540(self) != 0) {
            sub_ext_00522320(self);
        }

        if (field<std::int32_t>(self, 0x93) == 0 && dist_sq_proj < 36.0f) {
            if (field<Byte>(self, 0xff) == 0) {
                const float s_diff = ext_00516d3a(
                    field<float>(field<void*>(self, 0x69), 0x3c),
                    field<float>(self, 0x3c));
                if ((s_diff - 0.5f) + (car_speed * -0.5f) < 0.0f) {
                    sub_ext_0040f490(self);
                    field<Byte>(self, 0xff) = 1;
                }
            }

            if (car_speed < 0.1f) {
                if (field<float>(self, 0x104) >= 1.0f) {
                    if (heading_diff <= 0.87266463f) {
                        if (sub_ext_00520f40(static_cast<Byte*>(self) + 0x114u) != 0) {
                            if (field<Byte>(self, 0x8d) != 0 &&
                                (sub_ext_005672e0() < 4 ||
                                 sub_ext_0053e360(sub_ext_00538b40()) != 0) &&
                                field<Byte>(self, 0x102) == 0) {
                                field<Byte>(self, 0x102) = 1;
                                sub_ext_0040ed80(self);
                            }
                            field<Byte>(self, 0x8e) = 1;
                            sub_ext_00521ee0(self, 0);
                            field<std::int32_t>(self, 0x93) = 2;
                        } else if (field<float>(self, 0xc5) <= 0.0f) {
                            sub_ext_00522130(self);
                        }
                        field<Byte>(self, 0x101) = 0;
                        field<Byte>(self, 0x103) = 0;
                    } else {
                        if (field<Byte>(self, 0x8d) != 0 &&
                            (sub_ext_005672e0() < 4 ||
                             sub_ext_0053e360(sub_ext_00538b40()) != 0) &&
                            field<Byte>(self, 0x100) == 0) {
                            field<Byte>(self, 0x100) = 1;
                            sub_ext_0040ed60(self);
                        }
                        field<Byte>(self, 0x102) = 0;
                        field<Byte>(self, 0x101) = 0;
                        field<Byte>(self, 0x103) = 0;
                    }
                } else if (field<Byte>(self, 0x108) != 0) {
                    if (field<Byte>(self, 0x103) == 0) {
                        field<Byte>(self, 0x103) = 1;
                        const Byte r = sub_ext_00521720(self);
                        const Byte f = field<Byte>(self, 0xfe);
                        if ((r != 0) != (f != 0)) {
                            sub_ext_0040ed20(self);
                        } else {
                            sub_ext_0040ed30(self);
                        }
                    }
                    field<Byte>(self, 0x101) = 0;
                    field<Byte>(self, 0x100) = 0;
                    field<Byte>(self, 0x102) = 0;
                } else {
                    if (field<std::int32_t>(field<void*>(self, 0x69), 0x50) == 4 &&
                        field<Byte>(self, 0x101) == 0 && field<Byte>(self, 0x8d) != 0 &&
                        (sub_ext_005672e0() < 4 ||
                         sub_ext_0053e360(sub_ext_00538b40()) != 0)) {
                        field<Byte>(self, 0x101) = 1;
                        if (ext_00516d3a(
                                field<float>(self, 0x3c),
                                field<float>(field<void*>(self, 0x69), 0x3c)) > 0.0f) {
                            sub_ext_0040ed40(self);
                        } else {
                            sub_ext_0040ed50(self);
                        }
                    }
                    field<Byte>(self, 0x103) = 0;
                    field<Byte>(self, 0x100) = 0;
                    field<Byte>(self, 0x102) = 0;
                }
            } else {
                field<Byte>(self, 0x100) = 0;
                field<Byte>(self, 0x102) = 0;
                field<Byte>(self, 0x101) = 0;
                field<Byte>(self, 0x103) = 0;
            }
        }

        if (field<std::int32_t>(self, 0x93) == 2) {
            if (field<float>(self, 0x104) < 1.0f) {
                ++field<Byte>(self, 0xb3d);
            }
            if (active_crew_count == 0) {
                sub_ext_00521fe0(self);
            }
        }
    }

    sync_crew_visuals();
}

// Forward declarations for all 204 recovered AI vehicle state functions.
Byte __fastcall ai_fn_004039d0(void*, void*, Word, Word, Word);
Byte __fastcall ai_fn_00403ac0(void*, void*, Word, Word, Word);
void __fastcall ai_fn_004041c0(void*, void*, Byte* car);
void __fastcall ai_fn_00404430(void*, void*, Byte* car);
void __fastcall ai_fn_00404d90(void*, void*, Byte* car);
void __fastcall ai_fn_00405180(void*, void*, Byte* car);
void __fastcall ai_fn_00405490(void*, void*, Byte* car);
void __fastcall ai_fn_004056a0(void*, void*, Byte* car);
void __fastcall ai_fn_004058e0(void*, void*, Byte* car);
void __fastcall ai_fn_00405a30(void*, void*, Byte* car);
void __fastcall ai_fn_00405b60(void*, void*, Byte*);
void __fastcall ai_fn_00405e50(void*, void*, Byte* car);
void __fastcall ai_fn_00405fd0(void*, void*, Byte*);
void __fastcall ai_fn_00406090(void*, void*, Byte*);
void __fastcall ai_fn_004060a0(void*, void*, Byte* car);
void __fastcall ai_fn_00406160(void*, void*, Byte*);
void __fastcall ai_fn_00406170(void*, void*, Byte* car);
void __fastcall ai_fn_00406220(void*, void*, Byte*);
void __fastcall ai_fn_00406230(void*, void*, Byte*);
void __fastcall ai_fn_004062f0(void*, void*, Byte*);
void __fastcall ai_fn_00406550(void*, void*, Byte*);
void __fastcall ai_fn_00406660(void*, void*, Byte*);
void __fastcall ai_fn_004066d0(void*, void*, Byte*);
void __fastcall ai_fn_004066e0(void*, void*, Byte*);
void __fastcall ai_fn_00406710(void*, void*, Byte*);
void __fastcall ai_fn_00406720(void*, void*, Byte*);
void __fastcall ai_fn_00406730(void*, void*, Byte*, Word);
void __fastcall ai_fn_00406740(void*, void*, Byte*, Word);
void __fastcall ai_fn_00406750(void*, void*, Byte*, Word);
void __fastcall ai_fn_00406760(void*, void*, Byte*, Word);
void __fastcall ai_fn_004067f0(void*, void*, Byte*);
void __fastcall ai_fn_00406800(void*, void*, Byte* car);
void __fastcall ai_fn_004069d0(void*, void*, Byte*);
void __fastcall ai_fn_004070e0(void*, void*, Byte*);
void __fastcall ai_fn_004072e0(void*, void*, Byte* car);
void __fastcall ai_fn_004074e0(void*, void*, Byte*);
void __fastcall ai_fn_004074f0(void*, void*, Byte* car);
void __fastcall ai_fn_00407560(void*, void*, Byte*);
void __fastcall ai_fn_004076e0(void*, void*, Byte* car);
void __fastcall ai_fn_00407850(void*, void*, Byte*);
void __fastcall ai_fn_00407950(void*, void*, Byte*);
void __fastcall ai_fn_004082e0(void*, void*, Byte* car);
void __fastcall ai_fn_00408640(void*, void*, Byte*);
void __fastcall ai_fn_00408aa0(void*, void*, Byte* car);
void __fastcall ai_fn_00408c40(void*, void*, Byte* car);
void __fastcall ai_fn_00408d50(void*, void*, Byte*);
void __fastcall ai_fn_00408e30(void*, void*, Byte*);
void __fastcall ai_fn_00408f10(void*, void*, Byte*);
void __fastcall ai_fn_00408f50(void*, void*, Word, Word, Byte* first, Byte* second);
Byte __fastcall ai_fn_00408f70(void*, void*);
Byte __fastcall ai_fn_00408f80(void*, void*);
void __fastcall ai_fn_00408ff0(void*, void*, Byte* car);
Byte __fastcall ai_fn_00409000(void*, void*, Byte*);
Byte __fastcall ai_fn_00409010(void*, void*, Byte*);
Byte __fastcall ai_fn_00409020(void*, void*, Byte*);
Byte __fastcall ai_fn_00409030(void*, void*, Byte*);
Byte __fastcall ai_fn_00409040(void*, void*, Byte*);
Byte __fastcall ai_fn_00409050(void*, void*);
Byte __fastcall ai_fn_00409060(void*, void*);
Byte __fastcall ai_fn_00409070(void*, void*);
Byte __fastcall ai_fn_00409080(void*, void*);
Byte __fastcall ai_fn_00409090(void*, void*, Byte*);
Byte __fastcall ai_fn_004090a0(void*, void*, Byte*);
Byte __fastcall ai_fn_004090b0(void*, void*, Byte*);
Byte __fastcall ai_fn_004090c0(void*, void*, Byte*);
Byte __fastcall ai_fn_004090d0(void*, void*, Byte*);
Byte __fastcall ai_fn_004090e0(void*, void*, Byte*);
Byte __fastcall ai_fn_004090f0(void*, void*, Byte*);
Byte __fastcall ai_fn_00409100(void*, void*, Byte*);
Byte __fastcall ai_fn_00409110(void*, void*);
Byte __fastcall ai_fn_00409120(void*, void*, Byte*);
Byte __fastcall ai_fn_00409130(void*, void*);
Byte __fastcall ai_fn_00409140(void*, void*, Byte*);
Byte __fastcall ai_fn_00409150(void*, void*, Byte*);
Byte __fastcall ai_fn_00409160(void*, void*, Byte*);
Byte __fastcall ai_fn_00409170(void*, void*, Byte*);
Byte __fastcall ai_fn_00409180(void*, void*, Byte*);
Byte __fastcall ai_fn_00409190(void*, void*, Byte*);
Byte __fastcall ai_fn_004091a0(void*, void*, Byte*);
Byte __fastcall ai_fn_004091b0(void*, void*, Byte*);
Byte __fastcall ai_fn_004091c0(void*, void*, Byte*);
Byte __fastcall ai_fn_004091d0(void*, void*, Byte*);
Byte __fastcall ai_fn_004091e0(void*, void*, Byte*);
Byte __fastcall ai_fn_004091f0(void*, void*, Byte*);
Byte __fastcall ai_fn_00409200(void*, void*, Byte*);
Byte __fastcall ai_fn_00409210(void*, void*, Byte*);
Byte __fastcall ai_fn_00409220(void*, void*, Byte*);
Byte __fastcall ai_fn_00409230(void*, void*, Byte*);
Byte __fastcall ai_fn_00409240(void*, void*, Byte*);
void __fastcall ai_fn_004038d0(void* self, void* /*edx*/, void* car, void* other);
void __fastcall ai_fn_004039e0(void* self, void* /*edx*/, void* car, void* other);
void __cdecl ai_fn_00403a20(void* car, void* other);
void __cdecl ai_fn_00403a70(void* car, void* other);
void __fastcall ai_fn_00403c10(void* self, void* /*edx*/, void* car, void* other);
void __fastcall ai_fn_004040d0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_004041e0(void* self, void* /*edx*/, void* car);
void __cdecl ai_fn_00404230(void* car);
void __fastcall ai_fn_00404380(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00404450(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_004044a0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_004046c0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00404710(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00404770(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_004049d0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00404a70(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00404be0(void* self, void* /*edx*/, void* car);
void __cdecl ai_fn_00404ce0(void* car);
void __fastcall ai_fn_00404db0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00404e10(void* self, void* /*edx*/, void* car);
float __cdecl ai_fn_00404e40(void* car);
void __cdecl ai_fn_00404e60(void* car, void* ahead, float d_ahead, float d_pace);
void __cdecl ai_fn_00404f30(void* car, void* ahead, float dist);
void* __cdecl ai_fn_00405000(void* car);
void __fastcall ai_fn_00405040(void* self, void* /*edx*/, void* car);
float __cdecl ai_fn_00405140(void* car);
void __fastcall ai_fn_004051a0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00405390(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_004054b0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00405510(void* self, void* /*edx*/, void* car);
void __cdecl ai_fn_004055e0(void* car);
void __fastcall ai_fn_004056c0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00405720(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00405750(void* self, void* /*edx*/, void* car);
void __cdecl ai_fn_00405830(void* car);
void __fastcall ai_fn_00405900(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00405960(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00405a50(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00405ab0(void* self, void* /*edx*/, void* car);
Byte __cdecl ai_fn_00405b70(void* car);
void __fastcall ai_fn_00405bc0(void* /*self*/, void* /*edx*/, void* car);
void __cdecl ai_fn_00405cb0(void* car, void* target_state);
void __fastcall ai_fn_00405d80(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00405d90(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00405e70(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00405f20(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00405fe0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00405ff0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_004060c0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00406190(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00406240(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00406300(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_004063b0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00406460(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00406470(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00406490(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00406560(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_004065f0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00406630(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00406670(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_004066b0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_004066f0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00406770(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00406820(void* self, void* /*edx*/, void* car);
float __cdecl ai_fn_00406990(void* car, float target_s);
void __fastcall ai_fn_004069e0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00406c40(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00406d70(void* self, void* /*edx*/, void* /*car*/);
void __fastcall ai_fn_00406db0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00406fd0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_004070f0(void* self, void* /*edx*/, void* car);
void __fastcall ai_fn_00407210(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00407300(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00407430(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00407510(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00407570(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_004075b0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00407700(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_004077d0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00407860(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_004078f0(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00407960(void* /*self*/, void* /*edx*/, void* car);
void __fastcall ai_fn_00407a10(void* /*self*/, void* /*edx*/, void* vehicle);
float __cdecl ai_fn_00407aa0(void* target);
void __fastcall ai_fn_00407ac0(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00407ca0(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00407cd0(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00407eb0(void* /*self*/, void* /*edx*/, void* vehicle);
void __cdecl ai_fn_00407f20(void* vehicle, void* target, float* out_a, float* out_b);
void __fastcall ai_fn_004081e0(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408300(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408430(void* /*self*/, void* /*edx*/, void* vehicle);
float __cdecl ai_fn_00408570(void* target);
void __fastcall ai_fn_004085a0(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408650(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_004089f0(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408ac0(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408b20(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408b90(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408c60(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408cb0(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408d60(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408d90(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408e40(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408e70(void* /*self*/, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_00408f20(void* /*self*/, void* /*edx*/, void* vehicle);
double __fastcall ai_fn_00409250(void* self, void* /*edx*/);
double __fastcall ai_fn_00409290(void* self, void* /*edx*/);
void __fastcall ai_fn_0051d3a0(void* self, void* /*edx*/, void* vehicle);
void __fastcall ai_fn_0051d550(void* /*self*/, void* /*edx*/, void* vehicle);

// --- Trivial state methods (89 functions) ---
Byte __fastcall ai_fn_004039d0(void*, void*, Word, Word, Word) { return 0; } // 004039D0
Byte __fastcall ai_fn_00403ac0(void*, void*, Word, Word, Word) { return 0; } // 00403AC0
void __fastcall ai_fn_004041c0(void*, void*, Byte* car) { field<void*>(car, 0x13ab) = state_ptr(0x00bcf7b4); } // 004041C0
void __fastcall ai_fn_00404430(void*, void*, Byte* car) { field<void*>(car, 0x13ab) = state_ptr(0x00bcf7b4); } // 00404430
void __fastcall ai_fn_00404d90(void*, void*, Byte* car) { field<float>(car, 0x1bea) = 1.0f; } // 00404D90
void __fastcall ai_fn_00405180(void*, void*, Byte* car) { field<float>(car, 0x1bea) = 1.0f; } // 00405180
void __fastcall ai_fn_00405490(void*, void*, Byte* car) { field<float>(car, 0x1bea) = 1.0f; } // 00405490
void __fastcall ai_fn_004056a0(void*, void*, Byte* car) { field<float>(car, 0x1bea) = 1.0f; } // 004056A0
void __fastcall ai_fn_004058e0(void*, void*, Byte* car) { field<float>(car, 0x1bea) = 1.0f; } // 004058E0
void __fastcall ai_fn_00405a30(void*, void*, Byte* car) { field<float>(car, 0x1bea) = 1.0f; } // 00405A30
void __fastcall ai_fn_00405b60(void*, void*, Byte*) {} // 00405B60
void __fastcall ai_fn_00405e50(void*, void*, Byte* car) { field<float>(car, 0x1bea) = 1.0f; } // 00405E50
void __fastcall ai_fn_00405fd0(void*, void*, Byte*) {} // 00405FD0
void __fastcall ai_fn_00406090(void*, void*, Byte*) {} // 00406090
void __fastcall ai_fn_004060a0(void*, void*, Byte* car) { ai_fn_00405cb0(car, state_ptr(0x00bd7954)); } // 004060A0
void __fastcall ai_fn_00406160(void*, void*, Byte*) {} // 00406160
void __fastcall ai_fn_00406170(void*, void*, Byte* car) { ai_fn_00405cb0(car, state_ptr(0x00bd7954)); } // 00406170
void __fastcall ai_fn_00406220(void*, void*, Byte*) {} // 00406220
void __fastcall ai_fn_00406230(void*, void*, Byte*) {} // 00406230
void __fastcall ai_fn_004062f0(void*, void*, Byte*) {} // 004062F0
void __fastcall ai_fn_00406550(void*, void*, Byte*) {} // 00406550
void __fastcall ai_fn_00406660(void*, void*, Byte*) {} // 00406660
void __fastcall ai_fn_004066d0(void*, void*, Byte*) {} // 004066D0
void __fastcall ai_fn_004066e0(void*, void*, Byte*) {} // 004066E0
void __fastcall ai_fn_00406710(void*, void*, Byte*) {} // 00406710
void __fastcall ai_fn_00406720(void*, void*, Byte*) {} // 00406720
void __fastcall ai_fn_00406730(void*, void*, Byte*, Word) {} // 00406730
void __fastcall ai_fn_00406740(void*, void*, Byte*, Word) {} // 00406740
void __fastcall ai_fn_00406750(void*, void*, Byte*, Word) {} // 00406750
void __fastcall ai_fn_00406760(void*, void*, Byte*, Word) {} // 00406760
void __fastcall ai_fn_004067f0(void*, void*, Byte*) {} // 004067F0
void __fastcall ai_fn_00406800(void*, void*, Byte* car) { field<Word>(car, 0x1b2e) = 0; } // 00406800
void __fastcall ai_fn_004069d0(void*, void*, Byte*) {} // 004069D0
void __fastcall ai_fn_004070e0(void*, void*, Byte*) {} // 004070E0
void __fastcall ai_fn_004072e0(void*, void*, Byte* car) { field<Word>(car, 0x1b85) = field<Word>(car, 0x1b7d); field<Word>(car, 0x1b89) = field<Word>(car, 0x1b81); } // 004072E0
void __fastcall ai_fn_004074e0(void*, void*, Byte*) {} // 004074E0
void __fastcall ai_fn_004074f0(void*, void*, Byte* car) { field<Word>(car, 0x1b2e) = 0; ai_fn_004055e0(car); } // 004074F0
void __fastcall ai_fn_00407560(void*, void*, Byte*) {} // 00407560
void __fastcall ai_fn_004076e0(void*, void*, Byte* car) { field<Word>(car, 0x1b85) = 0; field<Word>(car, 0x1b89) = 0; } // 004076E0
void __fastcall ai_fn_00407850(void*, void*, Byte*) {} // 00407850
void __fastcall ai_fn_00407950(void*, void*, Byte*) {} // 00407950
void __fastcall ai_fn_004082e0(void*, void*, Byte* car) { field<Word>(car, 0x1b85) = field<Word>(car, 0x1b7d); field<Word>(car, 0x1b89) = field<Word>(car, 0x1b81); } // 004082E0
void __fastcall ai_fn_00408640(void*, void*, Byte*) {} // 00408640
void __fastcall ai_fn_00408aa0(void*, void*, Byte* car) { field<Word>(car, 0x1a82) = 0; } // 00408AA0
void __fastcall ai_fn_00408c40(void*, void*, Byte* car) { field<float>(car, 0x1bea) = 1.0f; } // 00408C40
void __fastcall ai_fn_00408d50(void*, void*, Byte*) {} // 00408D50
void __fastcall ai_fn_00408e30(void*, void*, Byte*) {} // 00408E30
void __fastcall ai_fn_00408f10(void*, void*, Byte*) {} // 00408F10
void __fastcall ai_fn_00408f50(void*, void*, Word, Word, Byte* first, Byte* second) { *second = 1; *first = 1; } // 00408F50
Byte __fastcall ai_fn_00408f70(void*, void*) { return 0; } // 00408F70
Byte __fastcall ai_fn_00408f80(void*, void*) { return 0; } // 00408F80
void __fastcall ai_fn_00408ff0(void*, void*, Byte* car) { ext_0051d9d0(car); } // 00408FF0
Byte __fastcall ai_fn_00409000(void*, void*, Byte*) { return 0; } // 00409000
Byte __fastcall ai_fn_00409010(void*, void*, Byte*) { return 0; } // 00409010
Byte __fastcall ai_fn_00409020(void*, void*, Byte*) { return 0; } // 00409020
Byte __fastcall ai_fn_00409030(void*, void*, Byte*) { return 0; } // 00409030
Byte __fastcall ai_fn_00409040(void*, void*, Byte*) { return 1; } // 00409040
Byte __fastcall ai_fn_00409050(void*, void*) { return 1; } // 00409050
Byte __fastcall ai_fn_00409060(void*, void*) { return 1; } // 00409060
Byte __fastcall ai_fn_00409070(void*, void*) { return 1; } // 00409070
Byte __fastcall ai_fn_00409080(void*, void*) { return 1; } // 00409080
Byte __fastcall ai_fn_00409090(void*, void*, Byte*) { return 0; } // 00409090
Byte __fastcall ai_fn_004090a0(void*, void*, Byte*) { return 0; } // 004090A0
Byte __fastcall ai_fn_004090b0(void*, void*, Byte*) { return 0; } // 004090B0
Byte __fastcall ai_fn_004090c0(void*, void*, Byte*) { return 0; } // 004090C0
Byte __fastcall ai_fn_004090d0(void*, void*, Byte*) { return 1; } // 004090D0
Byte __fastcall ai_fn_004090e0(void*, void*, Byte*) { return 1; } // 004090E0
Byte __fastcall ai_fn_004090f0(void*, void*, Byte*) { return 0; } // 004090F0
Byte __fastcall ai_fn_00409100(void*, void*, Byte*) { return 1; } // 00409100
Byte __fastcall ai_fn_00409110(void*, void*) { return 1; } // 00409110
Byte __fastcall ai_fn_00409120(void*, void*, Byte*) { return 1; } // 00409120
Byte __fastcall ai_fn_00409130(void*, void*) { return 1; } // 00409130
Byte __fastcall ai_fn_00409140(void*, void*, Byte*) { return 0; } // 00409140
Byte __fastcall ai_fn_00409150(void*, void*, Byte*) { return 0; } // 00409150
Byte __fastcall ai_fn_00409160(void*, void*, Byte*) { return 0; } // 00409160
Byte __fastcall ai_fn_00409170(void*, void*, Byte*) { return 0; } // 00409170
Byte __fastcall ai_fn_00409180(void*, void*, Byte*) { return 0; } // 00409180
Byte __fastcall ai_fn_00409190(void*, void*, Byte*) { return 1; } // 00409190
Byte __fastcall ai_fn_004091a0(void*, void*, Byte*) { return 0; } // 004091A0
Byte __fastcall ai_fn_004091b0(void*, void*, Byte*) { return 0; } // 004091B0
Byte __fastcall ai_fn_004091c0(void*, void*, Byte*) { return 0; } // 004091C0
Byte __fastcall ai_fn_004091d0(void*, void*, Byte*) { return 0; } // 004091D0
Byte __fastcall ai_fn_004091e0(void*, void*, Byte*) { return 0; } // 004091E0
Byte __fastcall ai_fn_004091f0(void*, void*, Byte*) { return 0; } // 004091F0
Byte __fastcall ai_fn_00409200(void*, void*, Byte*) { return 0; } // 00409200
Byte __fastcall ai_fn_00409210(void*, void*, Byte*) { return 0; } // 00409210
Byte __fastcall ai_fn_00409220(void*, void*, Byte*) { return 0; } // 00409220
Byte __fastcall ai_fn_00409230(void*, void*, Byte*) { return 0; } // 00409230
Byte __fastcall ai_fn_00409240(void*, void*, Byte*) { return 0; } // 00409240

// --- Pit stall & pit lane AI state methods (43 functions) ---
// Forward declarations for internal helpers called before definition or outside group_b_pit

// 004038d0
void __fastcall ai_fn_004038d0(void* self, void* /*edx*/, void* car, void* other) {
  if (vcall<Byte(__thiscall*)(void*, void*, void*, Word, Byte*)>(self, 0x38)(
          self, car, other, 0, nullptr) != 0) {
    void* obj = ext_005319c0(9, car, other);
    ext_0052a220(car, 4, obj, other, 0.0f);
  } else {
    ext_0052a220(car, 5, nullptr, other, 0.0f);
  }
}

// 00403920
Byte __fastcall ai_fn_00403920(void* self, void* /*edx*/, void* car, void* other,
                               Word /*arg3*/, Byte* out_flag) {
  (void)self;
  if (out_flag != nullptr) {
    *out_flag = 0;
  }
  const float dist = ext_0052b070(car, other);
  if (ext_00516e1a() * 0.5f <= dist) {
    return 1;
  }
  if (field<std::int32_t>(car, 0x1afe) != field<std::int32_t>(other, 0x1afe)) {
    return 1;
  }
  if (field<std::int32_t>(car, 0x1b02) <= field<std::int32_t>(other, 0x1b02)) {
    return 1;
  }
  void* g1 = ext_00415210();
  if (field<Byte>(g1, field<std::int32_t>(other, 0x5b2) + 0x4061) != 0) {
    return 1;
  }
  void* g2 = ext_00415210();
  if (ext_00417fc0(g2) == 1) {
    if (state_var<float>(0x0074b290) * 5.02524f > dist) {
      return 1;
    }
  }
  return 0;
}

// 004039e0
void __fastcall ai_fn_004039e0(void* self, void* /*edx*/, void* car, void* other) {
  if (vcall<Byte(__thiscall*)(void*, void*, void*, Word, Byte*)>(self, 0x38)(
          self, car, other, 0, nullptr) != 0) {
    ai_fn_00403a70(car, other);
  } else {
    ai_fn_00403a20(car, other);
  }
}

// 00403a20
void __cdecl ai_fn_00403a20(void* car, void* other) {
  if (ext_0052a650(other, car, 0) != 0) {
    ext_0052a220(car, 5, nullptr, other, 0.0f);
  } else {
    void* obj = ext_00531820(7, car, other);
    ext_0052a220(car, 5, obj, other, 0.0f);
  }
}

// 00403a70
void __cdecl ai_fn_00403a70(void* car, void* other) {
  if (ext_0052a650(other, car, 0) != 0) {
    void* obj = ext_005319c0(9, car, other);
    ext_0052a220(car, 4, obj, other, 0.0f);
  } else {
    void* obj = ext_00531820(7, car, other);
    ext_0052a220(car, 4, obj, other, 0.0f);
  }
}

// 00403ad0
Byte __fastcall ai_fn_00403ad0(void* self, void* /*edx*/, void* car, void* other,
                               Word /*arg3*/, Byte* out_flag) {
  (void)self;
  if (out_flag != nullptr) {
    *out_flag = 0;
  }
  if (field<std::int32_t>(field<void*>(other, 0x5ae), 0x50) == 4) {
    return 1;
  }
  void* state_obj = field<void*>(car, 0x13b3);
  void* lane = vcall<void*(__thiscall*)(void*, void*)>(state_obj, 0x4c)(state_obj, car);
  const float lane_lat = vcall<float(__thiscall*)(void*, void*, Word, Word, Word)>(
      lane, 0x18)(lane, car, field<Word>(other, 0x186e), 0, 0);
  const float lat_diff = std::fabs(field<float>(other, 0x1886) - lane_lat);

  void* stall = ext_00536280(state_ptr(0x00bdbd98), field<std::int32_t>(other, 0x1397));
  const float dist_to_stall = ext_00516d3a(field<float>(other, 0x186a), field<float>(stall, 0));
  if (dist_to_stall < 0.0f) {
    if (field<float>(other, 0x1872) + 0.012408f < field<float>(car, 0x1872)) {
      return 1;
    }
    if (lat_diff < field<float>(other, 0x18f2)) {
      if (ext_0052a650(other, car, 0) != 0) {
        return 0;
      }
    }
    if (ext_00535440(other) != 0 || ext_00535410(other) != 0) {
      return 1;
    }
    return 0;
  }

  if (lat_diff > field<float>(other, 0x18f2)) {
    return 1;
  }
  if (field<float>(other, 0x1872) + 0.06204f < field<float>(car, 0x1872)) {
    return 1;
  }
  return 0;
}

// 00403c10
void __fastcall ai_fn_00403c10(void* self, void* /*edx*/, void* car, void* other) {
  if (ext_00535440(car) == 0 && ext_00535410(car) == 0) {
    ext_0051d0d0(self, car, other);
  }
}

// 00403c50
Byte __fastcall ai_fn_00403c50(void* self, void* /*edx*/, void* car, void* other,
                               Word /*arg3*/, Byte* out_flag) {
  (void)self;
  if (out_flag != nullptr) {
    *out_flag = 0;
  }
  if (field<std::int32_t>(field<void*>(other, 0x5ae), 0x50) == 4) {
    return 1;
  }
  void* state_obj = field<void*>(car, 0x13b3);
  void* lane = vcall<void*(__thiscall*)(void*, void*)>(state_obj, 0x4c)(state_obj, car);
  const float lane_lat = vcall<float(__thiscall*)(void*, void*, Word, Word, Word)>(
      lane, 0x18)(lane, car, field<Word>(other, 0x186e), 0, 0);
  const float lat_diff = std::fabs(field<float>(other, 0x1886) - lane_lat);
  const float my_pit_dlat = field<float>(field<void*>(car, 0x21e8), 8);

  const std::int32_t other_stall_idx = field<std::int32_t>(other, 0x1397);
  void* stall = ext_00536280(state_ptr(0x00bdbd98), other_stall_idx);
  const float dist_to_stall = ext_00516d3a(field<float>(other, 0x186a), field<float>(stall, 0));
  if (dist_to_stall < -5.0f) {
    if (field<float>(other, 0x1872) + 0.06204f < field<float>(car, 0x1872) &&
        field<float>(car, 0x1ca2) > my_pit_dlat) {
      return 1;
    }
    if (field<float>(other, 0x1872) < 0.06204f) {
      return 1;
    }
    if (out_flag != nullptr &&
        lat_diff > field<float>(other, 0x18f2) &&
        field<float>(car, 0x1ca2) <= my_pit_dlat) {
      *out_flag = 1;
    }
    return 0;
  }

  if (lat_diff > field<float>(other, 0x18f2)) {
    if (field<float>(car, 0x1ca2) > my_pit_dlat) {
      return 1;
    }
    void* other_stall = ext_00536280(state_ptr(0x00bdbd98), other_stall_idx);
    void* my_stall = ext_00536280(state_ptr(0x00bdbd98), field<std::int32_t>(car, 0x1397));
    if (ext_00516d3a(field<float>(my_stall, 0), field<float>(other_stall, 0)) <= 0.0f) {
      return 1;
    }
    if (out_flag != nullptr) {
      *out_flag = 1;
    }
    return 0;
  }

  if (state_var<float>(0x0074b080) * 0.012408f + 0.06204f > field<float>(car, 0x1872) &&
      field<float>(other, 0x1872) + 0.06204f < field<float>(car, 0x1872) &&
      field<float>(car, 0x1ca2) > my_pit_dlat) {
    return 1;
  }
  if (field<float>(other, 0x1872) < 0.06204f) {
    return 1;
  }
  return 0;
}

// 00403e70
Byte __fastcall ai_fn_00403e70(void* self, void* /*edx*/, void* car, void* other,
                               Word /*arg3*/, Byte* out_flag) {
  (void)self;
  if (field<std::int32_t>(field<void*>(other, 0x5ae), 0x50) == 4) {
    return 1;
  }
  void* state_obj = field<void*>(car, 0x13b3);
  void* lane = vcall<void*(__thiscall*)(void*, void*)>(state_obj, 0x4c)(state_obj, car);
  const float lane_lat = vcall<float(__thiscall*)(void*, void*, Word, Word, Word)>(
      lane, 0x18)(lane, car, field<Word>(other, 0x186e), 0, 0);
  const float lat_diff = std::fabs(field<float>(other, 0x1886) - lane_lat);
  const float my_pit_dlat = field<float>(field<void*>(car, 0x21e8), 8);

  const std::int32_t car_zone = field<std::int32_t>(field<void*>(car, 0x5ae), 0x50);
  const std::int32_t other_zone = field<std::int32_t>(field<void*>(other, 0x5ae), 0x50);
  if (car_zone != 4 && car_zone != 2 && other_zone != 4 && other_zone != 2 &&
      field<float>(car, 0x1ca2) > my_pit_dlat) {
    return field<float>(other, 0x1872) < 0.037224f ? 1 : 0;
  }

  const std::int32_t other_stall_idx = field<std::int32_t>(other, 0x1397);
  void* stall = ext_00536280(state_ptr(0x00bdbd98), other_stall_idx);
  const float dist_to_stall = ext_00516d3a(field<float>(other, 0x186a), field<float>(stall, 0));
  if (dist_to_stall < -5.0f) {
    if (field<float>(other, 0x1872) + 0.06204f < field<float>(car, 0x1872) &&
        field<float>(car, 0x1ca2) > my_pit_dlat) {
      return 1;
    }
    if (field<float>(other, 0x1872) < 0.06204f) {
      return 1;
    }
    if (out_flag != nullptr &&
        lat_diff > field<float>(other, 0x18f2) &&
        field<float>(car, 0x1ca2) <= my_pit_dlat) {
      *out_flag = 1;
    }
    return 0;
  }

  if (lat_diff > field<float>(other, 0x18f2)) {
    if (field<float>(car, 0x1ca2) > my_pit_dlat) {
      return 1;
    }
    void* other_stall = ext_00536280(state_ptr(0x00bdbd98), other_stall_idx);
    void* my_stall = ext_00536280(state_ptr(0x00bdbd98), field<std::int32_t>(car, 0x1397));
    if (ext_00516d3a(field<float>(my_stall, 0), field<float>(other_stall, 0)) <= 0.0f) {
      return 1;
    }
    if (out_flag != nullptr) {
      *out_flag = 1;
    }
    return 0;
  }

  if (state_var<float>(0x0074b080) * 0.012408f + 0.06204f > field<float>(car, 0x1872) &&
      field<float>(other, 0x1872) + 0.06204f < field<float>(car, 0x1872) &&
      field<float>(car, 0x1ca2) > my_pit_dlat) {
    return 1;
  }
  if (field<float>(other, 0x1872) < 0.06204f) {
    return 1;
  }
  return 0;
}

// 004040d0
void __fastcall ai_fn_004040d0(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x16ba) = 0;
  field<Word>(car, 0x139f) |= 0x200u;
  ext_0052bea0(car, 5);
  ext_0052bea0(car, 2);
  ext_0052bea0(car, 4);
  field<Byte>(car, 0x1b60) = 0;

  void* target_state = state_ptr(0x00bd7924);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = target_state;
    field<void*>(car, 0x13b7) = target_state;
    field<void*>(car, 0x13b3) = target_state;
    vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
  } else {
    field<void*>(car, 0x13b7) = target_state;
    field<Byte>(car, 0x16b9) = 1;
  }

  field<std::int32_t>(car, 0x1b0a) = static_cast<std::int32_t>(ext_005f56b0(0) * 4320.0);
  field<Byte>(car, 0x16b9) = 1;
  const double r = ext_005f56b0(0);
  const std::int32_t delta = static_cast<std::int32_t>(r * r * -95.0);
  field<std::int32_t>(car, 0x1b06) = field<std::int32_t>(car, 0x1a7a) - delta + 5;
  ext_004f7680(&field<Byte>(car, 0x16be), 1.0f);
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 004041e0
void __fastcall ai_fn_004041e0(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1b2e) = 0;
  ext_00522500(&field<Byte>(car, 0x61f), ext_00509a20());
  if (--field<std::int32_t>(car, 0x1b0a) <= 0) {
    ai_fn_00404230(car);
  }
}

// 00404230
void __cdecl ai_fn_00404230(void* car) {
  field<std::int32_t>(car, 0x1b0a) = 0;
  for (std::int32_t i = 0; i < 8; ++i) {
    void* entry = &field<Byte>(car, 0x13df + i * 0x5d);
    const std::int32_t type = field<std::int32_t>(entry, -0xc);
    if (type == 0) {
      continue;
    }
    bool check_lat = false;
    if ((type == 1 || type == 2) && field<float>(entry, 4) < 108.0f) {
      check_lat = true;
    } else {
      void* other = field<void*>(entry, 0);
      if (ext_00516daa(field<float>(car, 0x186a), field<float>(other, 0x186a)) < 10.0f &&
          ext_004fff80(field<void*>(car, 0x21e8)) - 0.06204f > field<float>(other, 0x1872) &&
          field<float>(other, 0x1872) > 0.024816f) {
        check_lat = true;
      }
    }
    if (!check_lat) {
      continue;
    }
    void* other = field<void*>(entry, 0);
    void* state_obj = field<void*>(car, 0x13b3);
    void* lane = vcall<void*(__thiscall*)(void*, void*)>(state_obj, 0x4c)(state_obj, car);
    const float lane_lat = vcall<float(__thiscall*)(void*, void*, Word, Word, Word)>(
        lane, 0x18)(lane, car, field<Word>(other, 0x186e), 0, 0);
    const float diff = std::fabs(field<float>(other, 0x1886) - lane_lat);
    const float thresh = std::fabs(field<float>(field<void*>(car, 0x21e8), 0x3c) * 0.4f);
    if (thresh < diff) {
      field<std::int32_t>(car, 0x1b0a) = 1;
      break;
    }
  }
  if (field<std::int32_t>(car, 0x1b0a) == 0) {
    void* fsm = field<void*>(car, 0x13a3);
    vcall<void(__thiscall*)(void*, void*)>(fsm, 4)(fsm, car);
  }
}

// 00404380
void __fastcall ai_fn_00404380(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x16ba) = 0;
  field<Word>(car, 0x139f) |= 0x200u;
  ext_0052bea0(car, 5);
  ext_0052bea0(car, 2);
  ext_0052bea0(car, 4);
  field<Byte>(car, 0x1b60) = 0;

  void* target_state = state_ptr(0x00bd7924);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = target_state;
    field<void*>(car, 0x13b7) = target_state;
    field<void*>(car, 0x13b3) = target_state;
    vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
  } else {
    field<void*>(car, 0x13b7) = target_state;
    field<Byte>(car, 0x16b9) = 1;
  }

  field<std::int32_t>(car, 0x1b0a) = 1;
  field<Byte>(car, 0x16b9) = 1;
  ext_004f7680(&field<Byte>(car, 0x16be), 1.0f);
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 00404450
void __fastcall ai_fn_00404450(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1b2e) = 0;
  ext_00522500(&field<Byte>(car, 0x61f), ext_00509a20());
  ai_fn_00404230(car);
  if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
    state_var<std::int32_t>(0x00bdaa34) = 0;
  }
}

// 004044a0
void __fastcall ai_fn_004044a0(void* self, void* /*edx*/, void* car) {
  (void)self;
  static const char* const kTireStrs[4] = { "-", "L", "R", "A" };
  static const char* const kFuelStrs[6] = { "-", "s", "h", "1", "H", "2" };

  field<Word>(car, 0x139f) |= 0x200u;
  if (state_var<float>(0x0074b7d0) > 0.0f) {
    std::int32_t tire_laps[4];
    for (std::int32_t i = 0; i < 4; ++i) {
      const float rate = field<float>(car, 0x1cce + i * 4);
      tire_laps[i] = (rate > 1e-5f) ? static_cast<std::int32_t>(1.0f / rate) : 0;
    }
    const double fuel_gal = ai_fn_00409290(&field<Byte>(car, 0x518), nullptr) * 0.3524f;
    std::int32_t fuel_laps = 0;
    const float burn = field<float>(car, 0x54c);
    if (burn > 1e-5f) {
      fuel_laps = static_cast<std::int32_t>(
          field<float>(field<void*>(car, 0x58a), 0x24) / burn);
    }
    const char* dmg_str = field<Byte>(car, 0x73d) != 0 ? "D" : "-";
    const char* fuel_str = kFuelStrs[field<std::int32_t>(car, 0x6f5)];
    const std::int32_t tire_idx =
        (field<Byte>(car, 0x6f2) != 0 ? 2 : 0) + (field<Byte>(car, 0x6f1) != 0 ? 1 : 0);
    const char* tire_str = kTireStrs[tire_idx];
    char buf[128];
    ext_006c4f81(
        buf,
        "AIPIT IN %d: %d, %s%s%s, LF=%.2f(%d), LR=%.2f(%d), RR=%.2f(%d), RF=%.2f(%d), F=%.2f(%d)",
        field<std::int32_t>(car, 0x1222),
        field<std::int32_t>(car, 0x1a7e),
        tire_str,
        fuel_str,
        dmg_str,
        static_cast<double>(field<float>(car, 0x1cae)), tire_laps[0],
        static_cast<double>(field<float>(car, 0x1cb6)), tire_laps[2],
        static_cast<double>(field<float>(car, 0x1cba)), tire_laps[3],
        static_cast<double>(field<float>(car, 0x1cb2)), tire_laps[1],
        fuel_gal, fuel_laps);
    ext_004fabc0(1, buf);
  }

  field<std::int32_t>(car, 0x16ba) = 0;
  field<Byte>(car, 0x1b60) = 0;
  void* target_state = state_ptr(0x00bd7924);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = target_state;
    field<void*>(car, 0x13b7) = target_state;
    field<void*>(car, 0x13b3) = target_state;
    vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
  } else {
    field<void*>(car, 0x13b7) = target_state;
    field<Byte>(car, 0x16b9) = 1;
  }

  field<std::int32_t>(car, 0x1b0a) =
      ext_00521550(&field<Byte>(car, 0x61f)) != 0 ? 0 : 1;
  field<std::int32_t>(car, 0x1b06) = field<std::int32_t>(car, 0x1a7a) + 5;
  ext_004f7680(&field<Byte>(car, 0x16be), 0.8f);
  field<Byte>(car, 0x1fb8) = 1;
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 004046c0
void __fastcall ai_fn_004046c0(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1a7e) = 0;
  if (ext_00417fc0(ext_00415210()) != 7) {
    ++field<std::int32_t>(car, 0x21d4);
  }
  if (ext_005099b0() == 7) {
    ext_005417d0(state_ptr(0x00be0ed0), car);
    field<Byte>(car, 0x1fb8) = 1;
  }
  field<void*>(car, 0x13ab) = state_ptr(0x00bcf7b4);
}

// 00404710
void __fastcall ai_fn_00404710(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1b2e) = 0;
  void* pit_ctrl = &field<Byte>(car, 0x61f);
  ext_00522500(pit_ctrl, ext_00509a20());
  if (ext_00521550(pit_ctrl) != 0) {
    field<std::int32_t>(car, 0x1b0a) = 0;
  }
  if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
    state_var<std::int32_t>(0x00bdaa34) = 0;
  }
}

// 00404770
void __fastcall ai_fn_00404770(void* self, void* /*edx*/, void* car) {
  (void)self;
  static const char* const kTireStrs[4] = { "-", "L", "R", "A" };
  static const char* const kFuelStrs[6] = { "-", "s", "h", "1", "H", "2" };

  field<Word>(car, 0x139f) |= 0x200u;
  if (state_var<float>(0x0074b7d0) > 0.0f) {
    std::int32_t tire_laps[4];
    for (std::int32_t i = 0; i < 4; ++i) {
      const float rate = field<float>(car, 0x1cce + i * 4);
      tire_laps[i] = (rate > 1e-5f) ? static_cast<std::int32_t>(1.0f / rate) : 0;
    }
    const float fuel_gal = static_cast<float>(
        ai_fn_00409290(&field<Byte>(car, 0x518), nullptr) * 0.3524f);
    std::int32_t fuel_laps = 0;
    const float burn = field<float>(car, 0x54c);
    if (burn > 1e-5f) {
      fuel_laps = static_cast<std::int32_t>(
          field<float>(field<void*>(car, 0x58a), 0x24) / burn);
    }
    void* race_ctrl = ext_00538ab0();
    void* car_info = vcall<void*(__thiscall*)(void*, std::int32_t)>(race_ctrl, 0x30)(
        race_ctrl, field<std::int32_t>(car, 0x5b2));
    const float total_laps =
        static_cast<float>(ext_005443c0(car_info)) +
        field<float>(car, 0x186a) / ext_00516e1a();
    const std::int32_t rounded_lap = static_cast<std::int32_t>(total_laps + 0.5f);
    const char* dmg_str = field<Byte>(car, 0x73d) != 0 ? "D" : "-";
    const char* fuel_str = kFuelStrs[field<std::int32_t>(car, 0x6f5)];
    const std::int32_t tire_idx =
        (field<Byte>(car, 0x6f2) != 0 ? 2 : 0) + (field<Byte>(car, 0x6f1) != 0 ? 1 : 0);
    const char* tire_str = kTireStrs[tire_idx];
    char buf[128];
    ext_006c4f81(
        buf,
        "AIPIT IN %d: %d/%d, %s%s%s, LF=%.2f(%d), LR=%.2f(%d), RR=%.2f(%d), RF=%.2f(%d), F=%.2f(%d)",
        field<std::int32_t>(car, 0x1222),
        rounded_lap,
        field<std::int32_t>(car, 0x1a7e),
        tire_str,
        fuel_str,
        dmg_str,
        static_cast<double>(field<float>(car, 0x1cae)), tire_laps[0],
        static_cast<double>(field<float>(car, 0x1cb6)), tire_laps[2],
        static_cast<double>(field<float>(car, 0x1cba)), tire_laps[3],
        static_cast<double>(field<float>(car, 0x1cb2)), tire_laps[1],
        static_cast<double>(fuel_gal), fuel_laps);
    ext_004fabc0(1, buf);
  }

  field<std::int32_t>(car, 0x16ba) = 0;
  field<Byte>(car, 0x1b60) = 0;
  void* target_state = state_ptr(0x00bd7924);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = target_state;
    field<void*>(car, 0x13b7) = target_state;
    field<void*>(car, 0x13b3) = target_state;
    vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
  } else {
    field<void*>(car, 0x13b7) = target_state;
    field<Byte>(car, 0x16b9) = 1;
  }

  field<std::int32_t>(car, 0x1b0a) =
      ext_00521550(&field<Byte>(car, 0x61f)) != 0 ? 0 : 1;
  ext_004f7680(&field<Byte>(car, 0x16be), 1.0f);
  field<Byte>(car, 0x1fb8) = 1;
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 004049d0
void __fastcall ai_fn_004049d0(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1a7e) = 0;
  if (ext_00417fc0(ext_00415210()) != 7) {
    ++field<std::int32_t>(car, 0x21d4);
  }
  if (ext_005099b0() == 7) {
    ext_005417d0(state_ptr(0x00be0ed0), car);
    field<Byte>(car, 0x1fb8) = 1;
  }
  field<void*>(car, 0x13ab) = state_ptr(0x00bcf7b4);
  if (state_var<float>(0x0074b7d0) > 0.0f) {
    char buf[40];
    ext_006c4f81(buf, "AIPIT OUT %d: %.2f",
                 field<std::int32_t>(car, 0x1222),
                 static_cast<double>(field<float>(car, 0x6c6)));
    ext_004fabc0(1, buf);
  }
}

// 00404a70
void __fastcall ai_fn_00404a70(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1b2e) = 0;
  void* pit_ctrl = &field<Byte>(car, 0x61f);
  ext_00522500(pit_ctrl, ext_00509a20());
  if (ext_00521550(pit_ctrl) != 0) {
    field<std::int32_t>(car, 0x1b0a) = 0;
    void* fsm = field<void*>(car, 0x13a3);
    vcall<void(__thiscall*)(void*, void*)>(fsm, 4)(fsm, car);
  }

  if (field<std::int32_t>(car, 0x1b33) == 0 &&
      ext_00417fc0(ext_00415210()) != 7 &&
      field<Byte>(car, 0x73d) != 0) {
    void* pit_info = field<void*>(car, 0x21e8);
    const float exit_dlong = field<float>(pit_info, 0x28);
    void* pace_car = state_var<void*>(0x00760b38);
    const float pace_dist = ext_00516daa(field<float>(pace_car, 0x186a), exit_dlong);
    const float pace_time = pace_dist / (state_var<float>(0x0074b080) * 0.012408f);
    const float car_dist = ext_00516daa(field<float>(car, 0x186a), exit_dlong);
    const float car_time = car_dist / ext_004fff80(pit_info);
    const float margin = pace_time - car_time;
    if (margin > 72.0f && margin < 360.0f) {
      if (state_var<float>(0x0074b7d0) > 0.0f) {
        char buf[80];
        ext_006c4f81(buf, "AIPIT HALT %d: Halting damage repair due to pace car",
                     field<std::int32_t>(car, 0x1222));
        ext_004fabc0(1, buf);
      }
      ext_005237b0(pit_ctrl, 0);
    }
  }

  if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
    state_var<std::int32_t>(0x00bdaa34) = 0;
  }
}

// 00404be0
void __fastcall ai_fn_00404be0(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1b85) = 0;
  field<std::int32_t>(car, 0x1b89) = 0;
  field<Word>(car, 0x139f) |= 0x200u;
  field<float>(car, 0x1b71) = 1.0e8f;
  field<float>(car, 0x1bea) = 0.7f;
  ai_fn_00404ce0(car);

  if (ext_0052c0a0(car) != 0) {
    void* target_state = state_ptr(0x00bd7894);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = target_state;
      field<void*>(car, 0x13b7) = target_state;
      field<void*>(car, 0x13b3) = target_state;
      vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
    } else {
      field<void*>(car, 0x13b7) = target_state;
      field<Byte>(car, 0x16b9) = 1;
    }
  } else {
    ext_0052bec0(car, 4);
    void* target_state = state_ptr(0x00bd797c);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = target_state;
      field<void*>(car, 0x13b7) = target_state;
      field<void*>(car, 0x13b3) = target_state;
      vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
    } else {
      field<void*>(car, 0x13b7) = target_state;
      field<Byte>(car, 0x16b9) = 1;
    }
  }

  ext_004f7680(&field<Byte>(car, 0x16be), 0.8f);
  ext_0052b930(car);
  field<std::int32_t>(car, 0x1b2e) = 0;
  field<Byte>(car, 0x1fb8) = 0;
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 00404ce0
void __cdecl ai_fn_00404ce0(void* car) {
  void* seg = field<void*>(car, 0x5ae);
  if (seg == nullptr) {
    return;
  }
  switch (field<std::int32_t>(seg, 0x50)) {
    case 1:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 1);
      ext_0052bea0(car, 3);
      break;
    case 2:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 3);
      ext_0052bea0(car, 5);
      ext_0052bea0(car, 2);
      break;
    case 3:
    case 5:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 1);
      ext_0052bea0(car, 3);
      ext_0052bea0(car, 5);
      ext_0052bea0(car, 2);
      break;
    case 4:
      field<std::int32_t>(car, 0x16ba) = 0;
      break;
    default:
      break;
  }
}

// 00404db0
void __fastcall ai_fn_00404db0(void* self, void* /*edx*/, void* car) {
  (void)self;
  ext_00522500(&field<Byte>(car, 0x61f), ext_00509a20());
  ai_fn_00404ce0(car);
  void* seg = field<void*>(car, 0x5ae);
  if (seg != nullptr) {
    const std::int32_t zone = field<std::int32_t>(seg, 0x50);
    if (zone == 2 || zone == 4) {
      if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
        state_var<std::int32_t>(0x00bdaa34) = 0;
      }
    }
  }
}

// 00404e10
void __fastcall ai_fn_00404e10(void* self, void* /*edx*/, void* car) {
  (void)self;
  const float d_pace = ai_fn_00404e40(car);
  const float d_ahead = ai_fn_00404e40(car);
  void* ahead = ai_fn_00405000(car);
  ai_fn_00404e60(car, ahead, d_ahead, d_pace);
}

// 00404e40
float __cdecl ai_fn_00404e40(void* car) {
  float d = state_var<float>(0x0074b260) * 5.02524f;
  if (car == state_var<void*>(0x00760b38)) {
    d += d;
  }
  return d;
}

// 00404e60
void __cdecl ai_fn_00404e60(void* car, void* ahead, float d_ahead, float d_pace) {
  ai_fn_00404f30(car, ahead, d_ahead);
  void* pace_car = state_var<void*>(0x00760b38);
  if (pace_car == ahead) {
    return;
  }
  const std::int32_t pace_pos = field<std::int32_t>(pace_car, 0x1b02);
  const std::int32_t diff_pos = field<std::int32_t>(car, 0x1b02) - pace_pos;
  if (pace_pos < 0 || diff_pos <= 0) {
    return;
  }
  const float max_dist = static_cast<float>(diff_pos - 1) * d_pace;
  float dist = ext_0052b070(car, pace_car) + 0.02f;
  if (ext_00516e1a() * 0.5f <= dist) {
    return;
  }
  if (dist > max_dist) {
    dist = max_dist;
  }
  if (dist < d_ahead) {
    dist = d_ahead;
  }
  ext_0052a220(car, 7, nullptr, pace_car, dist);
}

// 00404f30
void __cdecl ai_fn_00404f30(void* car, void* ahead, float dist) {
  const std::int32_t pos = field<std::int32_t>(car, 0x1b02);
  if (pos > 0) {
    const std::int32_t ahead_id = field<std::int32_t>(ahead, 0x5b2);
    void* grid = ext_00413e20();
    const std::int32_t lane = field<std::int32_t>(car, 0x1afe);
    std::int32_t expected_id = -1;
    if (lane >= 0 && lane < field<std::int32_t>(grid, 0x3f4)) {
      expected_id = field<std::int32_t>(grid, (lane + pos * 2) * 4 - 4);
    }
    if (ahead_id != expected_id && ext_00416850(ext_00415210()) != 0) {
      dist *= 1.5f;
    }
  }
  const float gap = ext_0052b070(car, ahead);
  if (field<std::int32_t>(field<void*>(car, 0x13a7), 8) == 0xb && gap < 0.0f) {
    return;
  }
  if (gap < 5.527764f) {
    void* obj = ext_00531820(3, car, ahead);
    ext_0052a220(car, 7, obj, ahead, dist);
  } else {
    ext_0052a220(car, 7, nullptr, ahead, dist);
  }
}

// 00405000
void* __cdecl ai_fn_00405000(void* car) {
  void* grid = ext_00413e20();
  const std::int32_t idx = vcall<std::int32_t(__thiscall*)(void*, std::int32_t)>(
      grid, 0x20)(grid, field<std::int32_t>(car, 0x5b2));
  if (idx >= 0 && field<std::int32_t>(ext_004f5970(idx), 4) != 0) {
    return ext_004f5970(idx);
  }
  return state_var<void*>(0x00760b38);
}

// 00405040
void __fastcall ai_fn_00405040(void* self, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) |= 0x200u;
  ai_fn_00404e10(self, nullptr, car);
  field<std::int32_t>(car, 0x1b85) = 0;
  field<std::int32_t>(car, 0x1b89) = 0;
  field<float>(car, 0x1b71) = ai_fn_00405140(car);
  field<float>(car, 0x1bea) = 0.7f;
  ai_fn_00404ce0(car);

  if (ext_0052c0a0(car) != 0) {
    void* target_state = state_ptr(0x00bd7894);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = target_state;
      field<void*>(car, 0x13b7) = target_state;
      field<void*>(car, 0x13b3) = target_state;
      vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
    } else {
      field<void*>(car, 0x13b7) = target_state;
      field<Byte>(car, 0x16b9) = 1;
    }
  } else {
    ext_0052bec0(car, 4);
    void* target_state = state_ptr(0x00bd797c);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = target_state;
      field<void*>(car, 0x13b7) = target_state;
      field<void*>(car, 0x13b3) = target_state;
      vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
    } else {
      field<void*>(car, 0x13b7) = target_state;
      field<Byte>(car, 0x16b9) = 1;
    }
  }

  ext_004f7680(&field<Byte>(car, 0x16be), 1.0f);
  ext_0052b930(car);
  field<std::int32_t>(car, 0x1b2e) = 0;
  field<Byte>(car, 0x1fb8) = 0;
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 00405140
float __cdecl ai_fn_00405140(void* car) {
  if ((state_var<float>(0x0074b080) - 2.0f) * 0.012408f < field<float>(car, 0x1872)) {
    return 0.0022686f;
  }
  return 0.07562f;
}

// 004051a0
void __fastcall ai_fn_004051a0(void* self, void* /*edx*/, void* car) {
  void* pit_tbl = ext_00538ae0();
  const std::int32_t slot = field<std::int32_t>(field<void*>(car, 0x21e8), 0);
  const double val = ai_fn_00409250(&field<Byte>(pit_tbl, slot * 12 + 0x85), nullptr);

  if (val != -1.0 && val <= 0.01) {
    field<std::int32_t>(car, 0x1b2e) = 0;
    if (field<std::int32_t>(field<void*>(car, 0x13b3), 8) != 0 &&
        field<float>(car, 0x1872) < 0.06204f &&
        field<float>(car, 0x1986) < 0.0f) {
      void* target_state = state_ptr(0x00bd78f8);
      if (field<void*>(car, 0x13b7) == nullptr) {
        field<void*>(car, 0x1b91) = target_state;
        field<void*>(car, 0x13b7) = target_state;
        field<void*>(car, 0x13b3) = target_state;
        vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
      } else {
        field<void*>(car, 0x13b7) = target_state;
        field<Byte>(car, 0x16b9) = 1;
      }
    }
  } else {
    const std::int32_t cur_id = field<std::int32_t>(field<void*>(car, 0x13b3), 8);
    if (cur_id != 3 && cur_id != 5) {
      if (ext_0052c0a0(car) != 0) {
        void* target_state = state_ptr(0x00bd7894);
        if (field<void*>(car, 0x13b7) == nullptr) {
          field<void*>(car, 0x1b91) = target_state;
          field<void*>(car, 0x13b7) = target_state;
          field<void*>(car, 0x13b3) = target_state;
          vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
        } else {
          field<void*>(car, 0x13b7) = target_state;
          field<Byte>(car, 0x16b9) = 1;
        }
      } else {
        ext_0052bec0(car, 4);
        void* target_state = state_ptr(0x00bd797c);
        if (field<void*>(car, 0x13b7) == nullptr) {
          field<void*>(car, 0x1b91) = target_state;
          field<void*>(car, 0x13b7) = target_state;
          field<void*>(car, 0x13b3) = target_state;
          vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
        } else {
          field<void*>(car, 0x13b7) = target_state;
          field<Byte>(car, 0x16b9) = 1;
        }
      }
    }
  }

  ext_00522500(&field<Byte>(car, 0x61f), ext_00509a20());
  ai_fn_00404ce0(car);
  ai_fn_00404e10(self, nullptr, car);
  field<float>(car, 0x1b71) = ai_fn_00405140(car);
  void* seg = field<void*>(car, 0x5ae);
  if (seg != nullptr) {
    const std::int32_t zone = field<std::int32_t>(seg, 0x50);
    if (zone == 2 || zone == 4) {
      if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
        state_var<std::int32_t>(0x00bdaa34) = 0;
      }
    }
  }
}

// 00405390
void __fastcall ai_fn_00405390(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1b85) = 0;
  field<std::int32_t>(car, 0x1b89) = 0;
  field<Word>(car, 0x139f) |= 0x200u;
  field<float>(car, 0x1b71) = 1.0e8f;
  field<float>(car, 0x1bea) = 0.7f;
  ai_fn_00404ce0(car);

  if (ext_0052c0a0(car) != 0) {
    void* target_state = state_ptr(0x00bd7894);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = target_state;
      field<void*>(car, 0x13b7) = target_state;
      field<void*>(car, 0x13b3) = target_state;
      vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
    } else {
      field<void*>(car, 0x13b7) = target_state;
      field<Byte>(car, 0x16b9) = 1;
    }
  } else {
    ext_0052bec0(car, 4);
    void* target_state = state_ptr(0x00bd797c);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = target_state;
      field<void*>(car, 0x13b7) = target_state;
      field<void*>(car, 0x13b3) = target_state;
      vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
    } else {
      field<void*>(car, 0x13b7) = target_state;
      field<Byte>(car, 0x16b9) = 1;
    }
  }

  ext_004f7680(&field<Byte>(car, 0x16be), 1.0f);
  ext_0052b930(car);
  field<std::int32_t>(car, 0x1b2e) = 0;
  field<Byte>(car, 0x1fb8) = 0;
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 004054b0
void __fastcall ai_fn_004054b0(void* self, void* /*edx*/, void* car) {
  (void)self;
  ext_00522500(&field<Byte>(car, 0x61f), ext_00509a20());
  ai_fn_00404ce0(car);
  void* seg = field<void*>(car, 0x5ae);
  if (seg != nullptr) {
    const std::int32_t zone = field<std::int32_t>(seg, 0x50);
    if (zone == 2 || zone == 4) {
      if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
        state_var<std::int32_t>(0x00bdaa34) = 0;
      }
    }
  }
}

// 00405510
void __fastcall ai_fn_00405510(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1b85) = 0;
  field<std::int32_t>(car, 0x1b89) = 0;
  field<Word>(car, 0x139f) |= 0x200u;
  field<float>(car, 0x1b71) = 1.0e8f;
  field<float>(car, 0x1bea) = 0.7f;
  ai_fn_004055e0(car);

  void* target_state = field<void*>(car, 0x13af);
  if (target_state == nullptr) {
    target_state = state_ptr(0x00bd793c);
  }
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = target_state;
    field<void*>(car, 0x13b7) = target_state;
    field<void*>(car, 0x13b3) = target_state;
    vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
  } else {
    field<void*>(car, 0x13b7) = target_state;
    field<Byte>(car, 0x16b9) = 1;
  }

  void* fsm = field<void*>(car, 0x13a3);
  vcall<void(__thiscall*)(void*, void*)>(fsm, 0x24)(fsm, car);
  ext_004f7680(&field<Byte>(car, 0x16be), 0.9f);
  field<Byte>(car, 0x1b32) = 0;
}

// 004055e0
void __cdecl ai_fn_004055e0(void* car) {
  void* seg = field<void*>(car, 0x5ae);
  if (seg == nullptr) {
    return;
  }
  switch (field<std::int32_t>(seg, 0x50)) {
    case 1:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 1);
      ext_0052bea0(car, 3);
      ext_0052bea0(car, 5);
      break;
    case 2:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 5);
      ext_0052bea0(car, 2);
      break;
    case 3:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 1);
      ext_0052bea0(car, 3);
      ext_0052bea0(car, 5);
      ext_0052bea0(car, 2);
      break;
    case 4:
      field<std::int32_t>(car, 0x16ba) = 0;
      break;
    case 5:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 3);
      ext_0052bea0(car, 5);
      ext_0052bea0(car, 2);
      break;
    default:
      break;
  }
}

// 004056c0
void __fastcall ai_fn_004056c0(void* self, void* /*edx*/, void* car) {
  (void)self;
  ext_00522500(&field<Byte>(car, 0x61f), ext_00509a20());
  ai_fn_004055e0(car);
  void* seg = field<void*>(car, 0x5ae);
  if (seg != nullptr) {
    const std::int32_t zone = field<std::int32_t>(seg, 0x50);
    if (zone == 2 || zone == 4) {
      if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
        state_var<std::int32_t>(0x00bdaa34) = 0;
      }
    }
  }
}

// 00405720
void __fastcall ai_fn_00405720(void* self, void* /*edx*/, void* car) {
  (void)self;
  const float d_pace = ai_fn_00404e40(car);
  const float d_ahead = ai_fn_00404e40(car);
  void* ahead = ai_fn_00405000(car);
  ai_fn_00404e60(car, ahead, d_ahead, d_pace);
}

// 00405750
void __fastcall ai_fn_00405750(void* self, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) |= 0x200u;
  ai_fn_00405720(self, nullptr, car);
  field<std::int32_t>(car, 0x1b85) = 0;
  field<std::int32_t>(car, 0x1b89) = 0;
  field<float>(car, 0x1b71) = ai_fn_00405140(car);
  field<float>(car, 0x1bea) = 0.7f;
  ai_fn_00405830(car);

  void* target_state = field<void*>(car, 0x13af);
  if (target_state == nullptr) {
    target_state = state_ptr(0x00bd793c);
  }
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = target_state;
    field<void*>(car, 0x13b7) = target_state;
    field<void*>(car, 0x13b3) = target_state;
    vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
  } else {
    field<void*>(car, 0x13b7) = target_state;
    field<Byte>(car, 0x16b9) = 1;
  }

  void* fsm = field<void*>(car, 0x13a3);
  vcall<void(__thiscall*)(void*, void*)>(fsm, 0x24)(fsm, car);
  ext_004f7680(&field<Byte>(car, 0x16be), 1.0f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00405830
void __cdecl ai_fn_00405830(void* car) {
  void* seg = field<void*>(car, 0x5ae);
  if (seg == nullptr) {
    return;
  }
  switch (field<std::int32_t>(seg, 0x50)) {
    case 1:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 1);
      ext_0052bea0(car, 3);
      ext_0052bea0(car, 5);
      break;
    case 2:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 5);
      ext_0052bea0(car, 2);
      break;
    case 3:
    case 5:
      field<std::int32_t>(car, 0x16ba) = 0;
      ext_0052bea0(car, 1);
      ext_0052bea0(car, 3);
      ext_0052bea0(car, 5);
      ext_0052bea0(car, 2);
      break;
    case 4:
      field<std::int32_t>(car, 0x16ba) = 0;
      break;
    default:
      break;
  }
}

// 00405900
void __fastcall ai_fn_00405900(void* self, void* /*edx*/, void* car) {
  ext_00522500(&field<Byte>(car, 0x61f), ext_00509a20());
  ai_fn_00405830(car);
  ai_fn_00405720(self, nullptr, car);
  field<float>(car, 0x1b71) = ai_fn_00405140(car);
  if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
    state_var<std::int32_t>(0x00bdaa34) = 0;
  }
}

// 00405960
void __fastcall ai_fn_00405960(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<std::int32_t>(car, 0x1b85) = 0;
  field<std::int32_t>(car, 0x1b89) = 0;
  field<Word>(car, 0x139f) |= 0x200u;
  field<float>(car, 0x1b71) = 1.0e8f;
  field<float>(car, 0x1bea) = 0.7f;
  ai_fn_004055e0(car);

  void* target_state = field<void*>(car, 0x13af);
  if (target_state == nullptr) {
    target_state = state_ptr(0x00bd793c);
  }
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = target_state;
    field<void*>(car, 0x13b7) = target_state;
    field<void*>(car, 0x13b3) = target_state;
    vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
  } else {
    field<void*>(car, 0x13b7) = target_state;
    field<Byte>(car, 0x16b9) = 1;
  }

  void* fsm = field<void*>(car, 0x13a3);
  vcall<void(__thiscall*)(void*, void*)>(fsm, 0x24)(fsm, car);
  ext_004f7680(&field<Byte>(car, 0x16be), 1.0f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00405a50
void __fastcall ai_fn_00405a50(void* self, void* /*edx*/, void* car) {
  (void)self;
  ext_00522500(&field<Byte>(car, 0x61f), ext_00509a20());
  ai_fn_004055e0(car);
  void* seg = field<void*>(car, 0x5ae);
  if (seg != nullptr) {
    const std::int32_t zone = field<std::int32_t>(seg, 0x50);
    if (zone == 2 || zone == 4) {
      if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(ext_00538ac0(), 0x30)) {
        state_var<std::int32_t>(0x00bdaa34) = 0;
      }
    }
  }
}

// 00405ab0
void __fastcall ai_fn_00405ab0(void* self, void* /*edx*/, void* car) {
  (void)self;
  field<float>(car, 0x1b71) = 1.0e8f;
  field<Word>(car, 0x139f) &= ~0x200u;
  field<std::int32_t>(car, 0x1b0a) = 1;
  field<std::int32_t>(car, 0x1b85) = 0;
  field<std::int32_t>(car, 0x1b89) = 0;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);

  void* target_state = state_ptr(0x00bd7954);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = target_state;
    field<void*>(car, 0x13b7) = target_state;
    field<void*>(car, 0x13b3) = target_state;
    vcall<void(__thiscall*)(void*, void*)>(target_state, 0)(target_state, car);
  } else {
    field<void*>(car, 0x13b7) = target_state;
    field<Byte>(car, 0x16b9) = 1;
  }

  ext_004f7680(&field<Byte>(car, 0x16be), 0.95f);
  field<Byte>(car, 0x1fb6) = 1;
  field<Byte>(car, 0x1b32) = 0;
}

// --- Practice / qual / tow / limp / recover / pace car AI state methods (43 functions) ---
// Forward declarations for intra-file calls before definition.

// 00405b70
Byte __cdecl ai_fn_00405b70(void* car) {
  if (ext_004fffa0(field<void*>(car, 0x21e8)) != 0) {
    return field<float>(car, 0x1bbd) > 0.0f ? 1 : 0;
  }
  return field<float>(car, 0x1bb9) > 0.0f ? 1 : 0;
}

// 00405bc0
void __fastcall ai_fn_00405bc0(void* /*self*/, void* /*edx*/, void* car) {
  ai_fn_00405cb0(car, state_ptr(0x00bd7954));
  void* lane = field<void*>(car, 0x21e8);
  float dist = ext_00516daa(field<float>(car, 0x186a), field<float>(lane, 0x34));
  if (field<float>(car, 0x1872) * 180.0f > dist) {
    field<Word>(car, 0x139f) |= 0x200u;
    return;
  }
  float end_s = ext_0051700a(field<float>(lane, 0x38) + field<float>(lane, 0x34));
  if (ext_0052f2c0(field<float>(car, 0x186a), field<float>(lane, 0x34), end_s) != 0) {
    if (field<Byte>(car, 0x1fb7) != 0 ||
        (ext_00415a30(ext_00415210(), field<std::int32_t>(car, 0x5b2)) != 0 &&
         ai_fn_00405b70(car) == 0)) {
      field<std::int32_t>(car, 0x1b0a) = 0;
      void* mgr = field<void*>(car, 0x13a3);
      vcall<void(__thiscall*)(void*, void*)>(mgr, 0x04)(mgr, car);
    }
  } else {
    field<Word>(car, 0x139f) &= ~0x200u;
  }
}

// 00405cb0
void __cdecl ai_fn_00405cb0(void* car, void* target_state) {
  void* cur = field<void*>(car, 0x13b3);
  if (field<std::int32_t>(cur, 0x08) == field<std::int32_t>(target_state, 0x08) &&
      (ext_0052be80(car) != 0 || state_var<Byte>(0x00760fac) != 0)) {
    void* next_state = state_ptr(0x00bd7878);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = next_state;
      field<void*>(car, 0x13b7) = next_state;
      field<void*>(car, 0x13b3) = next_state;
      vcall<void(__thiscall*)(void*, void*)>(next_state, 0x00)(next_state, car);
    } else {
      field<void*>(car, 0x13b7) = next_state;
      field<Byte>(car, 0x16b9) = 1;
    }
    state_var<Byte>(0x00760fac) = 0;
    return;
  }
  if (field<std::int32_t>(field<void*>(car, 0x13b3), 0x08) == 8 &&
      ext_0052be90(car) != 0 && state_var<Byte>(0x00760fac) == 0) {
    void* prev = field<void*>(car, 0x13b7);
    field<void*>(car, 0x13b7) = target_state;
    if (prev == nullptr) {
      field<void*>(car, 0x1b91) = target_state;
      field<void*>(car, 0x13b3) = target_state;
      vcall<void(__thiscall*)(void*, void*)>(target_state, 0x00)(target_state, car);
    } else {
      field<Byte>(car, 0x16b9) = 1;
    }
  }
  state_var<Byte>(0x00760fac) = 0;
}

// 00405d80
void __fastcall ai_fn_00405d80(void* /*self*/, void* /*edx*/, void* car) {
  ai_fn_00408b20(state_ptr(0x00760f9c), nullptr, car);
}

// 00405d90
void __fastcall ai_fn_00405d90(void* /*self*/, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) &= ~0x200u;
  field<float>(car, 0x1b71) = ai_fn_00405140(car);
  field<std::int32_t>(car, 0x1b0a) = 1;
  ai_fn_00405d80(nullptr, nullptr, car);
  field<float>(car, 0x1bea) = 1.5f;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);
  ext_0052bea0(car, 5);
  void* st = state_ptr(0x00bd7954);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1fb6) = 1;
  field<Byte>(car, 0x1b32) = 0;
}

// 00405e70
void __fastcall ai_fn_00405e70(void* /*self*/, void* /*edx*/, void* car) {
  ai_fn_00405d80(nullptr, nullptr, car);
  ai_fn_00405cb0(car, state_ptr(0x00bd7954));
  field<float>(car, 0x1b71) = ai_fn_00405140(car);
  void* lane = field<void*>(car, 0x21e8);
  float end_s = ext_0051700a(field<float>(lane, 0x38) + field<float>(lane, 0x34));
  if (ext_0052f2c0(field<float>(car, 0x186a), field<float>(lane, 0x34), end_s) != 0) {
    if (field<Byte>(car, 0x1fb7) != 0 ||
        ext_00415a30(ext_00415210(), field<std::int32_t>(car, 0x5b2)) != 0) {
      field<std::int32_t>(car, 0x1b0a) = 0;
      void* mgr = field<void*>(car, 0x13a3);
      vcall<void(__thiscall*)(void*, void*)>(mgr, 0x04)(mgr, car);
    }
  }
  void* race_mgr = ext_00538ac0();
  if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(race_mgr, 0x30)) {
    state_var<std::int32_t>(0x00bdaa34) = 0;
  }
}

// 00405f20
void __fastcall ai_fn_00405f20(void* /*self*/, void* /*edx*/, void* car) {
  field<float>(car, 0x1b71) = 100000000.0f;
  field<Word>(car, 0x139f) &= ~0x200u;
  field<std::int32_t>(car, 0x1b0a) = 1;
  field<float>(car, 0x1b85) = 0.0f;
  field<float>(car, 0x1b89) = 0.0f;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);
  void* st = state_ptr(0x00bd7954);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1fb6) = 1;
  field<Byte>(car, 0x1b32) = 0;
}

// 00405fe0
void __fastcall ai_fn_00405fe0(void* /*self*/, void* /*edx*/, void* car) {
  ai_fn_00405bc0(state_ptr(0x00760f48), nullptr, car);
}

// 00405ff0
void __fastcall ai_fn_00405ff0(void* /*self*/, void* /*edx*/, void* car) {
  field<float>(car, 0x1b71) = 100000000.0f;
  field<Word>(car, 0x139f) &= ~0x200u;
  field<float>(car, 0x1b85) = 0.0f;
  field<float>(car, 0x1b89) = 0.0f;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);
  void* st = state_ptr(0x00bd7954);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.8f);
  field<Byte>(car, 0x1b32) = 0;
}

// 004060c0
void __fastcall ai_fn_004060c0(void* /*self*/, void* /*edx*/, void* car) {
  field<float>(car, 0x1b71) = 100000000.0f;
  field<Word>(car, 0x139f) &= ~0x200u;
  field<float>(car, 0x1b85) = 0.0f;
  field<float>(car, 0x1b89) = 0.0f;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);
  void* st = state_ptr(0x00bd7954);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00406190
void __fastcall ai_fn_00406190(void* /*self*/, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) &= ~0x200u;
  field<float>(car, 0x1b85) = 0.0f;
  field<float>(car, 0x1b89) = 0.0f;
  field<float>(car, 0x1b71) = 100000000.0f;
  field<std::int32_t>(car, 0x16ba) = 0;
  void* st = state_ptr(0x00bd7954);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00406240
void __fastcall ai_fn_00406240(void* /*self*/, void* /*edx*/, void* car) {
  field<float>(car, 0x1b71) = 100000000.0f;
  field<Word>(car, 0x139f) |= 0x200u;
  field<std::int32_t>(car, 0x16ba) = 0;
  field<void*>(car, 0x13b7) = nullptr;
  field<void*>(car, 0x1b91) = nullptr;
  ext_0052b4c0(car);
  field<Byte>(car, 0x1b60) = 0;
  void* st = state_ptr(0x00bd7924);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1fb6) = 1;
  field<Byte>(car, 0x1fb7) = 1;
  field<std::int32_t>(car, 0x1b0a) = 10;
  field<Byte>(car, 0x1b32) = 0;
}

// 00406300
void __fastcall ai_fn_00406300(void* /*self*/, void* /*edx*/, void* car) {
  field<std::int32_t>(car, 0x1b2e) = 0;
  double now = ext_00509a20();
  ext_00522500(static_cast<Byte*>(car) + 0x61f, now);
  float remaining = field<float>(car, 0x6d2);
  if (remaining < 2.0f && field<Byte>(car, 0x1fb8) == 0) {
    void* mgr = field<void*>(car, 0x13a3);
    vcall<void(__thiscall*)(void*, void*)>(mgr, 0x24)(mgr, car);
    field<Byte>(car, 0x1fb8) = 1;
  }
  std::int32_t timer = field<std::int32_t>(car, 0x1b0a);
  field<std::int32_t>(car, 0x1b0a) = timer - 1;
  if (timer < 2) {
    field<std::int32_t>(car, 0x1b0a) = 1;
    if (remaining <= 0.0f) {
      field<std::int32_t>(car, 0x1b0a) = 0;
      void* mgr = field<void*>(car, 0x13a3);
      vcall<void(__thiscall*)(void*, void*)>(mgr, 0x04)(mgr, car);
    }
  }
}

// 004063b0
void __fastcall ai_fn_004063b0(void* self, void* /*edx*/, void* car) {
  ext_0051d5c0(self, car);
  field<Word>(car, 0x139f) &= ~0x200u;
  field<float>(car, 0x1b71) = 100000000.0f;
  field<std::int32_t>(car, 0x16ba) = 0;
  void* st = state_ptr(0x00bd78f8);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1fb6) = 1;
  field<Byte>(car, 0x1fb7) = 1;
  field<std::int32_t>(car, 0x1b0a) = 0xb4;
  void* obj = ext_00538ad0();
  vcall<void(__thiscall*)(void*, std::int32_t)>(obj, 0x38)(
      obj, field<std::int32_t>(car, 0x5b2));
  field<Byte>(car, 0x1b32) = 0;
}

// 00406460
void __fastcall ai_fn_00406460(void* self, void* /*edx*/, void* car) {
  ext_0051d2d0(self, car);
}

// 00406470
void __fastcall ai_fn_00406470(void* self, void* /*edx*/, void* car) {
  ext_0051d610(self, car);
  field<std::int32_t>(car, 0x1b0a) -= 1;
}

// 00406490
void __fastcall ai_fn_00406490(void* /*self*/, void* /*edx*/, void* car) {
  field<float>(car, 0x1b71) = 100000000.0f;
  field<Word>(car, 0x139f) &= ~0x200u;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);
  ext_0052bea0(car, 5);
  void* st = state_ptr(0x00bd7988);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.7f);
  field<Byte>(car, 0x1fb6) = 1;
  field<Byte>(car, 0x1fb7) = 1;
  field<std::int32_t>(car, 0x1b0a) = 1;
  field<Byte>(car, 0x1b32) = 0;
}

// 00406560
void __fastcall ai_fn_00406560(void* /*self*/, void* /*edx*/, void* car) {
  if (field<std::int32_t>(car, 0x1b33) == 2) {
    field<float>(car, 0x1b71) = -0.0015124f;
  }
  void* lane = field<void*>(car, 0x21e8);
  float end_s = ext_0051700a(field<float>(lane, 0x38) + field<float>(lane, 0x34));
  if (ext_0052f2c0(field<float>(car, 0x186a), field<float>(lane, 0x34), end_s) != 0) {
    if (field<Byte>(car, 0x1fb7) != 0 ||
        ext_00415a30(ext_00415210(), field<std::int32_t>(car, 0x5b2)) != 0) {
      field<std::int32_t>(car, 0x1b0a) = 0;
      void* mgr = field<void*>(car, 0x13a3);
      vcall<void(__thiscall*)(void*, void*)>(mgr, 0x04)(mgr, car);
    }
  }
}

// 004065f0
void __fastcall ai_fn_004065f0(void* /*self*/, void* /*edx*/, void* car) {
  float a = ai_fn_00404e40(car);
  float b = ai_fn_00404e40(car);
  void* c = ai_fn_00405000(car);
  ai_fn_00404e60(car, c, b, a);
  field<float>(car, 0x1b71) = ai_fn_00405140(car);
}

// 00406630
void __fastcall ai_fn_00406630(void* self, void* /*edx*/, void* car) {
  ai_fn_00406490(state_ptr(0x00760de4), nullptr, car);
  ai_fn_004065f0(self, nullptr, car);
  field<Byte>(car, 0x1b32) = 0;
}

// 00406670
void __fastcall ai_fn_00406670(void* self, void* /*edx*/, void* car) {
  ai_fn_00406560(state_ptr(0x00760de4), nullptr, car);
  ai_fn_004065f0(self, nullptr, car);
  void* race_mgr = ext_00538ac0();
  if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(race_mgr, 0x30)) {
    state_var<std::int32_t>(0x00bdaa34) = 0;
  }
}

// 004066b0
void __fastcall ai_fn_004066b0(void* /*self*/, void* /*edx*/, void* car) {
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.7f);
  field<Byte>(car, 0x1b32) = 0;
}

// 004066f0
void __fastcall ai_fn_004066f0(void* /*self*/, void* /*edx*/, void* car) {
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00406770
void __fastcall ai_fn_00406770(void* /*self*/, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) |= 0x200u;
  field<Byte>(car, 0x1b60) = 0;
  void* st = state_ptr(0x00bd7924);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.7f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00406820
void __fastcall ai_fn_00406820(void* self, void* /*edx*/, void* car) {
  field<std::int32_t>(car, 0x1b0a) = 1;
  field<Byte>(car, 0x1b60) = 0;
  void* st = state_ptr(0x00bd7924);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.7f);
  float v_pace = state_var<float>(0x0074b080) * 0.012408f;
  float v_target = ext_00527560(state_ptr(0x00bd7954), car, 0u);
  std::int32_t idx = state_var<std::int32_t>(0x00bdbd00);
  float inv_decel =
      1.0f / field<float>(state_ptr(0x0071e8a8), static_cast<Word>(idx) * 4u);
  float t_decel = (v_pace - v_target) * inv_decel;
  field<float>(self, 0x10) = t_decel;
  float dist_decel = (v_target + v_pace) * t_decel * 0.5f;
  field<float>(self, 0x0c) = dist_decel;
  float base_t = v_pace * 165.30019f;
  field<float>(self, 0x14) = base_t;
  float rem_s = ai_fn_00406990(car, dist_decel);
  float total_t = (rem_s - base_t * v_pace * 0.5f) / v_pace + base_t;
  field<float>(self, 0x14) = total_t;
  float t_min = (t_decel < total_t) ? t_decel : total_t;
  float v_acc = 0.0060496f * t_min;
  field<float>(self, 0x1c) = 0.0060496f;
  field<Byte>(car, 0x1b32) = 0;
  state_var<float>(0x00760d44) = 0.0f;
  float t_const = (v_acc * t_min - 2.0f * rem_s) / (v_acc - v_pace);
  float t_ramp = t_min - t_const;
  field<float>(self, 0x18) = t_ramp;
  float v_ramp = t_ramp * 0.0060496f;
  field<float>(self, 0x24) = v_ramp;
  field<float>(self, 0x20) = (v_pace - v_ramp) / t_const;
}

// 00406990
float __cdecl ai_fn_00406990(void* car, float target_s) {
  float car_s = field<float>(car, 0x186a);
  if (ext_00516e1a() * 0.5f < car_s) {
    return target_s - (car_s - ext_00516e1a());
  }
  return target_s - car_s;
}

// 004069e0
void __fastcall ai_fn_004069e0(void* self, void* /*edx*/, void* car) {
  bool has_ahead = false;
  std::int32_t car_idx = field<std::int32_t>(car, 0x5b2);
  field<std::int32_t>(car, 0x1b2e) = 0;
  void* grid = ext_00413e20();
  if (car_idx != -1) {
    Byte* entry = static_cast<Byte*>(grid) + car_idx * 13;
    if (field<std::int32_t>(entry, 0x18c) != -1 &&
        field<std::int32_t>(entry, 0x188) != -1) {
      std::int32_t row = field<std::int32_t>(car, 0x1afe);
      void* grid2 = ext_00413e20();
      if (row >= 0 && row < field<std::int32_t>(grid2, 0x3f4)) {
        std::int32_t col = field<std::int32_t>(car, 0x1b02);
        std::int32_t ahead_idx = field<std::int32_t>(
            grid2, static_cast<Word>(row + col * 2) * 4u + 0x0c);
        if (ahead_idx >= 0) {
          void* ahead_car = ext_004f5970(ahead_idx);
          if (field<std::int32_t>(ahead_car, 0x04) != 0) {
            has_ahead = true;
          }
        }
      }
    }
  }
  float lead_t = field<float>(self, 0x14) + 72.0f;
  void* race_mgr = ext_00415210();
  std::int32_t leader_idx =
      vcall<std::int32_t(__thiscall*)(void*)>(race_mgr, 0x34)(race_mgr);
  if (leader_idx >= 0) {
    void* leader = ext_004f5970(leader_idx);
    float leader_speed = field<float>(leader, 0x1872);
    if (has_ahead) {
      float accum = state_var<float>(0x00760d44) + leader_speed;
      state_var<float>(0x00760d44) = accum;
      lead_t = (1.0f - accum / field<float>(self, 0x0c)) * field<float>(self, 0x10);
    } else {
      float leader_s = field<float>(leader, 0x186a);
      if (ext_00516e1a() * 0.1f < leader_s) {
        if (leader_speed < 0.1f) {
          leader_speed = 0.1f;
        }
        float tmp_c = 0.0f;
        ext_005273a0(state_ptr(0x00bd7954), leader, 0.0f, &leader_s, &lead_t,
                     &tmp_c);
        float leader_target_v = ext_00527560(state_ptr(0x00bd7954), leader,
                                             field<Word>(leader, 0x186e));
        lead_t = (leader_target_v / leader_speed) * lead_t +
                 field<float>(self, 0x10);
      }
    }
  }
  if (field<float>(self, 0x14) >= lead_t) {
    float v_pace = state_var<float>(0x0074b080) * 0.012408f;
    field<std::int32_t>(car, 0x1b0a) = 0;
    float a1 = 0.0060496f;
    float v_acc = lead_t * 0.0060496f;
    float d_acc = v_acc * lead_t;
    float rem_s = ai_fn_00406990(car, field<float>(self, 0x0c));
    float t_const = (d_acc - 2.0f * rem_s) / (v_acc - v_pace);
    float t_ramp = lead_t - t_const;
    float v_ramp = t_ramp * 0.0060496f;
    float a2 = (v_pace - v_ramp) / t_const;
    if (v_ramp > field<float>(self, 0x24) || t_ramp > field<float>(self, 0x18)) {
      a1 = field<float>(self, 0x1c);
      a2 = field<float>(self, 0x20);
      t_ramp = field<float>(self, 0x18);
      v_ramp = field<float>(self, 0x24);
    }
    state_var<float>(0x00760f24) = v_ramp;
    state_var<float>(0x00760f2c) = a2;
    state_var<std::int32_t>(0x00760f20) = 1;
    state_var<float>(0x00760f28) = a1;
    state_var<float>(0x00760f30) = t_ramp + 108.0f;
    void* mgr = field<void*>(car, 0x13a3);
    vcall<void(__thiscall*)(void*, void*)>(mgr, 0x04)(mgr, car);
  }
}

// 00406c40
void __fastcall ai_fn_00406c40(void* self, void* /*edx*/, void* car) {
  std::int32_t phase = field<std::int32_t>(self, 0x0c);
  field<float>(car, 0x1b85) = 0.0f;
  field<Word>(car, 0x139f) |= 0x200u;
  field<float>(car, 0x1b89) = 0.0f;
  if (phase == 1) {
    field<float>(car, 0x1b71) = field<float>(self, 0x14);
  } else {
    field<float>(car, 0x1b71) = 0.0060496f;
  }
  field<float>(self, 0x20) = 0.0f;
  field<std::int32_t>(car, 0x1b0a) = 1;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 4);
  ext_0052bea0(car, 2);
  ext_0052bea0(car, 5);
  ext_0052bea0(car, 3);
  ext_0052bea0(car, 1);
  if (ext_0052c0a0(car) != 0) {
    void* st = state_ptr(0x00bd7894);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = st;
      field<void*>(car, 0x13b7) = st;
      field<void*>(car, 0x13b3) = st;
      vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
    } else {
      field<void*>(car, 0x13b7) = st;
      field<Byte>(car, 0x16b9) = 1;
    }
  } else {
    ext_0052bec0(car, 4);
    void* st = state_ptr(0x00bd797c);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = st;
      field<void*>(car, 0x13b7) = st;
      field<void*>(car, 0x13b3) = st;
      vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
    } else {
      field<void*>(car, 0x13b7) = st;
      field<Byte>(car, 0x16b9) = 1;
    }
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  ext_0052b930(car);
  field<Byte>(car, 0x1b32) = 0;
}

// 00406d70
void __fastcall ai_fn_00406d70(void* self, void* /*edx*/, void* /*car*/) {
  state_var<float>(0x00760d58) = field<float>(self, 0x10);
  state_var<float>(0x00760d5c) = field<float>(self, 0x14);
  state_var<float>(0x00760d60) = field<float>(self, 0x18);
  state_var<std::int32_t>(0x00760d54) = field<std::int32_t>(self, 0x0c);
  state_var<float>(0x00760d64) =
      field<float>(self, 0x1c) - field<float>(self, 0x20);
}

// 00406db0
void __fastcall ai_fn_00406db0(void* self, void* /*edx*/, void* car) {
  float elapsed = field<float>(self, 0x20) + 1.0f;
  field<float>(self, 0x20) = elapsed;
  field<std::int32_t>(car, 0x1b2e) = 0;
  std::int32_t phase = field<std::int32_t>(self, 0x0c);
  bool done_phase = false;
  if (phase == 1) {
    if (field<float>(car, 0x1872) < field<float>(self, 0x10) &&
        elapsed < field<float>(self, 0x1c)) {
      field<float>(car, 0x1b71) = field<float>(self, 0x14);
      done_phase = true;
    } else {
      field<std::int32_t>(self, 0x0c) = 2;
      phase = 2;
    }
  }
  if (!done_phase && phase == 2) {
    if ((state_var<float>(0x0074b080) + 1.0f) * 0.012408f <
        field<float>(car, 0x1872)) {
      field<float>(car, 0x1b71) = field<float>(self, 0x18);
      done_phase = true;
    } else {
      field<std::int32_t>(self, 0x0c) = 0;
    }
  }
  if (!done_phase) {
    if (field<void*>(car, 0x13b3) == state_ptr(0x00bd797c)) {
      void* st = state_ptr(0x00bd7904);
      if (field<void*>(car, 0x13b7) == nullptr) {
        field<void*>(car, 0x1b91) = st;
        field<void*>(car, 0x13b7) = st;
        field<void*>(car, 0x13b3) = st;
        vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
      } else {
        field<void*>(car, 0x13b7) = st;
        field<Byte>(car, 0x16b9) = 1;
      }
    }
    field<float>(car, 0x1b71) = 0.0060496f;
  }
  void* lane = field<void*>(car, 0x21e8);
  if (ext_0052f2c0(field<float>(car, 0x186a), field<float>(lane, 0x24),
                   field<float>(lane, 0x30)) == 0) {
    std::int32_t car_idx = field<std::int32_t>(car, 0x5b2);
    void* grid = ext_00413e20();
    bool clear_timer = true;
    if (car_idx != -1) {
      Byte* entry = static_cast<Byte*>(grid) + car_idx * 13;
      if (field<std::int32_t>(entry, 0x18c) != -1 &&
          field<std::int32_t>(entry, 0x188) != -1) {
        float end_s = ext_0051700a(field<float>(lane, 0x38) +
                                   state_var<float>(0x0074b068));
        if (ext_0052f2c0(field<float>(car, 0x186a),
                         state_var<float>(0x0074b068), end_s) == 0) {
          void* grid2 = ext_00413e20();
          std::int32_t row =
              (car_idx >= 0 && car_idx < 0x30)
                  ? field<std::int32_t>(
                        static_cast<Byte*>(grid2) + car_idx * 13, 0x188)
                  : -1;
          void* grid3 = ext_00413e20();
          std::int32_t col =
              (car_idx >= 0 && car_idx < 0x30)
                  ? field<std::int32_t>(
                        static_cast<Byte*>(grid3) + car_idx * 13, 0x18c)
                  : -1;
          void* grid4 = ext_00413e20();
          if (row >= 0 && row < field<std::int32_t>(grid4, 0x3f4)) {
            std::int32_t ahead_idx = field<std::int32_t>(
                grid4, static_cast<Word>(row + col * 2) * 4u + 0x0c);
            if (ahead_idx >= 0) {
              void* ahead = ext_004f5970(ahead_idx);
              if (field<std::int32_t>(ahead, 0x04) != 0) {
                void* ahead2 = ext_004f5970(ahead_idx);
                if (ext_00516d3a(field<float>(ahead2, 0x186a),
                                 field<float>(car, 0x186a)) <= 0.0f) {
                  clear_timer = false;
                }
              }
            }
          }
        }
      }
    }
    if (clear_timer) {
      field<std::int32_t>(car, 0x1b0a) = 0;
    }
  }
  ai_fn_00404ce0(car);
}

// 00406fd0
void __fastcall ai_fn_00406fd0(void* self, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) &= ~0x200u;
  void* sub = field<void*>(car, 0x13b3);
  float lat = vcall<float(__thiscall*)(void*, void*, Word)>(sub, 0x40)(
                  sub, car, field<Word>(car, 0x186e)) *
              0.4f;
  field<float>(car, 0x1b89) = lat;
  field<float>(car, 0x1b85) = lat;
  std::int32_t phase = field<std::int32_t>(self, 0x0c);
  void* next_st = nullptr;
  if (phase == 1) {
    field<float>(car, 0x1b71) = field<float>(self, 0x14);
    next_st = state_ptr(0x00bd7954);
  } else if (phase == 2) {
    field<float>(car, 0x1b71) = field<float>(self, 0x18);
    next_st = state_ptr(0x00bd7954);
  } else {
    field<float>(car, 0x1b71) = 0.0060496f;
    next_st = state_ptr(0x00bd78ec);
  }
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = next_st;
    field<void*>(car, 0x13b7) = next_st;
    field<void*>(car, 0x13b3) = next_st;
    vcall<void(__thiscall*)(void*, void*)>(next_st, 0x00)(next_st, car);
  } else {
    field<void*>(car, 0x13b7) = next_st;
    field<Byte>(car, 0x16b9) = 1;
  }
  field<float>(self, 0x20) = 0.0f;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.7f);
  field<Byte>(car, 0x1b32) = 0;
}

// 004070f0
void __fastcall ai_fn_004070f0(void* self, void* /*edx*/, void* car) {
  float elapsed = field<float>(self, 0x20) + 1.0f;
  field<float>(self, 0x20) = elapsed;
  field<std::int32_t>(car, 0x1b2e) = 0;
  void* sub = field<void*>(car, 0x13b3);
  float lat = vcall<float(__thiscall*)(void*, void*, Word)>(sub, 0x40)(
                  sub, car, field<Word>(car, 0x186e)) *
              0.4f;
  field<float>(car, 0x1b89) = lat;
  field<float>(car, 0x1b85) = lat;
  std::int32_t phase = field<std::int32_t>(self, 0x0c);
  if (phase == 1) {
    if (field<float>(car, 0x1872) < field<float>(self, 0x10) &&
        elapsed < field<float>(self, 0x1c)) {
      field<float>(car, 0x1b71) = field<float>(self, 0x14);
      return;
    }
    field<std::int32_t>(self, 0x0c) = 2;
    phase = 2;
  }
  if (phase == 2) {
    if ((state_var<float>(0x0074b080) + 1.0f) * 0.012408f <
        field<float>(car, 0x1872)) {
      field<float>(car, 0x1b71) = field<float>(self, 0x18);
      return;
    }
    field<std::int32_t>(self, 0x0c) = 0;
    void* st = state_ptr(0x00bd78ec);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = st;
      field<void*>(car, 0x13b7) = st;
      field<void*>(car, 0x13b3) = st;
      vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
    } else {
      field<void*>(car, 0x13b7) = st;
      field<Byte>(car, 0x16b9) = 1;
    }
  }
  field<float>(car, 0x1b71) = 0.0060496f;
}

// 00407210
void __fastcall ai_fn_00407210(void* /*self*/, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) &= ~0x200u;
  void* st = state_ptr(0x00bd78ec);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_005267d0(st, car,
               reinterpret_cast<float*>(static_cast<Byte*>(car) + 0x1b85),
               reinterpret_cast<float*>(static_cast<Byte*>(car) + 0x1b89), car);
  void* sub = field<void*>(car, 0x13b3);
  float lat = vcall<float(__thiscall*)(void*, void*, Word)>(sub, 0x40)(
                  sub, car, field<Word>(car, 0x186e)) *
              0.4f;
  field<float>(car, 0x1b71) = 0.0022686f;
  field<std::int32_t>(car, 0x16ba) = 0;
  field<float>(car, 0x1b81) = lat;
  field<float>(car, 0x1b7d) = lat;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.7f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00407300
void __fastcall ai_fn_00407300(void* /*self*/, void* /*edx*/, void* car) {
  field<std::int32_t>(car, 0x1b2e) = 0;
  void* sub = field<void*>(car, 0x13b3);
  float lat = vcall<float(__thiscall*)(void*, void*, Word)>(sub, 0x40)(
                  sub, car, field<Word>(car, 0x186e)) *
              0.4f;
  field<float>(car, 0x1b89) = lat;
  field<float>(car, 0x1b85) = lat;
  if (ext_00417fc0(ext_00415210()) == 6 || ext_00509b60(-1) > 4) {
    void* lane = field<void*>(car, 0x21e8);
    if (ext_0052f2c0(field<float>(car, 0x186a), state_var<float>(0x0074b068),
                     field<float>(lane, 0x24)) != 0) {
      void* mgr = field<void*>(car, 0x13a3);
      vcall<void(__thiscall*)(void*, void*)>(mgr, 0x04)(mgr, car);
    }
  }
  float d1 = field<float>(car, 0x1b7d) - field<float>(car, 0x1b85);
  if (d1 > 0.14f) {
    d1 = 0.14f;
  } else if (d1 < -0.14f) {
    d1 = -0.14f;
  }
  field<float>(car, 0x1b85) += d1;
  float d2 = field<float>(car, 0x1b81) - field<float>(car, 0x1b89);
  if (d2 > 0.14f) {
    d2 = 0.14f;
  } else if (d2 < -0.14f) {
    d2 = -0.14f;
  }
  field<float>(car, 0x1b89) += d2;
}

// 00407430
void __fastcall ai_fn_00407430(void* /*self*/, void* /*edx*/, void* car) {
  field<float>(car, 0x1b85) = 0.0f;
  field<Word>(car, 0x139f) &= ~0x200u;
  field<float>(car, 0x1b89) = 0.0f;
  field<float>(car, 0x1b71) = 0.003781f;
  field<std::int32_t>(car, 0x16ba) = 0;
  ext_0052bea0(car, 1);
  ext_0052bea0(car, 3);
  ext_0052bea0(car, 5);
  void* st = state_ptr(0x00bd78dc);
  if (field<void*>(car, 0x13b7) == nullptr) {
    field<void*>(car, 0x1b91) = st;
    field<void*>(car, 0x13b7) = st;
    field<void*>(car, 0x13b3) = st;
    vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  } else {
    field<void*>(car, 0x13b7) = st;
    field<Byte>(car, 0x16b9) = 1;
  }
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00407510
void __fastcall ai_fn_00407510(void* /*self*/, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) &= ~0x200u;
  void* st = state_ptr(0x00bd78f8);
  field<void*>(car, 0x1b91) = st;
  field<void*>(car, 0x13b7) = st;
  field<void*>(car, 0x13b3) = st;
  vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.7f);
  field<Byte>(car, 0x1b32) = 0;
}

// 00407570
void __fastcall ai_fn_00407570(void* /*self*/, void* /*edx*/, void* car) {
  field<std::int32_t>(car, 0x1b2e) = 0;
  if ((field<Word>(car, 0x554) & 0x20u) != 0x20u) {
    Byte* sub = static_cast<Byte*>(car) + 0x0c;
    ext_0051a7d0(sub, 1);
    ext_0051a800(sub, 1);
  }
}

// 004075b0
void __fastcall ai_fn_004075b0(void* /*self*/, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) &= ~0x200u;
  void* query_obj = nullptr;
  if (ext_00535490(car) != 0) {
    void* st = state_ptr(0x00bd78ec);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = st;
      field<void*>(car, 0x13b7) = st;
      field<void*>(car, 0x13b3) = st;
      vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
    } else {
      field<void*>(car, 0x13b7) = st;
      field<Byte>(car, 0x16b9) = 1;
    }
    query_obj = state_ptr(0x00bd7954);
  } else {
    void* st = state_ptr(0x00bd7904);
    if (field<void*>(car, 0x13b7) == nullptr) {
      field<void*>(car, 0x1b91) = st;
      field<void*>(car, 0x13b7) = st;
      field<void*>(car, 0x13b3) = st;
      vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
    } else {
      field<void*>(car, 0x13b7) = st;
      field<Byte>(car, 0x16b9) = 1;
    }
    query_obj = field<void*>(car, 0x13bb);
  }
  ext_005267a0(query_obj, car,
               reinterpret_cast<float*>(static_cast<Byte*>(car) + 0x1b85),
               reinterpret_cast<float*>(static_cast<Byte*>(car) + 0x1b89), car);
  if (field<float>(car, 0x1b85) <= 0.0f) {
    field<float>(car, 0x1b85) = 0.0f;
  }
  if (field<float>(car, 0x1b89) <= 0.0f) {
    field<float>(car, 0x1b89) = 0.0f;
  }
  field<float>(car, 0x1b71) = 0.0030248f;
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 0.7f);
  field<std::int32_t>(car, 0x1b0a) = 1;
  field<std::int32_t>(car, 0x16ba) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 00407700
void __fastcall ai_fn_00407700(void* /*self*/, void* /*edx*/, void* car) {
  field<std::int32_t>(car, 0x1b2e) = 0;
  if (field<float>(car, 0x1872) > 0.1f) {
    float d1 = -field<float>(car, 0x1b85);
    if (d1 > 0.07f) {
      d1 = 0.07f;
    } else if (d1 < -0.07f) {
      d1 = -0.07f;
    }
    field<float>(car, 0x1b85) += d1;
    float d2 = -field<float>(car, 0x1b89);
    if (d2 > 0.07f) {
      d2 = 0.07f;
    } else if (d2 < -0.07f) {
      d2 = -0.07f;
    }
    field<float>(car, 0x1b89) += d2;
  }
  if (state_var<float>(0x0074b080) * 0.008313361f < field<float>(car, 0x1872)) {
    field<std::int32_t>(car, 0x1b0a) = 0;
  }
}

// 004077d0
void __fastcall ai_fn_004077d0(void* /*self*/, void* /*edx*/, void* car) {
  field<std::int32_t>(car, 0x1b0a) = -1;
  field<Word>(car, 0x139f) &= ~0x200u;
  void* st = state_ptr(0x00bd78f8);
  field<void*>(car, 0x1b91) = st;
  field<void*>(car, 0x13b7) = st;
  field<void*>(car, 0x13b3) = st;
  vcall<void(__thiscall*)(void*, void*)>(st, 0x00)(st, car);
  ext_00521bc0(static_cast<Byte*>(car) + 0x61f);
  ext_0052f7d0(car);
  field<std::int32_t>(car, 0x1a7e) = 0;
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 00407860
void __fastcall ai_fn_00407860(void* /*self*/, void* /*edx*/, void* car) {
  field<std::int32_t>(car, 0x1b2e) = 0;
  if (ext_00509b60(-1) >= 2) {
    std::int32_t timer = field<std::int32_t>(car, 0x1b0a);
    if (timer < 0) {
      field<std::int32_t>(car, 0x1b0a) =
          90 - static_cast<std::int32_t>(ext_005f56b0(0) * -90.0);
    } else {
      if (timer > 0) {
        field<std::int32_t>(car, 0x1b0a) = timer - 1;
      }
      if (field<std::int32_t>(car, 0x1b0a) == 0) {
        void* mgr = field<void*>(car, 0x13a3);
        vcall<void(__thiscall*)(void*, void*)>(mgr, 0x04)(mgr, car);
      }
    }
  }
  void* race_mgr = ext_00538ac0();
  if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(race_mgr, 0x30)) {
    state_var<std::int32_t>(0x00bdaa34) = 0;
  }
}

// 004078f0
void __fastcall ai_fn_004078f0(void* /*self*/, void* /*edx*/, void* car) {
  field<Word>(car, 0x139f) &= ~0x200u;
  ext_0051a800(static_cast<Byte*>(car) + 0x0c, 1);
  field<Word>(car, 0x139f) |= 4u;
  field<std::int32_t>(car, 0x1b0a) = -1;
  ext_004f7680(static_cast<Byte*>(car) + 0x16be, 1.0f);
  field<Byte>(car, 0x1b37) = 0;
  field<Byte>(car, 0x1b32) = 0;
}

// 00407960
void __fastcall ai_fn_00407960(void* /*self*/, void* /*edx*/, void* car) {
  field<std::int32_t>(car, 0x1b2e) = 0;
  if (field<std::int32_t>(car, 0x1b0a) < 0) {
    void* lead = state_var<void*>(0x00760b38);
    void* lead_st = field<void*>(lead, 0x13a7);
    if (field<std::int32_t>(lead_st, 0x08) == 0x23) {
      field<Word>(car, 0x139f) =
          (field<Word>(car, 0x139f) & 0xfffffff9u) | 8u;
      field<std::int32_t>(car, 0x1b0a) =
          40 - static_cast<std::int32_t>(ext_005f56b0(0) * -26.0);
    }
  }
  if (field<std::int32_t>(car, 0x1b0a) > 0) {
    field<std::int32_t>(car, 0x1b0a) -= 1;
  }
  if (field<std::int32_t>(car, 0x1b0a) == 0) {
    void* mgr = field<void*>(car, 0x13a3);
    vcall<void(__thiscall*)(void*, void*)>(mgr, 0x04)(mgr, car);
  }
  void* race_mgr = ext_00538ac0();
  if (field<std::int32_t>(car, 0x5b2) == field<std::int32_t>(race_mgr, 0x30)) {
    state_var<std::int32_t>(0x00bdaa34) = 0;
  }
}

// --- Grid / start / caution / racing AI state methods + high methods (29 functions) ---

// 00407a10
void __fastcall ai_fn_00407a10(void* /*self*/, void* /*edx*/, void* vehicle) {
    void* target = ai_fn_00405000(vehicle);
    float gap = ai_fn_00407aa0(target);
    if (field<std::int32_t>(vehicle, 0x1b0a) >= 0) {
        gap = ai_fn_00404e40(target);
    }
    float dist = ext_0052b070(vehicle, target);
    float desired_gap = (dist - gap) * 0.5f + gap;
    if (target == state_var<void*>(0x00760b38)) {
        desired_gap = gap;
    }
    ai_fn_00404e60(vehicle, target, desired_gap, gap);
    field<float>(vehicle, 0x1b71) = ai_fn_00405140(vehicle);
}

// 00407aa0
float __cdecl ai_fn_00407aa0(void* target) {
    if (target == state_var<void*>(0x00760b38)) {
        return 13.0656233f;
    }
    return 6.53281164f;
}

// 00407ac0
void __fastcall ai_fn_00407ac0(void* self, void* /*edx*/, void* vehicle) {
    field<Word>(vehicle, 0x139f) &= ~0x200u;
    field<std::int32_t>(vehicle, 0x21e8) = ext_004fff50(0);
    Byte flag = ext_00535490(vehicle);
    void* cur_state = field<void*>(vehicle, 0x13b7);
    void* line_obj = nullptr;

    if (flag != 0) {
        void* s = state_ptr(0x00bd7954);
        field<void*>(vehicle, 0x13b7) = s;
        if (cur_state == nullptr) {
            field<void*>(vehicle, 0x1b91) = s;
            field<void*>(vehicle, 0x13b3) = s;
            vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
        } else {
            field<Byte>(vehicle, 0x16b9) = 1;
        }
        line_obj = s;
    } else {
        void* s = state_ptr(0x00bd79a4);
        if (cur_state == nullptr) {
            field<void*>(vehicle, 0x1b91) = s;
            field<void*>(vehicle, 0x13b7) = s;
            field<void*>(vehicle, 0x13b3) = s;
            vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
        } else {
            field<void*>(vehicle, 0x13b7) = s;
            field<Byte>(vehicle, 0x16b9) = 1;
        }
        line_obj = field<void*>(vehicle, 0x13bb);
    }

    float* p_left = &field<float>(vehicle, 0x1b85);
    float* p_right = &field<float>(vehicle, 0x1b89);
    ext_005267a0(line_obj, vehicle, p_left, p_right, vehicle);
    if (*p_left <= 0.0f) {
        *p_left = 0.0f;
    }
    if (*p_right <= 0.0f) {
        *p_right = 0.0f;
    }

    field<Word>(vehicle, 0x16ba) = 0;
    ext_0052bea0(vehicle, 1);
    ext_0052bea0(vehicle, 3);
    ext_0052bea0(vehicle, 5);
    ext_0052bea0(vehicle, 2);
    ai_fn_00407a10(self, nullptr, vehicle);

    void* grid = ext_00413e20();
    if (field<std::int32_t>(grid, 0x3f4) != 2) {
        field<float>(vehicle, 0x1b7d) = 2.0f;
        field<float>(vehicle, 0x1b81) = 2.0f;
    } else {
        std::int32_t col = field<std::int32_t>(vehicle, 0x1afe);
        ext_00413e20();
        if (ext_0041aad0(ext_00415210()) > 0) {
            col = 1 - col;
        }
        void* track = ext_00544bf0();
        bool is_cw = ((field<Word>(track, 0x4c) & 0xf000u) == 0x2000u);
        if ((col != 0) == is_cw) {
            field<float>(vehicle, 0x1b7d) = 1.0f;
            field<float>(vehicle, 0x1b81) = 5.0f;
        } else {
            field<float>(vehicle, 0x1b7d) = 5.0f;
            field<float>(vehicle, 0x1b81) = 1.0f;
        }
    }

    ext_004f7680(&field<Byte>(vehicle, 0x16be), 1.0f);
    field<std::int32_t>(vehicle, 0x1b0a) = -1;
    field<Byte>(vehicle, 0x1b32) = 0;
}

// 00407ca0
void __fastcall ai_fn_00407ca0(void* /*self*/, void* /*edx*/, void* vehicle) {
    field<float>(vehicle, 0x1b85) = field<float>(vehicle, 0x1b7d);
    field<float>(vehicle, 0x1b89) = field<float>(vehicle, 0x1b81);
    vcall<void(__thiscall*)(void*)>(vehicle, 0x24)(vehicle);
}

// 00407cd0
void __fastcall ai_fn_00407cd0(void* self, void* /*edx*/, void* vehicle) {
    field<Word>(vehicle, 0x1b2e) = 0;
    ai_fn_00407a10(self, nullptr, vehicle);

    if (field<float>(vehicle, 0x1872) > 0.1f) {
        float d1 = field<float>(vehicle, 0x1b7d) - field<float>(vehicle, 0x1b85);
        if (d1 > 0.14f) {
            d1 = 0.14f;
        } else if (d1 < -0.14f) {
            d1 = -0.14f;
        }
        field<float>(vehicle, 0x1b85) += d1;

        float d2 = field<float>(vehicle, 0x1b81) - field<float>(vehicle, 0x1b89);
        if (d2 > 0.14f) {
            d2 = 0.14f;
        } else if (d2 < -0.14f) {
            d2 = -0.14f;
        }
        field<float>(vehicle, 0x1b89) += d2;
    }

    if (field<std::int32_t>(vehicle, 0x1b0a) < 0 &&
        state_var<float>(0x0074b080) * 0.006204f < field<float>(vehicle, 0x1872)) {
        field<std::int32_t>(vehicle, 0x1b0a) = 0;
        if (field<void*>(vehicle, 0x13b3) != state_ptr(0x00bd7954)) {
            float seg_f = field<float>(vehicle, 0x186a) * state_var<float>(0x00760e48);
            std::int32_t seg = static_cast<std::int32_t>(std::lrintf(seg_f));
            float lat = field<float>(vehicle, 0x1886);
            float line_lat = ext_005274a0(state_ptr(0x00bd7954), vehicle, seg, 0, 0);
            bool gt_lat = (line_lat > lat);

            std::int32_t col = field<std::int32_t>(vehicle, 0x1afe);
            ext_00413e20();
            if (ext_0041aad0(ext_00415210()) > 0) {
                col = 1 - col;
            }
            void* track = ext_00544bf0();
            bool side = ((field<Word>(track, 0x4c) & 0xf000u) == 0x2000u) ? (col == 0) : (col != 0);
            if (side == gt_lat) {
                field<std::int32_t>(vehicle, 0x1b0a) = 2;
            }
        }
    }

    ai_fn_00404ce0(vehicle);
    void* cam = ext_00538ac0();
    if (field<std::int32_t>(vehicle, 0x5b2) == field<std::int32_t>(cam, 0x30)) {
        state_var<Word>(0x00bdaa34) = 0;
    }
}

// 00407eb0
void __fastcall ai_fn_00407eb0(void* /*self*/, void* /*edx*/, void* vehicle) {
    void* target = ai_fn_00405000(vehicle);
    float gap = ai_fn_00404e40(target);
    float dist = ext_0052b070(vehicle, target);
    float desired_gap = (dist - gap) * 0.5f + gap;
    ai_fn_00404e60(vehicle, target, desired_gap, gap);
    field<float>(vehicle, 0x1b71) = ai_fn_00405140(vehicle);
    ai_fn_00407f20(vehicle, target, &field<float>(vehicle, 0x1b7d), &field<float>(vehicle, 0x1b81));
}

// 00407f20
void __cdecl ai_fn_00407f20(void* vehicle, void* target, float* out_a, float* out_b) {
    void* seg_table = state_var<void*>(0x00bd796c);
    state_var<Byte>(0x00760fac) = 0;
    std::int32_t seg_idx = field<std::int32_t>(vehicle, 0x186e);
    float track_width = field<float>(seg_table, seg_idx << 6);

    void* grid = ext_00413e20();
    if (field<std::int32_t>(grid, 0x3f4) == 2) {
        float narrow = track_width * 0.1f;
        float wide = track_width * 0.6f;
        if (wide < narrow + 4.0f) {
            wide = narrow + 4.0f;
        }
        std::int32_t col = field<std::int32_t>(vehicle, 0x1afe);
        ext_00413e20();
        if (ext_0041aad0(ext_00415210()) > 0) {
            col = 1 - col;
        }
        void* track = ext_00544bf0();
        bool is_cw = ((field<Word>(track, 0x4c) & 0xf000u) == 0x2000u);
        if ((col != 0) == is_cw) {
            *out_a = narrow;
            *out_b = wide;
        } else {
            *out_a = wide;
            *out_b = narrow;
        }
        return;
    }

    if (ext_00417fc0(ext_00415210()) == 1) {
        *out_b = 0.5f;
        *out_a = 0.5f;
        if (target != nullptr &&
            ext_0052b070(vehicle, target) > 10.0f &&
            ai_fn_00408180(vehicle, target) != 0) {
            state_var<Byte>(0x00760fac) = 1;
        }
        return;
    }

    float q = track_width * 0.25f;
    *out_b = q;
    *out_a = q;
    if (target == nullptr) {
        return;
    }

    float thresh = 10.0f;
    if (target == state_var<void*>(0x00760b38)) {
        thresh = 20.0f;
    } else {
        std::int32_t row = field<std::int32_t>(vehicle, 0x1b02);
        if (row > 0) {
            std::int32_t target_id = field<std::int32_t>(target, 0x5b2);
            void* g = ext_00413e20();
            std::int32_t col = field<std::int32_t>(vehicle, 0x1afe);
            std::int32_t grid_id = -1;
            if (col >= 0 && col < field<std::int32_t>(g, 0x3f4)) {
                grid_id = field<std::int32_t>(g, (col + row * 2) * 4 - 4);
            }
            if (target_id != grid_id) {
                thresh = 20.0f;
            }
        }
    }

    if (ext_0052b070(vehicle, target) >= thresh && ai_fn_00408180(vehicle, target) != 0) {
        *out_a = 0.0f;
        *out_b = 0.0f;
        state_var<Byte>(0x00760fac) = 1;
        return;
    }

    float v_a = track_width * 0.4f;
    *out_a = v_a;
    float v_b = track_width * 0.05f;
    *out_b = v_b;
    if (v_a < 0.0f) {
        *out_a = 0.0f;
    }
    if (v_b < 0.0f) {
        *out_b = 0.0f;
    }
}

// 004081e0
void __fastcall ai_fn_004081e0(void* self, void* /*edx*/, void* vehicle) {
    field<Word>(vehicle, 0x139f) &= ~0x200u;
    void* s = state_ptr(0x00bd7954);
    if (field<void*>(vehicle, 0x13b7) == nullptr) {
        field<void*>(vehicle, 0x1b91) = s;
        field<void*>(vehicle, 0x13b7) = s;
        field<void*>(vehicle, 0x13b3) = s;
        vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
    } else {
        field<void*>(vehicle, 0x13b7) = s;
        field<Byte>(vehicle, 0x16b9) = 1;
    }

    ai_fn_00407eb0(self, nullptr, vehicle);

    float* p_left = &field<float>(vehicle, 0x1b85);
    float* p_right = &field<float>(vehicle, 0x1b89);
    ext_005267a0(s, vehicle, p_left, p_right, vehicle);
    if (*p_left <= 0.0f) {
        *p_left = 0.0f;
    }
    if (*p_right <= 0.0f) {
        *p_right = 0.0f;
    }

    field<Word>(vehicle, 0x16ba) = 0;
    ext_0052bea0(vehicle, 1);
    ext_0052bea0(vehicle, 3);
    ext_0052bea0(vehicle, 5);
    ext_0052bea0(vehicle, 2);
    ext_004f7680(&field<Byte>(vehicle, 0x16be), 1.0f);
    field<Byte>(vehicle, 0x1b32) = 0;
}

// 00408300
void __fastcall ai_fn_00408300(void* self, void* /*edx*/, void* vehicle) {
    ai_fn_00407eb0(self, nullptr, vehicle);

    float d1 = field<float>(vehicle, 0x1b7d) - field<float>(vehicle, 0x1b85);
    float lim1 = std::fabs(d1) * 0.014f;
    if (lim1 < 0.14f) {
        lim1 = 0.14f;
    }
    if (d1 > lim1) {
        d1 = lim1;
    }
    if (d1 < -lim1) {
        d1 = -lim1;
    }
    field<float>(vehicle, 0x1b85) += d1;

    float d2 = field<float>(vehicle, 0x1b81) - field<float>(vehicle, 0x1b89);
    float lim2 = std::fabs(d2) * 0.014f;
    if (lim2 < 0.14f) {
        lim2 = 0.14f;
    }
    if (d2 > lim2) {
        d2 = lim2;
    }
    if (d2 < -lim2) {
        d2 = -lim2;
    }
    field<float>(vehicle, 0x1b89) += d2;

    void* cam = ext_00538ac0();
    if (field<std::int32_t>(vehicle, 0x5b2) == field<std::int32_t>(cam, 0x30)) {
        state_var<Word>(0x00bdaa34) = 0;
    }
}

// 00408430
void __fastcall ai_fn_00408430(void* /*self*/, void* /*edx*/, void* vehicle) {
    void* target = ai_fn_00405000(vehicle);
    float gap = ai_fn_00408570(target);
    if (target == state_var<void*>(0x00760b38)) {
        float speed_thresh = (state_var<float>(0x0074b080) - 5.0f) * 0.012408f;
        if (speed_thresh > field<float>(target, 0x1872)) {
            target = nullptr;
        }
    }

    field<float>(vehicle, 0x1b71) = ai_fn_00405140(vehicle);

    void* grid = ext_00413e20();
    std::int32_t col = field<std::int32_t>(vehicle, 0x1afe);
    if (vcall<std::int32_t(__thiscall*)(void*, std::int32_t)>(grid, 0x24)(grid, col) ==
        field<std::int32_t>(vehicle, 0x5b2)) {
        field<float>(vehicle, 0x1b71) =
            ((state_var<float>(0x0074b080) + 2.0f) * 0.012408f - field<float>(vehicle, 0x1872)) * 0.05f;
        if (col > 0) {
            void* grid2 = ext_00413e20();
            std::int32_t prev_id =
                vcall<std::int32_t(__thiscall*)(void*, std::int32_t)>(grid2, 0x24)(grid2, col - 1);
            if (prev_id >= 0) {
                void* prev_veh = ext_004f5970(prev_id);
                if (field<Word>(prev_veh, 0x04) != 0) {
                    if (field<std::int32_t>(vehicle, 0x1b0a) < 0) {
                        field<std::int32_t>(vehicle, 0x1b0a) = -2;
                    }
                    target = ext_004f5970(prev_id);
                    gap = 0.25f;
                    field<float>(vehicle, 0x1b71) = 1.0e8f;
                }
            }
        }
    }

    if (target != nullptr) {
        gap = (ext_0052b070(vehicle, target) - gap) * 0.5f + gap;
        ai_fn_00404f30(vehicle, target, gap);
    }

    ai_fn_00407f20(vehicle, target, &field<float>(vehicle, 0x1b85), &field<float>(vehicle, 0x1b89));
}

// 00408570
float __cdecl ai_fn_00408570(void* target) {
    if (target == state_var<void*>(0x00760b38)) {
        return (state_var<float>(0x0074b260) * 5.02524f) * 2.0f;
    }
    return state_var<float>(0x0074b278) * 5.02524f;
}

// 004085a0
void __fastcall ai_fn_004085a0(void* self, void* /*edx*/, void* vehicle) {
    field<Word>(vehicle, 0x139f) &= ~0x200u;
    ai_fn_00408430(self, nullptr, vehicle);

    field<Word>(vehicle, 0x16ba) = 0;
    ext_0052bea0(vehicle, 1);
    ext_0052bea0(vehicle, 3);

    void* s = state_ptr(0x00bd7954);
    if (field<void*>(vehicle, 0x13b7) == nullptr) {
        field<void*>(vehicle, 0x1b91) = s;
        field<void*>(vehicle, 0x13b7) = s;
        field<void*>(vehicle, 0x13b3) = s;
        vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
    } else {
        field<void*>(vehicle, 0x13b7) = s;
        field<Byte>(vehicle, 0x16b9) = 1;
    }

    ext_004f7680(&field<Byte>(vehicle, 0x16be), 1.0f);
    field<std::int32_t>(vehicle, 0x1b0a) = -1;
    field<Byte>(vehicle, 0x1b32) = 1;
}

// 00408650
void __fastcall ai_fn_00408650(void* self, void* /*edx*/, void* vehicle) {
    ai_fn_00408430(self, nullptr, vehicle);

    Word flags_buf = 0;
    void* flag_ptr = ext_0053d5d0(ext_00415210(), &flags_buf);
    if ((*reinterpret_cast<Byte*>(flag_ptr) & 4u) != 0 || ext_00417fc0(ext_00415210()) == 7) {
        std::int32_t timer = field<std::int32_t>(vehicle, 0x1b0a);
        if (timer < 0) {
            if (timer == -2) {
                field<std::int32_t>(vehicle, 0x1b0a) = 13;
            } else {
                field<std::int32_t>(vehicle, 0x1b0a) =
                    static_cast<std::int32_t>(ext_005f56b0(0) * 18.0);
            }
        } else {
            field<std::int32_t>(vehicle, 0x1b0a) = timer - 1;
        }

        std::int32_t cur = field<std::int32_t>(vehicle, 0x1b0a);
        if (cur > 0) {
            field<float>(vehicle, 0x1b71) = 0.0f;
        } else if (cur == 0) {
            void* state_obj = field<void*>(vehicle, 0x13a3);
            vcall<void(__thiscall*)(void*, void*)>(state_obj, 0x04)(state_obj, vehicle);
        }
    }

    void* cam = ext_00538ac0();
    if (field<std::int32_t>(vehicle, 0x5b2) == field<std::int32_t>(cam, 0x30)) {
        state_var<Word>(0x00bdaa34) = 0;
    }
}

// 00408800
void __fastcall ai_fn_00408800(
    void* /*self*/, void* /*edx*/, void* vehicle, void* other, Byte* out_a, Byte* out_b) {
    *out_a = 1;
    *out_b = 1;
    if (other == state_var<void*>(0x00760b38)) {
        return;
    }

    std::int32_t veh_id = field<std::int32_t>(vehicle, 0x5b2);
    void* grid = ext_00413e20();
    if (veh_id == -1 ||
        field<std::int32_t>(grid, veh_id * 13 + 0x18c) == -1 ||
        field<std::int32_t>(grid, veh_id * 13 + 0x188) == -1) {
        return;
    }

    std::int32_t other_id = field<std::int32_t>(other, 0x5b2);
    grid = ext_00413e20();
    if (other_id == -1 ||
        field<std::int32_t>(grid, other_id * 13 + 0x18c) == -1 ||
        field<std::int32_t>(grid, other_id * 13 + 0x188) == -1) {
        return;
    }

    void* track = ext_00544bf0();
    std::int32_t dir = ((field<Word>(track, 0x4c) & 0xf000u) == 0x1000u) ? 1 : -1;

    grid = ext_00413e20();
    std::int32_t veh_col =
        (veh_id >= 0 && veh_id < 0x30) ? field<std::int32_t>(grid, veh_id * 13 + 0x188) : -1;
    veh_col *= dir;

    grid = ext_00413e20();
    std::int32_t other_col =
        (other_id >= 0 && other_id < 0x30) ? field<std::int32_t>(grid, other_id * 13 + 0x188) : -1;
    other_col *= dir;

    if (veh_col == -1 || other_col == -1) {
        return;
    }

    bool inverted = false;
    ext_00413e20();
    if (ext_0041aad0(ext_00415210()) > 0) {
        inverted = true;
    }
    track = ext_00544bf0();
    bool is_cw = ((field<Word>(track, 0x4c) & 0xf000u) == 0x2000u);
    if (is_cw != inverted) {
        veh_col = -veh_col;
        other_col = -other_col;
    }

    if (veh_col > other_col) {
        if (dir == 1) {
            *out_a = 0;
        } else {
            *out_b = 0;
        }
        return;
    }

    if (veh_col == other_col) {
        grid = ext_00413e20();
        std::int32_t veh_row =
            (veh_id >= 0 && veh_id < 0x30) ? field<std::int32_t>(grid, veh_id * 13 + 0x18c) : -1;
        grid = ext_00413e20();
        std::int32_t other_row =
            (other_id >= 0 && other_id < 0x30) ? field<std::int32_t>(grid, other_id * 13 + 0x18c) : -1;
        if (veh_row != -1 && other_row != -1 && other_row < veh_row) {
            if (dir == 1) {
                *out_a = 0;
            } else {
                *out_b = 0;
            }
        }
    }
}

// 004089f0
void __fastcall ai_fn_004089f0(void* /*self*/, void* /*edx*/, void* vehicle) {
    field<float>(vehicle, 0x1b71) = 1.0e8f;
    field<Word>(vehicle, 0x139f) &= ~0x200u;
    field<float>(vehicle, 0x1b85) = 0.0f;
    field<float>(vehicle, 0x1b89) = 0.0f;
    field<Word>(vehicle, 0x16ba) = 0;
    ext_0052bea0(vehicle, 1);
    ext_0052bea0(vehicle, 3);

    void* s = state_ptr(0x00bd7954);
    if (field<void*>(vehicle, 0x13b7) == nullptr) {
        field<void*>(vehicle, 0x1b91) = s;
        field<void*>(vehicle, 0x13b7) = s;
        field<void*>(vehicle, 0x13b3) = s;
        vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
    } else {
        field<void*>(vehicle, 0x13b7) = s;
        field<Byte>(vehicle, 0x16b9) = 1;
    }

    ext_004f7680(&field<Byte>(vehicle, 0x16be), 1.0f);
    field<Word>(vehicle, 0x1a82) = 0;
    field<std::int32_t>(vehicle, 0x1b0a) = 1;
    field<Byte>(vehicle, 0x1b32) = 1;
}

// 00408ac0
void __fastcall ai_fn_00408ac0(void* /*self*/, void* /*edx*/, void* vehicle) {
    ai_fn_00405cb0(vehicle, state_ptr(0x00bd7954));
    if (field<float>(vehicle, 0x186a) < 200.0f) {
        field<std::int32_t>(vehicle, 0x1b0a) = 0;
        void* state_obj = field<void*>(vehicle, 0x13a3);
        vcall<void(__thiscall*)(void*, void*)>(state_obj, 0x04)(state_obj, vehicle);
    }
    void* cam = ext_00538ac0();
    if (field<std::int32_t>(vehicle, 0x5b2) == field<std::int32_t>(cam, 0x30)) {
        state_var<Word>(0x00bdaa34) = 0;
    }
}

// 00408b20
void __fastcall ai_fn_00408b20(void* /*self*/, void* /*edx*/, void* vehicle) {
    void* target = ai_fn_00405000(vehicle);
    float gap = ai_fn_00404e40(target);
    float dist = ext_0052b070(vehicle, target);
    float desired_gap = (dist - gap) * 0.5f + gap;
    ai_fn_00404e60(vehicle, target, desired_gap, gap);
    ai_fn_00407f20(vehicle, target, &field<float>(vehicle, 0x1b85), &field<float>(vehicle, 0x1b89));
}

// 00408b90
void __fastcall ai_fn_00408b90(void* self, void* /*edx*/, void* vehicle) {
    field<Word>(vehicle, 0x139f) &= ~0x200u;
    ai_fn_00408b20(self, nullptr, vehicle);
    field<float>(vehicle, 0x1bea) = 1.5f;
    field<float>(vehicle, 0x1b71) = ai_fn_00405140(vehicle);
    field<Word>(vehicle, 0x16ba) = 0;
    ext_0052bea0(vehicle, 1);
    ext_0052bea0(vehicle, 3);
    ext_0052bea0(vehicle, 5);

    void* s = state_ptr(0x00bd7954);
    if (field<void*>(vehicle, 0x13b7) == nullptr) {
        field<void*>(vehicle, 0x1b91) = s;
        field<void*>(vehicle, 0x13b7) = s;
        field<void*>(vehicle, 0x13b3) = s;
        vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
    } else {
        field<void*>(vehicle, 0x13b7) = s;
        field<Byte>(vehicle, 0x16b9) = 1;
    }

    ext_004f7680(&field<Byte>(vehicle, 0x16be), 1.0f);
    field<Byte>(vehicle, 0x1b32) = 0;
}

// 00408c60
void __fastcall ai_fn_00408c60(void* self, void* /*edx*/, void* vehicle) {
    ai_fn_00408b20(self, nullptr, vehicle);
    ai_fn_00405cb0(vehicle, state_ptr(0x00bd7954));
    field<float>(vehicle, 0x1b71) = ai_fn_00405140(vehicle);
    void* cam = ext_00538ac0();
    if (field<std::int32_t>(vehicle, 0x5b2) == field<std::int32_t>(cam, 0x30)) {
        state_var<Word>(0x00bdaa34) = 0;
    }
}

// 00408cb0
void __fastcall ai_fn_00408cb0(void* /*self*/, void* /*edx*/, void* vehicle) {
    field<float>(vehicle, 0x1b71) = 1.0e8f;
    field<Word>(vehicle, 0x139f) &= ~0x200u;
    field<float>(vehicle, 0x1b85) = 0.0f;
    field<float>(vehicle, 0x1b89) = 0.0f;
    field<Word>(vehicle, 0x16ba) = 0;
    ext_0052bea0(vehicle, 1);
    ext_0052bea0(vehicle, 3);

    void* s = state_ptr(0x00bd7954);
    if (field<void*>(vehicle, 0x13b7) == nullptr) {
        field<void*>(vehicle, 0x1b91) = s;
        field<void*>(vehicle, 0x13b7) = s;
        field<void*>(vehicle, 0x13b3) = s;
        vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
    } else {
        field<void*>(vehicle, 0x13b7) = s;
        field<Byte>(vehicle, 0x16b9) = 1;
    }

    ext_004f7680(&field<Byte>(vehicle, 0x16be), static_cast<float>(field<double>(vehicle, 0x1dc3)));
    field<Byte>(vehicle, 0x1b32) = 0;
}

// 00408d60
void __fastcall ai_fn_00408d60(void* /*self*/, void* /*edx*/, void* vehicle) {
    ext_004f7680(&field<Byte>(vehicle, 0x16be), static_cast<float>(field<double>(vehicle, 0x1dc3)));
    ai_fn_00405cb0(vehicle, state_ptr(0x00bd7954));
}

// 00408d90
void __fastcall ai_fn_00408d90(void* /*self*/, void* /*edx*/, void* vehicle) {
    field<float>(vehicle, 0x1b71) = 1.0e8f;
    field<Word>(vehicle, 0x139f) &= ~0x200u;
    field<float>(vehicle, 0x1b85) = 0.0f;
    field<float>(vehicle, 0x1b89) = 0.0f;
    field<Word>(vehicle, 0x16ba) = 0;
    ext_0052bea0(vehicle, 1);
    ext_0052bea0(vehicle, 3);

    void* s = state_ptr(0x00bd7954);
    if (field<void*>(vehicle, 0x13b7) == nullptr) {
        field<void*>(vehicle, 0x1b91) = s;
        field<void*>(vehicle, 0x13b7) = s;
        field<void*>(vehicle, 0x13b3) = s;
        vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
    } else {
        field<void*>(vehicle, 0x13b7) = s;
        field<Byte>(vehicle, 0x16b9) = 1;
    }

    ext_004f7680(&field<Byte>(vehicle, 0x16be), static_cast<float>(field<double>(vehicle, 0x1dc3)));
    field<Byte>(vehicle, 0x1b32) = 0;
}

// 00408e40
void __fastcall ai_fn_00408e40(void* /*self*/, void* /*edx*/, void* vehicle) {
    ext_004f7680(&field<Byte>(vehicle, 0x16be), static_cast<float>(field<double>(vehicle, 0x1dc3)));
    ai_fn_00405cb0(vehicle, state_ptr(0x00bd7954));
}

// 00408e70
void __fastcall ai_fn_00408e70(void* /*self*/, void* /*edx*/, void* vehicle) {
    field<float>(vehicle, 0x1b71) = 1.0e8f;
    field<Word>(vehicle, 0x139f) &= ~0x200u;
    field<float>(vehicle, 0x1b85) = 0.0f;
    field<float>(vehicle, 0x1b89) = 0.0f;
    field<Word>(vehicle, 0x16ba) = 0;
    ext_0052bea0(vehicle, 1);
    ext_0052bea0(vehicle, 3);

    void* s = state_ptr(0x00bd7954);
    if (field<void*>(vehicle, 0x13b7) == nullptr) {
        field<void*>(vehicle, 0x1b91) = s;
        field<void*>(vehicle, 0x13b7) = s;
        field<void*>(vehicle, 0x13b3) = s;
        vcall<void(__thiscall*)(void*, void*)>(s, 0x00)(s, vehicle);
    } else {
        field<void*>(vehicle, 0x13b7) = s;
        field<Byte>(vehicle, 0x16b9) = 1;
    }

    ext_004f7680(&field<Byte>(vehicle, 0x16be), static_cast<float>(field<double>(vehicle, 0x1dc3)));
    field<Byte>(vehicle, 0x1b32) = 0;
}

// 00408f20
void __fastcall ai_fn_00408f20(void* /*self*/, void* /*edx*/, void* vehicle) {
    ext_004f7680(&field<Byte>(vehicle, 0x16be), static_cast<float>(field<double>(vehicle, 0x1dc3)));
    ai_fn_00405cb0(vehicle, state_ptr(0x00bd7954));
}

// 00409250
double __fastcall ai_fn_00409250(void* self, void* /*edx*/) {
    if (field<Word>(self, 0x04) == 0u && field<Word>(self, 0x08) == 0xbff00000u) {
        return -1.0;
    }
    double now = vcall<double(__thiscall*)(void*)>(self, 0x00)(self);
    if (now > field<double>(self, 0x04)) {
        return 0.0;
    }
    return field<double>(self, 0x04) - vcall<double(__thiscall*)(void*)>(self, 0x00)(self);
}

// 00409290
double __fastcall ai_fn_00409290(void* self, void* /*edx*/) {
    void* lock = &field<Byte>(self, 0x0c);
    ext_005f5890(lock);
    const Word* src = field<const Word*>(self, 0x00);
    const Word* mask = field<const Word*>(self, 0x08);
    Word words[2];
    words[0] = src[0] ^ mask[0];
    words[1] = src[1] ^ mask[1];
    ext_005f58a0(lock);
    double result = 0.0;
    std::memcpy(&result, words, sizeof(result));
    return result;
}

// 0051d3a0
void __fastcall ai_fn_0051d3a0(void* self, void* /*edx*/, void* vehicle) {
    std::int32_t car_idx = field<std::int32_t>(vehicle, 0x5b2);
    void* body = static_cast<Byte*>(state_ptr(0x00b32eec)) + car_idx * 0x32c;

    float saved_a0 = field<float>(body, 0x160);
    float saved_a1 = field<float>(body, 0x164);
    float saved_a2 = field<float>(body, 0x168);
    float saved_b0 = field<float>(body, 0x16c);
    float saved_b1 = field<float>(body, 0x170);
    float saved_b2 = field<float>(body, 0x174);

    float aero_f[3] = { 0.0f, 0.0f, 0.0f };
    float aero_t[3] = { 0.0f, 0.0f, 0.0f };
#if defined(NR2003_SERVER_FOREGROUND)
    nr::physics::server_compute_ai_blowover_aero_wrench(
#else
    nr::physics::compute_ai_blowover_aero_wrench(
#endif
        static_cast<Byte*>(vehicle),
        reinterpret_cast<const float*>(static_cast<Byte*>(body) + 0x58),
        reinterpret_cast<const float*>(static_cast<Byte*>(body) + 0x0c),
        reinterpret_cast<const float*>(static_cast<Byte*>(body) + 0x8c),
        aero_f, aero_t, true, 1.0f / 36.0f, false);

    field<float>(body, 0x160) = aero_f[0];
    field<float>(body, 0x164) = aero_f[1];
    field<float>(body, 0x168) = field<float>(body, 0x178) * -9.8f + aero_f[2];
    field<float>(body, 0x16c) = aero_t[0];
    field<float>(body, 0x170) = aero_t[1];
    field<float>(body, 0x174) = aero_t[2];

    ext_005f60c0(body, 1.0f / 36.0f);

    float aero_f2[3] = { 0.0f, 0.0f, 0.0f };
    float aero_t2[3] = { 0.0f, 0.0f, 0.0f };
#if defined(NR2003_SERVER_FOREGROUND)
    nr::physics::server_compute_ai_blowover_aero_wrench(
#else
    nr::physics::compute_ai_blowover_aero_wrench(
#endif
        static_cast<Byte*>(vehicle),
        reinterpret_cast<const float*>(static_cast<Byte*>(body) + 0xf0),
        reinterpret_cast<const float*>(static_cast<Byte*>(body) + 0xa4),
        reinterpret_cast<const float*>(static_cast<Byte*>(body) + 0x124),
        aero_f2, aero_t2, false, 0.0f, false);

    field<float>(body, 0x160) = field<float>(body, 0x160) + aero_f2[0];
    field<float>(body, 0x164) = field<float>(body, 0x164) + aero_f2[1];
    field<float>(body, 0x168) = field<float>(body, 0x168) - field<float>(body, 0x178) * 9.8f + aero_f2[2];
    field<float>(body, 0x16c) = field<float>(body, 0x16c) + aero_t2[0];
    field<float>(body, 0x170) = field<float>(body, 0x170) + aero_t2[1];
    field<float>(body, 0x174) = field<float>(body, 0x174) + aero_t2[2];
    ext_005f6320(body, 1.0f / 36.0f);

    field<float>(body, 0x160) = saved_a0;
    field<float>(body, 0x164) = saved_a1;
    field<float>(body, 0x168) = saved_a2;
    field<float>(body, 0x16c) = saved_b0;
    field<float>(body, 0x170) = saved_b1;
    field<float>(body, 0x174) = saved_b2;

    ext_005f5a30(field<void*>(vehicle, 0x1a76), &field<Byte>(body, 0x98));
    ext_005f5ac0(
        field<void*>(vehicle, 0x1a76), &field<Byte>(body, 0xa4), &field<Byte>(body, 0x124));
    vcall<void(__thiscall*)(void*, void*)>(self, 0x10)(self, vehicle);

    Word cur_tick = ext_00546840();
    void* car_entry = static_cast<Byte*>(state_ptr(0x00b32e20)) + car_idx * 0x32c;
    ext_005a02b0(
        car_entry, car_idx, field<void*>(vehicle, 0x1a76), cur_tick, field<Word>(vehicle, 0x21ec));
    field<Word>(body, 0x19c) = 1;

    if (static_cast<float>(field<std::int32_t>(vehicle, 0x1b0e)) > 18.0f) {
        field<float>(vehicle, 0x1876) = -0.007562f;
        field<float>(vehicle, 0x1902) = state_var<float>(0x0074abd0);
        field<float>(vehicle, 0x188e) = 0.0f;
    } else {
        field<float>(vehicle, 0x1876) = 0.0f;
        field<float>(vehicle, 0x188e) = 0.0f;
    }
}

// 0051d550
void __fastcall ai_fn_0051d550(void* /*self*/, void* /*edx*/, void* vehicle) {
    std::int32_t car_idx = field<std::int32_t>(vehicle, 0x5b2);
    void* body = static_cast<Byte*>(state_ptr(0x00b32eec)) + car_idx * 0x32c;

    ext_005f5a60(field<void*>(vehicle, 0x1a76), &field<Byte>(body, 0x114));
    ext_005f74c0(
        &field<Byte>(vehicle, 0x18aa),
        &field<Byte>(vehicle, 0x18ca),
        &field<Byte>(vehicle, 0x18ce),
        &field<Byte>(body, 0xf0));
    field<float>(vehicle, 0x18d6) = field<float>(vehicle, 0x18ca);
    field<float>(vehicle, 0x18de) = field<float>(vehicle, 0x18ce);
}

} // namespace

// 40 AI vehicle state method tables (states 32..71, 18 slots each).
// State 32: InPitStallWaitingSlow (Main 0x006E9900 / Server 0x006E8900)
extern const Word VS_EDITION(vehicle_state_methods_006e9900, vehicle_state_methods_006e8900)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004040d0),
    nr::platform::ptr_to_u32(&ai_fn_004041c0),
    nr::platform::ptr_to_u32(&ai_fn_004041e0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409000),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 33: InPitStallWaitingFast (Main 0x006E9948 / Server 0x006E8948)
extern const Word VS_EDITION(vehicle_state_methods_006e9948, vehicle_state_methods_006e8948)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00404380),
    nr::platform::ptr_to_u32(&ai_fn_00404430),
    nr::platform::ptr_to_u32(&ai_fn_00404450),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409010),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 34: InPitStallSlow (Main 0x006E9990 / Server 0x006E8990)
extern const Word VS_EDITION(vehicle_state_methods_006e9990, vehicle_state_methods_006e8990)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004044a0),
    nr::platform::ptr_to_u32(&ai_fn_004046c0),
    nr::platform::ptr_to_u32(&ai_fn_00404710),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409020),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 35: InPitStallFast (Main 0x006E99D8 / Server 0x006E89D8)
extern const Word VS_EDITION(vehicle_state_methods_006e99d8, vehicle_state_methods_006e89d8)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00404770),
    nr::platform::ptr_to_u32(&ai_fn_004049d0),
    nr::platform::ptr_to_u32(&ai_fn_00404a70),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409030),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 36: LeavingPitsSlow (Main 0x006E9A20 / Server 0x006E8A20)
extern const Word VS_EDITION(vehicle_state_methods_006e9a20, vehicle_state_methods_006e8a20)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00404be0),
    nr::platform::ptr_to_u32(&ai_fn_00404d90),
    nr::platform::ptr_to_u32(&ai_fn_00404db0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004039e0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403ad0),
    nr::platform::ptr_to_u32(&ai_fn_00403ac0),
    nr::platform::ptr_to_u32(&ai_fn_00409050),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 37: LeavingPitsCaution (Main 0x006E9A68 / Server 0x006E8A68)
extern const Word VS_EDITION(vehicle_state_methods_006e9a68, vehicle_state_methods_006e8a68)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405040),
    nr::platform::ptr_to_u32(&ai_fn_00405180),
    nr::platform::ptr_to_u32(&ai_fn_004051a0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004039e0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403ad0),
    nr::platform::ptr_to_u32(&ai_fn_00403ac0),
    nr::platform::ptr_to_u32(&ai_fn_00409050),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 38: LeavingPitsFast (Main 0x006E9AB0 / Server 0x006E8AB0)
extern const Word VS_EDITION(vehicle_state_methods_006e9ab0, vehicle_state_methods_006e8ab0)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405390),
    nr::platform::ptr_to_u32(&ai_fn_00405490),
    nr::platform::ptr_to_u32(&ai_fn_004054b0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004039e0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403ad0),
    nr::platform::ptr_to_u32(&ai_fn_00403ac0),
    nr::platform::ptr_to_u32(&ai_fn_00409050),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 39: EnteringPitsSlow (Main 0x006E9AF8 / Server 0x006E8AF8)
extern const Word VS_EDITION(vehicle_state_methods_006e9af8, vehicle_state_methods_006e8af8)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405510),
    nr::platform::ptr_to_u32(&ai_fn_004056a0),
    nr::platform::ptr_to_u32(&ai_fn_004056c0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004039e0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_00403c10),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403c50),
    nr::platform::ptr_to_u32(&ai_fn_00403ac0),
    nr::platform::ptr_to_u32(&ai_fn_00409060),
    nr::platform::ptr_to_u32(&ai_fn_00409070),
};

// State 40: EnteringPitsCaution (Main 0x006E9B40 / Server 0x006E8B40)
extern const Word VS_EDITION(vehicle_state_methods_006e9b40, vehicle_state_methods_006e8b40)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405750),
    nr::platform::ptr_to_u32(&ai_fn_004058e0),
    nr::platform::ptr_to_u32(&ai_fn_00405900),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004039e0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_00403c10),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403e70),
    nr::platform::ptr_to_u32(&ai_fn_00403ac0),
    nr::platform::ptr_to_u32(&ai_fn_00409060),
    nr::platform::ptr_to_u32(&ai_fn_00409070),
};

// State 41: EnteringPitsFast (Main 0x006E9B88 / Server 0x006E8B88)
extern const Word VS_EDITION(vehicle_state_methods_006e9b88, vehicle_state_methods_006e8b88)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405960),
    nr::platform::ptr_to_u32(&ai_fn_00405a30),
    nr::platform::ptr_to_u32(&ai_fn_00405a50),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004039e0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_00403c10),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403c50),
    nr::platform::ptr_to_u32(&ai_fn_00403ac0),
    nr::platform::ptr_to_u32(&ai_fn_00409060),
    nr::platform::ptr_to_u32(&ai_fn_00409070),
};

// State 42: PitInLapSlow (Main 0x006E9BD0 / Server 0x006E8BD0)
extern const Word VS_EDITION(vehicle_state_methods_006e9bd0, vehicle_state_methods_006e8bd0)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405ab0),
    nr::platform::ptr_to_u32(&ai_fn_00405b60),
    nr::platform::ptr_to_u32(&ai_fn_00405bc0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00409080),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 43: PitInLapCaution (Main 0x006E9C18 / Server 0x006E8C18)
extern const Word VS_EDITION(vehicle_state_methods_006e9c18, vehicle_state_methods_006e8c18)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405d90),
    nr::platform::ptr_to_u32(&ai_fn_00405e50),
    nr::platform::ptr_to_u32(&ai_fn_00405e70),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004038d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409090),
    nr::platform::ptr_to_u32(&ai_fn_004090a0),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403920),
    nr::platform::ptr_to_u32(&ai_fn_004039d0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 44: PitInLapFast (Main 0x006E9C60 / Server 0x006E8C60)
extern const Word VS_EDITION(vehicle_state_methods_006e9c60, vehicle_state_methods_006e8c60)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405f20),
    nr::platform::ptr_to_u32(&ai_fn_00405fd0),
    nr::platform::ptr_to_u32(&ai_fn_00405fe0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 45: WarmingUp (Main 0x006E9CA8 / Server 0x006E8CA8)
extern const Word VS_EDITION(vehicle_state_methods_006e9ca8, vehicle_state_methods_006e8ca8)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00405ff0),
    nr::platform::ptr_to_u32(&ai_fn_00406090),
    nr::platform::ptr_to_u32(&ai_fn_004060a0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 46: Practicing (Main 0x006E9CF0 / Server 0x006E8CF0)
extern const Word VS_EDITION(vehicle_state_methods_006e9cf0, vehicle_state_methods_006e8cf0)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004060c0),
    nr::platform::ptr_to_u32(&ai_fn_00406160),
    nr::platform::ptr_to_u32(&ai_fn_00406170),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 47: Qualifying (Main 0x006E9D38 / Server 0x006E8D38)
extern const Word VS_EDITION(vehicle_state_methods_006e9d38, vehicle_state_methods_006e8d38)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00406190),
    nr::platform::ptr_to_u32(&ai_fn_00406220),
    nr::platform::ptr_to_u32(&ai_fn_00406230),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_004090b0),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 48: BeingTowed (Main 0x006E9D80 / Server 0x006E8D80)
extern const Word VS_EDITION(vehicle_state_methods_006e9d80, vehicle_state_methods_006e8d80)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00406240),
    nr::platform::ptr_to_u32(&ai_fn_004062f0),
    nr::platform::ptr_to_u32(&ai_fn_00406300),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_004090c0),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 49: CallingTow (Main 0x006E9DC8 / Server 0x006E8DC8)
extern const Word VS_EDITION(vehicle_state_methods_006e9dc8, vehicle_state_methods_006e8dc8)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004063b0),
    nr::platform::ptr_to_u32(&ai_fn_00406460),
    nr::platform::ptr_to_u32(&ai_fn_00406470),
    nr::platform::ptr_to_u32(&ai_fn_0051d3a0),
    nr::platform::ptr_to_u32(&ai_fn_0051d550),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_004090d0),
    nr::platform::ptr_to_u32(&ai_fn_004090e0),
    nr::platform::ptr_to_u32(&ai_fn_004090f0),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 50: LimpingToPits (Main 0x006E9E10 / Server 0x006E8E10)
extern const Word VS_EDITION(vehicle_state_methods_006e9e10, vehicle_state_methods_006e8e10)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00406490),
    nr::platform::ptr_to_u32(&ai_fn_00406550),
    nr::platform::ptr_to_u32(&ai_fn_00406560),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409100),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00409110),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 51: LimpingToPitsCaution (Main 0x006E9E58 / Server 0x006E8E58)
extern const Word VS_EDITION(vehicle_state_methods_006e9e58, vehicle_state_methods_006e8e58)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00406630),
    nr::platform::ptr_to_u32(&ai_fn_00406660),
    nr::platform::ptr_to_u32(&ai_fn_00406670),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409120),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00409130),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 52: RecoveringSlow (Main 0x006E9EA0 / Server 0x006E8EA0)
extern const Word VS_EDITION(vehicle_state_methods_006e9ea0, vehicle_state_methods_006e8ea0)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004066b0),
    nr::platform::ptr_to_u32(&ai_fn_004066d0),
    nr::platform::ptr_to_u32(&ai_fn_004066e0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 53: RecoveringFast (Main 0x006E9EE8 / Server 0x006E8EE8)
extern const Word VS_EDITION(vehicle_state_methods_006e9ee8, vehicle_state_methods_006e8ee8)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004066f0),
    nr::platform::ptr_to_u32(&ai_fn_00406710),
    nr::platform::ptr_to_u32(&ai_fn_00406720),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 54: PaceCarParked (Main 0x006E9F30 / Server 0x006E8F30)
extern const Word VS_EDITION(vehicle_state_methods_006e9f30, vehicle_state_methods_006e8f30)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00406770),
    nr::platform::ptr_to_u32(&ai_fn_004067f0),
    nr::platform::ptr_to_u32(&ai_fn_00406800),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_00406730),
    nr::platform::ptr_to_u32(&ai_fn_00406740),
    nr::platform::ptr_to_u32(&ai_fn_00406750),
    nr::platform::ptr_to_u32(&ai_fn_00406760),
    nr::platform::ptr_to_u32(&ai_fn_00409150),
    nr::platform::ptr_to_u32(&ai_fn_00409140),
    nr::platform::ptr_to_u32(&ai_fn_00409160),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 55: PaceCarWaitingForLeader (Main 0x006E9F78 / Server 0x006E8F78)
extern const Word VS_EDITION(vehicle_state_methods_006e9f78, vehicle_state_methods_006e8f78)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00406820),
    nr::platform::ptr_to_u32(&ai_fn_004069d0),
    nr::platform::ptr_to_u32(&ai_fn_004069e0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_00406730),
    nr::platform::ptr_to_u32(&ai_fn_00406740),
    nr::platform::ptr_to_u32(&ai_fn_00406750),
    nr::platform::ptr_to_u32(&ai_fn_00406760),
    nr::platform::ptr_to_u32(&ai_fn_00409170),
    nr::platform::ptr_to_u32(&ai_fn_00409140),
    nr::platform::ptr_to_u32(&ai_fn_00409180),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 56: PaceCarLeavingPits (Main 0x006E9FC0 / Server 0x006E8FC0)
extern const Word VS_EDITION(vehicle_state_methods_006e9fc0, vehicle_state_methods_006e8fc0)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00406c40),
    nr::platform::ptr_to_u32(&ai_fn_00406d70),
    nr::platform::ptr_to_u32(&ai_fn_00406db0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_00406730),
    nr::platform::ptr_to_u32(&ai_fn_00406740),
    nr::platform::ptr_to_u32(&ai_fn_00406750),
    nr::platform::ptr_to_u32(&ai_fn_00406760),
    nr::platform::ptr_to_u32(&ai_fn_00409190),
    nr::platform::ptr_to_u32(&ai_fn_00409140),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 57: PaceCarCaution (Main 0x006EA008 / Server 0x006E9008)
extern const Word VS_EDITION(vehicle_state_methods_006ea008, vehicle_state_methods_006e9008)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00406fd0),
    nr::platform::ptr_to_u32(&ai_fn_004070e0),
    nr::platform::ptr_to_u32(&ai_fn_004070f0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_00406730),
    nr::platform::ptr_to_u32(&ai_fn_00406740),
    nr::platform::ptr_to_u32(&ai_fn_00406750),
    nr::platform::ptr_to_u32(&ai_fn_00406760),
    nr::platform::ptr_to_u32(&ai_fn_00409190),
    nr::platform::ptr_to_u32(&ai_fn_00409140),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 58: PaceCarPitInLap (Main 0x006EA050 / Server 0x006E9050)
extern const Word VS_EDITION(vehicle_state_methods_006ea050, vehicle_state_methods_006e9050)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00407210),
    nr::platform::ptr_to_u32(&ai_fn_004072e0),
    nr::platform::ptr_to_u32(&ai_fn_00407300),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_00406730),
    nr::platform::ptr_to_u32(&ai_fn_00406740),
    nr::platform::ptr_to_u32(&ai_fn_00406750),
    nr::platform::ptr_to_u32(&ai_fn_00406760),
    nr::platform::ptr_to_u32(&ai_fn_00409190),
    nr::platform::ptr_to_u32(&ai_fn_00409140),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 59: PaceCarEnteringPits (Main 0x006EA098 / Server 0x006E9098)
extern const Word VS_EDITION(vehicle_state_methods_006ea098, vehicle_state_methods_006e9098)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00407430),
    nr::platform::ptr_to_u32(&ai_fn_004074e0),
    nr::platform::ptr_to_u32(&ai_fn_004074f0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_00406730),
    nr::platform::ptr_to_u32(&ai_fn_00406740),
    nr::platform::ptr_to_u32(&ai_fn_00406750),
    nr::platform::ptr_to_u32(&ai_fn_00406760),
    nr::platform::ptr_to_u32(&ai_fn_00409190),
    nr::platform::ptr_to_u32(&ai_fn_00409140),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 60: PaceCarOnGrid (Main 0x006EA0E0 / Server 0x006E90E0)
extern const Word VS_EDITION(vehicle_state_methods_006ea0e0, vehicle_state_methods_006e90e0)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00407510),
    nr::platform::ptr_to_u32(&ai_fn_00407560),
    nr::platform::ptr_to_u32(&ai_fn_00407570),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_00406730),
    nr::platform::ptr_to_u32(&ai_fn_00406740),
    nr::platform::ptr_to_u32(&ai_fn_00406750),
    nr::platform::ptr_to_u32(&ai_fn_00406760),
    nr::platform::ptr_to_u32(&ai_fn_004091a0),
    nr::platform::ptr_to_u32(&ai_fn_00409140),
    nr::platform::ptr_to_u32(&ai_fn_004091b0),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 61: PaceCarLeavingGrid (Main 0x006EA128 / Server 0x006E9128)
extern const Word VS_EDITION(vehicle_state_methods_006ea128, vehicle_state_methods_006e9128)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004075b0),
    nr::platform::ptr_to_u32(&ai_fn_004076e0),
    nr::platform::ptr_to_u32(&ai_fn_00407700),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_00406730),
    nr::platform::ptr_to_u32(&ai_fn_00406740),
    nr::platform::ptr_to_u32(&ai_fn_00406750),
    nr::platform::ptr_to_u32(&ai_fn_00406760),
    nr::platform::ptr_to_u32(&ai_fn_004091c0),
    nr::platform::ptr_to_u32(&ai_fn_00409140),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 62: OnGridEngOff (Main 0x006EA170 / Server 0x006E9170)
extern const Word VS_EDITION(vehicle_state_methods_006ea170, vehicle_state_methods_006e9170)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004077d0),
    nr::platform::ptr_to_u32(&ai_fn_00407850),
    nr::platform::ptr_to_u32(&ai_fn_00407860),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_004091d0),
    nr::platform::ptr_to_u32(&ai_fn_004091e0),
    nr::platform::ptr_to_u32(&ai_fn_004091f0),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 63: OnGridEngOn (Main 0x006EA1B8 / Server 0x006E91B8)
extern const Word VS_EDITION(vehicle_state_methods_006ea1b8, vehicle_state_methods_006e91b8)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004078f0),
    nr::platform::ptr_to_u32(&ai_fn_00407950),
    nr::platform::ptr_to_u32(&ai_fn_00407960),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409200),
    nr::platform::ptr_to_u32(&ai_fn_00409210),
    nr::platform::ptr_to_u32(&ai_fn_00409220),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 64: LeavingGrid (Main 0x006EA200 / Server 0x006E9200)
extern const Word VS_EDITION(vehicle_state_methods_006ea200, vehicle_state_methods_006e9200)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00407ac0),
    nr::platform::ptr_to_u32(&ai_fn_00407ca0),
    nr::platform::ptr_to_u32(&ai_fn_00407cd0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004038d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409090),
    nr::platform::ptr_to_u32(&ai_fn_004090a0),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403920),
    nr::platform::ptr_to_u32(&ai_fn_004039d0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 65: GatheringForStart (Main 0x006EA248 / Server 0x006E9248)
extern const Word VS_EDITION(vehicle_state_methods_006ea248, vehicle_state_methods_006e9248)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004081e0),
    nr::platform::ptr_to_u32(&ai_fn_004082e0),
    nr::platform::ptr_to_u32(&ai_fn_00408300),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004038d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409090),
    nr::platform::ptr_to_u32(&ai_fn_004090a0),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403920),
    nr::platform::ptr_to_u32(&ai_fn_004039d0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 66: BunchedForStart (Main 0x006EA290 / Server 0x006E9290)
extern const Word VS_EDITION(vehicle_state_methods_006ea290, vehicle_state_methods_006e9290)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004085a0),
    nr::platform::ptr_to_u32(&ai_fn_00408640),
    nr::platform::ptr_to_u32(&ai_fn_00408650),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004038d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409090),
    nr::platform::ptr_to_u32(&ai_fn_004090a0),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403920),
    nr::platform::ptr_to_u32(&ai_fn_004039d0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 67: Starting (Main 0x006EA2D8 / Server 0x006E92D8)
extern const Word VS_EDITION(vehicle_state_methods_006ea2d8, vehicle_state_methods_006e92d8)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_004089f0),
    nr::platform::ptr_to_u32(&ai_fn_00408aa0),
    nr::platform::ptr_to_u32(&ai_fn_00408ac0),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409230),
    nr::platform::ptr_to_u32(&ai_fn_00409240),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408800),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 68: Caution (Main 0x006EA320 / Server 0x006E9320)
extern const Word VS_EDITION(vehicle_state_methods_006ea320, vehicle_state_methods_006e9320)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00408b90),
    nr::platform::ptr_to_u32(&ai_fn_00408c40),
    nr::platform::ptr_to_u32(&ai_fn_00408c60),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_004038d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_00409090),
    nr::platform::ptr_to_u32(&ai_fn_004090a0),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_00403920),
    nr::platform::ptr_to_u32(&ai_fn_004039d0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 69: Cruising (Main 0x006EA368 / Server 0x006E9368)
extern const Word VS_EDITION(vehicle_state_methods_006ea368, vehicle_state_methods_006e9368)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00408cb0),
    nr::platform::ptr_to_u32(&ai_fn_00408d50),
    nr::platform::ptr_to_u32(&ai_fn_00408d60),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 70: Defending (Main 0x006EA3B0 / Server 0x006E93B0)
extern const Word VS_EDITION(vehicle_state_methods_006ea3b0, vehicle_state_methods_006e93b0)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00408d90),
    nr::platform::ptr_to_u32(&ai_fn_00408e30),
    nr::platform::ptr_to_u32(&ai_fn_00408e40),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

// State 71: Attacking (Main 0x006EA3F8 / Server 0x006E93F8)
extern const Word VS_EDITION(vehicle_state_methods_006ea3f8, vehicle_state_methods_006e93f8)[18] = {
    nr::platform::ptr_to_u32(&ai_fn_00408e70),
    nr::platform::ptr_to_u32(&ai_fn_00408f10),
    nr::platform::ptr_to_u32(&ai_fn_00408f20),
    nr::platform::ptr_to_u32(&ai_fn_00408ff0),
    nr::platform::ptr_to_u32(&ai_fn_0051ce70),
    nr::platform::ptr_to_u32(&ai_fn_0051ce80),
    nr::platform::ptr_to_u32(&ai_fn_0051cf70),
    nr::platform::ptr_to_u32(&ai_fn_0051cfa0),
    nr::platform::ptr_to_u32(&ai_fn_0051d080),
    nr::platform::ptr_to_u32(&ai_fn_0051d0d0),
    nr::platform::ptr_to_u32(&ai_fn_0051d0f0),
    nr::platform::ptr_to_u32(&ai_fn_0051d130),
    nr::platform::ptr_to_u32(&ai_fn_00409040),
    nr::platform::ptr_to_u32(&ai_fn_00408f50),
    nr::platform::ptr_to_u32(&ai_fn_0051d190),
    nr::platform::ptr_to_u32(&ai_fn_0051d1a0),
    nr::platform::ptr_to_u32(&ai_fn_00408f70),
    nr::platform::ptr_to_u32(&ai_fn_00408f80),
};

namespace {

struct AiLookupTable1D {
    float x_min;
    float inv_step;
    std::int32_t max_index;
    float values[1];
};

float ai_eval_table_1d(const void* table_ptr, float x) {
    if (!table_ptr)
        return 0.0f;
    const auto* const tbl = static_cast<const AiLookupTable1D*>(table_ptr);
    if (tbl->max_index < 0)
        return 0.0f;
    const float scaled = (x - tbl->x_min) * tbl->inv_step;
    if (!std::isfinite(scaled))
        return 0.0f;
    std::int32_t idx = static_cast<std::int32_t>(std::floor(scaled));
    float base_idx = 0.0f;
    if (idx < 0) {
        idx = 0;
        base_idx = 0.0f;
    } else if (idx > tbl->max_index) {
        idx = tbl->max_index;
        base_idx = static_cast<float>(tbl->max_index);
    } else {
        base_idx = static_cast<float>(idx);
    }
    const float frac = scaled - base_idx;
    const float y0 = tbl->values[idx];
    const float y1 = tbl->values[idx + 1];
    return y0 + (y1 - y0) * frac;
}

float g_ai_roof_flap_pos[48] = {};
float g_ai_roof_flap_vel[48] = {};
Word g_ai_roof_flap_last_tick[48] = {};

inline bool ai_roof_flaps_setting_enabled() {
#if defined(NR2003_SERVER_FOREGROUND)
    return employ_roof_flaps_0071e904 != 0u;
#else
    return employ_roof_flaps_0071f904 != 0u;
#endif
}

float ai_get_roof_flap_pos_impl(Word car_index) {
    if (car_index >= 48u || !ai_roof_flaps_setting_enabled())
        return 0.0f;
    return g_ai_roof_flap_pos[car_index];
}

void ai_reset_roof_flap_impl(Word car_index) {
    if (car_index < 48u) {
        g_ai_roof_flap_pos[car_index] = 0.0f;
        g_ai_roof_flap_vel[car_index] = 0.0f;
        g_ai_roof_flap_last_tick[car_index] = 0u;
    }
}

void ai_reset_all_roof_flaps_impl() {
    for (Word i = 0; i < 48u; ++i) {
        g_ai_roof_flap_pos[i] = 0.0f;
        g_ai_roof_flap_vel[i] = 0.0f;
        g_ai_roof_flap_last_tick[i] = 0u;
    }
}

// Evaluates player-matching blowover aerodynamics (Main 00410280..00410BA0 & 00561B70)
// for an AI rigid-body sample.
bool ai_compute_blowover_aero_impl(
    Byte* model,
    const float* rot_mat,
    const float* vel_world,
    const float* omega_body,
    float* out_force_world,
    float* out_torque_world,
    bool step_flaps,
    float flap_dt,
    bool require_blowover_yaw) {
    out_force_world[0] = 0.0f;
    out_force_world[1] = 0.0f;
    out_force_world[2] = 0.0f;
    out_torque_world[0] = 0.0f;
    out_torque_world[1] = 0.0f;
    out_torque_world[2] = 0.0f;

    if (!model || !rot_mat || !vel_world || !omega_body)
        return false;

    const Word car_idx = field<Word>(model, 0x5b2);
    if (car_idx >= 48u)
        return false;

    const auto* const car_params = field<const Byte*>(model, 0x58a);
    if (!car_params)
        return false;

    // Wind projection matching eval_wind_vector_cb_00561a80.
    const float wx = state_var<float>(0x00e0b840u);
    const float wy = state_var<float>(0x00e0b844u);
    const float wz = state_var<float>(0x00e0b848u);
    float wind_x = wx * 0.5f;
    float wind_y = wy * 0.5f;
    float wind_z = wz * 0.5f;
    const auto* const surface = field<const Byte*>(model, 0x5ae);
    if (surface != nullptr) {
        const float nx = field<float>(surface, 0x24);
        const float ny = field<float>(surface, 0x28);
        const float nz = field<float>(surface, 0x2c);
        const float dot = wx * nx + wy * ny + wz * nz;
        wind_x = (wx - dot * nx) * 0.5f;
        wind_y = (wy - dot * ny) * 0.5f;
        wind_z = (wz - dot * nz) * 0.5f;
    }

    // Relative air velocity transformed from world frame into chassis body frame (R^T * v_rel).
    const float rvx = vel_world[0] - wind_x;
    const float rvy = vel_world[1] - wind_y;
    const float rvz = vel_world[2] - wind_z;
    const float vx = rot_mat[0] * rvx + rot_mat[3] * rvy + rot_mat[6] * rvz;
    const float vy = rot_mat[1] * rvx + rot_mat[4] * rvy + rot_mat[7] * rvz;
    const float vz = rot_mat[2] * rvx + rot_mat[5] * rvy + rot_mat[8] * rvz;

    const float vx2 = vx * vx;
    const float vy2 = vy * vy;
    const float vz2 = vz * vz;
    const float v2 = vx2 + vy2 + vz2;

    const bool flaps_allowed =
        ((car_params[0x9c] & 2u) != 0u) && ai_roof_flaps_setting_enabled();
    if (!flaps_allowed) {
        g_ai_roof_flap_pos[car_idx] = 0.0f;
        g_ai_roof_flap_vel[car_idx] = 0.0f;
    }

    if (v2 < 1.0f) {
        if (flaps_allowed && step_flaps && flap_dt > 0.0f && g_ai_roof_flap_pos[car_idx] > 0.0f) {
            const Word tick = ext_00546840();
            if (tick != g_ai_roof_flap_last_tick[car_idx]) {
                g_ai_roof_flap_last_tick[car_idx] = tick;
                float& fvel = g_ai_roof_flap_vel[car_idx];
                float& fpos = g_ai_roof_flap_pos[car_idx];
                fvel += -3.0f * flap_dt * 0.13333334f;
                fpos += fvel;
                if (fpos <= 0.0f) {
                    fpos = 0.0f;
                    fvel = 0.0f;
                }
            }
        }
        return false;
    }

    const float yaw = std::atan2(vy, vx);
    const float horiz = std::sqrt(vx2 + vy2);
    const float pitch = std::atan2(-vz, horiz);

    float rho = state_var<float>(0x00e0b84cu);
    if (!(rho > 0.0f) || !std::isfinite(rho))
        rho = 1.225f;
    const float q = 0.5f * rho * v2;

    // During non-crashing contact passes, only engage blowover aero when the AI car
    // is spinning/yawed (> 45 deg) at high speed (> 35 m/s ~ 78 mph), keeping normal
    // racing AI and bump-drafting 100% untouched.
    if (require_blowover_yaw) {
        if (std::fabs(yaw) <= 0.78539816f || v2 <= 1225.0f) {
            if (flaps_allowed && step_flaps && flap_dt > 0.0f && g_ai_roof_flap_pos[car_idx] > 0.0f) {
                const Word tick = ext_00546840();
                if (tick != g_ai_roof_flap_last_tick[car_idx]) {
                    g_ai_roof_flap_last_tick[car_idx] = tick;
                    const float lift_yaw = ai_eval_table_1d(field<const void*>(car_params, 0xf8), yaw);
                    float& fvel = g_ai_roof_flap_vel[car_idx];
                    float& fpos = g_ai_roof_flap_pos[car_idx];
                    fvel += (((lift_yaw - 1.5f) * q * 0.01f) - 3.0f) * flap_dt * 0.13333334f;
                    fpos += fvel;
                    if (fpos > 1.0f) {
                        fpos = 1.0f;
                        fvel = 0.0f;
                    } else if (fpos <= 0.0f) {
                        fpos = 0.0f;
                        fvel = 0.0f;
                    }
                }
            }
            return false;
        }
    }

    // Step roof flaps (exact match to Main 00410BA0) at most once per 36 Hz tick.
    if (flaps_allowed && step_flaps && flap_dt > 0.0f) {
        const Word tick = ext_00546840();
        if (tick != g_ai_roof_flap_last_tick[car_idx]) {
            g_ai_roof_flap_last_tick[car_idx] = tick;
            const float lift_yaw = ai_eval_table_1d(field<const void*>(car_params, 0xf8), yaw);
            float& fvel = g_ai_roof_flap_vel[car_idx];
            float& fpos = g_ai_roof_flap_pos[car_idx];
            fvel += (((lift_yaw - 1.5f) * q * 0.01f) - 3.0f) * flap_dt * 0.13333334f;
            fpos += fvel;
            if (fpos > 1.0f) {
                fpos = 1.0f;
                fvel = 0.0f;
            } else if (fpos <= 0.0f) {
                fpos = 0.0f;
                fvel = 0.0f;
            }
        }
    }
    const float flap_pos = flaps_allowed ? g_ai_roof_flap_pos[car_idx] : 0.0f;

    const float cos_yaw = std::cos(yaw);
    const float sin_yaw = std::sin(yaw);
    const float abs_cos_yaw = std::fabs(cos_yaw);
    const float cos_pitch = std::cos(pitch);
    const float cos_yaw_cos_pitch = cos_yaw * cos_pitch;
    const float half_1p_cos_yaw = (cos_yaw + 1.0f) * 0.5f;

    // 11-region aerodynamic damage penalties (matching eval_aero_damage_00410910
    // and model_damage_totals_004101c0: AI/server damage floats live at
    // get_model_damage(car_idx) + 0x10, NOT player offset model + 0x14a3).
    float dmg_drag = 0.0f;
    float dmg_lift = 0.0f;
    float dmg_pitch = 0.0f;
    float dmg_yaw = 0.0f;
    void* const car_info = sub_ext_00567610(static_cast<std::int32_t>(car_idx));
    {
        const auto* const tbl_drag = field<const float*>(car_params, 0x138);
        const auto* const tbl_lift = field<const float*>(car_params, 0x13c);
        const auto* const tbl_pitch = field<const float*>(car_params, 0x140);
        const auto* const tbl_yaw = field<const float*>(car_params, 0x144);
        if (car_info && tbl_drag && tbl_lift && tbl_pitch && tbl_yaw) {
            const auto* const regions = reinterpret_cast<const float*>(
                static_cast<const Byte*>(car_info) + 0x10u);
            for (int i = 0; i < 11; ++i) {
                const float dmg = regions[i];
                if (!std::isfinite(dmg))
                    continue;
                const int idx = i * 2;
                if (dmg == 2.0f) {
                    dmg_drag += tbl_drag[idx + 1];
                    dmg_lift += tbl_lift[idx + 1];
                    dmg_pitch += tbl_pitch[idx + 1];
                    dmg_yaw += tbl_yaw[idx + 1];
                } else {
                    dmg_drag += dmg * tbl_drag[idx];
                    dmg_lift += dmg * tbl_lift[idx];
                    dmg_pitch += dmg * tbl_pitch[idx];
                    dmg_yaw += dmg * tbl_yaw[idx];
                }
            }
#if defined(NR2003_SERVER_FOREGROUND)
            float dmg_scale = static_cast<float>(nr2003::server::get_damage_scale_005479d0());
#else
            float dmg_scale = nr::physics::get_damage_scale_00547ec0();
#endif
            if (!(dmg_scale > 0.5f) || !std::isfinite(dmg_scale))
                dmg_scale = 0.5f;
            dmg_drag *= dmg_scale;
            dmg_lift *= dmg_scale;
            dmg_pitch *= dmg_scale;
            dmg_yaw *= dmg_scale;
        }
    }

    // Tape & spoiler from AI garage setup (matching update_ai_aero_loads_0051eca0).
    float spoiler = 0.0f;
    float tape = 0.0f;
    if ((state_var<Byte>(0x00bebd9c) & 1u) != 0u) {
        spoiler = *sub_ext_00557d60(state_ptr(0x00c055c0), 0x3d);
        tape = *sub_ext_00557d60(state_ptr(0x00c055c0), 0x3b);
    } else {
        spoiler = *sub_ext_00557d60(state_ptr(0x00c03350), 0x3d);
        tape = *sub_ext_00557d60(state_ptr(0x00c03350), 0x3b);
        if (ext_005099b0() == 5)
            tape = 1.0f;
    }
    if (car_info != nullptr) {
        if (field<float>(car_info, 0x14) > 1.0f)
            tape = 0.0f;
    }

    float draft_drag = field<float>(model, 0x59e);
    float draft_front_df = field<float>(model, 0x5a2);
    float draft_rear_df = field<float>(model, 0x5a6);
    if (!std::isfinite(draft_drag) || draft_drag <= 0.0f) draft_drag = 1.0f;
    if (!std::isfinite(draft_front_df) || draft_front_df <= 0.0f) draft_front_df = 1.0f;
    if (!std::isfinite(draft_rear_df) || draft_rear_df <= 0.0f) draft_rear_df = 1.0f;

    // Ground-effect effective ride height: nominal 0.11 m when upright on track,
    // fading to 0.0 m (no ground effect) as the chassis pitches/rolls/flips.
    const float up_z = rot_mat[8];
    float rh_eff = 0.0f;
    if (up_z > 0.85f) {
        const float upright_blend = (up_z - 0.85f) / 0.15f;
        rh_eff = (0.1778f - 0.11f) * (upright_blend < 1.0f ? upright_blend : 1.0f);
    }

    // Exact player aerodynamic force coefficients (Main 00410280..004108F0).
    const float drag_yaw = ai_eval_table_1d(field<const void*>(car_params, 0xec), yaw)
        + ai_eval_table_1d(field<const void*>(car_params, 0xf0), yaw) * flap_pos;
    const float side_yaw = ai_eval_table_1d(field<const void*>(car_params, 0xf4), yaw);
    const float lift_yaw = ai_eval_table_1d(field<const void*>(car_params, 0xf8), yaw)
        + ai_eval_table_1d(field<const void*>(car_params, 0xfc), yaw) * flap_pos;
    const float roll_m_yaw = ai_eval_table_1d(field<const void*>(car_params, 0x100), yaw);
    const float pitch_m_yaw = ai_eval_table_1d(field<const void*>(car_params, 0x104), yaw)
        + ai_eval_table_1d(field<const void*>(car_params, 0x108), yaw) * flap_pos;
    const float yaw_m_yaw = ai_eval_table_1d(field<const void*>(car_params, 0x10c), yaw);

    const bool fine_pitch = (pitch >= -0.17453299f && pitch <= 0.17453299f);
    const float drag_pitch = ai_eval_table_1d(
        field<const void*>(car_params, fine_pitch ? 0x114 : 0x110), pitch);
    float lift_pitch_yaw = 0.0f;
    if (yaw > -1.570797f && yaw < 1.570797f) {
        lift_pitch_yaw = ai_eval_table_1d(
            field<const void*>(car_params, fine_pitch ? 0x120 : 0x118), pitch);
    } else {
        lift_pitch_yaw = ai_eval_table_1d(field<const void*>(car_params, 0x11c), pitch);
    }
    const float pitch_m_pitch = ai_eval_table_1d(
        field<const void*>(car_params, fine_pitch ? 0x128 : 0x124), pitch);

    const float drag_rh = ai_eval_table_1d(field<const void*>(car_params, 0x12c), rh_eff);
    const float lift_rh = ai_eval_table_1d(field<const void*>(car_params, 0x130), rh_eff);
    const float pitch_m_rh = ai_eval_table_1d(field<const void*>(car_params, 0x134), rh_eff);

    const float drag_extra = (drag_rh
        + tape * field<float>(car_params, 0xb8) * half_1p_cos_yaw
        + spoiler * field<float>(car_params, 0xc4) * draft_rear_df
        - field<float>(car_params, 0xa8)
        + dmg_drag) * cos_yaw_cos_pitch;

    float cf[3];
    cf[0] = (drag_yaw * cos_pitch + drag_extra + cos_yaw * drag_pitch) * draft_drag;
    cf[1] = side_yaw * cos_pitch + sin_yaw * drag_pitch;

    const float lift_extra = (lift_rh
        + (1.0f - draft_drag) * field<float>(car_params, 0xd8)
        + tape * field<float>(car_params, 0xbc) * half_1p_cos_yaw * draft_front_df
        + spoiler * field<float>(car_params, 0xc8) * draft_rear_df) * cos_yaw_cos_pitch;

    const float lift_mid = (lift_yaw
        + half_1p_cos_yaw * field<float>(car_params, 0xac)
        + dmg_lift) * cos_pitch + lift_extra;

    float cz = lift_pitch_yaw * abs_cos_yaw + lift_mid;
    if (cz > 3.0f)
        cz = 3.0f;
    cf[2] = cz;

    float cm[3];
    cm[0] = roll_m_yaw * cos_pitch - sin_yaw * pitch_m_pitch * 0.34999999f;

    const float pitch_m_extra = (pitch_m_rh
        + (1.0f - draft_front_df) * field<float>(car_params, 0xdc)
        + (1.0f - draft_rear_df) * field<float>(car_params, 0xe0)
        + tape * field<float>(car_params, 0xc0) * half_1p_cos_yaw * draft_front_df
        + spoiler * field<float>(car_params, 0xcc) * draft_rear_df) * cos_yaw_cos_pitch;

    cm[1] = (pitch_m_yaw + dmg_pitch) * cos_pitch + pitch_m_extra + cos_yaw * pitch_m_pitch;
    cm[2] = (yaw_m_yaw + dmg_yaw) * cos_pitch;

    // Aerodynamic angular damping (exact match to Main 00561B70 / 006F5CF8).
    const float w_mag = std::sqrt(
        omega_body[0] * omega_body[0] +
        omega_body[1] * omega_body[1] +
        omega_body[2] * omega_body[2]);
    const float inv_w = (w_mag > 0.1f) ? (1.0f / w_mag) : 10.0f;
    const float damp = inv_w * -0.039999999f;
    cm[0] += omega_body[0] * damp;
    cm[1] += omega_body[1] * damp;
    cm[2] += omega_body[2] * damp;

    const float q_area = q * field<float>(car_params, 0xa0);
    const float fx_b = cf[0] * q_area;
    const float fy_b = cf[1] * q_area;
    const float fz_b = cf[2] * q_area;

    const float q_area_len = q_area * field<float>(car_params, 0xa4);
    const float tx_b = cm[0] * q_area_len;
    const float ty_b = cm[1] * q_area_len;
    const float tz_b = cm[2] * q_area_len;

    // Transform body-frame force and torque into world frame (R * v).
    const float fw0 = rot_mat[0] * fx_b + rot_mat[1] * fy_b + rot_mat[2] * fz_b;
    const float fw1 = rot_mat[3] * fx_b + rot_mat[4] * fy_b + rot_mat[5] * fz_b;
    const float fw2 = rot_mat[6] * fx_b + rot_mat[7] * fy_b + rot_mat[8] * fz_b;

    const float tw0 = rot_mat[0] * tx_b + rot_mat[1] * ty_b + rot_mat[2] * tz_b;
    const float tw1 = rot_mat[3] * tx_b + rot_mat[4] * ty_b + rot_mat[5] * tz_b;
    const float tw2 = rot_mat[6] * tx_b + rot_mat[7] * ty_b + rot_mat[8] * tz_b;

    if (!std::isfinite(fw0) || !std::isfinite(fw1) || !std::isfinite(fw2) ||
        !std::isfinite(tw0) || !std::isfinite(tw1) || !std::isfinite(tw2)) {
        return false;
    }

    out_force_world[0] = fw0;
    out_force_world[1] = fw1;
    out_force_world[2] = fw2;
    out_torque_world[0] = tw0;
    out_torque_world[1] = tw1;
    out_torque_world[2] = tw2;
    return true;
}

} // namespace

} // namespace

namespace nr::physics {

#if defined(NR2003_SERVER_FOREGROUND)
float __cdecl server_get_ai_roof_flap_pos(std::uint32_t car_index) {
    return nr2003::server::ai_get_roof_flap_pos_impl(car_index);
}

void __cdecl server_reset_ai_roof_flap(std::uint32_t car_index) {
    nr2003::server::ai_reset_roof_flap_impl(car_index);
}

void __cdecl server_reset_all_ai_roof_flaps() {
    nr2003::server::ai_reset_all_roof_flaps_impl();
}

bool __cdecl server_compute_ai_blowover_aero_wrench(
    std::uint8_t* model,
    const float* rot_mat,
    const float* vel_world,
    const float* omega_body,
    float* out_force_world,
    float* out_torque_world,
    bool step_flaps,
    float flap_dt,
    bool require_blowover_yaw) {
    return nr2003::server::ai_compute_blowover_aero_impl(
        model, rot_mat, vel_world, omega_body,
        out_force_world, out_torque_world, step_flaps, flap_dt, require_blowover_yaw);
}
#else
float __cdecl get_ai_roof_flap_pos(std::uint32_t car_index) {
    return nr2003::core::ai_get_roof_flap_pos_impl(car_index);
}

void __cdecl reset_ai_roof_flap(std::uint32_t car_index) {
    nr2003::core::ai_reset_roof_flap_impl(car_index);
}

void __cdecl reset_all_ai_roof_flaps() {
    nr2003::core::ai_reset_all_roof_flaps_impl();
}

bool __cdecl compute_ai_blowover_aero_wrench(
    std::uint8_t* model,
    const float* rot_mat,
    const float* vel_world,
    const float* omega_body,
    float* out_force_world,
    float* out_torque_world,
    bool step_flaps,
    float flap_dt,
    bool require_blowover_yaw) {
    return nr2003::core::ai_compute_blowover_aero_impl(
        model, rot_mat, vel_world, omega_body,
        out_force_world, out_torque_world, step_flaps, flap_dt, require_blowover_yaw);
}
#endif

} // namespace nr::physics
