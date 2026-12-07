#pragma once
#include "../platform/msvc_alias.h"
#include <cstddef>
#include <cstdint>

namespace nr2003::core {
// Three published startup words. The method tables remain external
// dependencies.
struct VehicleStateStartupWords {
  const std::uint32_t *volatile methods;
  char *volatile name;
  volatile std::uint32_t identifier;
};
NR_ASSERT_LAYOUT_32((sizeof(VehicleStateStartupWords) == 12), "");
NR_ASSERT_LAYOUT_32((alignof(VehicleStateStartupWords) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(VehicleStateStartupWords, methods) == 0), "");
NR_ASSERT_LAYOUT_32((offsetof(VehicleStateStartupWords, name) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(VehicleStateStartupWords, identifier) == 8), "");

extern VehicleStateStartupWords vehicle_state_00760ea0;
extern char vehicle_state_name_0071e8c0[];
extern const std::uint32_t vehicle_state_methods_006e9870[];
void __cdecl initialize_vehicle_state_00402f50();
void __cdecl start_vehicle_state_00402f40();
extern VehicleStateStartupWords vehicle_state_00760e7c;
extern char vehicle_state_name_0071e8d0[];
extern const std::uint32_t vehicle_state_methods_006e98b8[];
void __cdecl initialize_vehicle_state_00402f80();
void __cdecl start_vehicle_state_00402f70();
extern VehicleStateStartupWords vehicle_state_00760f60;
extern char vehicle_state_name_0071e8e0[];
extern const std::uint32_t vehicle_state_methods_006e9900[];
void __cdecl initialize_vehicle_state_00402fb0();
void __cdecl start_vehicle_state_00402fa0();
extern VehicleStateStartupWords vehicle_state_00760f08;
extern char vehicle_state_name_0071e8f8[];
extern const std::uint32_t vehicle_state_methods_006e9948[];
void __cdecl initialize_vehicle_state_00402fe0();
void __cdecl start_vehicle_state_00402fd0();
extern VehicleStateStartupWords vehicle_state_00760ed8;
extern char vehicle_state_name_0071e910[];
extern const std::uint32_t vehicle_state_methods_006e9990[];
void __cdecl initialize_vehicle_state_00403010();
void __cdecl start_vehicle_state_00403000();
extern VehicleStateStartupWords vehicle_state_00760ebc;
extern char vehicle_state_name_0071e920[];
extern const std::uint32_t vehicle_state_methods_006e99d8[];
void __cdecl initialize_vehicle_state_00403040();
void __cdecl start_vehicle_state_00403030();
extern VehicleStateStartupWords vehicle_state_00760efc;
extern char vehicle_state_name_0071e930[];
extern const std::uint32_t vehicle_state_methods_006e9a20[];
void __cdecl initialize_vehicle_state_00403070();
void __cdecl start_vehicle_state_00403060();
extern VehicleStateStartupWords vehicle_state_00760d84;
extern char vehicle_state_name_0071e940[];
extern const std::uint32_t vehicle_state_methods_006e9a68[];
void __cdecl initialize_vehicle_state_004030a0();
void __cdecl start_vehicle_state_00403090();
extern VehicleStateStartupWords vehicle_state_00760f6c;
extern char vehicle_state_name_0071e954[];
extern const std::uint32_t vehicle_state_methods_006e9ab0[];
void __cdecl initialize_vehicle_state_004030d0();
void __cdecl start_vehicle_state_004030c0();
extern VehicleStateStartupWords vehicle_state_00760f84;
extern char vehicle_state_name_0071e964[];
extern const std::uint32_t vehicle_state_methods_006e9af8[];
void __cdecl initialize_vehicle_state_00403100();
void __cdecl start_vehicle_state_004030f0();
extern VehicleStateStartupWords vehicle_state_00760f54;
extern char vehicle_state_name_0071e978[];
extern const std::uint32_t vehicle_state_methods_006e9b40[];
void __cdecl initialize_vehicle_state_00403130();
void __cdecl start_vehicle_state_00403120();
extern VehicleStateStartupWords vehicle_state_00760f90;
extern char vehicle_state_name_0071e98c[];
extern const std::uint32_t vehicle_state_methods_006e9b88[];
void __cdecl initialize_vehicle_state_00403160();
void __cdecl start_vehicle_state_00403150();
extern VehicleStateStartupWords vehicle_state_00760f48;
extern char vehicle_state_name_0071e9a0[];
extern const std::uint32_t vehicle_state_methods_006e9bd0[];
void __cdecl initialize_vehicle_state_00403190();
void __cdecl start_vehicle_state_00403180();
extern VehicleStateStartupWords vehicle_state_00760d94;
extern char vehicle_state_name_0071e9b0[];
extern const std::uint32_t vehicle_state_methods_006e9c18[];
void __cdecl initialize_vehicle_state_004031c0();
void __cdecl start_vehicle_state_004031b0();
extern VehicleStateStartupWords vehicle_state_00760f78;
extern char vehicle_state_name_0071e9c0[];
extern const std::uint32_t vehicle_state_methods_006e9c60[];
void __cdecl initialize_vehicle_state_004031f0();
void __cdecl start_vehicle_state_004031e0();
extern VehicleStateStartupWords vehicle_state_00760dfc;
extern char vehicle_state_name_0071e9d0[];
extern const std::uint32_t vehicle_state_methods_006e9ca8[];
void __cdecl initialize_vehicle_state_00403220();
void __cdecl start_vehicle_state_00403210();
extern VehicleStateStartupWords vehicle_state_00760d2c;
extern char vehicle_state_name_0071e9dc[];
extern const std::uint32_t vehicle_state_methods_006e9cf0[];
void __cdecl initialize_vehicle_state_00403250();
void __cdecl start_vehicle_state_00403240();
extern VehicleStateStartupWords vehicle_state_00760e08;
extern char vehicle_state_name_0071e9e8[];
extern const std::uint32_t vehicle_state_methods_006e9d38[];
void __cdecl initialize_vehicle_state_00403280();
void __cdecl start_vehicle_state_00403270();
extern VehicleStateStartupWords vehicle_state_00760df0;
extern char vehicle_state_name_0071e9f4[];
extern const std::uint32_t vehicle_state_methods_006e9d80[];
void __cdecl initialize_vehicle_state_004032b0();
void __cdecl start_vehicle_state_004032a0();
extern VehicleStateStartupWords vehicle_state_00760f3c;
extern char vehicle_state_name_0071ea00[];
extern const std::uint32_t vehicle_state_methods_006e9dc8[];
void __cdecl initialize_vehicle_state_004032e0();
void __cdecl start_vehicle_state_004032d0();
extern VehicleStateStartupWords vehicle_state_00760de4;
extern char vehicle_state_name_0071ea0c[];
extern const std::uint32_t vehicle_state_methods_006e9e10[];
void __cdecl initialize_vehicle_state_00403310();
void __cdecl start_vehicle_state_00403300();
extern VehicleStateStartupWords vehicle_state_00760d78;
extern char vehicle_state_name_0071ea1c[];
extern const std::uint32_t vehicle_state_methods_006e9e58[];
void __cdecl initialize_vehicle_state_00403340();
void __cdecl start_vehicle_state_00403330();
extern VehicleStateStartupWords vehicle_state_00760e94;
extern char vehicle_state_name_0071ea34[];
extern const std::uint32_t vehicle_state_methods_006e9ea0[];
void __cdecl initialize_vehicle_state_00403370();
void __cdecl start_vehicle_state_00403360();
extern VehicleStateStartupWords vehicle_state_00760ecc;
extern char vehicle_state_name_0071ea44[];
extern const std::uint32_t vehicle_state_methods_006e9ee8[];
void __cdecl initialize_vehicle_state_004033a0();
void __cdecl start_vehicle_state_00403390();
extern VehicleStateStartupWords vehicle_state_00760e30;
extern char vehicle_state_name_0071ea54[];
extern const std::uint32_t vehicle_state_methods_006e9f30[];
void __cdecl initialize_vehicle_state_004033d0();
void __cdecl start_vehicle_state_004033c0();
extern VehicleStateStartupWords vehicle_state_00760da0;
extern char vehicle_state_name_0071ea64[];
extern const std::uint32_t vehicle_state_methods_006e9f78[];
void __cdecl initialize_vehicle_state_00403400();
void __cdecl start_vehicle_state_004033f0();
extern VehicleStateStartupWords vehicle_state_00760f14;
extern char vehicle_state_name_0071ea7c[];
extern const std::uint32_t vehicle_state_methods_006e9fc0[];
void __cdecl initialize_vehicle_state_00403430();
void __cdecl start_vehicle_state_00403420();
extern VehicleStateStartupWords vehicle_state_00760d48;
extern char vehicle_state_name_0071ea90[];
extern const std::uint32_t vehicle_state_methods_006ea008[];
void __cdecl initialize_vehicle_state_00403460();
void __cdecl start_vehicle_state_00403450();
extern VehicleStateStartupWords vehicle_state_00760e5c;
extern char vehicle_state_name_0071eaa0[];
extern const std::uint32_t vehicle_state_methods_006ea050[];
void __cdecl initialize_vehicle_state_00403490();
void __cdecl start_vehicle_state_00403480();
extern VehicleStateStartupWords vehicle_state_00760e3c;
extern char vehicle_state_name_0071eab0[];
extern const std::uint32_t vehicle_state_methods_006ea098[];
void __cdecl initialize_vehicle_state_004034c0();
void __cdecl start_vehicle_state_004034b0();
extern VehicleStateStartupWords vehicle_state_00760dcc;
extern char vehicle_state_name_0071eac4[];
extern const std::uint32_t vehicle_state_methods_006ea0e0[];
void __cdecl initialize_vehicle_state_004034f0();
void __cdecl start_vehicle_state_004034e0();
extern VehicleStateStartupWords vehicle_state_00760dd8;
extern char vehicle_state_name_0071ead4[];
extern const std::uint32_t vehicle_state_methods_006ea128[];
void __cdecl initialize_vehicle_state_00403520();
void __cdecl start_vehicle_state_00403510();
extern VehicleStateStartupWords vehicle_state_00760e24;
extern char vehicle_state_name_0071eae8[];
extern const std::uint32_t vehicle_state_methods_006ea170[];
void __cdecl initialize_vehicle_state_00403550();
void __cdecl start_vehicle_state_00403540();
extern VehicleStateStartupWords vehicle_state_00760d6c;
extern char vehicle_state_name_0071eaf8[];
extern const std::uint32_t vehicle_state_methods_006ea1b8[];
void __cdecl initialize_vehicle_state_00403580();
void __cdecl start_vehicle_state_00403570();
extern VehicleStateStartupWords vehicle_state_00760e88;
extern char vehicle_state_name_0071eb04[];
extern const std::uint32_t vehicle_state_methods_006ea200[];
void __cdecl initialize_vehicle_state_004035b0();
void __cdecl start_vehicle_state_004035a0();
extern VehicleStateStartupWords vehicle_state_00760e70;
extern char vehicle_state_name_0071eb10[];
extern const std::uint32_t vehicle_state_methods_006ea248[];
void __cdecl initialize_vehicle_state_004035e0();
void __cdecl start_vehicle_state_004035d0();
extern VehicleStateStartupWords vehicle_state_00760d38;
extern char vehicle_state_name_0071eb24[];
extern const std::uint32_t vehicle_state_methods_006ea290[];
void __cdecl initialize_vehicle_state_00403610();
void __cdecl start_vehicle_state_00403600();
extern VehicleStateStartupWords vehicle_state_00760e18;
extern char vehicle_state_name_0071eb34[];
extern const std::uint32_t vehicle_state_methods_006ea2d8[];
void __cdecl initialize_vehicle_state_00403640();
void __cdecl start_vehicle_state_00403630();
extern VehicleStateStartupWords vehicle_state_00760f9c;
extern char vehicle_state_name_0071eb40[];
extern const std::uint32_t vehicle_state_methods_006ea320[];
void __cdecl initialize_vehicle_state_00403670();
void __cdecl start_vehicle_state_00403660();
extern VehicleStateStartupWords vehicle_state_00760e50;
extern char vehicle_state_name_0071eb48[];
extern const std::uint32_t vehicle_state_methods_006ea368[];
void __cdecl initialize_vehicle_state_004036a0();
void __cdecl start_vehicle_state_00403690();
extern VehicleStateStartupWords vehicle_state_00760ee4;
extern char vehicle_state_name_0071eb54[];
extern const std::uint32_t vehicle_state_methods_006ea3b0[];
void __cdecl initialize_vehicle_state_004036d0();
void __cdecl start_vehicle_state_004036c0();
extern VehicleStateStartupWords vehicle_state_00760eb0;
extern char vehicle_state_name_0071eb60[];
extern const std::uint32_t vehicle_state_methods_006ea3f8[];
void __cdecl initialize_vehicle_state_00403700();
void __cdecl start_vehicle_state_004036f0();
// Receiver view only. No complete component layout is implied.
struct VehicleAuxiliaryControl {
  std::uint8_t __thiscall group_enabled_0040ee50(std::uint32_t);
  void __thiscall set_first_005234b0(std::uint8_t, std::uint8_t);
  void __thiscall set_second_00523520(std::uint8_t, std::uint8_t);
  void __thiscall set_kind_00523590(std::uint32_t);
  void __thiscall set_slot_005235b0(std::uint32_t, float);
  void __thiscall set_first_word_00523660(std::int32_t);
  void __thiscall set_float_005236b0(float);
  void __thiscall set_second_word_00523760(std::int32_t);
  void __thiscall activate_005237b0(std::uint8_t);
  void __thiscall apply_command_005237d0(const void *);
  std::uint32_t __thiscall write_controls_005238d0(void *, std::uint32_t);
  std::uint8_t __thiscall requires_attention_00523990();
  void __thiscall update_contact_flags_005215c0();
  void __thiscall refresh_binding_00521950();
  void __thiscall bind_position_005218c0(std::uint32_t, const void *);
  void __thiscall snapshot_mode_00523ac0(void *);
  void __thiscall write_group_00523b00(void *, std::uint32_t, std::uint8_t);
  void __thiscall finish_mode_00522320();
  void __thiscall reset_mode_00521fe0();
  void __thiscall start_auxiliary_00521bc0();
  std::uint32_t __thiscall stop_00521ea0();
  std::uint32_t __thiscall set_enabled_00521ee0(std::uint8_t);
};
std::uint32_t __cdecl clear_model_aux_value_005f5f90(void *);
std::int32_t __cdecl auxiliary_flag_count_0040ece0();
void __cdecl set_auxiliary_positions_005503d0(float, float);
extern std::uint8_t auxiliary_position_first_00c085a0[];
extern std::uint8_t auxiliary_position_second_00c081e8[];
struct VehicleAuxiliaryGroup {
  void __thiscall clear_00520010();
};
struct VehicleAuxiliarySwitches {
  void __thiscall initialize_00520130(void *, std::uint8_t, void *);
  void __thiscall refresh_samples_00521000();
  void __thiscall update_00520170();
  long double __thiscall pending_total_005208c0();
  void __thiscall start_00520260();
  std::uint8_t __thiscall finish_if_idle_00520860();
  void __thiscall stop_005202f0();
  void __thiscall publish_values_005210f0();
  void __thiscall apply_slot_00520af0(std::uint32_t, float, void *);
  void __thiscall activate_00520330(std::uint8_t);
  std::int32_t __thiscall select_slot_005203d0();
  long double __thiscall score_slot_00520440(std::uint32_t);
  float __thiscall sample_00520910(std::uint32_t, const void *);
  std::uint8_t __thiscall active_slot_00520df0(std::uint32_t);
  std::uint8_t __thiscall any_active_00520e50();
  std::uint8_t __thiscall active_history_slot_00520e80(std::uint32_t);
  std::uint8_t __thiscall active_00520f40();
  std::uint8_t __thiscall relative_activity_00520f80();
  long double __thiscall sum_switch_value_loss_00520fb0();
  long double __thiscall current_total_00521140();
  long double __thiscall activity_total_00521150();
};
long double __stdcall auxiliary_value_total_00521160(const void *);
extern float auxiliary_activity_thresholds_0071f2b8[27];
extern std::uint8_t auxiliary_selection_limits_0071f0d8[27];
extern float auxiliary_selection_weights_0071f0f8[27];
extern float auxiliary_refresh_factors_0071f1d8[];
extern float auxiliary_refresh_limits_0071f248[];
extern const double auxiliary_update_threshold_006f4a20;
extern float auxiliary_contact_offsets_0074ba60[12];
struct VehicleAuxiliaryParameters {
  float __thiscall minimum_00557d80(std::uint32_t);
  float __thiscall maximum_00557dc0(std::uint32_t);
  std::int32_t __thiscall minimum_word_00557da0(std::uint32_t);
  std::int32_t __thiscall maximum_word_00557de0(std::uint32_t);
  float __thiscall step_float_00557e00(std::uint32_t);
  std::int32_t __thiscall step_word_00557e20(std::uint32_t);
  float __thiscall read_float_00557e40(std::uint32_t);
  std::uint32_t __thiscall read_word_00557ee0(std::uint32_t);
};
struct VehicleAuxiliaryBackground {
  void __thiscall noop_00540880();
};
struct VehicleAuxiliaryDamage {
  void __thiscall reset_recording_0054b4c0(std::uint8_t);
};
struct VehicleAuxiliaryModelModes {
  void __thiscall first_0051a7d0(std::uint8_t);
  void __thiscall second_0051a800(std::uint8_t);
};
extern std::uint8_t auxiliary_shared_snapshot_00bd2318[];
extern std::uint8_t auxiliary_shared_groups_00bd0ef0[];
extern std::uint8_t auxiliary_model_snapshots_00bd64e8[];
extern std::uint8_t auxiliary_model_groups_00bd44a8[];
extern std::uint32_t auxiliary_group_selectors_0074ba58[];
void __cdecl copy_live_shared_stage_row_005249e0(void *, std::uint32_t);
void __cdecl copy_live_model_stage_row_00524a10(void *, std::uint32_t,
                                                std::uint32_t);
std::uint8_t *__cdecl full_model_pit_crew_row(std::uint32_t model,
                                              std::uint32_t group);
void __cdecl clear_full_model_pit_crew_rows(std::uint32_t model);
void __cdecl copy_full_live_model_stage_row(void *output, std::uint32_t model,
                                            std::uint32_t group);
void __cdecl copy_replay_shared_stage_row_00524a70(void *, std::uint32_t);
void __cdecl copy_replay_model_stage_row_00524aa0(void *, std::uint32_t,
                                                  std::uint32_t);
std::uint8_t __cdecl auxiliary_first_flag_00441750(std::int32_t);
std::uint8_t __cdecl auxiliary_second_flag_00441770(std::int32_t);
std::uint32_t __cdecl auxiliary_all_flags_0040edc0();
std::uint8_t __cdecl auxiliary_model_kind_five_00535440(void *);
extern std::uint8_t auxiliary_first_flags_0072c818[4];
extern std::uint8_t auxiliary_second_flags_0072c81c[4];
extern std::uint8_t auxiliary_parameter_entries_00c05150[];
extern const std::uint8_t auxiliary_turn_006ee484[];

// Callback and model receiver views, without class allocation or table
// definitions.
struct VehicleGarageModel {
  void __thiscall refresh_0052f7d0();
};
struct VehicleStateCallbacks {
  std::uint32_t __thiscall begin_garage_slow_00403720(void *);
  std::uint32_t __thiscall advance_garage_slow_004037a0(void *);
  std::uint32_t __thiscall finish_garage_slow_004037e0(void *);
  std::uint32_t __thiscall begin_garage_fast_00403800(void *);
  std::uint32_t __thiscall advance_garage_fast_00403870(void *);
  std::uint32_t __thiscall finish_garage_fast_004038b0(void *);
};
extern std::uint8_t vehicle_control_stop_00bd78f8[];
extern const double vehicle_garage_delay_006ea440;
extern std::uint32_t vehicle_garage_jitter_00bd79c4[];
extern const float vehicle_garage_floor_006f5218;
extern const float vehicle_garage_scale_006f521c;

#if defined(NR2003_EXTENDED_X87)
void __thiscall no_action_005296b0(std::uint8_t *, std::uint32_t);
std::uint32_t __thiscall zero_005296c0(std::uint8_t *);
void __thiscall forward_00526740(std::uint8_t *, std::uint8_t *, std::uint32_t,
                                 std::uint32_t, std::uint32_t, std::uint32_t);
void __thiscall forward_00526770(std::uint8_t *, std::uint8_t *, std::uint32_t,
                                 std::uint32_t, std::uint32_t, std::uint32_t);
void __thiscall forward_00526800(std::uint8_t *, std::uint8_t *, std::uint32_t,
                                 std::uint32_t, std::uint32_t, std::uint32_t);
void __thiscall forward_00526830(std::uint8_t *, std::uint8_t *, std::uint32_t,
                                 std::uint32_t, std::uint32_t);
void __thiscall forward_00526860(std::uint8_t *, std::uint8_t *, std::uint32_t);
void __thiscall forward_005268c0(std::uint8_t *, std::uint8_t *, std::uint32_t,
                                 std::uint32_t);
void __thiscall forward_005268f0(std::uint8_t *, std::uint8_t *, std::uint32_t);
void __thiscall forward_00526910(std::uint8_t *, std::uint8_t *, std::uint32_t);
void __thiscall forward_00526930(std::uint8_t *, std::uint8_t *, std::uint32_t,
                                 std::uint32_t, std::uint32_t);
std::uint32_t __thiscall stop_kind_005296d0(std::uint8_t *, std::uint32_t);
std::uint8_t __thiscall false_005296e0(std::uint8_t *, std::uint32_t);
std::uint32_t __thiscall identity_005296f0(std::uint8_t *, std::uint32_t);
std::uint32_t __thiscall identity_00529700(std::uint8_t *, std::uint32_t);
std::uint32_t __thiscall identity_00529710(std::uint8_t *, std::uint32_t);
std::uint32_t __thiscall identity_00529720(std::uint8_t *, std::uint32_t);

std::uint8_t *__cdecl select_pit_path_00526400(std::uint8_t *);
std::uint8_t *__thiscall pit_spline_reference_00527b10(std::uint8_t *,
                                                       std::uint8_t *);
std::uint8_t *__thiscall panic_spline_reference_00526960(std::uint8_t *,
                                                         std::uint8_t *);
std::uint8_t __thiscall path_is_spline_00529760(std::uint8_t *);
void __thiscall race_path_steering_00527680(std::uint8_t *, std::uint8_t *,
                                            float *, float *, float *);
void __thiscall race_path_speed_00527790(std::uint8_t *, std::uint8_t *,
                                         float *);
extern const float stall_entry_progress_006efac8;

long double __thiscall
stall_segment_speed_00526880(std::uint8_t *, std::uint8_t *, std::uint32_t);
long double __thiscall stall_speed_ratio_005268a0(std::uint8_t *,
                                                  std::uint8_t *);
void __thiscall build_stall_cubic_00526970(std::uint8_t *, std::uint8_t *,
                                           std::uint32_t, std::uint32_t,
                                           std::uint32_t, std::uint32_t,
                                           std::uint32_t, std::uint32_t);
void __thiscall advance_stall_cubic_005269e0(std::uint8_t *, std::uint8_t *);
void __thiscall evaluate_stall_cubic_00526a40(std::uint8_t *, std::uint8_t *,
                                              float *, float *, float *);
void __thiscall stall_cubic_direction_00526ae0(std::uint8_t *, std::uint8_t *,
                                               float *, float *);
std::uint8_t *__thiscall stall_path_00526b50(std::uint8_t *, std::uint8_t *);
std::uint8_t *__thiscall stall_path_00526b60(std::uint8_t *, std::uint8_t *);
void __cdecl update_stall_distance_00528040(std::uint8_t *);
void __cdecl cap_stall_approach_speed_00528260(std::uint8_t *, float *,
                                               std::uint8_t);
void __cdecl cap_stall_exit_speed_005286c0(std::uint8_t *, float *);

void __thiscall begin_pit_stall_enter_00527ec0(std::uint8_t *, std::uint8_t *);
void __thiscall step_pit_stall_enter_00527fb0(std::uint8_t *, std::uint8_t *);
void __thiscall steer_pit_stall_enter_005280e0(std::uint8_t *, std::uint8_t *,
                                               float *, float *, float *);
void __thiscall speed_pit_stall_enter_00528450(std::uint8_t *, std::uint8_t *,
                                               float *);

struct MainPitStallEnterMethods {
  std::uint32_t callbacks[27];
  float lookahead;
};
NR_ASSERT_LAYOUT_32((offsetof(MainPitStallEnterMethods, lookahead) == 0x6c), "");
NR_ASSERT_LAYOUT_32((sizeof(MainPitStallEnterMethods) == 0x70), "");
extern const MainPitStallEnterMethods pit_stall_enter_methods_006f4b90;
long double __thiscall stall_overlay_lookahead_00529770(std::uint8_t *,
                                                        std::uint32_t);
#endif

} // namespace nr2003::core

namespace nr2003::server {
void __cdecl copy_live_shared_stage_row_005244f0(void *, std::uint32_t);
void __cdecl copy_live_model_stage_row_00524520(void *, std::uint32_t,
                                                std::uint32_t);
void __cdecl copy_replay_shared_stage_row_00524580(void *, std::uint32_t);
void __cdecl copy_replay_model_stage_row_005245b0(void *, std::uint32_t,
                                                  std::uint32_t);
} // namespace nr2003::server
