#include "../platform/msvc_alias.h"
#include "../network/session_protected_double.h"
#include "../physics/coefficient_table.h"
#include "../physics/damage_classification.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_frame.h"
#include "../physics/track_model_binding.h"
#include "../physics/track_model_resources.h"
#include "../physics/track_path_geometry.h"
#include "game_server_status_packets.h"
#include "race_crash_providers.h"
#include "vehicle_state_startup.h"
#include "x87_trig.h"
#include <cmath>
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
#include "../graphics/main_model_render_selection.h"
#include "../network/context_protected.h"
#include "game_server_track_wrap.h"
#else
#include "../menus/sound_curves.h"
#include "../network/context_protocol.h"
#include "game_server_session_transition.h"
#include "../physics/track_coordinates.h"
#include "game_server_track_response.h"
#include "game_server_track_updates.h"
#endif

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>

NR_ASSERT_X87_80();

namespace nr2003::session_stage {
using Byte = std::uint8_t;
using Word = std::uint32_t;

// x86 __fastcall with an unused EDX has the native __thiscall layout:
// ECX carries the receiver, and the callee pops the remaining arguments.
using CarAction = void(__fastcall *)(void *, void *, Byte *);
using Event = void(__fastcall *)(void *, void *, Byte *, Word, Word,
                                 const void *);
using Position = void(__fastcall *)(void *, void *, Byte *, void *, void *,
                                    void *);
using Flag = Byte(__fastcall *)(void *, void *, Byte *);

struct StageMethods {
  CarAction enter;
  CarAction update;
  CarAction dispatch;
  Event event;
  Position pit_position;
  Position dispatch_pit_position;
  Position grid_position;
  CarAction lap;
  Flag flag;
  CarAction auxiliary;
};
NR_ASSERT_LAYOUT_32((sizeof(StageMethods) == 40 && alignof(StageMethods) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, enter) == 0x00), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, update) == 0x04), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, dispatch) == 0x08), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, event) == 0x0c), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, pit_position) == 0x10), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, dispatch_pit_position) == 0x14), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, grid_position) == 0x18), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, lap) == 0x1c), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, flag) == 0x20), "");
NR_ASSERT_LAYOUT_32((offsetof(StageMethods, auxiliary) == 0x24), "");

void __fastcall dispatch_practice_00409ef0(void *, void *, Byte *);
void __fastcall dispatch_lone_qualify_0040a3b0(void *, void *, Byte *);
void __fastcall dispatch_race_0040b410(void *, void *, Byte *);
void __fastcall ignore_practice_event_00409f00(void *, void *, Byte *, Word,
                                               Word, const void *);
void __fastcall ignore_lone_qualify_event_0040a3c0(void *, void *, Byte *, Word,
                                                   Word, const void *);
void __fastcall ignore_pace_car_event_0040bd10(void *, void *, Byte *, Word,
                                               Word, const void *);
void __fastcall dispatch_position_0040bda0(void *, void *, Byte *, void *,
                                           void *, void *);
void __fastcall ignore_practice_grid_0040bdc0(void *, void *, Byte *, void *,
                                              void *, void *);
void __fastcall ignore_lone_qualify_grid_0040bdd0(void *, void *, Byte *,
                                                  void *, void *, void *);
void __fastcall ignore_stage_lap_0040bdb0(void *, void *, Byte *);
Byte __fastcall lone_qualify_flag_0040a400(void *, void *, Byte *);
Byte __fastcall pace_car_flag_0040bd80(void *, void *, Byte *);
void __fastcall ignore_pace_car_auxiliary_0040bd90(void *, void *, Byte *);
void __fastcall change_vehicle_state(void *, void *, void *);
} // namespace nr2003::session_stage

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
namespace nr2003::server {
#else
namespace nr::physics {
#endif

// Main [0052F2C0, 0052F32C) and Server [0052EDD0, 0052EE3C) are identical.
// Equal or unordered endpoints return false.
bool __cdecl
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
compare_track_path_range_0052edd0(float value, float start, float end) {
#else
compare_track_path_range_0052f2c0(float value, float start, float end) {
#endif
  if (start < end) {
    return value > start && value < end;
  }
  if (start > end) {
    return value > start || value < end;
  }
  return false;
}

} // namespace

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
namespace nr2003::server {
#else
namespace nr2003::core {
#endif
using namespace session_stage;

void __fastcall read_practice_position_00409f10(void *, void *, Byte *, void *,
                                                void *, void *);
void __fastcall read_lone_qualify_position_0040a3d0(void *, void *, Byte *,
                                                    void *, void *, void *);
void __fastcall read_race_position_0040b4c0(void *, void *, Byte *, void *,
                                            void *, void *);
void __fastcall read_race_grid_0040b4d0(void *, void *, Byte *, void *, void *,
                                        void *);
void __fastcall read_pace_car_pit_position_0040bd20(void *, void *, Byte *,
                                                    void *, void *, void *);
void __fastcall read_pace_car_grid_0040bd50(void *, void *, Byte *, void *,
                                            void *, void *);
void __fastcall set_practice_auxiliary_00409fe0(void *, void *, Byte *);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
extern Byte server_zero_prefix_0075fba0[0x460];
extern Byte server_zero_state_00760000[0x84f000];
extern Byte rule_model_records_00acbaa0[];
#pragma pack(push, 1)
struct RaceClockTicks {
  std::int32_t ticks;
};
struct RaceClockIndex {
  std::uint32_t index;
};
struct RaceClockLapLimit {
  std::int16_t laps;
};
#pragma pack(pop)
extern Byte race_clock_modes_00beae13[];
extern volatile RaceClockIndex race_clock_index_00beae59;
extern volatile RaceClockTicks race_clock_phase_00beae61;
std::int32_t __cdecl race_phase_00544970();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl server_session_laps_00509510();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t model);
struct RaceParameters {
  std::uint32_t __thiscall read_word_005579f0(std::uint32_t index);
  float __thiscall read_float_00557950(std::uint32_t index);
};
struct StageAuxiliaryControl {
  void __thiscall bind_00521360(Byte *, float, float, Byte);
  void __thiscall reset_00521510();
  long double __thiscall event_delay_00521310();
  void __thiscall apply_event_delay_00521290(Word);
  void __thiscall write_group_00523610(void *, Word, Byte);
};
void __fastcall reset_car_position_0052cd20(Byte *);
Word __fastcall refresh_pace_car_garage_0052f2e0(Byte *);
Byte __fastcall check_remaining_practice_time_0052e0f0(Byte *);
Byte __cdecl compare_damage_packets_0054ad90(const void *, const void *);
struct StartupFlagFields;
extern StartupFlagFields *volatile model_reset_interface_00bdaa48;
struct StartupTrackRules;
StartupTrackRules *__cdecl race_interface_005385f0();
Byte *__thiscall read_lane_race_flags_0053d100(const StartupTrackRules *,
                                               Byte *, Word);
struct StartupModel;
struct StartupLapRecords;
StartupModel *__cdecl model_interface_005385c0();
std::int32_t __thiscall lap_count_00543ed0(const StartupLapRecords *,
                                           std::int32_t);
float __cdecl track_length_0051692a();
Byte __fastcall relative_switch_activity_00520a90(void *);
Byte __fastcall any_switch_activity_00520960(void *);
void __fastcall activate_switches_0051fe40(void *, void *, Byte);
long double __cdecl track_position_wrap_00516b1a(Word);
struct StartupSession;
struct StartupSimulation;
extern StartupSession *volatile session_interface_00bdfe9c;
extern StartupSimulation *volatile simulation_interface_00bdfea0;
extern void *selected_model_0075fba8;
struct TrackRangePoint;
struct TrackRangeFrame;
struct TrackRangeDirectory;
void __thiscall bind_auxiliary_position_005213d0(void *, std::uint32_t,
                                                const void *);
extern Byte track_range_directory_00bdae08[];
extern const Word session_zero_006e9454;
const TrackRangePoint *__thiscall
resolve_track_range_point_00535d90(TrackRangeDirectory *, std::int32_t);
std::int32_t __thiscall select_track_range_segment_00535c90(
    TrackRangeDirectory *, std::int32_t, std::int32_t *);
void __cdecl calculate_track_range_frame_005f5470(TrackRangeFrame *, Word,
                                                Word, Word);
const TrackRangePoint *__fastcall
resolve_stage_range_point_00535d90(TrackRangeDirectory *, void *, std::int32_t);
Byte __thiscall test_track_range_point_00536270(TrackRangeDirectory *,
                                                const void *,
                                                const TrackRangePoint *,
                                                std::int32_t, Byte *);
double __thiscall update_stage_protected_double_0040bde0(void *,
                                                         const double *);
extern float track_length_00bac988;
struct StageLapRecorder {
  void __thiscall record_car_00541540(Byte *);
};
#else
using StageAuxiliaryControl = VehicleAuxiliaryControl;
// These four auxiliary entry points are separate from start_auxiliary_00521bc0.
void __fastcall bind_stage_auxiliary_00521850(StageAuxiliaryControl *, void *,
                                              Byte *, float, float, Byte);
void __fastcall reset_stage_auxiliary_00521a00(StageAuxiliaryControl *);
long double __fastcall
stage_auxiliary_event_delay_00521800(StageAuxiliaryControl *);
void __fastcall
apply_stage_auxiliary_event_delay_00521780(StageAuxiliaryControl *, void *,
                                           Word);
void __fastcall reset_car_position_0052d210(Byte *);
void __fastcall set_lone_qualify_auxiliary_0040a410(void *, void *, Byte *);
void __fastcall set_race_auxiliary_0040b740(void *, void *, Byte *);
extern Byte main_zero_prefix_00760b30[0x4d0];
extern Byte main_zero_state_00761000[0x84f000];
long double __cdecl stage_track_wrap(Word) NR_MSVC_ALIAS(
    "?track_position_wrap_0051700a@core@nr2003@@YAXI@Z");
void __cdecl calculate_stage_track_frame_words(void *, Word, Word, Word)
    NR_MSVC_ALIAS("?calculate_track_frame_005f5960@physics@nr@@YAXPAXMMM@Z");
struct StageLapRecorder {
  void __thiscall record_car_00541a30(Byte *);
};
extern Byte model_reset_interface_00bdb9d8[];
Byte __fastcall check_remaining_practice_time_0052e5e0(Byte *);
Byte __cdecl compare_damage_packets_0054b280(const void *, const void *);
long double __cdecl
stage_pair_wrap(Word,
                Word) NR_MSVC_ALIAS("?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
// Main 0040BDE0 leaves a double in ST0. The pace update discards it.
double __thiscall
update_stage_protected_double_0040bde0(void *, const double *) NR_MSVC_ALIAS(
    "?replace_0040bde0@TrackStepProtected@core@nr2003@@QAENPBX@Z");
#endif

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
Byte auxiliary_first_flags_0072b818[4]{1, 1, 1, 1};
Byte auxiliary_second_flags_0072b81c[4]{1, 1, 1, 1};
Word auxiliary_group_selectors_0074aac0[]{10, 7};
#else
Byte auxiliary_first_flags_0072c818[4]{1, 1, 1, 1};
Byte auxiliary_second_flags_0072c81c[4]{1, 1, 1, 1};
#endif

struct StageTrackRules {
  Word __thiscall restrict_lap_count_00415a30(Word);
};

namespace {
template <class T> volatile T &field(void *object, std::size_t offset) {
  return *reinterpret_cast<volatile T *>(static_cast<Byte *>(object) + offset);
}

template <class T>
const volatile T &field(const void *object, std::size_t offset) {
  return *reinterpret_cast<const volatile T *>(
      static_cast<const Byte *>(object) + offset);
}

const StageMethods &stage_methods(void *stage) {
  return *field<const StageMethods *>(stage, 0);
}

StageAuxiliaryControl *auxiliary_control(Byte *car) {
  return reinterpret_cast<StageAuxiliaryControl *>(car + 0x61f);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
Byte *stage_state(Word main_address) {
  const auto address = main_address - 0xf90;
  return address < 0x00760000
             ? server_zero_prefix_0075fba0 + (address - 0x0075fba0)
             : server_zero_state_00760000 + (address - 0x00760000);
}

std::int32_t stage_phase() { return game_server_model_mode_00509670(-1); }

void set_auxiliary_kind(Byte *auxiliary, Word kind) {
  // Server 005230A0.
  if (field<Byte>(auxiliary, 0xfc))
    field<Word>(auxiliary, 0xd6) = kind;
}

void set_auxiliary_switch(Byte *auxiliary, bool second, Byte value) {
  // Server 00522FC0 and 00523030, with force set to zero in both callers.
  if (!field<Byte>(auxiliary, 0xfc))
    return;
  const bool alternate = field<Byte>(auxiliary, 0xfe) != 0;
  field<Byte>(auxiliary, second ? 0xd3 : 0xd2) = value;
  field<Byte>(auxiliary, alternate != second ? 0xd4 : 0xd5) = value;
  if (field<Byte>(auxiliary, 0x8d) && !value) {
    auto *const parameters = reinterpret_cast<RaceParameters *>(
        server_zero_state_00760000 + (0x00c04630 - 0x00760000));
    const auto index = static_cast<Word>(second);
    field<float>(auxiliary, 0xda + 4 * index) =
        parameters->read_float_00557950(index);
    field<float>(auxiliary, 0xe2 + 4 * index) =
        parameters->read_float_00557950(index + 2);
  }
}
#else
std::int32_t stage_phase() { return game_server_model_mode_00509b60(-1); }
#endif

void clear_position_velocities(Byte *car) {
  field<Word>(car, 0x188a) = 0;
  field<Word>(car, 0x1872) = 0;
}

void begin_stage(void *stage, Byte *car, Position StageMethods::*position,
                 void *state) {
  auto *const auxiliary = auxiliary_control(car);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  auxiliary->bind_00521360(car, 1.0f, 1.0f, 0);
  auxiliary->reset_00521510();
#else
  bind_stage_auxiliary_00521850(auxiliary, nullptr, car, 1.0f, 1.0f, 0);
  reset_stage_auxiliary_00521a00(auxiliary);
#endif
  (stage_methods(stage).*position)(stage, nullptr, car, car + 0x186a,
                                   car + 0x1886, car + 0x18a6);
  using StateEntry = void(__thiscall *)(void *, Byte *);
  auto *const methods = field<const void *>(state, 0);
  clear_position_velocities(car);
  field<void *>(car, 0x13a7) = state;
  field<StateEntry>(methods, 0)(state, car);
}

void count_stage_placement(Byte *car) {
  const auto placements = field<Word>(car, 0x21ec);
  field<Word>(car, 0x1ca6) = 0x22;
  field<Word>(car, 0x21ec) = placements + 1;
}

void __fastcall enter_practice_00409990(void *stage, void *, Byte *car) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  auto *const state = stage_state(0x00760ea0);
#else
  auto *const state = &vehicle_state_00760ea0;
#endif
  begin_stage(stage, car, &StageMethods::pit_position, state);
  count_stage_placement(car);
}

void __fastcall enter_lone_qualify_0040a010(void *stage, void *, Byte *car) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  auto *const state = stage_state(0x00760e7c);
#else
  auto *const state = &vehicle_state_00760e7c;
#endif
  begin_stage(stage, car, &StageMethods::pit_position, state);
  count_stage_placement(car);
}

void __fastcall enter_race_0040a440(void *stage, void *, Byte *car) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  auto *const state = stage_state(0x00760e24);
#else
  auto *const state = &vehicle_state_00760e24;
#endif
  begin_stage(stage, car, &StageMethods::grid_position, state);
  count_stage_placement(car);
}

void __fastcall enter_pace_car_0040b850(void *stage, void *, Byte *car) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  begin_stage(stage, car, &StageMethods::grid_position,
              stage_state(0x00760dcc));
  auto *const samples = server_zero_state_00760000 + (0x00b31f5c - 0x00760000);
#else
  begin_stage(stage, car, &StageMethods::grid_position,
              &vehicle_state_00760dcc);
  auto *const samples = main_zero_state_00761000 + (0x00b32eec - 0x00761000);
#endif
  const auto sample = reinterpret_cast<std::uintptr_t>(samples) +
                      field<Word>(car, 0x5b2) * 0x32c;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  // Server 005F5AA0 clears the corresponding four-byte sample field.
  field<Word>(reinterpret_cast<void *>(sample), 0x1a0) = 0;
  refresh_pace_car_garage_0052f2e0(car);
#else
  clear_model_aux_value_005f5f90(reinterpret_cast<void *>(sample));
  reinterpret_cast<VehicleGarageModel *>(car)->refresh_0052f7d0();
#endif
  const auto placements = field<Word>(car, 0x21ec);
  field<Word>(car, 0x1a7e) = 0;
  field<Word>(car, 0x21ec) = placements + 1;
}

Word current_state_kind(Byte *car) {
  return field<Word>(field<void *>(car, 0x13a7), 8);
}

void *model_rules() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return model_reset_interface_00bdaa48;
#else
  return field<void *>(model_reset_interface_00bdb9d8, 0);
#endif
}

// Main 00534F40 / 00535000 and Server 00534A50 / 00534B10.
bool any_active_model_rule(Word model, std::size_t slot) {
  auto *const rules = model_rules();
  using RuleTest = Byte(__thiscall *)(void *, Word);
  for (std::int32_t index = 0; index < field<std::int32_t>(rules, 8); ++index) {
    auto *const entries = field<Byte *>(rules, 4);
    auto *const rule = field<void *>(entries, static_cast<Word>(index) * 4);
    if (field<Byte>(rule, 0xc4) &&
        field<RuleTest>(field<void *>(rule, 0), slot)(rule, model))
      return true;
  }
  return false;
}

// Main 0052E740 / Server 0052E250.
bool damage_requests_flag(Byte *car) {
  const auto model = field<std::int32_t>(car, 0x5b2);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  auto *const damage = get_model_damage_00567120(model);
#else
  auto *const damage = nr::physics::get_model_damage_00567610(model);
#endif
  const auto value = field<float>(damage, 0x28);
  return value >= 0.5f && value <= 1.0f;
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
} // namespace
#endif

// The eleven packed damage descriptors have stride 21 in Main 006F56B8
// and Server 006F46B8. The first seven reserve their top code for level 3.
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
unsigned __cdecl packet_damage_level_00547ff0(const void *packet,
                                              unsigned slot) {
#else
unsigned packet_damage_level(const void *packet, unsigned slot) {
#endif
  const auto maximum = slot == 10 ? 3u : 7u;
  const auto code = (field<Word>(packet, 8) >> (3u * slot)) & maximum;
  const bool has_special_code = slot < 7;
  if (has_special_code && code == maximum)
    return 3;
  const auto value =
      static_cast<long double>(code) / (maximum - has_special_code);
  if (value >= 0.6f)
    return 2;
  if (value >= 0.3f)
    return 1;
  return 0;
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
namespace {
#endif

long double packet_damage_fraction(const void *packet) {
  constexpr float quantum = 1.0f / 63.0f;
  return static_cast<long double>(field<Word>(packet, 12) & 0x3fu) * quantum;
}

long double packet_optional_damage_fraction(const void *packet) {
  constexpr float quantum = 1.0f / 3.0f;
  if ((field<Byte>(packet, 15) & 1u) == 0)
    return 0.0L;
  return static_cast<long double>(field<std::uint16_t>(packet, 2) >> 14) *
         quantum;
}

// Main 0054B280 / Server 0054AD90: only an increase in a scored field counts.
bool packet_damage_increased(const void *first, const void *second) {
  if (std::memcmp(first, second, 16) == 0)
    return false;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  constexpr auto damage_level = packet_damage_level_00547ff0;
#else
  constexpr auto damage_level = packet_damage_level;
#endif
  for (unsigned slot = 0; slot < 11; ++slot) {
    const auto first_level = damage_level(first, slot);
    if (first_level > damage_level(second, slot))
      return true;
  }
  const auto first_fraction = packet_damage_fraction(first);
  if (first_fraction - packet_damage_fraction(second) > 0.5f)
    return true;
  // Only the first optional fraction is rounded to float before subtraction.
  const volatile float first_optional =
      static_cast<float>(packet_optional_damage_fraction(first));
  const auto second_optional = packet_optional_damage_fraction(second);
  if (static_cast<long double>(first_optional) - second_optional > 0.5f)
    return true;
  for (unsigned slot = 0; slot < 4; ++slot) {
    const auto shift = 2u * slot;
    const auto first_pair = (field<std::uint16_t>(first, 2) >> shift) & 3u;
    const auto second_pair = (field<std::uint16_t>(second, 2) >> shift) & 3u;
    if (first_pair > second_pair)
      return true;
  }
  return false;
}

bool damage_exceeds_practice_packet(Byte *car) {
  const auto model = field<Word>(car, 0x5b2);
  alignas(Word) Byte packet[16];
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  // Server 005479F0 publishes the four words before setting the packet count.
  field<Word>(packet, 0) = 0;
  field<Word>(packet, 4) = 0;
  field<Word>(packet, 8) = 0;
  field<Word>(packet, 12) = 0;
  field<std::uint16_t>(packet, 0) = 0x1f;
  const auto previous = field<Word>(packet, 4);
  field<Word>(packet, 4) = ((previous ^ model) & 0x7f) ^ previous;
#else
  initialize_server_model_packet_00547ee0(packet, model);
#endif
  using DamagePacket = const void *(__thiscall *)(Byte *);
  auto *const live = field<DamagePacket>(field<void *>(car, 0), 8)(car);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return compare_damage_packets_0054ad90(live, packet) != 0;
#else
  return compare_damage_packets_0054b280(live, packet) != 0;
#endif
}

Byte __fastcall practice_flag_00409f50(void *, void *, Byte *car) {
  const auto model = field<Word>(car, 0x5b2);
  if (any_active_model_rule(model, 0x30) || any_active_model_rule(model, 0x28))
    return 1;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  if (check_remaining_practice_time_0052e0f0(car))
    return 1;
#else
  if (check_remaining_practice_time_0052e5e0(car))
    return 1;
#endif
  // Main 0052E710 / Server 0052E220 reads all four damage values.
  bool worn = false;
  for (std::size_t offset = 0x1cae; offset < 0x1cbe; offset += 4)
    worn |= field<float>(car, offset) > 0.95f;
  return worn || damage_requests_flag(car) ||
         damage_exceeds_practice_packet(car);
}

Byte *track_rules() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return server_zero_state_00760000 + (0x0076a2a0 - 0x00760000);
#else
  return main_zero_state_00761000 + (0x0076b230 - 0x00761000);
#endif
}

std::int32_t track_rules_mode() {
  // 00415210 returns the image's rules object. 00417FC0 reads its mode.
  return field<std::int32_t>(track_rules(), 0x3f54);
}

void *stage_lap_model() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return model_interface_005385c0();
#else
  return nr::physics::model_interface_00538ab0();
#endif
}

std::int32_t model_lap_count(void *model_interface, std::int32_t model) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  using GetRecords = StartupLapRecords *(__thiscall *)(void *);
#else
  using GetRecords = nr::physics::ModelLapRecords *(__thiscall *)(void *);
#endif
  auto *const records = field<GetRecords>(field<void *>(model_interface, 0),
                                          0x30)(model_interface);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return lap_count_00543ed0(records, model);
#else
  return records->lap_count_005443c0(model);
#endif
}

float wrapped_position(Word position) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return static_cast<float>(track_position_wrap_00516b1a(position));
#else
  return static_cast<float>(stage_track_wrap(position));
#endif
}

