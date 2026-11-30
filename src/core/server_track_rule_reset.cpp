#include <cstdint>
#include <cstring>

namespace nr2003::server {

struct StartupModel;
struct StartupTrackRules;
struct StartupFlagFields;
extern StartupFlagFields *volatile model_reset_interface_00bdaa48;
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t rule_model_records_00acbaa0[];
extern void *selected_model_0075fba8;

StartupModel *__cdecl model_interface_005385c0();
std::uint8_t *__cdecl get_track_model_rules_00413e20();
std::int32_t __cdecl race_mode_005094c0();
float __cdecl track_length_0051692a();
void __cdecl reset_race_session_clock_005096e0(std::uint32_t ticks);
void __cdecl reset_session_completion_00535080();
bool __cdecl next_state_context_005c28c0(std::uint8_t **);
std::int32_t __cdecl context_mode_005c2830(void *);
std::int32_t __cdecl context_index_005c2920(const std::uint8_t *);
struct StartupSession;
StartupSession *__cdecl server_session_interface_005385d0();
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession *, void *,
                                                     std::uint32_t);
std::uint32_t __fastcall mark_session_lane_0053b060(StartupSession *, void *,
                                                    std::uint32_t);
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
std::int32_t __cdecl race_phase_00544970();
long double __cdecl race_clock_00509530();
StartupTrackRules *__cdecl race_interface_005385f0();
void __thiscall update_track_rules_004157a0(StartupTrackRules *);
void __thiscall update_track_rule_lanes_004167b0(StartupTrackRules *);
std::int32_t __thiscall select_track_rule_lane_00417e10(StartupTrackRules *);

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

Byte *cell(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

template <class T> T &field(void *receiver, Word offset) {
  return *reinterpret_cast<T *>(static_cast<Byte *>(receiver) + offset);
}

template <class R, class... Args>
R invoke(void *receiver, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return field<Method>(field<void *>(receiver, 0), slot)(receiver, args...);
}

bool override_flag_25() {
  return (*reinterpret_cast<volatile Byte *>(cell(0x00beadf7)) & 2) != 0;
}

bool apply_qualification_cutoff() {
  return (*reinterpret_cast<volatile Byte *>(cell(0x00beadf7)) & 1) != 0;
}

void configure_flags_00534950(StartupFlagFields *flags, std::int32_t mode,
                              Word override_enabled) {
  field<Byte>(flags, 0x3cc) = static_cast<Byte>(override_enabled);
  for (std::int32_t row = 0; row < field<std::int32_t>(flags, 8); ++row)
    invoke<void>(field<void **>(flags, 4)[row], 0x34, mode, override_enabled);
}

void reset_track_rule_base_0053cb60(StartupTrackRules *self) {
  field<double>(self, 0x1c) = 0.0;
  field<double>(self, 0x0c) = 0.0;
  field<double>(self, 4) = 0.1;
  field<double>(self, 0x14) = 0.25;
  for (Word lane = 0; lane != 48; ++lane)
    invoke<void>(self, 0x10, lane);
  for (Word row = 0; row != 12; ++row)
    field<double>(self, 0x29 + row * 12) = -1.0;
  field<Word>(self, 0xb5) = 0xc0000000u;
  field<Word>(self, 0xb9) = 0x412e847fu;
  field<double>(self, 0xc1) = -1.0;
  field<std::uint16_t>(self, 0xc9) = 0;
  reset_race_session_clock_005096e0(1);
  field<Byte>(self, 0x24) = 0;
  field<Word>(self, 0x9cc) = 0;
  field<Word>(self, 0x9d0) = 0;
  field<std::int32_t>(self, 0x9d4) = -1;
  field<Byte>(self, 0x12b) = 0;
  auto *const flags = model_reset_interface_00bdaa48;
  for (std::int32_t row = 0; row < field<std::int32_t>(flags, 8); ++row)
    field<Byte>(field<void **>(flags, 4)[row], 0xc4) = 0;
}

std::int32_t selected_lane() {
  return field<std::int32_t>(
      static_cast<void *volatile &>(selected_model_0075fba8), 0x5b2);
}

bool below_qualification_cutoff(const float *position) {
  static const float cutoff_scale = 0.5f;
  std::uint16_t status;
  __asm {
        call track_length_0051692a
        fmul dword ptr [cutoff_scale]
        mov edx, position
        fcomp dword ptr [edx]
        fnstsw ax
        mov status, ax
  }
  return (status & 0x4100u) != 0;
}

void set_qualification_lane(std::int32_t lane, bool rejected) {
  field<std::int32_t>(rule_model_records_00acbaa0 + lane * 0x2214u, 0x1a8a) =
      rejected ? -1 : 0;
}
} // namespace

