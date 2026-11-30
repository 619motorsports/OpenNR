#include "random.h"

#include <cstdint>
#include <cstring>
#include <initializer_list>

namespace nr2003::server {
struct StartupModel;
struct StartupSession;
struct StartupTrackRules;
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern void *selected_model_0075fba8;

std::uint8_t *__cdecl get_track_model_rules_00413e20();

StartupModel *__cdecl model_interface_005385c0();
StartupSession *__cdecl server_session_interface_005385d0();
std::uint32_t __fastcall query_session_lane_0053b1b0(StartupSession *, void *,
                                                     std::uint32_t);
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
long double __cdecl race_clock_00509530();
float __cdecl track_length_0051692a();
std::int32_t __cdecl task_get_rate_005f7760();
bool __cdecl next_enabled_model_004f5a80(void **);
bool __thiscall track_rule_pair_valid_00417f50(StartupTrackRules *);
void __thiscall update_timed_rule_lane_00420680(unsigned char *, std::int32_t,
                                                std::uint32_t);
void __thiscall update_timed_rule_lane_00420a10(unsigned char *, std::int32_t,
                                                std::uint32_t);

namespace {
using Byte = std::uint8_t;
using Half = std::uint16_t;
using Word = std::uint32_t;
using Index = std::int32_t;
constexpr Word lane_count = 48;

Byte *cell(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}

template <class T> T load(const void *base, Word offset) {
  T value;
  std::memcpy(&value, static_cast<const Byte *>(base) + offset, sizeof value);
  return value;
}

template <class T> void store(void *base, Word offset, T value) {
  std::memcpy(static_cast<Byte *>(base) + offset, &value, sizeof value);
}

template <class R, class... Args>
R invoke(void *self, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return load<Method>(load<void *>(self, 0), slot)(self, args...);
}

Byte *model_record(Index lane) { // 004F5480
  return reinterpret_cast<Byte *>(
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
      static_cast<Word>(lane) * 0x2214u);
}

bool has_rule_row(const void *rules, Index lane) {
  const Word offset = static_cast<Word>(lane) * 13u;
  return lane != -1 && load<Index>(rules, offset + 0x18c) != -1 &&
         load<Index>(rules, offset + 0x188) != -1;
}

Index model_phase() { // 005393E0
  return load<Index>(model_interface_005385c0(), 0x127e);
}

void select_rule_policy(void *rules,
                        Word index) { // 00413E30, stock table 00720A78
  constexpr Word policies[]{0x0076a170, 0x0076a17c, 0x0076a174};
  auto *const policy = cell(policies[index]);
  store(rules, 0x3f8, policy);
  store(rules, 0x3f4, invoke<Index>(policy, 4));
}

// 0041A930: set the grid policy and lap target on the shared model rules.
void update_rule_policy(StartupTrackRules *self, bool force) {
  const auto *const records = invoke<void *>(model_interface_005385c0(), 0x30);
  const Index recorded_lap =
      load<Index>(records, 0x20); // 00543EF0 also writes +24h to dead scratch.
  if (game_server_model_mode_00509670(-1) != 4) {
    auto *const rules = get_track_model_rules_00413e20();
    select_rule_policy(rules, 0);
    store(rules, 0x3fc, recorded_lap);
    return;
  }

  const Word lap =
      load<Word>(self, 0x3f58) + load<Word>(selected_model_0075fba8, 0x1a8a);
  store(get_track_model_rules_00413e20(), 0x3fc, lap);
  const bool allow_default = (load<Word>(cell(0x00beadf4), 0) & 0x60000) == 0 ||
                             !force || model_phase() == 5;
  bool use_default = false;
  if (!force || load<Index>(get_track_model_rules_00413e20(), 0x3f4) <= 1) {
    const auto remaining = invoke<Word>(model_interface_005385c0(), 0x44) - lap;
    use_default = __builtin_bit_cast(Index, remaining) <= 11 ||
                  !invoke<Byte>(get_track_model_rules_00413e20(), 0x34);
  }
  auto *const rules = get_track_model_rules_00413e20();
  if (allow_default || use_default) {
    select_rule_policy(rules, 2);
  } else {
    const bool reorder = load<Index>(rules, 0x3f4) == 1;
    select_rule_policy(rules, 1);
    if (reorder)
      invoke<void>(get_track_model_rules_00413e20(), 0x38);
  }
}

double half_track_length() {
  return static_cast<double>(track_length_0051692a()) * 0.5;
} // 006E944C

void enter_mode_zero(StartupTrackRules *self, Byte option) {
  const auto flags = load<Half>(self, 0xc9);
  store(self, 0xc9,
        static_cast<Half>((flags & 0xfdb3) | 0x100 | ((option & 1u) << 6)));
  store(self, 0x3f58, load<Word>(self, 0x3f50));
  float clock;
  __asm {
        call race_clock_00509530
        fstp dword ptr [clock]
  }
  store(self, 0x3f5c, clock);
  store(self, 0x3f60, Word{2});
  if (model_phase() == 0)
    store(self, 0x3f60, Word{3});
  store(self, 0x9cc, load<Word>(self, 0x9cc) + 1u);
  invoke<void>(get_track_model_rules_00413e20(), 4);
  for (Word lane = 0; lane < lane_count; ++lane) {
    store(model_record(lane), 0x1a8a, Word{0});
    store(self, 0xfb + lane, Byte{0});
    store(self, 0x4061 + lane, Byte{0});
    store(self, 0x4095 + lane * 12, -1.0);
    store(self, 0x42d1 + lane, Byte{0});
    store(self, 0x4301 + lane, Byte{0});
    store(self, 0x433b + lane, Byte{0});
  }
  const auto *const selected = selected_model_0075fba8;
  if (half_track_length() > load<float>(selected, 0x186a))
    store(selected_model_0075fba8, 0x1a8a, Word{1});
  store(self, 0x4333, Word{0});
  store(self, 0x4337, Word{0});
  store(self, 0x436b, Word{0x201});
  update_rule_policy(self, false);
}

void enter_mode_six(StartupTrackRules *self) {
  const float upper = load<float>(cell(0x00bdcd48), 0);
  const float lower = load<float>(cell(0x00bdcf98), 0);
  const float units_per_second = 60.0f; // 0074A0E8 (no stock writes)
  const float coefficient = __builtin_bit_cast(float, 0x3c4b4aedu); // 006E8810
  float delay;
  __asm {
        push 0
        call core::server_random_uniform_005f51c0
        add esp, 4
        fld dword ptr [upper]
        fsub dword ptr [lower]
        fmulp st(1), st(0)
        fadd dword ptr [lower]
        fstp dword ptr [delay]
  }
  const auto rate = task_get_rate_005f7760();
  __asm {
        fild dword ptr [rate]
        fld dword ptr [units_per_second]
        fmul dword ptr [coefficient]
        fmulp st(1), st(0)
        fadd st(0), st(0)
        fsubr dword ptr [delay]
        fstp dword ptr [delay]
  }
  store(self, 0x43cf, delay);
  if (game_server_model_mode_00509670(-1) != 3)
    store(self, 0xc9,
          static_cast<Half>((load<Half>(self, 0xc9) & 0xfefb) | 0x208));
}

void clear_separated_pair(StartupTrackRules *self) {
  if (!track_rule_pair_valid_00417f50(self))
    return;
  const auto first = load<Index>(self, 0x43d3);
  const auto second = load<Index>(self, 0x43d7);
  auto *const a = model_record(first);
  if (!a || !load<void *>(a, 0x5ae))
    return;
  auto *const b = model_record(second);
  if (!b || !load<void *>(b, 0x5ae))
    return;
  if (invoke<Byte>(get_track_model_rules_00413e20(), 0x40, b, a, 4.5f))
    return;
  const auto *const b_pose = load<void *>(b, 0x5ae);
  const auto *const a_pose = load<void *>(a, 0x5ae);
  if (static_cast<double>(load<float>(a_pose, 0x44)) + 5.0 >
      load<float>(b_pose, 0x44)) { // 006E9514
    store(self, 0x43d3, Index{-1});
    store(self, 0x43d7, Index{-1});
  }
}

void enter_mode_seven(StartupTrackRules *self) {
  store(self, 0xc9, static_cast<Half>(load<Half>(self, 0xc9) & 0xfcf7));
  store(self, 0x4d, -1.0);
  store(self, 0x3f5c, -1.0f);
  store(self, 0x3f60, Word{0});
  void *cursor = nullptr;
  while (next_enabled_model_004f5a80(&cursor)) {
    const auto lane = load<Word>(cursor, 0x5b2);
    store(self, 0x3ef0 + lane, Byte{0});
    store(self, 0x3f20 + lane, Byte{0});
    if (load<Byte>(cursor, 0x1233)) {
      update_timed_rule_lane_00420680(cell(0x0086b908),
                                      load<Index>(cursor, 0x122e), 1);
      update_timed_rule_lane_00420a10(cell(0x0086f900),
                                      load<Index>(cursor, 0x122e), 1);
    }
  }
  const auto selected_lane = load<Index>(selected_model_0075fba8, 0x5b2);
  auto *const rules = get_track_model_rules_00413e20();
  if (has_rule_row(rules, selected_lane))
    invoke<void>(get_track_model_rules_00413e20(), 0x10,
                 load<Index>(selected_model_0075fba8, 0x5b2));
  clear_separated_pair(self);
  invoke<void>(get_track_model_rules_00413e20(), 0x3c);
  for (Word lane = 0; lane < lane_count; ++lane) {
    const Word offset = 0x3d70 + lane * 4;
    for (Word base : {offset, offset + 0xc0}) {
      store(self, base + 3,
            static_cast<Byte>(load<Byte>(self, base + 3) & 0xc0));
      store(self, base + 2, Byte{0x31});
      store(self, base, Half{0xfc19});
    }
  }
}
} // namespace

// Server 004168D0. The caller at 00416B07 tests AL.
__declspec(noinline) bool __thiscall
track_rule_completion_ready_004168d0(StartupTrackRules *self) {
  if (model_phase() == 5)
    return true;

  for (Index lane = 0; lane < static_cast<Index>(lane_count); ++lane) {
    const auto index = static_cast<Word>(lane);
    if (static_cast<Byte>(query_session_lane_0053b1b0(
            server_session_interface_005385d0(), nullptr, index)) &&
        !reinterpret_cast<const volatile Byte *>(self)[0x433b + index])
      return false;
  }

  static constexpr float length_scale =
      __builtin_bit_cast(float, 0x3a22e573u);   // 006EBFD8
  static constexpr float minimum_length = 1.0f; // 006E87D8
  Half status;
  __asm {
        call track_length_0051692a
        fmul dword ptr [length_scale]
        fcomp dword ptr [minimum_length]
        fnstsw ax
        mov status, ax
  }
  // C0 and C3 are both clear only for ordered greater-than.
  return (status & 0x4100u) == 0;
}

// Server 00417FD0, eight entries in the jump table at 004184C4.
void __thiscall publish_track_rule_mode_00417fd0(StartupTrackRules *self,
                                                 std::uint32_t mode,
                                                 std::uint8_t option) {
  if (load<Word>(self, 0x3f54) == mode)
    return;
  store(self, 0x12b, Byte{0});
  switch (mode) {
  case 0:
    enter_mode_zero(self, option);
    break;
  case 1: {
    store(self, 0xc9,
          static_cast<Half>((load<Half>(self, 0xc9) & 0xfdf3) | 0x100));
    const auto *const selected = selected_model_0075fba8;
    if (half_track_length() < load<float>(selected, 0x186a)) {
      const auto rounds = load<Word>(self, 0x3f60);
      store(self, 0x3f54, mode);
      store(self, 0x3f60, rounds + 1u);
      return;
    }
    break;
  }
  case 2:
  case 3:
  case 4:
    store(self, 0x3f54, mode);
    store(self, 0xc9, static_cast<Half>((load<Half>(self, 0xc9) & 0xfcfb) | 8));
    return;
  case 5:
    update_rule_policy(self, true);
    store(self, 0x4d, -1.0);
    store(self, 0xc9,
          static_cast<Half>((load<Half>(self, 0xc9) & 0xfefb) | 0x208));
    break;
  case 6:
    enter_mode_six(self);
    break;
  case 7:
    enter_mode_seven(self);
    break;
  }
  store(self, 0x3f54, mode);
}
} // namespace nr2003::server