bool in_track_range(Byte *car, std::size_t position_offset, const void *track,
                    Word end) {
  const auto wrapped_end = wrapped_position(end);
  const auto start = field<float>(track, 0x34);
  const auto position = field<float>(car, position_offset);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return compare_track_path_range_0052edd0(position, start, wrapped_end);
#else
  return nr::physics::compare_track_path_range_0052f2c0(position, start,
                                                       wrapped_end);
#endif
}

// The two images use the same state IDs, but their state objects move by 0xf90.
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
Byte *stage_state(Word address) {
  return address < 0x00761000
             ? main_zero_prefix_00760b30 + (address - 0x00760b30)
             : main_zero_state_00761000 + (address - 0x00761000);
}
#endif

enum StageState : Word {
  practicing = 0x00760d2c,
  bunched_for_start = 0x00760d38,
  pace_caution = 0x00760d48,
  grid_engine_on = 0x00760d6c,
  limping_caution = 0x00760d78,
  leaving_pits_caution = 0x00760d84,
  pit_lap_caution = 0x00760d94,
  pace_waiting = 0x00760da0,
  pace_leaving_grid = 0x00760dd8,
  limping = 0x00760de4,
  qualifying = 0x00760e08,
  starting = 0x00760e18,
  pace_parked = 0x00760e30,
  pace_entering_pits = 0x00760e3c,
  cruising = 0x00760e50,
  pace_pit_lap = 0x00760e5c,
  gathering_for_start = 0x00760e70,
  leaving_grid = 0x00760e88,
  garage_slow = 0x00760ea0,
  attacking = 0x00760eb0,
  pit_stall_fast = 0x00760ebc,
  pit_stall_slow = 0x00760ed8,
  leaving_pits_slow = 0x00760efc,
  pit_wait_fast = 0x00760f08,
  pace_leaving_pits = 0x00760f14,
  calling_tow = 0x00760f3c,
  pit_lap_slow = 0x00760f48,
  entering_pits_caution = 0x00760f54,
  pit_wait_slow = 0x00760f60,
  leaving_pits_fast = 0x00760f6c,
  pit_lap_fast = 0x00760f78,
  entering_pits_slow = 0x00760f84,
  entering_pits_fast = 0x00760f90,
  caution = 0x00760f9c,
  crashed = 0x00bcf7b4,
  done_for_session = 0x00bcf7f4,
  crashing = 0x00bcf80c,
};

void transition_to(Byte *car, StageState next) {
  change_vehicle_state(car, nullptr, stage_state(next));
}

std::int32_t timer(Byte *car) { return field<std::int32_t>(car, 0x1b0a); }
std::int32_t decrement_timer(Byte *car) {
  const auto ticks = field<Word>(car, 0x1b0a) - 1u;
  field<Word>(car, 0x1b0a) = ticks;
  return static_cast<std::int32_t>(ticks);
}

std::int32_t damage_class(Byte *car) {
  return field<std::int32_t>(car, 0x1b33);
}
float departure_value(Byte *car) { return field<float>(car, 0x1b2e); }
float lateral_magnitude(Byte *car) {
  return __builtin_fabsf(field<float>(car, 0x1886));
}
const void *current_track(Byte *car) {
  return field<const void *>(car, 0x21e8);
}
bool retirement_requested(Byte *car) {
  return (field<Word>(car, 0x139f) & 0x400) != 0;
}
bool stopped_with_tow_damage(Byte *car) {
  return damage_class(car) == 2 && field<float>(car, 0x1872) < 0.12408f;
}

Byte *session_interface() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return reinterpret_cast<Byte *>(session_interface_00bdfe9c);
#else
  return static_cast<Byte *>(server_session_interface_00538ac0());
#endif
}

Byte *simulation_interface() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return reinterpret_cast<Byte *>(simulation_interface_00bdfea0);
#else
  return static_cast<Byte *>(server_simulation_interface_00538ad0());
#endif
}

std::int32_t stage_lap_limit() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return server_session_laps_00509510();
#else
  return server_session_laps_00509a00();
#endif
}

std::int32_t stage_race_mode() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return race_mode_005094c0();
#else
  return nr::physics::race_mode_005099b0();
#endif
}

// Main 0052E5E0 / Server 0052E0F0: request a flag when there is not time
// for the remaining laps, subject to the native lap-count and mode gates.
bool practice_time_requires_flag(Byte *car) {
  const auto lap_time_bits = field<Word>(car, 0x54c);
  auto *const lock = car + 0x524;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  lock_protected_005f53a0(lock);
#else
  network::lock_protected_005f5890(lock);
#endif
  const auto *const key = field<const void *>(car, 0x520);
  const auto *const encoded = field<const void *>(car, 0x518);
  const auto low = field<Word>(encoded, 0);
  const auto decoded_low = low ^ field<Word>(key, 0);
  const auto high = field<Word>(encoded, 4);
  const auto decoded_high = high ^ field<Word>(key, 4);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  unlock_protected_005f53b0(lock);
#else
  network::unlock_protected_005f58a0(lock);
#endif
  const auto decoded =
      (static_cast<std::uint64_t>(decoded_high) << 32) | decoded_low;
  const long double remaining = __builtin_bit_cast(double, decoded);
  // The early compare uses the full decoded double; the quotient uses this
  // store.
  const volatile float rounded_remaining = static_cast<float>(remaining);
  const long double lap_time = __builtin_bit_cast(float, lap_time_bits);
  if (remaining > lap_time * 3.0f)
    return false;

  Word lap_difference;
  if (stage_race_mode() == 7) {
    const auto model = field<std::int32_t>(car, 0x5b2);
    const auto completed = model_lap_count(stage_lap_model(), model);
    lap_difference = static_cast<Word>(stage_lap_limit()) -
                     static_cast<Word>(completed) - 1u;
  } else {
    const auto target = field<Word>(car, 0x1b06);
    lap_difference = target - field<Word>(car, 0x1a7a);
  }
  const auto laps = __builtin_bit_cast(std::int32_t, lap_difference);
  if (laps > 3)
    return true;
  if (laps < 1)
    return false;
  if (stage_race_mode() == 7 && field<float>(car, 0x186a) < 20.0f)
    return false;

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const long double length =
      static_cast<const volatile float &>(track_length_00bac988);
#else
  const long double length = static_cast<const volatile float &>(
      nr::physics::track_length_value_00bad918);
#endif
  const long double progress =
      static_cast<long double>(field<float>(car, 0x186a)) / length;
  const long double projected_time =
      (static_cast<long double>(laps + 1) - progress) * lap_time;
  return static_cast<long double>(rounded_remaining) / projected_time < 1.0f;
}

void classify_stage_damage(Byte *car) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  classify_damage_0052f5e0(car);
#else
  nr::physics::classify_damage_0052fad0(car);
#endif
}

void *selected_stage_model() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return static_cast<void *volatile &>(selected_model_0075fba8);
#else
  return static_cast<void *volatile &>(nr::physics::selected_model_00760b38);
#endif
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Server 00520A50 and its indexed test 00520990.
bool switches_active(Byte *switches) {
  if (field<Word>(switches, 0)) {
    for (unsigned slot = 0; slot < 27; ++slot) {
      if ((slot == 11 || slot == 15) &&
          (static_cast<long double>(field<float>(switches, 0x123)) +
                   field<float>(switches, 0x113) >
               0.4f ||
           field<float>(switches, 0x3b) > 0.7f ||
           field<float>(switches, 0x4b) > 1.0f))
        return true;
      if ((slot >= 14 && slot <= 16) &&
          (field<float>(switches, 0xe7 + slot * 4u) > 0.15f ||
           field<float>(switches, 0x47) > 1.0f ||
           field<float>(switches, 0x4b) > 1.0f ||
           field<float>(switches, 0x4f) > 1.0f))
        return true;
    }
  }
  return relative_switch_activity_00520a90(switches) != 0;
}
#endif