void __thiscall reset_track_rules_00415500(StartupTrackRules *self) {
  reset_track_rule_base_0053cb60(self);
  const Word override_enabled = override_flag_25();
  const auto mode = race_mode_005094c0();
  configure_flags_00534950(model_reset_interface_00bdaa48, mode,
                           override_enabled);

  auto *const policy = cell(0x0076a170); // 00413E30(0), table 00720A78.
  auto *const rules = get_track_model_rules_00413e20();
  field<Byte *>(rules, 0x3f8) = policy;
  field<Word>(rules, 0x3f4) = invoke<Word>(policy, 4);
  invoke<void>(get_track_model_rules_00413e20(), 4);
  field<Word>(self, 0x4333) = 2;
  field<Word>(self, 0x4337) = 2;
  field<Word>(self, 0x436b) = 0x201;

  if (race_mode_005094c0() == 7) {
    auto *const order =
        reinterpret_cast<Byte *>(model_interface_005385c0()) + 0x106c;
    invoke<void>(get_track_model_rules_00413e20(), 8, order);
    auto *const grid = cell(0x00bdcfb0);
    for (Word row = 0; row != 48; ++row) {
      const auto lane = static_cast<std::int32_t>(order[9 + row * 10]);
      if (lane >= 48)
        continue;
      const float position = lane == selected_lane()
                                 ? field<float>(grid, 0x308)
                                 : field<float>(grid, 8 + row * 12);
      set_qualification_lane(lane, apply_qualification_cutoff() &&
                                       below_qualification_cutoff(&position));
    }
    const auto lane = selected_lane();
    if (lane >= 0 && lane < 48) {
      const bool rejected =
          apply_qualification_cutoff() &&
          below_qualification_cutoff(&field<float>(grid, 0x308));
      set_qualification_lane(selected_lane(), rejected);
    }
    field<Word>(self, 0x4333) = 0;
    field<Word>(self, 0x4337) = 0;
  }

  invoke<void>(model_reset_interface_00bdaa48, 0);
  auto *const timer = reinterpret_cast<Byte *>(self) + 0x4055;
  static const double clock_delay = 2.0;
  __asm {
        mov ecx, timer
        mov eax, [ecx]
        call dword ptr [eax]
        fadd qword ptr [clock_delay]
        mov edx, timer
        fstp qword ptr [edx + 4]
  }
  for (Word lane = 0; lane != 48; ++lane) {
    field<std::uint16_t>(self, 0x436f + lane * 2) = 0;
    field<Byte>(self, 0x4061 + lane) = 0;
    field<double>(self, 0x4095 + lane * 12) = -1.0;
    field<Byte>(self, 0x42d1 + lane) = 0;
    field<Byte>(self, 0x4301 + lane) = 1;
    field<Byte>(self, 0x4025 + lane) = 0;
  }
  field<std::int32_t>(self, 0x3f50) = -1;
  field<std::int32_t>(self, 0x3f58) = -1;
  field<std::int32_t>(self, 0x3f60) = -1;
  field<std::int32_t>(self, 0x43d3) = -1;
  field<std::int32_t>(self, 0x43d7) = -1;
  field<std::int32_t>(self, 0x9d4) = -10;
  field<std::int32_t>(self, 0x3f54) = 5;
  field<float>(self, 0x3f5c) = -1.0f;
  field<Word>(self, 0x43df) = 0;
  field<Word>(self, 0x43e3) = 0;
  std::memset(reinterpret_cast<Byte *>(self) + 0x3f65, 0, 48 * sizeof(Word));
  reset_session_completion_00535080();
}