bool stage_switches_active(Byte *car) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return switches_active(car + 0x733);
#else
  return reinterpret_cast<VehicleAuxiliarySwitches *>(car + 0x733)
             ->active_00520f40() != 0;
#endif
}

bool stage_range(Byte *car, float start, float end) {
  const auto position = field<float>(car, 0x186a);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return compare_track_path_range_0052edd0(position, start, end);
#else
  return nr::physics::compare_track_path_range_0052f2c0(position, start, end);
#endif
}

float wrap_stage_position(long double position) {
  return wrapped_position(
      __builtin_bit_cast(Word, static_cast<float>(position)));
}

const volatile float &stage_coefficient(Word address) {
  const auto row =
      (address - 0x0074aa70 - offsetof(nr::physics::CoefficientRecord, value)) /
      sizeof(nr::physics::CoefficientRecord);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return static_cast<const volatile nr::physics::CoefficientRecord &>(
             coefficient_records_00749ad8[row])
      .value;
#else
  return static_cast<const volatile nr::physics::CoefficientRecord &>(
             nr::physics::coefficient_records_0074aa70[row])
      .value;
#endif
}

__attribute__((always_inline)) inline void
snapshot_stage_coefficient(float &value, Word address) {
  // The coefficient is copied as a DWORD, without an early x87 float load.
  const Word bits =
      *reinterpret_cast<const volatile Word *>(&stage_coefficient(address));
  value = __builtin_bit_cast(float, bits);
}

__attribute__((always_inline)) inline long double
restore_absolute_input(const volatile float &source) {
  float rounded;
  nr2003::core::binding_store_float(&rounded,
                                    nr2003::core::binding_load_float(source));
  const auto bits = __builtin_bit_cast(Word, rounded) & 0x7fffffffu;
  const auto absolute = __builtin_bit_cast(float, bits);
  return nr2003::core::binding_load_float(absolute);
}
} // namespace

// Main 0052E0F0 / Server 0052DC00. ECX is the car; AL is the predicate.
__attribute__((
    noinline)) bool __thiscall CrashRestoreState::can_restore_previous_state() {
  using nr2003::core::binding_compare_float;
  using nr2003::core::binding_load_float;
  using nr2003::core::X87Order;
  auto *const car = reinterpret_cast<Byte *>(this);
  if (!field<Word>(car, 4) || car == selected_stage_model() ||
      field<std::int32_t>(car, 0x1b1e) > 0)
    return true;
  if (field<std::int32_t>(car, 0x1b1a) > 0)
    return false;
  float yaw_limit, lateral_limit, alignment_limit, pitch_limit;
  snapshot_stage_coefficient(yaw_limit, 0x0074aff0);
  snapshot_stage_coefficient(lateral_limit, 0x0074b008);
  snapshot_stage_coefficient(alignment_limit, 0x0074b020);
  auto *pose = field<void *>(car, 0x5ae);
  snapshot_stage_coefficient(pitch_limit, 0x0074b038);
  if (!pose)
    pose = field<void *>(car, 0x1a76);

  // Keep both adds in the x87 stack under the caller's control word, then
  // round once to binary32 before any of the gates (even if yaw will fail).
  const long double dot =
      static_cast<long double>(field<float>(pose, 0x78)) *
          static_cast<long double>(field<float>(pose, 0x2c)) +
      static_cast<long double>(field<float>(pose, 0x6c)) *
          static_cast<long double>(field<float>(pose, 0x28)) +
      static_cast<long double>(field<float>(pose, 0x60)) *
          static_cast<long double>(field<float>(pose, 0x24));
  const float alignment = static_cast<float>(dot);
  static constexpr float departure_limit = 0x1.fc3b5p-4f;
  if (binding_compare_float(restore_absolute_input(field<float>(car, 0x197e)),
                            yaw_limit) != X87Order::less &&
      binding_compare_float(binding_load_float(field<float>(car, 0x1862)),
                            departure_limit) != X87Order::less)
    return false;
  if (binding_compare_float(restore_absolute_input(field<float>(car, 0x18ae)),
                            lateral_limit) != X87Order::less)
    return false;
  const auto order =
      binding_compare_float(binding_load_float(alignment), alignment_limit);
  if (order != X87Order::greater && order != X87Order::equal)
    return false;
  return binding_compare_float(binding_load_float(field<float>(car, 0x18b6)),
                               pitch_limit) == X87Order::less;
}

namespace {

bool left_pit_section(Byte *car, bool use_configured_end = false) {
  auto *const switch_mode = stage_state(0x00bdbdd3);
  if (!field<Byte>(switch_mode, 0)) {
    const auto *track = current_track(car);
    const auto end = use_configured_end ? stage_coefficient(0x0074b050)
                                        : field<float>(track, 0x30);
    if (!stage_range(car, field<float>(track, 0x24), end))
      return true;
    if (!field<Byte>(switch_mode, 0))
      return false;
  }
  if (field<void *>(car, 0x13bb) != stage_state(0x00bd78a0))
    return false;
  const auto *track = current_track(car);
  const auto origin = use_configured_end ? stage_coefficient(0x0074b050)
                                         : field<float>(track, 0x30);
  const auto end = wrap_stage_position(
      static_cast<long double>(field<float>(track, 0x38)) + origin);
  return stage_range(car, origin, end);
}

void place_car_in_pit(void *stage, Byte *car, StageState next) {
  stage_methods(stage).pit_position(stage, nullptr, car, car + 0x186a,
                                    car + 0x1886, car + 0x18a6);
  clear_position_velocities(car);
  transition_to(car, next);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  reset_car_position_0052cd20(car);
#else
  reset_car_position_0052d210(car);
#endif
}

const Byte *stage_pit_directory() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return track_range_directory_00bdae08;
#else
  return reinterpret_cast<const Byte *>(&nr::physics::pit_lane_map_00bdbd98);
#endif
}

const void *pit_lane_record(std::int32_t lane) {
  return stage_state(0x00b6f480) + static_cast<Word>(lane) * 0x40u;
}

const Byte *pit_lane_segment(std::int32_t lane) {
  return stage_pit_directory() + 0xc + static_cast<Word>(lane) * 0x394u;
}

Byte *pit_slot_state(Word address, Word offset) {
  return reinterpret_cast<Byte *>(
      reinterpret_cast<std::uintptr_t>(stage_state(address)) + offset);
}

const void *stage_pit_slot(std::int32_t index) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return resolve_stage_range_point_00535d90(
      reinterpret_cast<TrackRangeDirectory *>(track_range_directory_00bdae08),
      nullptr, index);
#else
  return nr::physics::pit_lane_map_00bdbd98.entry_00536280(index);
#endif
}

long double signed_track_distance(float first, float second) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return track_pair_wrap_0051684a(__builtin_bit_cast(Word, first),
                                  __builtin_bit_cast(Word, second));
#else
  return stage_pair_wrap(__builtin_bit_cast(Word, first),
                         __builtin_bit_cast(Word, second));
#endif
}

// Main 0052C0E0 / Server 0052BBF0. Query the position source before reading the
// pose.
bool at_pit_stall(Byte *car) {
  if (field<Word>(field<void *>(car, 0x13b3), 8) != 1)
    return false;
  float position[3];
  auto *const source = field<void *>(car, 0x13a3);
  using PositionQuery =
      void(__thiscall *)(void *, Byte *, float *, float *, float *);
  field<PositionQuery>(field<void *>(source, 0),
                       0x14)(source, car, position, position + 1, position + 2);
  auto *const pose = field<void *>(car, 0x5ae);
  const auto *directory = stage_pit_directory();
  std::int32_t index = -5000;
  float best = 10.0f;
  for (std::int32_t candidate = 0;
       candidate < field<std::int32_t>(directory, 4); ++candidate) {
    const auto *entry = stage_pit_slot(candidate);
    const auto along =
        signed_track_distance(field<float>(entry, 0), position[0]);
    const auto across =
        static_cast<long double>(field<float>(entry, 4)) - position[1];
    const auto squared = across * across + along * along;
    if (squared < best) {
      index = candidate;
      best = static_cast<float>(squared);
      if (squared < 1.0L)
        break;
    }
  }
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return test_track_range_point_00536270(
             reinterpret_cast<TrackRangeDirectory *>(
                 track_range_directory_00bdae08),
             pose, reinterpret_cast<const TrackRangePoint *>(position), index,
             nullptr) != 0;
#else
  return nr::physics::pit_lane_map_00bdbd98.contains_entry_00536760(
             pose, position, index, nullptr) != 0;
#endif
}

long double forward_track_distance(float first, float second) {
  auto difference = static_cast<long double>(second) - first;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const volatile auto &length = track_length_00bac988;
#else
  const volatile auto &length = nr::physics::track_length_value_00bad918;
#endif
  while (difference < 0.0L)
    difference += length;
  return difference;
}

bool in_pit_entry_window(Byte *car, const Byte *segment) {
  const auto first = field<float>(segment, 0xf);
  auto last = field<float>(segment, 0x17);
  if (last < 0.0f)
    last = wrap_stage_position(static_cast<long double>(first) + 100.0f);
  const auto position = field<float>(car, 0x186a);
  const auto distance =
      static_cast<float>(forward_track_distance(first, position));
  return distance < forward_track_distance(first, last) && first != position;
}

} // namespace

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Server 00515FEA. Probe every boundary at the same track position.
bool __cdecl lateral_crosses_boundary(const void *pose, float lower,
                                      float upper) {
  const auto index = field<Word>(pose, 0x54) & 0x7fffu;
  if (static_cast<std::int32_t>(index) >=
      field<std::int32_t>(stage_state(0x00bad920), 0))
    return false;
  const auto *segment =
      field<const Byte *>(stage_state(0x00bcf734), 0) + index * 0x1550u;
  auto along = static_cast<long double>(field<float>(pose, 0x3c)) -
               field<float>(segment, 4);
  if (along < -1.0L)
    along += field<float>(stage_state(0x00bad918), 0);
  const auto fraction = static_cast<float>(along * field<float>(segment, 0xc));
  const auto first = field<std::int32_t>(segment, 0x60);
  const auto last = field<std::int32_t>(segment, 0x64);
  for (auto edge = first; edge <= last; ++edge) {
    const auto *ends = segment + 0x928u + static_cast<Word>(edge) * 0x108u;
    const auto position = (static_cast<long double>(field<float>(ends, 4)) -
                           field<float>(ends, 0)) *
                              fraction +
                          field<float>(ends, 0);
    if (position > lower && position < upper)
      return true;
  }
  return false;
}
#else
using menus::exponential_curve_negative_one_006ea4a8;
using nr::physics::track_length_value_00bad918;
using nr::physics::track_segment_count_00bad920;
using nr::physics::track_segments_00bcf734;

// Main [005164DA, 00516581).
Byte __cdecl lateral_crosses_boundary_005164da(const void *pose, float low,
                                               float high) {
  const auto *const pose_bytes = static_cast<const Byte *>(pose);
  const std::int32_t segment_index =
      static_cast<std::int32_t>(field<Word>(pose_bytes, 0x54) & 0x7fffu);
  if (segment_index < 0 ||
      segment_index >= static_cast<std::int32_t>(track_segment_count_00bad920))
    return 0;
  const auto *const segment =
      reinterpret_cast<const Byte *>(track_segments_00bcf734) +
      static_cast<Word>(segment_index) * 0x1550u;
  long double relative =
      static_cast<long double>(field<float>(pose_bytes, 0x3c)) -
      static_cast<long double>(field<float>(segment, 4));
  const float neg_one =
      *reinterpret_cast<const float *>(&exponential_curve_negative_one_006ea4a8);
  if (relative < static_cast<long double>(neg_one)) {
    relative += static_cast<long double>(
        *reinterpret_cast<const float *>(&track_length_value_00bad918));
  }
  const float fraction = static_cast<float>(
      relative * static_cast<long double>(field<float>(segment, 0x0c)));
  const std::int32_t first_edge = field<std::int32_t>(segment, 0x60);
  const std::int32_t last_edge = field<std::int32_t>(segment, 0x64);
  if (first_edge > last_edge)
    return 0;
  for (std::int32_t edge_index = first_edge; edge_index <= last_edge;
       ++edge_index) {
    const auto *const edge =
        segment + 0x928u + static_cast<Word>(edge_index) * 0x108u;
    const long double start_y = static_cast<long double>(field<float>(edge, 0));
    const long double end_y = static_cast<long double>(field<float>(edge, 4));
    const long double interpolated =
        (end_y - start_y) * static_cast<long double>(fraction) + start_y;
    if (interpolated > static_cast<long double>(low) &&
        interpolated < static_cast<long double>(high))
      return 1;
  }
  return 0;
}
#endif
namespace {

bool crosses_path_boundary(Byte *car, const void *path, Word index) {
  const auto offset = index * 0x1cu + 0x14u;
  const auto high = field<float>(field<void *>(path, 0x10), offset);
  const auto low = field<float>(field<void *>(path, 0x14), offset);
  if (field<float>(car, 0x1886) > high &&
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
      lateral_crosses_boundary(
#else
      lateral_crosses_boundary_005164da(
#endif
          field<void *>(car, 0x5ae), high, field<float>(car, 0x1886)))
    return true;
  return field<float>(car, 0x1886) < low &&
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
         lateral_crosses_boundary(
#else
         lateral_crosses_boundary_005164da(
#endif
             field<void *>(car, 0x5ae), field<float>(car, 0x1886), low);
}

// 004098B0: ask the active path twice, then use its lane boundaries.
void follow_current_path(Byte *car, StageState next) {
  const auto section = field<Word>(field<void *>(car, 0x5ae), 0x50);
  if (section != 1 && section != 3)
    return;
  using GetPath = void *(__thiscall *)(void *, Byte *);
  auto *path_source = field<void *>(car, 0x13bb);
  if (!path_source ||
      !field<GetPath>(field<void *>(path_source, 0), 0x4c)(path_source, car))
    return;
  path_source = field<void *>(car, 0x13bb);
  const auto index = field<Word>(car, 0x186e);
  const auto *path =
      field<GetPath>(field<void *>(path_source, 0), 0x4c)(path_source, car);
  if (crosses_path_boundary(car, path, index))
    transition_to(car, next);
}

// 004096A0: choose the entry or through state from the matching pit lane.
void follow_pit_entry(Byte *car, StageState entry, StageState through) {
  const auto *pose = field<void *>(car, 0x5ae);
  const auto section = field<Word>(pose, 0x50);
  if (section == 2 || section == 4) {
    for (std::int32_t lane = 0;
         lane < field<std::int32_t>(stage_pit_directory(), 0); ++lane) {
      const auto *segment = pit_lane_segment(lane);
      const auto position = field<float>(pose, 0x3c);
      const auto lane_start = field<float>(segment, 0xb);
      const auto lane_end = field<float>(segment, 0xf);
      const auto wraps = field<Byte>(segment, 0xa);
      const bool inside =
          wraps == 0
              ? position > lane_start && position <= lane_end
              : wraps == 1 && (position > lane_start || position <= lane_end);
      if (!inside)
        continue;
      const auto side = field<float>(pose, 0x40);
      if (!(field<Byte>(segment, 8) ? side < 0.0f : side > 0.0f))
        continue;
      if (pit_lane_record(lane) == current_track(car)) {
        const auto end =
            field<float>(stage_pit_slot(field<std::int32_t>(car, 0x1397)), 0);
        transition_to(car, stage_range(car, field<float>(segment, 0xb), end)
                               ? entry
                               : through);
      }
      return;
    }
  }
  if (section != 5 ||
      !crosses_path_boundary(car, car, field<Word>(car, 0x186e)))
    return;
  for (std::int32_t lane = 0;
       lane < field<std::int32_t>(stage_pit_directory(), 0); ++lane) {
    const auto *track = pit_lane_record(lane);
    const auto *segment = pit_lane_segment(field<std::int32_t>(track, 0));
    const auto lateral = field<float>(car, 0x1886);
    if (!(field<Byte>(segment, 8) ? lateral < 0.0f : lateral > 0.0f) ||
        track != current_track(car))
      continue;
    if (in_pit_entry_window(car, pit_lane_segment(lane))) {
      transition_to(car, through);
      return;
    }
    const auto end = wrap_stage_position(
        static_cast<long double>(field<float>(track, 0x38)) +
        field<float>(track, 0x34));
    if (stage_range(car, end, field<float>(pit_lane_segment(lane), 0xb))) {
      transition_to(car, entry);
      return;
    }
  }
}

void __fastcall record_race_lap_0040b510(void *, void *, Byte *car) {
  if (track_rules_mode() == 7) {
    field<Word>(car, 0x21d4) = 0;
    field<Word>(car, 0x21d8) = 0;
  } else {
    const auto model = field<Word>(car, 0x5b2);
    if (reinterpret_cast<StageTrackRules *>(track_rules())
            ->restrict_lap_count_00415a30(model)) {
      auto *const track = field<void *>(car, 0x21e8);
      const auto length = field<float>(track, 0x38);
      const auto base = field<float>(track, 0x34);
      const auto end = __builtin_bit_cast(
          Word, static_cast<float>(static_cast<long double>(length) + base));
      if (!in_track_range(car, 0x186a, track, end) &&
          in_track_range(car, 0x21dc, track, end))
        field<Word>(car, 0x21d8) = field<Word>(car, 0x21d8) + 1;
    }
  }
  field<Word>(car, 0x21dc) = field<Word>(car, 0x186a);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  auto *const recorder = server_zero_state_00760000 + (0x00bdff40 - 0x00760000);
  reinterpret_cast<StageLapRecorder *>(recorder)->record_car_00541540(car);
#else
  auto *const recorder = main_zero_state_00761000 + (0x00be0ed0 - 0x00761000);
  reinterpret_cast<StageLapRecorder *>(recorder)->record_car_00541a30(car);
#endif
}

bool reached_race_threshold(Byte *car) {
  auto *const model_interface = stage_lap_model();
  const auto laps =
      model_lap_count(model_interface, field<std::int32_t>(car, 0x5b2));
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto length = track_length_0051692a();
#else
  const auto length = nr::physics::track_length_00516e1a();
#endif
  const auto progress =
      static_cast<long double>(field<float>(car, 0x186a)) / length + laps;
  return field<double>(car, 0x1dbb) >= 0.0 &&
         progress + 1.0L >= field<double>(car, 0x1dbb);
}

bool has_relative_switch_activity(Byte *car) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return relative_switch_activity_00520a90(car + 0x733) != 0;
#else
  return reinterpret_cast<VehicleAuxiliarySwitches *>(car + 0x733)
             ->relative_activity_00520f80() != 0;
#endif
}

bool has_any_switch_activity(Byte *car) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return any_switch_activity_00520960(car + 0x733) != 0;
#else
  return reinterpret_cast<VehicleAuxiliarySwitches *>(car + 0x733)
             ->any_active_00520e50() != 0;
#endif
}

Byte __fastcall race_flag_0040b5d0(void *, void *, Byte *car) {
  if (field<Byte>(car, 0x1fb6) || field<Byte>(car, 0x1fb7))
    return 1;
  if (!(reached_race_threshold(car) || damage_requests_flag(car) ||
        has_relative_switch_activity(car))) {
    const auto model = field<Word>(car, 0x5b2);
    if (any_active_model_rule(model, 0x28)) {
      field<Byte>(car, 0x1fb7) = 1;
    } else {
      const auto mode = track_rules_mode();
      if (!any_active_model_rule(model, 0x30) ||
          (mode != 7 && !has_any_switch_activity(car)))
        return 0;
    }
  }
  field<Byte>(car, 0x1fb6) = 1;
  return 1;
}

void __fastcall handle_race_event_0040b420(void *, void *, Byte *car,
                                           Word event, Word,
                                           const void *position) {
  if (static_cast<Byte>(event) != 0xc9)
    return;
  const auto kind = current_state_kind(car);
  if (kind != 0x17 && kind != 2 && kind != 1)
    return;
  field<Word>(car, 0x1ca6) = 0x22;
  const auto first = field<Word>(position, 0);
  const auto second = field<Word>(position, 4);
  const auto third = field<Word>(position, 8);
  field<Word>(car, 0x1886) = second;
  const auto placements = field<Word>(car, 0x21ec);
  field<Word>(car, 0x18a6) = third;
  field<Word>(car, 0x186a) = first;
  clear_position_velocities(car);
  field<Word>(car, 0x21ec) = placements + 1;
  auto *const auxiliary = auxiliary_control(car);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto delay = static_cast<float>(auxiliary->event_delay_00521310());
  auxiliary->apply_event_delay_00521290(__builtin_bit_cast(Word, delay));
  change_vehicle_state(car, nullptr, stage_state(0x00760df0));
  reset_car_position_0052cd20(car);
#else
  const auto delay =
      static_cast<float>(stage_auxiliary_event_delay_00521800(auxiliary));
  apply_stage_auxiliary_event_delay_00521780(auxiliary, nullptr,
                                             __builtin_bit_cast(Word, delay));
  change_vehicle_state(car, nullptr, &vehicle_state_00760df0);
  reset_car_position_0052d210(car);
#endif
}

void __fastcall dispatch_pace_car_0040bce0(void *, void *, Byte *car) {
  if (current_state_kind(car) != 0x1f || stage_phase() <= 4)
    return;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  change_vehicle_state(car, nullptr, stage_state(0x00760e5c));
#else
  change_vehicle_state(car, nullptr, &vehicle_state_00760e5c);
#endif
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
void __fastcall set_lone_qualify_auxiliary_0040a410(void *, void *, Byte *car) {
  auto *const auxiliary = car + 0x61f;
  set_auxiliary_kind(auxiliary, 0);
  set_auxiliary_switch(auxiliary, false, 0);
  set_auxiliary_switch(auxiliary, true, 0);
}

void __fastcall set_race_auxiliary_0040b740(void *, void *, Byte *car) {
  field<Byte>(car, 0x1fb5) = 1;
  auto *const auxiliary = car + 0x61f;
  auto *const switches = auxiliary + 0x114;
  if (stage_phase() > 4) {
    set_auxiliary_kind(auxiliary, 0);
    set_auxiliary_switch(auxiliary, false, 0);
    set_auxiliary_switch(auxiliary, true, 0);
    activate_switches_0051fe40(switches, nullptr, 0);
    return;
  }
  const auto kind = field<Word>(car, 0x1dcf);
  set_auxiliary_kind(auxiliary, kind <= 5 ? kind : 0);
  const auto mode = field<Word>(car, 0x1dcb);
  set_auxiliary_switch(auxiliary, false, mode == 1 || mode == 3);
  set_auxiliary_switch(auxiliary, true, mode == 2 || mode == 3);
  activate_switches_0051fe40(switches, nullptr, field<Byte>(car, 0x1dd3));
}
#endif

bool has_assigned_pit(Byte *car, std::int32_t mode) {
  if (mode == 7)
    return false;
  const auto model = field<Word>(car, 0x5b2);
  const auto *rules = stage_state(0x0076acf8);
  if (model == 0xffffffffu)
    return false;
  const auto row = model * 0xdu;
  return field<Word>(rules, row + 0x18c) != 0xffffffffu &&
         field<Word>(rules, row + 0x188) != 0xffffffffu;
}

void race_tow(Byte *car) {
  field<Byte>(car, 0x1b37) = 1;
  transition_to(car, crashing);
}

void race_pit_entry(Byte *car, StageState entry, StageState through) {
  if (departure_value(car) > 10.0f)
    race_tow(car);
  else
    follow_pit_entry(car, entry, through);
}

void race_pit_return(Byte *car, StageState next) {
  if (departure_value(car) > 8.0f)
    race_tow(car);
  else
    follow_current_path(car, next);
}

void race_pit_exit(Byte *car, StageState next) {
  const auto *slot = stage_pit_slot(field<std::int32_t>(car, 0x1397));
  const auto slot_position = field<float>(slot, 0);
  if (signed_track_distance(slot_position, field<float>(car, 0x186a)) > -0.1f)
    transition_to(car, next);
  else
    race_tow(car);
}

bool race_rule_requests_return(Byte *car) {
  return any_active_model_rule(field<Word>(car, 0x5b2), 0x28);
}

bool pace_pit_approach(Byte *car) {
  const auto end = field<float>(current_track(car), 0x24);
  return stage_range(car, stage_coefficient(0x0074b068), end);
}

// Main 00521800 / Server 00521310. Wrap negative distances before scaling.
long double auxiliary_event_delay(StageAuxiliaryControl *control) {
  const auto *const model = field<const void *>(control, 0x89);
  const auto *const pose = field<const void *>(model, 0x5ae);
  if (!pose || !field<Byte>(control, 0x64))
    return 0.0L;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto &length =
      static_cast<const volatile float &>(track_length_00bac988);
#else
  const auto &length = static_cast<const volatile float &>(
      nr::physics::track_length_value_00bad918);
#endif
  const long double position = field<float>(control, 0x3c);
  const auto current = field<float>(pose, 0x3c);
  auto distance = position - current;
  while (distance < 0.0L)
    distance += length;
  return distance * 0.06666667f + 15.0f;
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Server 0051F8D0 uses its own track group directory.
void __fastcall initialize_track_model_binding_0051f8d0(Byte *row, void *,
                                                        Byte *parent,
                                                        Word index) {
  nr::physics::track_model_detail::initialize_binding(
      row, parent, index, server_zero_state_00760000 + 0xf0);
}
#endif

// Main 00521850 / Server 00521360.
void bind_stage_auxiliary(StageAuxiliaryControl *control, Byte *model,
                          Word first, Word second, Byte mode) {
  field<Byte *>(control, 0x89) = model;
  field<Byte>(control, 0x8d) = mode;
  field<Word>(control, 0xca) = first;
  field<Word>(control, 0xce) = second;
  field<Byte>(control, 0x64) = 0;
  auto *const parent = reinterpret_cast<Byte *>(control);
  auto *row = parent + 0x282;
  for (std::int32_t i = 0; i < nr::physics::track_model_group_count_0040ecf0();
       ++i, row += 0xcb) {
    field<Word>(row, 0x19) = 0;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
    initialize_track_model_binding_0051f8d0(row, nullptr, parent, i);
#else
    nr::physics::initialize_track_model_binding_0051fdc0(row, nullptr, parent,
                                                         i);
#endif
  }
}

std::int32_t auxiliary_session_kind() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto *const selector =
      server_zero_state_00760000 + (0x00c05848 - 0x00760000);
  const Byte *row = nullptr;
  if (field<Word>(selector, 0) != 0xffffffffu) {
    const auto index = field<Word>(selector, 0);
    row = server_zero_state_00760000 + (0x00c05a05 - 0x00760000) + index * 8u;
  }
  // Server 00566D90 reads the word even when 0055A210 returned null.
  return field<std::int16_t>(row, 0);
#else
  return network::selected_session_kind_00567280();
#endif
}

std::int32_t auxiliary_race_mode() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return race_mode_005094c0();
#else
  return nr::physics::race_mode_005099b0();
#endif
}

bool auxiliary_group_enabled(StageAuxiliaryControl *control, Word index) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  if (index != 9)
    return true;
  return (field<Byte>(control, 0x8d) ? auxiliary_session_kind()
                                     : auxiliary_race_mode()) == 7;
#else
  return control->group_enabled_0040ee50(index) != 0;
#endif
}

bool auxiliary_group_has_flags() {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  return field<Byte>(auxiliary_first_flags_0072b818, 0) &&
         field<Byte>(auxiliary_second_flags_0072b81c, 0);
#else
  return auxiliary_all_flags_0040edc0() != 0;
#endif
}

bool auxiliary_group_has_pose(StageAuxiliaryControl *control) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto pose_kind = [&] {
    const auto *const model = field<void *>(control, 0x89);
    const auto *const pose = field<void *>(model, 0x5ae);
    return pose ? field<Word>(pose, 0x50) : 0u;
  };
  const auto kind = pose_kind();
  return kind == 2 || kind == 4 || pose_kind() == 5;
#else
  return track_model_alternate_00535410(field<void *>(control, 0x89)) ||
         auxiliary_model_kind_five_00535440(field<void *>(control, 0x89));
#endif
}