void __thiscall
select_track_rule_context_lane_00415480(StartupTrackRules *self) {
  Byte *cursor = nullptr;
  while (next_state_context_005c28c0(&cursor) &&
         context_mode_005c2830(cursor) != 1) {
  }
  std::int32_t lane = -1;
  if (cursor) {
    const auto row = static_cast<Word>(context_index_005c2920(cursor)) * 0x3ecu;
    lane = field<std::int32_t>(field<void *>(cell(0x00be0217), row), 0x5b2);
  }
  field<std::int32_t>(self, 0x43db) = lane;
}

void __thiscall track_rules_return_0041b3f0(StartupTrackRules *) {
  // Stock is a single RET; this is a populated slot, not a null.
}

void __thiscall release_track_rule_flags_0053cc20(StartupTrackRules *) {
  invoke<void>(model_reset_interface_00bdaa48, 4);
}

void __thiscall reset_paired_track_lane_004178c0(StartupTrackRules *,
                                                 std::int32_t lane) {
  auto *const rules = get_track_model_rules_00413e20();
  if (lane == -1)
    return;
  const auto offset = static_cast<Word>(lane) * 13;
  if (field<std::int32_t>(rules, 0x18c + offset) == -1 ||
      field<std::int32_t>(rules, 0x188 + offset) == -1)
    return;
  invoke<void>(get_track_model_rules_00413e20(), 0x10, lane);
}

Word __thiscall query_track_rule_activation_00419660(StartupTrackRules *self,
                                                     Word *reason) {
  *reason = 0x8b1;
  if (!field<Byte>(model_interface_005385c0(), 0x1286) ||
      invoke<Word>(model_interface_005385c0(), 0x3c) != 7 ||
      invoke<Word>(model_interface_005385c0(), 0x40) != 4)
    return 0;
  *reason = 0x8b2;
  if (!(field<Word>(invoke<void *>(model_interface_005385c0(), 0x54), 0x4c) &
        0x100000u))
    return 0;
  const auto mode = field<Word>(self, 0x3f54);
  *reason = 0x8b3;
  return mode >= 5 && mode <= 7;
}

void __thiscall latch_track_rule_activation_004196f0(StartupTrackRules *self) {
  Word reason;
  if (invoke<Byte>(self, 0x2c, &reason))
    field<Byte>(self, 0x12b) = 1;
}

Word __thiscall track_rule_flag_class_00417f00(StartupTrackRules *self) {
  const auto flags = field<std::uint16_t>(self, 0xc9);
  if (flags & 0x10)
    return 2;
  if (flags & 8)
    return 1;
  return (flags & 0x100) ? 3 : 0;
}

void __thiscall clear_track_rule_lane_00417900(StartupTrackRules *self,
                                               Word lane) {
  invoke<void>(get_track_model_rules_00413e20(), 0x10, lane);
  field<Byte>(self, 0x4061 + lane) = 0;
  field<double>(self, 0x4095 + lane * 12) = -1.0;
  field<Byte>(self, 0x42d1 + lane) = 0;
}