// Main 00523B00 / Server 00523610. The blend factor and bounds round to float.
void write_auxiliary_group(StageAuxiliaryControl *control,
                           volatile Word *home) {
  auto *const output = reinterpret_cast<void *>(home[0]);
  if (!output)
    return;
  const Word index = home[1];
  field<Word>(output, 0) = 0;
  auto *const group = reinterpret_cast<Byte *>(control) + 0x282 + index * 0xcb;
  if (!auxiliary_group_enabled(control, index))
    return;
  const auto *model = field<void *>(control, 0x89);
  const auto active = field<Word>(model, 4);
  const auto *const force = reinterpret_cast<const volatile Byte *>(home + 2);
  if (!(active && !*force) && !field<Byte>(group, 0xca))
    return;
  if (!field<void *>(group, 0xc2) || !field<Byte>(control, 0x64) ||
      !field<Byte>(group, 0) || field<Byte>(control, 0x88))
    return;
  if (!auxiliary_group_has_flags() && field<std::int32_t>(group, 0xc6) <= 0)
    return;
  if (!field<Byte>(group, 0xca) && !auxiliary_group_has_pose(control))
    return;
  const auto flags = field<Word>(output, 0) | 1u;
  field<Word>(output, 0) = flags;
  if (field<std::int32_t>(group, 0xc6) > 0)
    field<Word>(output, 0) = flags | 2u;

  long double x = field<float>(group, 1);
  x *= field<float>(control, 0x58);
  x += field<float>(control, 0);
  long double y = field<float>(group, 5);
  y *= field<float>(control, 0x5c);
  field<float>(output, 4) = static_cast<float>(x - y);
  x = field<float>(group, 5);
  x *= field<float>(control, 0x58);
  y = field<float>(control, 0x5c);
  y *= field<float>(group, 1);
  x += y;
  x += field<float>(control, 4);
  field<float>(output, 8) = static_cast<float>(x);
  x = field<float>(control, 0x60);
  x += field<float>(group, 9);
  field<float>(output, 0x10) = static_cast<float>(x);

  x = field<float>(control, 0x82);
  model = field<void *>(control, 0x89);
  x *= field<float>(group, 0x11);
  const auto blend_active = field<Word>(model, 4);
  auto *const factor = reinterpret_cast<volatile float *>(home + 2);
  *factor = static_cast<float>(x);
  constexpr float half_turn = 0x1.921fb6p+1f;
  constexpr float turn = 0x1.921fb6p+2f;
  if (blend_active && field<Byte>(control, 0x81) && *factor > 0.0f) {
    const auto bits = home[2];
    const long double inverse = 1.0L - *factor;
    field<Word>(output, 0x20) = bits;
    x = field<float>(control, 0x71);
    x *= field<float>(group, 1);
    x += field<float>(control, 0x79);
    y = field<float>(group, 5);
    y *= field<float>(control, 0x75);
    x -= y;
    x *= *factor;
    y = inverse * field<float>(output, 4);
    field<float>(output, 4) = static_cast<float>(x + y);
    x = field<float>(control, 0x75);
    x *= field<float>(group, 1);
    y = field<float>(control, 0x71);
    y *= field<float>(group, 5);
    x += y;
    x += field<float>(control, 0x7d);
    x *= *factor;
    y = inverse * field<float>(output, 8);
    field<float>(output, 8) = static_cast<float>(x + y);
    long double angle = field<float>(control, 0x6d);
    angle += field<float>(group, 9);
    auto *const bound = reinterpret_cast<volatile float *>(home);
    *bound = static_cast<float>(
        static_cast<long double>(field<float>(output, 0x10)) - half_turn);
    while (angle < *bound)
      angle += turn;
    *bound = static_cast<float>(
        static_cast<long double>(field<float>(output, 0x10)) + half_turn);
    while (angle > *bound)
      angle -= turn;
    angle *= *factor;
    y = inverse * field<float>(output, 0x10);
    field<float>(output, 0x10) = static_cast<float>(angle + y);
  } else {
    field<Word>(output, 0x20) = 0;
  }

  long double angle = field<float>(output, 0x10);
  if (angle < 0.0L) {
    do {
      angle += turn;
    } while (angle < 0.0L);
    field<float>(output, 0x10) = static_cast<float>(angle);
  }
  angle = field<float>(output, 0x10);
  if (angle >= turn) {
    do {
      angle -= turn;
    } while (angle >= turn);
    field<float>(output, 0x10) = static_cast<float>(angle);
  }
  for (unsigned i = 0; i < 3; ++i)
    field<Word>(output, 0x14 + 4 * i) = field<Word>(control, 0x24 + 4 * i);
  field<Word>(output, 0xc) = field<Word>(control, 8);
  field<Word>(output, 0x24) = field<Word>(group, 0xd);
  field<Word>(output, 0x28) = field<Word>(group, 0x15);
  model = field<void *>(control, 0x89);
  const Word current = home[1];
  const auto model_index = field<Word>(model, 0x5b2);
  field<Word>(output, 0x30) = current;
  field<Word>(output, 0x2c) = model_index;
  if (field<Byte>(control, 0xfe))
    field<Word>(output, 0) = field<Word>(output, 0) | 4u;
}

template <class Visit>
void for_each_auxiliary_group(StageAuxiliaryControl *control, Visit visit) {
  auto *row = reinterpret_cast<Byte *>(control) + 0x282;
  for (std::int32_t i = 0; i < nr::physics::track_model_group_count_0040ecf0();
       ++i, row += 0xcb)
    visit(row);
}

void initialize_auxiliary_rows(StageAuxiliaryControl *control) {
  for_each_auxiliary_group(control, [](Byte *row) {
    field<Byte>(row, 0) = 1;
    for (unsigned i = 0; i < 5; ++i)
      field<Word>(row, 1 + 4 * i) = 0;
  });
}

// Main 00523AC0 / Server 005235D0. Copy forward even if the ranges overlap.
void snapshot_auxiliary_mode(StageAuxiliaryControl *control, void *output) {
  if (!output)
    return;
  for (unsigned i = 0; i < 22; ++i)
    field<Word>(output, 4 * i) = field<Word>(control, 4 * i);
  field<Word>(output, 0x58) = field<Word>(control, 0x60);
  field<Word>(output, 0x5c) = field<Word>(control, 0x79);
  field<Word>(output, 0x60) = field<Word>(control, 0x7d);
  field<Word>(output, 0x64) = field<Word>(control, 0x6d);
}

alignas(4) Byte full_model_pit_crew_rows[48][11][0x34]{};

void publish_auxiliary_mode(StageAuxiliaryControl *control, Byte force,
                            bool shared) {
  // The writer reads the real stack arguments.
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  volatile auto writer = &StageAuxiliaryControl::write_group_00523610;
  const auto *selectors =
      static_cast<const volatile Word *>(auxiliary_group_selectors_0074aac0);
#else
  volatile auto writer = &StageAuxiliaryControl::write_group_00523b00;
  const auto *selectors =
      static_cast<const volatile Word *>(auxiliary_group_selectors_0074ba58);
#endif
  if (shared) {
    snapshot_auxiliary_mode(control, stage_state(0x00bd2318));
    auto *output = stage_state(0x00bd0ef0);
    for (std::int32_t i = 0;
         i < nr::physics::track_model_group_count_0040ecf0();
         ++i, output += 0x34)
      (control->*writer)(output, i, 0);
    return;
  }
  const auto *model = field<void *>(control, 0x89);
  auto model_index = field<Word>(model, 0x5b2);
  snapshot_auxiliary_mode(control,
                          stage_state(0x00bd64e8) + model_index * 0x68u);
  for (Word i = 0; i < 2; ++i) {
    model = field<void *>(control, 0x89);
    const auto selector = selectors[i];
    model_index = field<Word>(model, 0x5b2);
    (control->*writer)(stage_state(0x00bd44a8) + (i + 2 * model_index) * 0x34u,
                       selector, force);
  }
  model = field<void *>(control, 0x89);
  model_index = field<Word>(model, 0x5b2);
  if (model_index < 48u) {
    const auto full_count = nr::physics::track_model_group_count_0040ecf0();
    for (std::int32_t g = 0; g < full_count && g < 11; ++g) {
      (control->*writer)(full_model_pit_crew_rows[model_index][g],
                         static_cast<Word>(g), force);
    }
  }
}

void publish_auxiliary_mode(StageAuxiliaryControl *control, Byte force) {
  publish_auxiliary_mode(control, force, field<Byte>(control, 0x8d) != 0);
}

// Main 005200A0 / Server 0051FBB0.
void set_auxiliary_group_tag(Byte *row, std::int32_t tag, bool enabled) {
  const auto index = field<Word>(row, 0x1d);
  const auto *const parent = field<void *>(row, 0xbe);
  const auto tags = field<Byte>(parent, 0xfe) ? 0x114u : 0x1eau;
  const auto *const group = stage_state(0x00761080) + index * 0x370u;
  for (unsigned i = 0; i < 2; ++i) {
    if (field<std::int8_t>(group, tags + i) != tag)
      continue;
    const auto flags = field<Word>(row, 0x15);
    const auto bit = 1u << i;
    field<Word>(row, 0x15) = enabled ? flags | bit : flags & ~bit;
    return;
  }
}

// Main and Server 0040EDF0.
void finalize_auxiliary_binding(StageAuxiliaryControl *control) {
  field<Word>(control, 0xb36) = 2;
  field<Byte>(control, 0xb3a) = 1;
  auto *base = reinterpret_cast<Byte *>(control);
  auto *row = base + 0x282;
  for (auto count = nr::physics::track_model_group_count_0040ecf0(); count > 0;
       --count, row += 0xcb) {
    field<Word>(row, 0x15) = 0;
    field<Word>(row, 0x19) = 0;
  }
  row = base + 0xa70;
  set_auxiliary_group_tag(row, 0, true);
  field<Word>(row, 0x19) = field<Word>(row, 0x15);
}

// Main 00521A00 / Server 00521510.
void reset_auxiliary_binding(StageAuxiliaryControl *control) {
  field<Word>(control, 0x8f) = 0;
  field<Word>(control, 0xab) = 0;
  field<Word>(control, 0xa7) = 0;
  field<Word>(control, 0x93) = 2;
  field<Word>(control, 0xb3) = 0;
  field<Byte>(control, 0xb7) = 0;
  field<Byte>(control, 0xb8) = 0;
  for (auto offset : {0xb9, 0xbd, 0xc1, 0x9f, 0xa3})
    field<Word>(control, offset) = 0;
  field<Byte>(control, 0xfc) = 1;
  field<Byte>(control, 0xfd) = 1;
  field<Word>(control, 0x104) = 0;
  field<Byte>(control, 0x108) = 0;
  field<Byte>(control, 0x64) = 0;
  for_each_auxiliary_group(control, [](Byte *row) { field<Byte>(row, 0) = 0; });
  initialize_auxiliary_rows(control);
  publish_auxiliary_mode(control, 0);
  const auto mode = field<Byte>(control, 0x8d) ? auxiliary_session_kind()
                                               : auxiliary_race_mode();
  field<Byte>(control, 0x88) =
      mode == 5 || mode == 6 || (mode == 7 && field<Byte>(control, 0x8d));
  finalize_auxiliary_binding(control);
}

// Main 00521FE0 / Server 00521AF0.
void reset_auxiliary_mode(StageAuxiliaryControl *control) {
  for_each_auxiliary_group(control, [](Byte *row) {
    // Main 00520010 / Server 0051FB20.
    for (auto offset : {0x6a, 0x66, 0x62, 0x2d, 0x21})
      field<Word>(row, offset) = 0;
    field<Word>(row, 0x15) = field<Word>(row, 0x19);
  });
  field<Word>(control, 0x8f) = 0;
  field<Word>(control, 0x93) = 2;
  field<Byte>(control, 0x86) = 0;
  field<Byte>(control, 0xfc) = 1;
  field<Byte>(control, 0xfd) = 1;
  field<Byte>(control, 0x10e) = 0;
  field<Word>(control, 0xb9) = 0;
  for (auto offset : {0x10f, 0x110, 0x112, 0x113})
    field<Byte>(control, offset) = 0;
  initialize_auxiliary_rows(control);
  publish_auxiliary_mode(control, 1);
}

void mark_auxiliary_enabled(StageAuxiliaryControl *control, Byte enabled) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  // Server 005219F0. The active model is read again after the first mark.
  auto *model = field<void *>(control, 0x89);
  if (!model)
    return;
  auto index = field<Word>(model, 0x5b2);
  field<Word>(stage_state(0x00c08874) + 812u * index, 0x1a0) = enabled != 0;
  model = field<void *>(control, 0x89);
  index = field<Word>(model, 0x5b2);
  field<Word>(stage_state(0x00b32eec) + 812u * index, 0x1a0) = enabled != 0;
#else
  control->set_enabled_00521ee0(enabled);
#endif
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Server 00521460 resolves the model's pit slot before binding the position.
void refresh_garage_auxiliary_binding(Byte *control) {
  auto *const model = field<Byte *>(control, 0x89);
  const auto index = field<Word>(model, 0x5b2);
  auto *const row = reinterpret_cast<Byte *>(
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
      index * 0x2214u);
  const auto slot = field<std::int32_t>(row, 0x1397);
  const auto *const entry = stage_pit_slot(slot);
  bind_auxiliary_position_005213d0(control, static_cast<Word>(slot), entry);
}

// 005230C0 clamps the slot value to the live parameter bounds.
void reset_garage_auxiliary_slot(Byte *control, RaceParameters *parameters,
                                 Word slot) {
  if (!field<Byte>(control, 0xfc))
    return;
  const auto parameter_range = [](unsigned offset)->const volatile float & {
    const auto *const rows =
        server_zero_state_00760000 + (0x00c041c2 - 0x00760000);
    return field<float>(field<const Byte *>(rows, 0), offset);
  };
  const auto clamp = [](float &value, const volatile float &bound,
                        core::X87Order replace) {
    const auto limit = core::binding_load_float(bound);
    const auto current = core::binding_load_float(value);
    const bool should_replace = (replace == core::X87Order::less)
                                    ? (current < limit)
                                    : (current > limit);
    if (should_replace)
      core::binding_store_float(&value, limit);
  };
  float value = 0.0f;
  clamp(value, parameter_range(2), core::X87Order::less);
  clamp(value, parameter_range(6), core::X87Order::greater);
  core::binding_store_float(control + 0xda + 4 * slot,
                            core::binding_load_float(value));
  const auto preferred = parameters->read_float_00557950(slot);
  if (core::binding_compare_float(preferred, value) != core::X87Order::equal)
    set_auxiliary_switch(control, (slot & 1u) != 0, 1);
}

// Server 0051FC40 initializes the switch arrays in three interleaved writes.
void initialize_garage_switches(Byte *switches, Byte *model, Byte mode,
                                Byte *control) {
  field<Byte *>(switches, 0) = model;
  field<Byte>(switches, 4) = mode;
  field<Byte *>(switches, 5) = control;
  field<Byte>(switches, 9) = 0;
  field<Byte>(switches, 0xa) = 0;
  field<Word>(switches, 0xb) = 0;
  for (unsigned offset = 0; offset != 0x6c; offset += 4) {
    field<Word>(switches, 0xf + offset) = 0;
    field<Word>(switches, 0x7b + offset) = 0;
    field<Word>(switches, 0xe7 + offset) = 0;
  }
}
#endif

// Main 00521780 / Server 00521290.
void apply_auxiliary_event_delay(StageAuxiliaryControl *control, Word bits) {
  const bool positive = __builtin_bit_cast(float, bits) > 0.0f;
  field<Word>(control, 0xb3) = bits;
  if (!positive)
    return;
  field<Byte>(control, 0x8e) = 1;
  mark_auxiliary_enabled(control, 0);
  reset_auxiliary_mode(control);
  const auto *const model = field<void *>(control, 0x89);
  field<Byte>(control, 0xb7) = 1;
  const auto *const pose = field<void *>(model, 0x5ae);
  bool passed = false;
  if (pose && field<Byte>(control, 0x64)) {
    const long double position = field<float>(pose, 0x3c);
    passed = position > field<float>(control, 0x3c);
  }
  field<Byte>(control, 0xb8) = passed;
}

void copy_stage_row(void *output, Word base, Word index) {
  auto *const input =
      reinterpret_cast<const volatile Word *>(pit_slot_state(base, index * 0x34u));
  auto *const dst = reinterpret_cast<volatile Word *>(output);
  for (Word i = 0; i < 13; ++i)
    dst[i] = input[i];
}

void copy_grouped_stage_row(void *output, Word base, Word model,
                            const volatile Word &selector) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const volatile Word *const selectors = auxiliary_group_selectors_0074aac0;
#else
  const volatile Word *const selectors = auxiliary_group_selectors_0074ba58;
#endif
  // The first copy can overlap the argument or selector table. Reload both
  // for the second comparison, which can select a second copy.
  for (Word i = 0; i < 2; ++i) {
    const auto requested = selector;
    if (selectors[i] == requested)
      copy_stage_row(output, base, 2u * model + i);
  }
}