namespace {
// Server 005349E0 visits only active flag rules, reloading count and table on
// each advance because the virtual callbacks can update the registry.
void *next_active_flag_rule(StartupFlagFields *flags, std::int32_t &row) {
  while (++row < field<std::int32_t>(flags, 8)) {
    auto *rule = field<void **>(flags, 4)[row];
    if (field<Byte>(rule, 0xc4))
      return rule;
  }
  return nullptr;
}

void reset_lane_flag_rules(StartupFlagFields *flags, Word lane, Word slot) {
  std::int32_t row = -1;
  while (auto *rule = next_active_flag_rule(flags, row))
    invoke<void>(rule, slot, lane);
  field<Word>(flags, 0x30c + lane * 4) = 0xffffffffu;
  field<double>(flags, 0xd0 + lane * 12) = -1.0;
  field<Byte>(flags, 0x3c + lane) = 0;
  field<Byte>(flags, 0x6c + lane) = 0;
  field<Byte>(flags, 0x9c + lane) = 0;
}

bool flag_rules_reject_lane(StartupFlagFields *flags, Word lane) {
  std::int32_t row = -1;
  while (auto *rule = next_active_flag_rule(flags, row))
    if (invoke<Byte>(rule, 0x28, lane))
      return true;
  return false;
}

void mark_lane_after_rule_reset(Word lane) {
  if (!field<Byte>(rule_model_records_00acbaa0, lane * 0x2214u + 0x1233) ||
      game_server_model_mode_00509670(-1) == 0 ||
      game_server_model_mode_00509670(-1) >= 5 ||
      flag_rules_reject_lane(model_reset_interface_00bdaa48, lane))
    return;
  if (race_mode_005094c0() == 7 && game_server_model_mode_00509670(-1) != 4)
    return;
  field<Byte>(server_session_interface_005385d0(), 0x308 + lane) =
      1; // 0053B030.
}

void reset_lane_rule_clock(StartupTrackRules *self, Word lane) {
  if (game_server_model_mode_00509670(-1) == 0)
    field<double>(self, 0x75c + lane * 8) = -1.0;
  else
    field<double>(self, 0x75c + lane * 8) =
        static_cast<double>(race_clock_00509530());
}

void reset_lane_rule_rows(StartupTrackRules *self, Word lane,
                          bool clear_status) {
  for (Word row = 0; row != 12; ++row)
    field<double>(self, 0x9e0 + 8 * lane + 0x180 * row) = -1.0;
  field<std::uint16_t>(self, 0x1be0 + lane * 2) = 0;
  for (Word row = 0; row != 48; ++row)
    field<Byte>(self, 0x1c40 + lane + 0x30 * row) = 0;
  for (Word row = 0; row != 32; ++row) {
    // 00534CF0 with (kind, amount) both zero commits two separate stores.
    auto &entry = field<volatile Word>(self, 0x2540 + lane * 4 + 0xc0 * row);
    const auto old = entry;
    entry = old & ~0xfu;
    entry = old & ~0xffffu;
    if (clear_status)
      entry = entry & ~0x10000u;
  }
}

void reset_lane_rule_summary(StartupTrackRules *self, Word lane) {
  const auto base = 0x3d70 + lane * 4;
  field<Byte>(self, base + 2) = 0x31;
  field<std::uint16_t>(self, base) = 0xfc19;
  field<Byte>(self, base + 3) &= 0xc0;
  field<std::uint16_t>(self, base + 0xc0) = 0xfc19;
  field<Byte>(self, base + 0xc2) = 0x31;
  field<Byte>(self, base + 0xc3) &= 0xc0;
}
} // namespace

void __thiscall reset_track_rule_lane_0053cc30(StartupTrackRules *self,
                                               Word lane) {
  field<Byte>(self, 0x12c + lane) = 0;
  field<double>(self, 0x15c + lane * 8) = -1.0;
  field<double>(self, 0x2dc + lane * 8) = -1.0;
  field<double>(self, 0x45c + lane * 8) = -1.0;
  field<double>(self, 0x5dc + lane * 8) = -1.0;
  reset_lane_rule_clock(self, lane);
  field<Byte>(self, 0x8dc + lane) = 0;
  field<Word>(self, 0x90c + lane * 4) = 0;
  reset_lane_flag_rules(model_reset_interface_00bdaa48, lane, 0x10);
  field<Byte>(self, 0xcb + lane) = 0;
  field<Byte>(self, 0xfb + lane) =
      game_server_model_mode_00509670(-1) != 4 ||
      invoke<Word>(race_interface_005385f0(), 0x38) == 1;
  reset_lane_rule_rows(self, lane, true);
  field<Byte>(self, 0x3d40 + lane) = 0;
  reset_lane_rule_summary(self, lane);
  field<Byte>(self, 0x3ef0 + lane) = 0;
  field<Byte>(self, 0x3f20 + lane) = 0;
}

void __thiscall reset_and_mark_track_rule_lane_0053cde0(StartupTrackRules *self,
                                                        Word lane) {
  invoke<void>(self, 0x10, lane);
  mark_lane_after_rule_reset(lane);
}

void __thiscall refresh_track_rule_lane_0053ce70(StartupTrackRules *self,
                                                 Word lane) {
  reset_lane_flag_rules(model_reset_interface_00bdaa48, lane, 0x14);
  reset_lane_rule_clock(self, lane);
  field<Byte>(self, 0x3ef0 + lane) = 0;
  field<Byte>(self, 0x3f20 + lane) = 0;
  reset_lane_rule_rows(self, lane, false);
  reset_lane_rule_summary(self, lane);
  mark_lane_after_rule_reset(lane);
  field<Byte>(self, 0x3d40 + lane) = 0;
}

void __thiscall record_track_rule_lane_0053cfe0(StartupTrackRules *self,
                                                Word lane) {
  if (race_phase_00544970() >= 2 && race_phase_00544970() <= 3 &&
      (race_phase_00544970() != 2 ||
       *reinterpret_cast<volatile std::int32_t *>(cell(0x00beada4)) >= 1) &&
      static_cast<Byte>(query_session_lane_0053b1b0(
          server_session_interface_005385d0(), nullptr, lane)))
    mark_session_lane_0053b060(server_session_interface_005385d0(), nullptr,
                               lane);
  field<Byte>(model_reset_interface_00bdaa48, 0x3cd + lane) = 1;
  field<double>(self, 0x5dc + lane * 8) =
      static_cast<double>(race_clock_00509530());
}

struct TrackRuleMethods {
  decltype(&select_track_rule_context_lane_00415480) select_context_lane;
  decltype(&track_rules_return_0041b3f0) reserved;
  decltype(&reset_track_rules_00415500) reset;
  decltype(&release_track_rule_flags_0053cc20) release;
  decltype(&reset_track_rule_lane_0053cc30) reset_lane;
  decltype(&reset_and_mark_track_rule_lane_0053cde0) reset_and_mark_lane;
  decltype(&refresh_track_rule_lane_0053ce70) refresh_lane;
  decltype(&reset_paired_track_lane_004178c0) reset_paired_lane;
  decltype(&update_track_rules_004157a0) update;
  decltype(&update_track_rule_lanes_004167b0) update_lanes;
  decltype(&record_track_rule_lane_0053cfe0) record_lane;
  decltype(&query_track_rule_activation_00419660) query_activation;
  decltype(&latch_track_rule_activation_004196f0) latch_activation;
  decltype(&select_track_rule_lane_00417e10) select_lane;
  decltype(&track_rule_flag_class_00417f00) flag_class;
  decltype(&clear_track_rule_lane_00417900) clear_lane;
};
static_assert(sizeof(TrackRuleMethods) == 16 * sizeof(void *));

extern const TrackRuleMethods track_rule_methods_006ebcf8 = {
    select_track_rule_context_lane_00415480,
    track_rules_return_0041b3f0,
    reset_track_rules_00415500,
    release_track_rule_flags_0053cc20,
    reset_track_rule_lane_0053cc30,
    reset_and_mark_track_rule_lane_0053cde0,
    refresh_track_rule_lane_0053ce70,
    reset_paired_track_lane_004178c0,
    update_track_rules_004157a0,
    update_track_rule_lanes_004167b0,
    record_track_rule_lane_0053cfe0,
    query_track_rule_activation_00419660,
    latch_track_rule_activation_004196f0,
    select_track_rule_lane_00417e10,
    track_rule_flag_class_00417f00,
    clear_track_rule_lane_00417900,
};

} // namespace nr2003::server