// Main 00524D20 / Server 00524830. The two flag reads are separate, and
// status 2 is published before testing the rounded float against its cutoff.
void read_stage_auxiliary_status(const volatile core::X87DoubleBytes &now,
                                 Word *status, float *value) {
  static constexpr float zero = 0.0f;
  static constexpr float minimum = 0.25f;
  static constexpr float delay_window = 5.0f;
  const auto *const control = stage_state(0x00bd1130);
  auto &code = field<Word>(status, 0);
  if (field<Byte>(control, 0x10e)) {
    code = 3;
    core::binding_store_float(value, core::binding_load_float(field<float>(control, 0xb9)));
    return;
  }

  bool active = field<Word>(control, 0x93) == 1;
  if (!active && field<Byte>(control, 0xb3b)) {
    const auto &start =
        *reinterpret_cast<const volatile core::X87DoubleBytes *>(control + 0x9f);
    const double now_value = *reinterpret_cast<const volatile double *>(&now);
    const double start_value =
        *reinterpret_cast<const volatile double *>(&start);
    const long double elapsed =
        static_cast<long double>(now_value) -
        static_cast<long double>(start_value);
    active = core::binding_compare_float(elapsed, delay_window) == core::X87Order::less;
  }

  if (active) {
    code = 2;
    const auto magnitude = core::binding_load_float(field<float>(control, 0xa7));
    float rounded;
    core::binding_copy_float(&rounded, magnitude);
    core::binding_store_float(value, magnitude);
    if (core::binding_compare_float(core::binding_load_float(rounded), minimum) ==
        core::X87Order::greater) {
      if (field<Byte>(control, 0xb3b))
        core::binding_store_float(value, -core::binding_load_float(rounded));
      return;
    }
  } else if (core::binding_compare_float(
                 core::binding_load_float(field<float>(control, 0xb3)), zero) ==
             core::X87Order::greater) {
    code = 1;
    core::binding_store_float(value, core::binding_load_float(field<float>(control, 0xb3)));
    return;
  }

  code = 0;
  field<float>(value, 0) = 0.0f;
}
} // namespace

std::uint8_t *__cdecl full_model_pit_crew_row(std::uint32_t model,
                                              std::uint32_t group) {
  if (model >= 48u || group >= 11u)
    return nullptr;
  return full_model_pit_crew_rows[model][group];
}

void __cdecl clear_full_model_pit_crew_rows(std::uint32_t model) {
  if (model >= 48u)
    return;
  for (std::uint32_t g = 0; g < 11u; ++g)
    field<Word>(full_model_pit_crew_rows[model][g], 0) = 0;
}

void __cdecl copy_full_live_model_stage_row(void *output, std::uint32_t model,
                                            std::uint32_t group) {
  if (!output)
    return;
  field<Word>(output, 0) = 0;
  if (model >= 48u || group >= 11u)
    return;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto *const record = model_render_record_00562a80(model);
#else
  const auto *const record = server_model_interface_00562f70(model);
#endif
  if (!record || !field<Byte>(record, 0x59a))
    return;
  const auto *const input =
      reinterpret_cast<const volatile Word *>(full_model_pit_crew_rows[model][group]);
  auto *const dst = reinterpret_cast<volatile Word *>(output);
  for (Word i = 0; i < 13u; ++i)
    dst[i] = input[i];
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
void __cdecl copy_live_shared_stage_row_005244f0(void *output, Word index) {
#else
void __cdecl copy_live_shared_stage_row_005249e0(void *output, Word index) {
#endif
  copy_stage_row(output, 0x00bd0ef0, index);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
__declspec(noinline) void __cdecl
copy_live_model_stage_row_00524520(void *output, Word model, Word) {
#else
__declspec(noinline) void __cdecl
copy_live_model_stage_row_00524a10(void *output, Word model, Word) {
#endif
  field<Word>(output, 0) = 0;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto *const record = model_render_record_00562a80(model);
#else
  const auto *const record = server_model_interface_00562f70(model);
#endif
  if (field<Byte>(record, 0x59a))
    copy_grouped_stage_row(output, 0x00bd44a8, model,
                           field<Word>(__builtin_frame_address(0), 0x10));
}

// Recording opcode 0x10 populates both replay tables via Main
// 00524E40/00524EC0 -> 00523DE0 and Server 00524950/005249D0 -> 005238F0.
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
void __cdecl copy_replay_shared_stage_row_00524580(void *output, Word index) {
#else
void __cdecl copy_replay_shared_stage_row_00524a70(void *output, Word index) {
#endif
  copy_stage_row(output, 0x00bcf868, index);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
__declspec(noinline) void __cdecl
copy_replay_model_stage_row_005245b0(void *output, Word model, Word) {
#else
__declspec(noinline) void __cdecl
copy_replay_model_stage_row_00524aa0(void *output, Word model, Word) {
#endif
  field<Word>(output, 0) = 0;
  copy_grouped_stage_row(output, 0x00bcfaa8, model,
                         field<Word>(__builtin_frame_address(0), 0x10));
}

// Stock Main 00524AF0..00524D19 / Server 00524600..00524829.
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
void __cdecl set_model_pit_slot_00524600(Word model, Word slot) {
#else
void __cdecl set_model_pit_slot_00524af0(Word model, Word slot) {
#endif
  auto &current = field<Word>(pit_slot_state(0x00bd0e28, model * 4u), 0);
  if (slot != 0xff && current == slot)
    return;
  current = slot;

  const Word offset = model * 0x68u;
  auto *const rows = pit_slot_state(0x00bd44a8, offset);
  if (slot == 0xff) {
    field<Word>(rows, 0) = 0;
    field<Word>(rows, 0x34) = 0;
    clear_full_model_pit_crew_rows(model);
    return;
  }

  auto *const frame = pit_slot_state(0x00bd64e8, offset);
  const auto index = static_cast<std::int32_t>(slot);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  auto *const directory =
      reinterpret_cast<TrackRangeDirectory *>(track_range_directory_00bdae08);
  const auto *const point = resolve_track_range_point_00535d90(directory, index);
#else
  auto &directory = nr::physics::pit_lane_map_00bdbd98;
  const auto *const point = directory.entry_00536280(index);
#endif
  const auto lateral = field<Word>(point, 4);
  const auto distance = field<Word>(point, 0);
  const auto point_angle = field<Word>(point, 8);
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  calculate_track_range_frame_005f5470(
      reinterpret_cast<TrackRangeFrame *>(frame), distance, lateral, 0);
  const auto &zero = session_zero_006e9454;
  static constexpr Word pit_slot_turn_006ed484 = 0x40c90fdbu;
  const auto &turn = pit_slot_turn_006ed484;
#else
  calculate_stage_track_frame_words(frame, distance, lateral, 0);
  const auto &zero = nr::physics::track_zero_006ea454;
  const auto &turn = *reinterpret_cast<const X87FloatBytes *>(
      auxiliary_turn_006ee484);
#endif

  // Round the first angle before the subtraction loop starts from the reloaded
  // 32-bit angle.
  const float y_val = __builtin_bit_cast(float, field<Word>(frame, 0x38));
  const float x_val = __builtin_bit_cast(float, field<Word>(frame, 0x34));
  const float point_val = __builtin_bit_cast(float, point_angle);
  const float zero_val = *reinterpret_cast<const float *>(&zero);
  const float turn_val = *reinterpret_cast<const float *>(&turn);
  long double angle_val =
      static_cast<long double>(
          std::atan2(static_cast<double>(y_val), static_cast<double>(x_val))) +
      static_cast<long double>(point_val);
  field<Word>(frame, 0x58) =
      __builtin_bit_cast(Word, static_cast<float>(angle_val));
  if (angle_val < static_cast<long double>(zero_val)) {
    do {
      angle_val += static_cast<long double>(turn_val);
    } while (angle_val < static_cast<long double>(zero_val));
    field<Word>(frame, 0x58) =
        __builtin_bit_cast(Word, static_cast<float>(angle_val));
  }
  long double wrapped = static_cast<long double>(
      __builtin_bit_cast(float, field<Word>(frame, 0x58)));
  if (wrapped >= static_cast<long double>(turn_val)) {
    do {
      wrapped -= static_cast<long double>(turn_val);
    } while (wrapped >= static_cast<long double>(turn_val));
    field<Word>(frame, 0x58) =
        __builtin_bit_cast(Word, static_cast<float>(wrapped));
  }

  const auto x = field<Word>(frame, 0);
  const auto y = field<Word>(frame, 4);
  const auto angle = field<Word>(frame, 0x58);
  field<Word>(frame, 0x5c) = x;
  field<Word>(frame, 0x60) = y;
  field<Word>(frame, 0x64) = angle;

  std::int32_t remainder;
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto segment_index =
      select_track_range_segment_00535c90(directory, index, &remainder);
  const auto *const segment = pit_lane_segment(segment_index); // 00535D70
  const volatile Word *const selectors = auxiliary_group_selectors_0074aac0;
#else
  const auto segment_index = directory.select_00536180(index, &remainder);
  const auto *const segment = directory.segment_00536260(segment_index);
  const volatile Word *const selectors = auxiliary_group_selectors_0074ba58;
#endif
  const bool extra_flags = field<Byte>(segment, 8) == 0;

  // Keep the frame reloads between the row stores as in the stock body.
  field<Word>(rows, 4) = field<Word>(frame, 0);
  const auto first_y = field<Word>(frame, 4);
  field<Word>(rows, 0) = 3;
  field<Word>(rows, 0x2c) = model;
  const auto first_z = field<Word>(frame, 8);
  field<Word>(rows, 8) = first_y;
  const auto first_angle = field<Word>(frame, 0x58);
  field<Word>(rows, 0xc) = first_z;
  field<Word>(rows, 0x10) = first_angle;
  field<Word>(rows, 0x14) = field<Word>(frame, 0x24);
  field<Word>(rows, 0x18) = field<Word>(frame, 0x28);
  const auto first_selector = selectors[0];
  const auto first_direction_z = field<Word>(frame, 0x2c);
  field<Word>(rows, 0x30) = first_selector;
  field<Word>(rows, 0x1c) = first_direction_z;
  field<Word>(rows, 0x20) = 0;
  field<Word>(rows, 0x24) = 0;
  field<Word>(rows, 0x28) = 1;
  if (extra_flags)
    field<Word>(rows, 0) = 7;

  field<Word>(rows, 0x34) = 1;
  field<Word>(rows, 0x60) = model;
  field<Word>(rows, 0x38) = field<Word>(frame, 0);
  field<Word>(rows, 0x3c) = field<Word>(frame, 4);
  field<Word>(rows, 0x40) = field<Word>(frame, 8);
  field<Word>(rows, 0x44) = field<Word>(frame, 0x58);
  field<Word>(rows, 0x48) = field<Word>(frame, 0x24);
  const auto second_direction_y = field<Word>(frame, 0x28);
  const auto second_direction_z = field<Word>(frame, 0x2c);
  field<Word>(rows, 0x4c) = second_direction_y;
  field<Word>(rows, 0x50) = second_direction_z;
  field<Word>(rows, 0x64) = selectors[1];
  field<Word>(rows, 0x54) = 0;
  field<Word>(rows, 0x58) = 0;
  field<Word>(rows, 0x5c) = 0;
  if (extra_flags)
    field<Word>(rows, 0x34) = 5;

  clear_full_model_pit_crew_rows(model);
  if (auto *const first_dst = full_model_pit_crew_row(model, selectors[0])) {
    const auto *const src = reinterpret_cast<const volatile Word *>(rows);
    auto *const dst = reinterpret_cast<volatile Word *>(first_dst);
    for (Word i = 0; i < 13u; ++i)
      dst[i] = src[i];
  }
  if (auto *const second_dst = full_model_pit_crew_row(model, selectors[1])) {
    const auto *const src = reinterpret_cast<const volatile Word *>(rows + 0x34);
    auto *const dst = reinterpret_cast<volatile Word *>(second_dst);
    for (Word i = 0; i < 13u; ++i)
      dst[i] = src[i];
  }
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Server 00509510: read the signed lap limit from the selected eight-byte clock
// row.
std::int32_t __cdecl server_session_laps_00509510() {
  race_phase_00544970();
  const auto base = reinterpret_cast<std::uintptr_t>(race_clock_modes_00beae13);
  const auto slot = race_clock_index_00beae59.index;
  return reinterpret_cast<const volatile RaceClockLapLimit *>(base + 2u +
                                                              slot * 8u)
      ->laps;
}

// Server 00509670: the -1 path never consults the model or the lap limit.
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t model) {
  race_phase_00544970();
  if (model != -1 && race_mode_005094c0() == 5 &&
      race_clock_phase_00beae61.ticks < 5) {
    Byte flags;
    const auto *const race = race_interface_005385f0();
    if ((*read_lane_race_flags_0053d100(race, &flags,
                                        static_cast<Word>(model)) &
         2u) != 0)
      return 5;
    // Virtual +0x30 takes only the receiver; 00543ED0 takes the model argument.
    const auto count = model_lap_count(model_interface_005385c0(), model);
    if (count == server_session_laps_00509510())
      return 5;
  }
  return race_clock_phase_00beae61.ticks;
}
#endif

// Main and Server 00415A30. Mode 1 checks the flag for this model.
Word __thiscall StageTrackRules::restrict_lap_count_00415a30(Word model) {
#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
  const auto base =
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0);
  const auto *const record =
      reinterpret_cast<const Byte *>(base + model * 0x2214u);
#else
  const auto *const record =
      nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(model));
#endif
  const auto *const track = field<const void *>(record, 0x21e8);
  const auto row = field<Word>(track, 0);
  const auto mode = field<Word>(this, 0x4333u + row * 4u);
  return mode == 2 || (mode == 1 && field<Byte>(this, 0x433bu + model) != 0);
}

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
// Server 0054FEE0: capture both words before publishing either one.
__declspec(noinline) Word __cdecl
set_auxiliary_positions_0054fee0(Word first, Word second) {
  const auto first_bits = static_cast<volatile Word &>(first);
  const auto second_bits = static_cast<volatile Word &>(second);
  field<Word>(stage_state(0x00c085a0), 0) = first_bits;
  field<Word>(stage_state(0x00c081e8), 0) = second_bits;
  return first_bits;
}

// Server 005216D0. Setters and group snapshots are shared with the stage
// callbacks.
void __fastcall start_garage_auxiliary_005216d0(Byte *auxiliary) {
  auto *const control = reinterpret_cast<StageAuxiliaryControl *>(auxiliary);
  auto *const parameters = reinterpret_cast<RaceParameters *>(
      server_zero_state_00760000 + (0x00c04630 - 0x00760000));
  field<Word>(auxiliary, 0x8f) = 0;
  field<Word>(auxiliary, 0xab) = 0;
  field<Word>(auxiliary, 0xa7) = 0;
  field<Word>(auxiliary, 0x93) = 2;
  field<Word>(auxiliary, 0xb3) = 0;
  field<Byte>(auxiliary, 0xb7) = 0;
  field<Byte>(auxiliary, 0xb8) = 0;
  for (auto offset : {0xb9, 0xbd, 0xc1, 0x9f, 0xa3, 0x82})
    field<Word>(auxiliary, offset) = 0;
  field<Byte>(auxiliary, 0x86) = 0;
  field<Byte>(auxiliary, 0xfc) = 1;
  field<Byte>(auxiliary, 0xfd) = 1;
  field<Word>(auxiliary, 0x104) = 0;
  field<Byte>(auxiliary, 0x108) = 0;
  field<Byte>(auxiliary, 0x10e) = 0;
  field<Byte>(auxiliary, 0x10d) = 1;
  field<Byte>(auxiliary, 0x111) = 1;
  for (auto offset : {0x10f, 0x110, 0x112, 0x113, 0x100, 0x101, 0x102, 0x103})
    field<Byte>(auxiliary, offset) = 0;
  field<Word>(auxiliary, 0xc5) = 0;
  set_auxiliary_switch(auxiliary, false, 1);
  set_auxiliary_switch(auxiliary, true, 1);
  set_auxiliary_kind(auxiliary, 5);
  for (Word i = 0; i < 4; ++i)
    reset_garage_auxiliary_slot(auxiliary, parameters, i);
  if (field<Byte>(field<Byte *>(auxiliary, 0x89), 0x59b))
    refresh_garage_auxiliary_binding(auxiliary);
  field<Byte>(auxiliary, 0x8e) = 0;
  mark_auxiliary_enabled(control, 1);
  for (unsigned i = 0; i < 0x27; ++i)
    field<Byte>(auxiliary, 0xb3b + i) = 0; // 0040ECE0
  auto *row = auxiliary + 0x282;
  for (std::int32_t i = 0; i < nr::physics::track_model_group_count_0040ecf0();
       ++i, row += 0xcb)
    initialize_track_model_binding_0051f8d0(row, nullptr, auxiliary, i);
  auto *const switches = auxiliary + 0x114;
  const auto mode = field<Byte>(auxiliary, 0x8d);
  auto *const model = field<Byte *>(auxiliary, 0x89);
  initialize_garage_switches(switches, model, mode, auxiliary);
  initialize_auxiliary_rows(control);

  const bool has_shared_output = field<Byte>(auxiliary, 0x8d) != 0;
  publish_auxiliary_mode(control, 0, has_shared_output);
  if (has_shared_output) {
    set_auxiliary_positions_0054fee0(0xc9742400, 0xc9742400);
    for (Word i = 0; i < 4; ++i)
      field<float>(auxiliary, 0xda + 4 * i) =
          parameters->read_float_00557950(i);
    field<Word>(auxiliary, 0xea) = parameters->read_word_005579f0(0x40);
    field<float>(auxiliary, 0xee) = parameters->read_float_00557950(0x2e);
    field<Word>(auxiliary, 0xf2) = parameters->read_word_005579f0(0x3b);
    activate_switches_0051fe40(switches, nullptr, 1);
  } else {
    auto *const bound = field<Byte *>(auxiliary, 0x89);
    const auto value = field<Word>(bound, 0x1aee);
    field<Word>(bound, 0x18ee) = 0;
    field<Word>(bound, 0x1af2) = value;
  }
}

Byte __fastcall check_remaining_practice_time_0052e0f0(Byte *car) {
  return practice_time_requires_flag(car);
}

Byte __cdecl compare_damage_packets_0054ad90(const void *first,
                                             const void *second) {
  return packet_damage_increased(first, second);
}

// Server 00520960 and 00520900. Only four slots can report activity.
Byte __fastcall any_switch_activity_00520960(void *switches) {
  if (!field<void *>(switches, 0))
    return 0;
  constexpr unsigned slots[]{11, 14, 15, 16};
  for (unsigned slot : slots) {
    bool active = false;
    if (slot == 11 || slot == 15) {
      const long double first = field<float>(switches, 0x4b);
      const auto second = field<float>(switches, 0x3b);
      active = first + second > 0.4f;
    }
    if (slot != 11) {
      const auto value = field<float>(switches, 0xf + 4 * slot);
      active |= value > 0.15f;
    }
    if (active)
      return 1;
  }
  return 0;
}

__declspec(noinline) void __thiscall StageAuxiliaryControl::
    write_group_00523610(void *, Word, Byte) {
  auto *const frame = static_cast<Byte *>(__builtin_frame_address(0));
  write_auxiliary_group(this, reinterpret_cast<volatile Word *>(frame + 8));
}

void __thiscall StageAuxiliaryControl::bind_00521360(Byte *model, float first,
                                                     float second, Byte mode) {
  bind_stage_auxiliary(this, model, __builtin_bit_cast(Word, first),
                       __builtin_bit_cast(Word, second), mode);
}

void __thiscall StageAuxiliaryControl::reset_00521510() {
  reset_auxiliary_binding(this);
}

// Server 005243E0: publish the selected model to the fixed garage control.
void __cdecl stage_provider_005243e0(void *model) {
  auto *const control =
      reinterpret_cast<StageAuxiliaryControl *>(stage_state(0x00bd1130));
  control->bind_00521360(static_cast<Byte *>(model), 1.0f, 1.0f, 1);
  control->reset_00521510();
}

void __thiscall StageAuxiliaryControl::apply_event_delay_00521290(
    Word delay_bits) {
  apply_auxiliary_event_delay(this, delay_bits);
}

void __fastcall reset_stage_auxiliary_mode_00521af0(void *control) {
  reset_auxiliary_mode(static_cast<StageAuxiliaryControl *>(control));
}

bool __fastcall auxiliary_switches_active_00520a50(void *switches) {
  return switches_active(static_cast<Byte *>(switches));
}

long double __thiscall StageAuxiliaryControl::event_delay_00521310() {
  return auxiliary_event_delay(this);
}

void __cdecl start_session_auxiliary_00524440() {
  return start_garage_auxiliary_005216d0(stage_state(0x00bd1130));
}

// 00524490/005244A0 use the fixed Server auxiliary control, not the selected
// car.
void __cdecl phase_four_provider_00524490(float delay) {
  auto *const control =
      reinterpret_cast<StageAuxiliaryControl *>(stage_state(0x00bd1130));
  control->apply_event_delay_00521290(__builtin_bit_cast(Word, delay));
}

long double __cdecl phase_four_provider_005244a0() {
  auto *const control =
      reinterpret_cast<StageAuxiliaryControl *>(stage_state(0x00bd1130));
  return control->event_delay_00521310();
}

__declspec(noinline) void __cdecl
read_stage_auxiliary_status_00524830(double, Word *status, float *value) {
  read_stage_auxiliary_status(
      field<core::X87DoubleBytes>(__builtin_frame_address(0), 8), status, value);
}
#else
__declspec(noinline) void __thiscall VehicleAuxiliaryControl::
    write_group_00523b00(void *, Word, Byte) {
  auto *const frame = static_cast<Byte *>(__builtin_frame_address(0));
  write_auxiliary_group(this, reinterpret_cast<volatile Word *>(frame + 8));
}

void __fastcall bind_stage_auxiliary_00521850(StageAuxiliaryControl *control,
                                              void *, Byte *model, float first,
                                              float second, Byte mode) {
  bind_stage_auxiliary(control, model, __builtin_bit_cast(Word, first),
                       __builtin_bit_cast(Word, second), mode);
}

void __fastcall reset_stage_auxiliary_00521a00(StageAuxiliaryControl *control) {
  reset_auxiliary_binding(control);
}

// Main 005248D0 binds the live model, then jumps to 00521A00.
void __cdecl stage_provider_005248d0(void *model) {
  auto *const control =
      reinterpret_cast<StageAuxiliaryControl *>(stage_state(0x00bd1130));
  [[clang::noinline]] bind_stage_auxiliary_00521850(
      control, nullptr, static_cast<Byte *>(model), 1.0f, 1.0f, 1);
  [[clang::noinline]] return reset_stage_auxiliary_00521a00(control);
}

void __fastcall
apply_stage_auxiliary_event_delay_00521780(StageAuxiliaryControl *control,
                                           void *, Word delay_bits) {
  apply_auxiliary_event_delay(control, delay_bits);
}

void __thiscall VehicleAuxiliaryControl::reset_mode_00521fe0() {
  reset_auxiliary_mode(this);
}

void __thiscall VehicleAuxiliaryControl::snapshot_mode_00523ac0(void *output) {
  snapshot_auxiliary_mode(this, output);
}

long double __fastcall
stage_auxiliary_event_delay_00521800(StageAuxiliaryControl *control) {
  return auxiliary_event_delay(control);
}

void __cdecl start_session_auxiliary_00524930() {
  auto *const control =
      reinterpret_cast<VehicleAuxiliaryControl *>(stage_state(0x00bd1130));
  return control->start_auxiliary_00521bc0();
}

__declspec(noinline) void __cdecl
read_stage_auxiliary_status_00524d20(double, Word *status, float *value) {
  read_stage_auxiliary_status(
      field<core::X87DoubleBytes>(__builtin_frame_address(0), 8), status, value);
}

// 00524980/00524990 use the fixed Main auxiliary control, not the selected car.
void __cdecl phase_four_provider_00524980(float delay) {
  auto *const control = reinterpret_cast<StageAuxiliaryControl *>(
      main_zero_state_00761000 + (0x00bd1130 - 0x00761000));
  apply_stage_auxiliary_event_delay_00521780(control, nullptr,
                                             __builtin_bit_cast(Word, delay));
}

long double __cdecl phase_four_provider_00524990() {
  auto *const control = reinterpret_cast<StageAuxiliaryControl *>(
      main_zero_state_00761000 + (0x00bd1130 - 0x00761000));
  return stage_auxiliary_event_delay_00521800(control);
}

Byte __fastcall check_remaining_practice_time_0052e5e0(Byte *car) {
  return practice_time_requires_flag(car);
}

Byte __cdecl compare_damage_packets_0054b280(const void *first,
                                             const void *second) {
  return packet_damage_increased(first, second);
}
#endif

// Same switch and call sites in Main and Server. The data homes differ.
void __fastcall update_practice_00409a20(void *stage, void *, Byte *car) {
  classify_stage_damage(car);
  switch (current_state_kind(car)) {
  case 1:
    if (lateral_magnitude(car) > 250.0f)
      return transition_to(car, garage_slow);
    if (field<std::int32_t>(car, 0x1b16) > 9)
      return transition_to(car, crashed);
    if (departure_value(car) > 5.0f)
      return transition_to(car, garage_slow);
    if (reinterpret_cast<CrashRestoreState *>(car)
            ->can_restore_previous_state()) {
      auto *const previous = field<void *>(car, 0x13ab);
      if (field<Word>(previous, 8) != 1) {
        if (damage_class(car) > 1)
          field<void *>(car, 0x13ab) = stage_state(crashing);
        else
          change_vehicle_state(car, nullptr, previous);
      }
    }
    return;
  case 2:
    if (field<std::int32_t>(car, 0x1b16) > 180)
      transition_to(car, garage_slow);
    return;
  case 4:
    if (decrement_timer(car) < 1)
      place_car_in_pit(stage, car, pit_wait_slow);
    return;
  case 6:
    if (timer(car) == 0)
      transition_to(car, leaving_pits_slow);
    return;
  case 8:
    if (timer(car) == 0)
      transition_to(car, pit_wait_slow);
    return;
  case 10:
    if (left_pit_section(car))
      transition_to(car, practicing);
    if (departure_value(car) > 8.0f)
      return transition_to(car, garage_slow);
    return follow_current_path(car, practicing);
  case 0xd:
    if (at_pit_stall(car)) {
      if (race_rule_requests_return(car))
        return transition_to(car, done_for_session);
      return transition_to(car, damage_exceeds_practice_packet(car)
                                    ? garage_slow
                                    : pit_stall_slow);
    }
    if (departure_value(car) > 8.0f)
      return transition_to(car, garage_slow);
    return follow_current_path(car, pit_lap_slow);
  case 0x10:
    if (damage_class(car) > 0)
      return transition_to(car, limping);
    if (timer(car) == 0)
      return transition_to(car, entering_pits_slow);
    break;
  case 0x14:
    if (damage_class(car) > 0)
      return transition_to(car, limping);
    if (field<std::int32_t>(car, 0x1b06) <= field<std::int32_t>(car, 0x1a7a) ||
        stage_methods(stage).flag(stage, nullptr, car))
      return transition_to(car, pit_lap_slow);
    break;
  case 0x18:
    if (stopped_with_tow_damage(car))
      return transition_to(car, crashing);
    if (timer(car) == 0)
      return transition_to(car, entering_pits_slow);
    break;
  default:
    return;
  }
  if (departure_value(car) > 10.0f)
    transition_to(car, garage_slow);
  else
    follow_pit_entry(car, entering_pits_slow, leaving_pits_slow);
}

void __fastcall update_lone_qualify_0040a0a0(void *stage, void *, Byte *car) {
  switch (current_state_kind(car)) {
  case 1:
    if (!(lateral_magnitude(car) > 250.0f)) {
      if (field<std::int32_t>(car, 0x1b16) > 9 || departure_value(car) > 3.0f)
        return transition_to(car, crashed);
      if (reinterpret_cast<CrashRestoreState *>(car)
              ->can_restore_previous_state())
        change_vehicle_state(car, nullptr, field<void *>(car, 0x13ab));
      return;
    }
    [[fallthrough]];
  case 2:
    field<Word>(car, 0x1ca6) = 0x1a;
    return transition_to(car, done_for_session);
  case 5:
    if (decrement_timer(car) < 1)
      place_car_in_pit(stage, car, pit_stall_fast);
    return;
  case 9:
    if (timer(car) == 0)
      transition_to(car, leaving_pits_fast);
    return;
  case 0xc:
    if (left_pit_section(car)) {
      transition_to(car, qualifying);
      auto *const session = session_interface();
      using LapAdjustment = Byte(__thiscall *)(void *);
      const auto adjusted =
          field<LapAdjustment>(field<void *>(session, 0), 0x2c)(session) != 0;
      const auto limit = stage_lap_limit();
      field<Word>(car, 0x1b06) =
          field<Word>(car, 0x1a7a) + static_cast<Word>(limit) + 1u + adjusted;
    }
    if (departure_value(car) > 8.0f)
      transition_to(car, done_for_session);
    return;
  case 0xd:
    if (at_pit_stall(car) || departure_value(car) > 8.0f)
      transition_to(car, done_for_session);
    return;
  case 0x10:
    if (timer(car) == 0)
      return transition_to(car, entering_pits_slow);
    return;
  case 0x15:
    if (field<std::int32_t>(car, 0x1a7a) < field<std::int32_t>(car, 0x1b06))
      field<Word>(car, 0x1b0a) = 3;
    else if (decrement_timer(car) < 0)
      transition_to(car, done_for_session);
    return;
  }
}

void __fastcall update_race_0040a4d0(void *stage, void *, Byte *car) {
  const auto mode = track_rules_mode();
  const bool assigned_pit = has_assigned_pit(car, mode);
  if (stage_phase() > 4) {
    const auto model = field<Word>(car, 0x5b2);
    if (!field<Byte>(session_interface(), model + 0x308u))
      field<Word>(car, 0x139f) = field<Word>(car, 0x139f) | 0x400u;
  }
  classify_stage_damage(car);
  const auto kind = current_state_kind(car);
  switch (kind) {
  case 1:
    if (lateral_magnitude(car) > 250.0f) {
      field<Word>(car, 0x1ca6) = 0x1a;
      return transition_to(car, done_for_session);
    }
    if (field<std::int32_t>(car, 0x1b16) > 9)
      return transition_to(car, crashed);
    if (departure_value(car) > 5.0f)
      return transition_to(car, calling_tow);
    if (reinterpret_cast<CrashRestoreState *>(car)
            ->can_restore_previous_state() &&
        damage_class(car) < 2 && !field<Byte>(car, 0x1b37)) {
      change_vehicle_state(car, nullptr, field<void *>(car, 0x13ab));
      if (retirement_requested(car))
        stage_methods(stage).dispatch(stage, nullptr, car);
    }
    return;
  case 2:
    if (field<std::int32_t>(car, 0x1b16) > 180 || departure_value(car) > 12.0f)
      transition_to(car, calling_tow);
    return;
  case 7:
    if (timer(car) == 0)
      transition_to(car, leaving_pits_fast);
    return;
  case 9:
    if (timer(car) == 0) {
      if (stage_switches_active(car) || damage_class(car) > 0)
        return transition_to(car, done_for_session);
      field<Word>(car, 0x1a7e) = 0;
      transition_to(car, pit_wait_fast);
    }
    return;
  case 0xb:
    if (!assigned_pit)
      transition_to(car, leaving_pits_fast);
    else if (left_pit_section(car))
      transition_to(car, retirement_requested(car) ? pit_lap_caution : caution);
    return race_pit_return(car, caution);
  case 0xc:
    if (assigned_pit)
      transition_to(car, leaving_pits_caution);
    else if (left_pit_section(car))
      transition_to(car, retirement_requested(car) ? pit_lap_slow : cruising);
    return race_pit_return(car, cruising);
  case 0xd:
    if (assigned_pit)
      return transition_to(car, entering_pits_caution);
    if (at_pit_stall(car))
      return transition_to(car, retirement_requested(car) ||
                                        race_rule_requests_return(car)
                                    ? done_for_session
                                    : pit_stall_fast);
    if (!(departure_value(car) > 8.0f))
      return follow_current_path(car, pit_lap_slow);
    if (retirement_requested(car) || race_rule_requests_return(car))
      return transition_to(car, done_for_session);
    return race_pit_exit(car, leaving_pits_fast);
  case 0xe:
    if (!assigned_pit)
      return transition_to(car, retirement_requested(car) ? entering_pits_slow
                                                          : entering_pits_fast);
    if (at_pit_stall(car))
      return transition_to(car, retirement_requested(car) ||
                                        race_rule_requests_return(car)
                                    ? done_for_session
                                    : pit_stall_fast);
    if (departure_value(car) > 8.0f)
      return race_pit_exit(car, leaving_pits_caution);
    return follow_current_path(car, pit_lap_caution);
  case 0xf:
    if (assigned_pit)
      return transition_to(car, entering_pits_caution);
    if (at_pit_stall(car))
      return transition_to(car, retirement_requested(car) ||
                                        race_rule_requests_return(car)
                                    ? done_for_session
                                    : pit_stall_fast);
    if (departure_value(car) > 8.0f)
      return race_pit_exit(car, leaving_pits_fast);
    return follow_current_path(car, pit_lap_fast);
  case 0x10:
    if (damage_class(car) > 0)
      return transition_to(car, limping);
    if (assigned_pit)
      return transition_to(car, pit_lap_caution);
    if (timer(car) == 0)
      return transition_to(car, entering_pits_slow);
    return race_pit_entry(car, entering_pits_slow, leaving_pits_fast);
  case 0x11:
    if (damage_class(car) > 0)
      return transition_to(car, limping_caution);
    if (!assigned_pit)
      return transition_to(car, retirement_requested(car) ? pit_lap_slow
                                                          : pit_lap_fast);
    if (timer(car) == 0)
      return transition_to(car, entering_pits_caution);
    return race_pit_entry(car, entering_pits_caution, leaving_pits_caution);
  case 0x12:
    if (damage_class(car) > 0)
      return transition_to(car, limping);
    if (assigned_pit)
      return transition_to(car, pit_lap_caution);
    if (retirement_requested(car))
      return transition_to(car, pit_lap_slow);
    if (timer(car) == 0)
      return transition_to(car, entering_pits_fast);
    return race_pit_entry(car, entering_pits_fast, leaving_pits_fast);
  case 0x16:
    if (timer(car) == 0) {
      if (!stage_switches_active(car))
        return transition_to(car, pit_stall_fast);
      field<Word>(car, 0x1ca6) = 0x22;
      transition_to(car, done_for_session);
    }
    return;
  case 0x17:
    if (timer(car) < 1) {
      auto *const simulation = simulation_interface();
      using RequestTow = void(__thiscall *)(void *, Word);
      const auto model = field<Word>(car, 0x5b2);
      // The simulation interface owns the queue. Enqueue before restarting the
      // timer.
      field<RequestTow>(field<void *>(simulation, 0), 0x38)(simulation, model);
      field<Word>(car, 0x1b0a) = 180;
    }
    return;
  case 0x18:
    if (assigned_pit)
      return transition_to(car, limping_caution);
    if (stopped_with_tow_damage(car))
      return race_tow(car);
    if (timer(car) == 0)
      return transition_to(car, entering_pits_fast);
    return race_pit_entry(car, entering_pits_fast, leaving_pits_fast);
  case 0x19:
    if (!assigned_pit)
      return transition_to(car, limping);
    if (stopped_with_tow_damage(car))
      return race_tow(car);
    if (timer(car) == 0)
      return transition_to(car, entering_pits_caution);
    return race_pit_entry(car, entering_pits_caution, leaving_pits_caution);
  case 0x24:
    if (stage_phase() > 1 && timer(car) == 0)
      transition_to(car, grid_engine_on);
    return;
  case 0x25:
    if (timer(car) == 0)
      transition_to(car, leaving_grid);
    return;
  case 0x26: {
    if (damage_class(car) > 0)
      return transition_to(car, limping_caution);
    if (!assigned_pit)
      return transition_to(car, bunched_for_start);
    const auto ticks = timer(car);
    if (ticks >= 0 && left_pit_section(car, true)) {
      if (ticks == 0)
        return transition_to(car, gathering_for_start);
      field<Word>(car, 0x1b0a) = static_cast<Word>(ticks) - 1u;
    } else if (departure_value(car) > 10.0f) {
      race_tow(car);
    }
    return;
  }
  case 0x27:
    if (damage_class(car) > 0)
      return transition_to(car, limping_caution);
    if (mode == 6 || !assigned_pit)
      return transition_to(car, bunched_for_start);
    if (mode == 5) {
      const auto *pace_car = selected_stage_model();
      if (field<Word>(car, 0x1a8a) == field<Word>(pace_car, 0x1a8a)) {
        const auto distance =
            static_cast<long double>(stage_coefficient(0x0074b080)) *
            0.012408f * 720.0f;
        const auto start = static_cast<float>(
            field<float>(stage_state(0x00bddf28), 0) - distance);
        if (stage_range(car, start, 0.0f))
          return transition_to(car, bunched_for_start);
      }
    } else if (mode < 5) {
      return transition_to(car, caution);
    }
    return race_pit_entry(car, entering_pits_fast, leaving_pits_fast);
  case 0x28:
    if (damage_class(car) > 0)
      return transition_to(car, limping_caution);
    if (timer(car) == 0)
      return transition_to(car, starting);
    if (mode < 5)
      return transition_to(car, caution);
    return race_pit_entry(car, entering_pits_fast, leaving_pits_fast);
  case 0x29:
    if (damage_class(car) > 0)
      return transition_to(car, limping);
    if (assigned_pit)
      return transition_to(car, caution);
    if (timer(car) < 1)
      return transition_to(car, cruising);
    return race_pit_entry(car, entering_pits_fast, leaving_pits_fast);
  case 0x2a:
    if (damage_class(car) > 0)
      return transition_to(car, limping_caution);
    if (!assigned_pit)
      return transition_to(car, cruising);
    if (mode == 5)
      return transition_to(car, gathering_for_start);
    if (retirement_requested(car) ||
        stage_methods(stage).flag(stage, nullptr, car))
      return transition_to(car, pit_lap_caution);
    return race_pit_entry(car, entering_pits_caution, leaving_pits_caution);
  case 0x2b:
  case 0x2c:
  case 0x2d:
    if (damage_class(car) > 0)
      return transition_to(car, limping);
    if (assigned_pit)
      return transition_to(car, caution);
    if (retirement_requested(car))
      return transition_to(car, pit_lap_slow);
    if (stage_methods(stage).flag(stage, nullptr, car))
      return transition_to(car, pit_lap_fast);
    if (kind != 0x2d && (mode == 0 || mode == 1))
      return transition_to(car, attacking);
    return race_pit_entry(car, entering_pits_fast, leaving_pits_fast);
  }
}

void __fastcall update_pace_car_0040b910(void *stage, void *, Byte *car) {
  const auto mode = track_rules_mode();
  if (mode == 6)
    field<Byte>(stage, 8) = 1;
  const double value = field<float>(field<void *>(car, 0x58a), 0x24);
  (void)update_stage_protected_double_0040bde0(car + 0x518, &value);
  field<Word>(car, 0x548) = 0xbff00000u;
  field<Word>(car, 0x544) = 0;
  switch (current_state_kind(car)) {
  case 1:
    if (!(lateral_magnitude(car) > 250.0f)) {
      if (field<std::int32_t>(car, 0x1b16) > 9)
        return transition_to(car, crashed);
      if (reinterpret_cast<CrashRestoreState *>(car)
              ->can_restore_previous_state())
        change_vehicle_state(car, nullptr, field<void *>(car, 0x13ab));
      return;
    }
    [[fallthrough]];
  case 2:
    return transition_to(car, pace_parked);
  case 0x1c:
    field<Byte>(stage, 8) = 0;
    if (stage_phase() < 5 && (mode == 0 || mode == 1 || mode == 4 || mode == 5))
      transition_to(car, pace_waiting);
    return;
  case 0x1d:
    if (stage_phase() >= 5)
      return transition_to(car, pace_parked);
    if (timer(car) == 0)
      transition_to(car, pace_leaving_pits);
    return;
  case 0x1e:
    if (timer(car) == 0)
      transition_to(car, pace_caution);
    return;
  case 0x1f:
    if (mode == 5 || mode == 7)
      transition_to(car, pace_pit_lap);
    return;
  case 0x20:
    if (mode == 4) {
      field<Word>(stage_state(0x00760d54), 0) = 0;
      transition_to(car, pace_caution);
    }
    if ((mode == 6 || mode == 7 || stage_phase() >= 5) &&
        pace_pit_approach(car))
      transition_to(car, pace_entering_pits);
    return;
  case 0x21:
    if (at_pit_stall(car))
      transition_to(car, pace_parked);
    if (stage_phase() < 5 && (mode == 0 || mode == 1 || mode == 4 ||
                              (mode == 5 && field<Byte>(stage, 8)))) {
      field<Word>(stage_state(0x00760f20), 0) = 0;
      transition_to(car, pace_leaving_pits);
    }
    return;
  case 0x22:
    if (stage_phase() == 3)
      transition_to(car, pace_leaving_grid);
    return;
  case 0x23:
    field<Byte>(stage, 8) = 0;
    if (timer(car) == 0 &&
        !stage_range(car, field<float>(current_track(car), 0x24),
                     stage_coefficient(0x0074b050)))
      transition_to(car, pace_pit_lap);
    if (field<void *>(car, 0x13b3) == stage_state(0x00bd78ec) &&
        pace_pit_approach(car))
      transition_to(car, pace_entering_pits);
    return;
  }
}

namespace {

constexpr StageMethods practice_methods{
    enter_practice_00409990,         update_practice_00409a20,
    dispatch_practice_00409ef0,      ignore_practice_event_00409f00,
    read_practice_position_00409f10, dispatch_position_0040bda0,
    ignore_practice_grid_0040bdc0,   ignore_stage_lap_0040bdb0,
    practice_flag_00409f50,          set_practice_auxiliary_00409fe0,
};
constexpr StageMethods lone_qualify_methods{
    enter_lone_qualify_0040a010,         update_lone_qualify_0040a0a0,
    dispatch_lone_qualify_0040a3b0,      ignore_lone_qualify_event_0040a3c0,
    read_lone_qualify_position_0040a3d0, dispatch_position_0040bda0,
    ignore_lone_qualify_grid_0040bdd0,   ignore_stage_lap_0040bdb0,
    lone_qualify_flag_0040a400,          set_lone_qualify_auxiliary_0040a410,
};
constexpr StageMethods race_methods{
    enter_race_0040a440,         update_race_0040a4d0,
    dispatch_race_0040b410,      handle_race_event_0040b420,
    read_race_position_0040b4c0, dispatch_position_0040bda0,
    read_race_grid_0040b4d0,     record_race_lap_0040b510,
    race_flag_0040b5d0,          set_race_auxiliary_0040b740,
};
constexpr StageMethods pace_car_methods{
    enter_pace_car_0040b850,
    update_pace_car_0040b910,
    dispatch_pace_car_0040bce0,
    ignore_pace_car_event_0040bd10,
    read_pace_car_pit_position_0040bd20,
    dispatch_position_0040bda0,
    read_pace_car_grid_0040bd50,
    ignore_stage_lap_0040bdb0,
    pace_car_flag_0040bd80,
    ignore_pace_car_auxiliary_0040bd90,
};
} // namespace

#if defined(NR2003_BUILD_SERVER_INITIALIZERS)
extern const StageMethods stage_methods_006e9554 = practice_methods;
extern const StageMethods stage_methods_006e957c = lone_qualify_methods;
extern const StageMethods stage_methods_006e95a4 = practice_methods;
extern const StageMethods stage_methods_006e95cc = race_methods;
extern const StageMethods stage_methods_006e95f4 = pace_car_methods;
#else
extern const StageMethods stage_methods_006ea554 = practice_methods;
extern const StageMethods stage_methods_006ea57c = lone_qualify_methods;
extern const StageMethods stage_methods_006ea5a4 = practice_methods;
extern const StageMethods stage_methods_006ea5cc = race_methods;
extern const StageMethods stage_methods_006ea5f4 = pace_car_methods;

namespace {
[[clang::disable_tail_calls]]
void __fastcall enter_default_track_controller_00509260(void *, void *,
                                                        Byte *car) {
  auto *const auxiliary = auxiliary_control(car);
  [[clang::noinline]] bind_stage_auxiliary_00521850(auxiliary, nullptr, car,
                                                    1.0f, 1.0f, 0);
  reset_stage_auxiliary_00521a00(auxiliary);
  field<Word>(car, 0x18a6) = 0;
  field<Word>(car, 0x1886) = 0;
  field<Word>(car, 0x186a) = 0;
  clear_position_velocities(car);
  auto *const state = stage_state(done_for_session);
  field<void *>(car, 0x13a7) = state;
  using StateEntry = void(__thiscall *)(void *, Byte *);
  auto *const methods = field<const void *>(state, 0);
  field<StateEntry>(methods, 0)(state, car);
}

// Distinct native direct-return callbacks with their original stack cleanup.
void __fastcall update_default_track_controller_005092c0(void *, void *,
                                                         Byte *) {}
void __fastcall dispatch_default_track_controller_005092d0(void *, void *,
                                                           Byte *) {}
void __fastcall event_default_track_controller_005092e0(void *, void *, Byte *,
                                                        Word, Word,
                                                        const void *) {}
Byte __fastcall flag_default_track_controller_00509330(void *, void *, Byte *) {
  return 0;
}
void __fastcall auxiliary_default_track_controller_00509340(void *, void *,
                                                            Byte *) {}
void __fastcall grid_default_track_controller_00509350(void *, void *, Byte *,
                                                       void *, void *, void *) {
}

constexpr StageMethods default_track_controller_methods_006f4020{
    enter_default_track_controller_00509260,
    update_default_track_controller_005092c0,
    dispatch_default_track_controller_005092d0,
    event_default_track_controller_005092e0,
    read_practice_position_00409f10, // Same implementation as Main 005092F0.
    dispatch_position_0040bda0,
    grid_default_track_controller_00509350,
    ignore_stage_lap_0040bdb0,
    flag_default_track_controller_00509330,
    auxiliary_default_track_controller_00509340,
};
constexpr char default_track_controller_name_00749358[] = "None";
} // namespace

// Main CRT 2074: 00509200 jumps to these two stores at 00509210.
void __cdecl cpp_initializer_00509200() {
  auto *const controller = track_default_controller_00b8f1a4;
  field<const char *>(controller, 4) = default_track_controller_name_00749358;
  field<const StageMethods *>(controller, 0) =
      &default_track_controller_methods_006f4020;
}
#endif
} // namespace nr2003::core or nr2003::server
