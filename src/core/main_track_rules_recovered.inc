// Recovered Main (NR2003.exe) StartupTrackRules (006ECCF8, object 0x0076B230).
// Ported 1:1 from the verified Server (server.exe) StartupTrackRules units
// (server_track_rule_{lane_selection,mode,field,lane_restore,finalize,lane_tick,tick,reset}.cpp)
// with Main's exact +0xF90 zero-state addresses and Main symbols.
// Stock NR2003.exe addresses:
//   00415480, 0041B3F0, 00415500, 0053D110, 0053D120, 0053D2D0, 0053D360,
//   004178C0, 004157A0, 004167B0, 0053D4D0, 00419660, 004196F0, 00417E10,
//   00417F00, 00417900, 00416940, 0041ADE0, 00417FD0, 004191C0, 00417940.
#if !defined(NR2003_BUILD_SERVER_INITIALIZERS)
#pragma push_macro("interface")
#undef interface
} // namespace nr2003::core

namespace main_track_rules_external {
struct TrackRuleSessionGate {
  std::uint32_t __thiscall pit_ready_0053a660(std::int32_t) NR_MSVC_ALIAS(
      "?pit_ready_0053a660@SessionResultGate@core@nr2003@@QAEIH@Z");
};
} // namespace main_track_rules_external

namespace nr2003::network {
bool __cdecl next_state_context_005c2db0(std::uint8_t **);
std::int32_t __cdecl context_mode_005c2d20(const std::uint8_t *);
std::int32_t __cdecl context_index_005c2e10(const std::uint8_t *);
bool __cdecl valid_context_005c2cf0(const std::uint8_t *);
std::int32_t __cdecl task_rate_005f7c50();
std::uint32_t __cdecl matching_context_transfer_005c37f0(std::uint8_t *, std::uint8_t, const void *);
std::uint32_t __cdecl submit_context_transfer_005c38b0(std::uint8_t *, std::uint8_t, std::uint32_t, const void *);
} // namespace nr2003::network

namespace nr::physics {
bool __cdecl compare_track_path_range_0052f2c0(float, float, float);
float __cdecl track_length_00516e1a();
unsigned char *__cdecl get_model_damage_00567610(int);
} // namespace nr::physics

namespace nr2003::core {
long double __cdecl main_track_rules_model_time_00509a20() NR_MSVC_ALIAS(
    "?model_time_00509a20@physics@nr@@YAXXZ");
double __cdecl main_track_rules_session_seconds_005099e0() NR_MSVC_ALIAS(
    "?session_seconds_005099e0@core@nr2003@@YAXXZ");
double __cdecl main_track_rules_random_uniform_005f56b0(std::uint32_t) NR_MSVC_ALIAS(
    "?random_uniform_005f56b0@core@nr2003@@YAXI@Z");
std::int32_t __cdecl server_session_laps_00509a00();
std::int32_t __cdecl game_server_model_mode_00509b60(std::int32_t);
void __cdecl set_server_model_mode_00509bd0(std::uint32_t);
std::int32_t __cdecl game_server_phase_00544e60();
std::uint32_t __cdecl mode_0056e2b0();
std::uint8_t *__cdecl get_track_model_rules_00413e20();
extern const void *const track_model_rule_methods_006ecb64[2];
extern const void *const track_model_rule_base_methods_006ecb6c[2];

namespace main_track_rules {

struct StartupModel;
struct StartupSession;
struct StartupTrackRules;
struct StartupFlagFields;
struct StartupLapRecords;

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Index = std::int32_t;

// Main zero-state cell mapper: server VA + 0xF90 == Main VA.
inline Byte *main_cell_from_server_va(Word server_va) {
  return nr2003::core::main_zero_state_00761000 +
         ((server_va + 0xF90u) - 0x00761000u);
}

// Main globals matching Server's externs (+0xF90 in zero_state).
#define server_zero_state_00760000 (nr2003::core::main_zero_state_00761000 - 0x70u)
#define model_reset_interface_00bdaa48 (*reinterpret_cast<StartupFlagFields *volatile *>(main_cell_from_server_va(0x00bdaa48u)))
#define rule_model_records_00acbaa0 (main_cell_from_server_va(0x00acbaa0u))
#define active_model_head_00acba94 (*reinterpret_cast<void *volatile *>(main_cell_from_server_va(0x00acba94u)))
#define selected_model_0075fba8 (nr::physics::selected_model_00760b38)
#define track_range_directory_00bdae08 (main_cell_from_server_va(0x00bdae08u))
#define startup_flag_rule_0086b908 (main_cell_from_server_va(0x0086b908u))
#define startup_flag_rule_0086d200 (main_cell_from_server_va(0x0086d200u))
#define startup_flag_rule_0086f900 (main_cell_from_server_va(0x0086f900u))
#define track_model_rule_methods_006ebb64 (nr2003::core::track_model_rule_methods_006ecb64)
#define track_model_rule_base_methods_006ebb6c (nr2003::core::track_model_rule_base_methods_006ecb6c)

static volatile float pit_speed_units_per_second_0074a0e8 = 60.0f;

// Timer helpers matching server_flag_rule_common.h
struct StartupFlagTimer;
using StartupFlagClock = long double(__thiscall *)(StartupFlagTimer *);
struct [[gnu::packed]] StartupFlagTimer {
  const StartupFlagClock *methods;
  std::uint32_t time_words[2];
};
NR_ASSERT_LAYOUT_32(sizeof(StartupFlagTimer) == 0xc, "");

inline double timer_deadline(const StartupFlagTimer &timer) {
  double value = 0.0;
  std::memcpy(&value, timer.time_words, sizeof(value));
  return value;
}
inline bool timer_unset(const StartupFlagTimer &timer) {
  return timer_deadline(timer) < 0.0;
}
inline void set_timer_deadline(StartupFlagTimer &timer, double value) {
  std::memcpy(timer.time_words, &value, sizeof(value));
}
inline long double timer_now(StartupFlagTimer &timer) {
  return timer.methods[0](&timer);
}

// Main function shims matching Server's declarations
inline StartupModel *model_interface_005385c0() {
  return reinterpret_cast<StartupModel *>(nr::physics::model_interface_00538ab0());
}
inline StartupSession *server_session_interface_005385d0() {
  return reinterpret_cast<StartupSession *>(nr2003::core::server_session_interface_00538ac0());
}
inline StartupTrackRules *race_interface_005385f0() {
  return reinterpret_cast<StartupTrackRules *>(nr::physics::race_interface_00538ae0());
}
inline StartupTrackRules *track_session_rules_00415210() {
  return reinterpret_cast<StartupTrackRules *>(nr2003::core::main_zero_state_00761000 + (0x0076b230u - 0x00761000u));
}
inline std::uint8_t *get_track_model_rules_00413e20() {
  return nr2003::core::get_track_model_rules_00413e20();
}
inline std::int32_t race_mode_005094c0() {
  return nr::physics::race_mode_005099b0();
}
inline float track_length_0051692a() {
  return nr::physics::track_length_00516e1a();
}
inline long double race_clock_00509530() {
  return nr2003::core::main_track_rules_model_time_00509a20();
}
inline float session_seconds_005094f0() {
  return static_cast<float>(nr2003::core::main_track_rules_session_seconds_005099e0());
}
inline std::int32_t server_session_laps_00509510() {
  return nr2003::core::server_session_laps_00509a00();
}
inline std::int32_t game_server_model_mode_00509670(std::int32_t m) {
  return nr2003::core::game_server_model_mode_00509b60(m);
}
inline void reset_race_session_clock_005096e0(std::uint32_t ticks) {
  nr2003::core::set_server_model_mode_00509bd0(ticks);
}
inline std::int32_t race_phase_00544970() {
  return nr2003::core::game_server_phase_00544e60();
}
inline std::uint32_t mode_0056ddc0() {
  return nr2003::core::mode_0056e2b0();
}
inline bool next_enabled_model_004f5a80(void **cursor) {
  return nr::physics::next_enabled_model_004f5f70(cursor) != 0;
}
inline bool next_state_context_005c28c0(std::uint8_t **cursor) {
  return nr2003::network::next_state_context_005c2db0(cursor);
}
inline std::int32_t context_mode_005c2830(void *ctx) {
  return nr2003::network::context_mode_005c2d20(static_cast<const std::uint8_t *>(ctx));
}
inline std::int32_t context_index_005c2920(const std::uint8_t *ctx) {
  return nr2003::network::context_index_005c2e10(ctx);
}
inline bool is_socket_context_005c2800(const void *ctx) {
  return nr2003::network::valid_context_005c2cf0(static_cast<const std::uint8_t *>(ctx));
}
inline std::uint32_t matching_context_transfer_005c3300(const void *ctx, std::uint8_t kind, const void *out) {
  return nr2003::network::matching_context_transfer_005c37f0(
      const_cast<std::uint8_t *>(static_cast<const std::uint8_t *>(ctx)), kind, out);
}
inline std::uint32_t submit_context_transfer_005c33c0(std::uint8_t *ctx, std::uint8_t kind, std::uint32_t size, const void *data) {
  return nr2003::network::submit_context_transfer_005c38b0(ctx, kind, size, data);
}
inline unsigned char *get_model_damage_00567120(int idx) {
  return nr::physics::get_model_damage_00567610(idx);
}
inline std::int32_t task_get_rate_005f7760() {
  return nr2003::network::task_rate_005f7c50();
}
inline long double track_pair_forward_wrap_005168ba(std::uint32_t a, std::uint32_t b) {
  return nr2003::core::track_pair_forward_wrap_x87(a, b);
}
inline bool compare_track_path_range_0052edd0(float a, float b, float c) {
  return nr::physics::compare_track_path_range_0052f2c0(a, b, c);
}
inline double server_random_uniform_005f51c0(unsigned s) {
  return nr2003::core::main_track_rules_random_uniform_005f56b0(s);
}
inline double crt_floor_006c4b4f(double x) {
  return ::floor(x);
}
inline std::uint8_t select_directional_rule_range_005360d0(
    const std::uint8_t *, const void *pose, std::int32_t *selected) {
  return nr::physics::pit_lane_map_00bdbd98.find_directional_segment_005365c0(pose, selected);
}
inline std::uint32_t query_session_lane_0053b1b0(StartupSession *sess, void *, std::uint32_t lane) {
  return (lane & 0xffffff00u) |
         *reinterpret_cast<const volatile Byte *>(reinterpret_cast<const Byte *>(sess) + lane + 0x308u);
}
inline std::uint32_t mark_session_lane_0053b060(StartupSession *sess, void *, std::uint32_t lane) {
  *reinterpret_cast<volatile Byte *>(reinterpret_cast<Byte *>(sess) + lane + 0x278u) = 1;
  return lane;
}
inline std::int32_t lap_count_00543ed0(const StartupLapRecords *recs, std::int32_t lane) {
  return read_cut_course_lap_count(
      reinterpret_cast<const nr::physics::ModelLapRecords *>(recs), lane);
}
inline std::uint8_t valid_model_range_0053a170(StartupModel *model, std::uint32_t lane) {
  return static_cast<std::uint8_t>(
      reinterpret_cast<main_track_rules_external::TrackRuleSessionGate *>(model)
          ->pit_ready_0053a660(static_cast<std::int32_t>(lane)));
}
// Stock NR2003.exe 005354F0 (excludes_pit_pose).
inline bool excludes_pit_pose_00535000(const void *pose) {
  if (!pose)
    return false;
  const auto kind = *reinterpret_cast<const volatile Word *>(static_cast<const Byte *>(pose) + 0x50u);
  return kind == 2u || kind == 4u;
}
// Stock NR2003.exe 005484E0 (packet_damage_level).
inline unsigned packet_damage_level_00547ff0(const void *packet, unsigned slot) {
  const auto maximum = slot == 10u ? 3u : 7u;
  const auto code = (*reinterpret_cast<const volatile Word *>(static_cast<const Byte *>(packet) + 8u) >> (3u * slot)) & maximum;
  const bool has_special = slot < 7u;
  if (has_special && code == maximum)
    return 3u;
  const auto value = static_cast<long double>(code) / (maximum - (has_special ? 1u : 0u));
  if (value >= 0.6f)
    return 2u;
  if (value >= 0.3f)
    return 1u;
  return 0u;
}
// Stock NR2003.exe 00535570 (reset_session_completion) & 005355F0 (record_session_completion).
inline Byte *main_completion_packet_00bdb270() {
  return nr2003::core::main_zero_state_00761000 + (0x00bdb270u - 0x00761000u);
}
inline void reset_session_completion_00535080() {
  auto *const packet = main_completion_packet_00bdb270();
  (void)race_phase_00544970();
  packet[0] = static_cast<Byte>(*reinterpret_cast<const volatile Word *>(main_cell_from_server_va(0x00beae59u)));
  (void)race_phase_00544970();
  packet[1] = static_cast<Byte>(*reinterpret_cast<const volatile Word *>(main_cell_from_server_va(0x00beae5du)));
  packet[2] = 0;
  *reinterpret_cast<std::uint16_t *>(packet + 3) = 5u;
  for (Word i = 0; i != 125u; ++i) {
    auto *const entry = packet + 5u + i * 7u;
    Word ev = 0;
    std::memcpy(&ev, entry, 4);
    entry[6] = 0xffu;
    ev &= 0xfffc0000u;
    std::memcpy(entry, &ev, 4);
    std::uint16_t idlap = 0;
    std::memcpy(&idlap, entry + 4, 2);
    idlap = static_cast<std::uint16_t>((idlap & 0xc01fu) | 0x1fu);
    std::memcpy(entry + 4, &idlap, 2);
  }
}
inline Word record_session_completion_00535100(Word event, Word identity, std::int32_t lane) {
  auto *const packet = main_completion_packet_00bdb270();
  if (!(event & 0xfu)) {
    if (!(event & 0x10000u))
      return 0;
    const auto count = packet[2];
    for (Word index = count; index-- != 0;) {
      auto *const entry = packet + 5u + index * 7u;
      if ((entry[4] & 0x1fu) != identity)
        continue;
      const auto following = count - index - 1u;
      if (following)
        std::memmove(entry, entry + 7u, following * 7u);
      packet[2] = static_cast<Byte>(count - 1u);
      auto *const tail = packet + 5u + packet[2] * 7u;
      Word tev = 0;
      std::memcpy(&tev, tail, 4);
      tev &= 0xfffc0000u;
      std::memcpy(tail, &tev, 4);
      std::uint16_t tid = 0;
      std::memcpy(&tid, tail + 4, 2);
      tid = static_cast<std::uint16_t>((tid & 0xc01fu) | 0x1fu);
      std::memcpy(tail + 4, &tid, 2);
      tail[6] = 0xffu;
      break;
    }
    return 0;
  }
  if (identity == 0x1fu || packet[2] >= 125u)
    return 0;
  auto *const entry = packet + 5u + packet[2] * 7u;
  std::memcpy(entry, &event, 4);
  std::uint16_t idlap = 0;
  std::memcpy(&idlap, entry + 4, 2);
  idlap = static_cast<std::uint16_t>((idlap & 0xffe0u) | (identity & 0x1fu));
  auto *const results = model_interface_005385c0();
  void *grid = nullptr;
  if (results != nullptr) {
    auto *const rvt = *reinterpret_cast<void *const *const *>(results);
    using GetGridFn = void *(__thiscall *)(void *);
    grid = reinterpret_cast<GetGridFn>(rvt[12])(results);
  }
  const auto lap = grid ? (static_cast<Word>(lap_count_00543ed0(reinterpret_cast<const StartupLapRecords *>(grid), lane)) + 1u) : 1u;
  idlap = static_cast<std::uint16_t>((idlap & 0xc01fu) | ((lap << 5) & 0x3fe0u));
  std::memcpy(entry + 4, &idlap, 2);
  entry[6] = static_cast<Byte>(lane);
  std::uint16_t sz = 0;
  std::memcpy(&sz, packet + 3, 2);
  sz = static_cast<std::uint16_t>(sz + 7u);
  std::memcpy(packet + 3, &sz, 2);
  packet[2] = static_cast<Byte>(packet[2] + 1u);
  return 1u;
}
inline bool select_directional_rule_range(const void *pose, std::int32_t &out_index) {
  return nr::physics::pit_lane_map_00bdbd98.find_directional_segment_005365c0(pose, &out_index) != 0;
}
inline const Byte *rule_model(Word lane) {
  return rule_model_records_00acbaa0 + lane * 0x2214u;
}

// Forward declarations ONLY for functions called by EARLIER units in our order:
bool __thiscall track_rule_pair_valid_00417f50(StartupTrackRules *);
bool __thiscall track_rule_completion_ready_004168d0(StartupTrackRules *);
void __thiscall update_track_rules_004157a0(StartupTrackRules *);
void __thiscall update_track_rule_lanes_004167b0(StartupTrackRules *);

// --- From server_track_rule_lane_selection.cpp ---
namespace unit_0 {


using Byte = std::uint8_t;
using Index = std::int32_t;

#pragma pack(push, 1)
template<class T> struct Field { T value; };
#pragma pack(pop)

template<class T>
T read_field(const void* object, std::uint32_t offset) {
    return reinterpret_cast<const volatile Field<T>*>(
        static_cast<const Byte*>(object) + offset)->value;
}

bool greater_float(const void* lhs, const void* rhs) {
    return read_field<float>(lhs, 0) > read_field<float>(rhs, 0);
}

bool clears_lane_threshold(const Byte* pose) {
    static constexpr double threshold = 0x1.1e147ae147ae1p+2; // Server 006EBFF0.
    return static_cast<long double>(read_field<float>(pose, 0x44)) >
           static_cast<long double>(threshold);
}


std::int32_t __thiscall select_track_rule_lane_00417e10(StartupTrackRules* self) {
    if (read_field<Index>(self, 0x3f54) == 7) return -1; // 00417FC0.

    auto& head = static_cast<void* volatile&>(active_model_head_00acba94);
    auto& selected = static_cast<void* volatile&>(selected_model_0075fba8);
    const auto* const rules = reinterpret_cast<const Byte*>(self);
    Index best_lane = -1;
    std::uint32_t best_distance_bits = 0;
    for (auto* model = head; model;) {
        if (model != selected) {
            const auto* pose = read_field<const Byte*>(model, 0x5ae);
            if (pose && read_field<Index>(pose, 0x50) == 1) { // 00535040.
                const auto lane = read_field<Index>(model, 0x5b2);
                if ((read_field<Byte>(rules + 0xfb + lane, 0) ||
                     lane == read_field<Index>(server_session_interface_005385d0(), 0x28)) &&
                    !select_directional_rule_range_005360d0(
                        track_range_directory_00bdae08,
                        read_field<const Byte*>(model, 0x5ae), nullptr)) {
                    pose = read_field<const Byte*>(model, 0x5ae);
                    if (clears_lane_threshold(pose) &&
                        greater_float(pose + 0x3c, &best_distance_bits)) {
                        best_distance_bits = read_field<std::uint32_t>(pose, 0x3c);
                        best_lane = read_field<Index>(model, 0x5b2);
                    }
                }
            }
        }
        // The intrusive link stores the address of the next model's link slot.
        const auto link = read_field<std::uintptr_t>(model, 4);
        model = link ? reinterpret_cast<void*>(link - 4u) : nullptr;
        if (model == head) break;
    }
    return best_lane;
}

} // namespace unit_0
inline std::int32_t __thiscall select_track_rule_lane_00417e10(StartupTrackRules *s) { return unit_0::select_track_rule_lane_00417e10(s); }

// --- From server_track_rule_mode.cpp ---
namespace unit_1 {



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
  store(self, 0x3f5c, static_cast<float>(race_clock_00509530()));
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
  const float coefficient = __builtin_bit_cast(float, 0x3c4b4aedu); // 006E8810
  const long double uniform =
      static_cast<long double>(main_track_rules::server_random_uniform_005f51c0(0));
  float delay = static_cast<float>(
      uniform * (static_cast<long double>(upper) - static_cast<long double>(lower)) +
      static_cast<long double>(lower));
  const auto rate = task_get_rate_005f7760();
  const long double scaled =
      static_cast<long double>(rate) *
      (static_cast<long double>(pit_speed_units_per_second_0074a0e8) *
       static_cast<long double>(coefficient));
  delay = static_cast<float>(static_cast<long double>(delay) - (scaled + scaled));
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
      ::nr2003::core::update_timed_rule_lane_00420680(cell(0x0086b908),
                                      load<Index>(cursor, 0x122e), 1);
      ::nr2003::core::update_timed_rule_lane_00420a10(cell(0x0086f900),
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
  return static_cast<long double>(track_length_0051692a()) *
             static_cast<long double>(length_scale) >
         static_cast<long double>(minimum_length);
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
} // namespace unit_1
inline void __thiscall publish_track_rule_mode_00417fd0(StartupTrackRules *s, std::int32_t m, std::uint8_t d) { unit_1::publish_track_rule_mode_00417fd0(s, m, d); }

// --- From server_track_rule_field.cpp ---
namespace unit_2 {



using Byte = std::uint8_t;
using Half = std::uint16_t;
using Word = std::uint32_t;
using Index = std::int32_t;
using core::binding_add_double;
using core::binding_compare_double;
using core::binding_compare_float;
using core::binding_load_double;
using core::binding_load_float;
using core::binding_store_double;
using core::binding_subtract_from_double;
using core::X87Order;

constexpr Word lane_count = 48;
constexpr Word model_stride = 0x2214;
constexpr Word segment_stride = 0x394;
constexpr Word mode_offset = 0x3f54;
constexpr Word phase_lap_offset = 0x3f60;
constexpr Word first_lane_offset = 0x43d3;
constexpr Word second_lane_offset = 0x43d7;
constexpr Word damage_baseline_offset = 0x3f65;
constexpr Word range_state_offset = 0x4333;
constexpr float unbounded_time = 999999.875f;
constexpr float long_interval = 900000.0f;
constexpr float start_distance =
    0.0f; // 0074A0D0, initialized zero with no stock writes.
constexpr double second = 1.0;
constexpr double zero = 0.0;
constexpr float zero_float = 0.0f;
constexpr float ten = 10.0f;

// Several stock objects and their timer/float fields are unaligned.
template <class T> struct [[gnu::packed, gnu::may_alias]] Field {
  T value;
};

template <class T>
const volatile Field<T> &field(const void *base, Word offset) {
  return *reinterpret_cast<const volatile Field<T> *>(
      static_cast<const Byte *>(base) + offset);
}

template <class T> T load(const void *base, Word offset) {
  return field<T>(base, offset).value;
}

template <class T> void store(void *base, Word offset, T value) {
  reinterpret_cast<volatile Field<T> *>(static_cast<Byte *>(base) + offset)
      ->value = value;
}

long double load_float(const void *base, Word offset) {
  return static_cast<long double>(load<float>(base, offset));
}

X87Order compare_float(long double left, const void *base, Word offset) {
  const long double right = static_cast<long double>(load<float>(base, offset));
  if (left > right)
    return X87Order::greater;
  if (left < right)
    return X87Order::less;
  if (left == right)
    return X87Order::equal;
  return X87Order::unordered;
}

long double subtract_double(long double left, const void *right) {
  return left - static_cast<long double>(load<double>(right, 0));
}

template <class R, class... Args>
R invoke(void *self, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return load<Method>(load<const void *>(self, 0), slot)(self, args...);
}

Byte *bytes(void *object) { return static_cast<Byte *>(object); }

Byte *state(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000);
}

Index signed_word(Word word) { return __builtin_bit_cast(Index, word); }
Index add(Index a, Index b) {
  return signed_word(static_cast<Word>(a) + static_cast<Word>(b));
}
Index subtract(Index a, Index b) {
  return signed_word(static_cast<Word>(a) - static_cast<Word>(b));
}

Index truncate(long double value) {
  return signed_word(static_cast<Word>(core::binding_truncate_integer(value)));
}

X87Order compare_extended(long double left, long double right) {
  if (left > right)
    return X87Order::greater;
  if (left < right)
    return X87Order::less;
  if (left == right)
    return X87Order::equal;
  return X87Order::unordered;
}

float round_float(long double value) {
  float rounded;
  core::binding_store_float(&rounded, value);
  return rounded;
}

float float_magnitude(float value) {
  return __builtin_bit_cast(float,
                            __builtin_bit_cast(Word, value) & 0x7fffffffu);
}

Byte *model(Index lane) {
  return reinterpret_cast<Byte *>(
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
      static_cast<Word>(lane) * model_stride); // 004F5480
}

Byte *selected_model() {
  return static_cast<Byte *>(
      static_cast<void *volatile &>(selected_model_0075fba8));
}

Index selected_lap() { return load<Index>(selected_model(), 0x1a8a); }

Index phase(StartupTrackRules *self) { return load<Index>(self, mode_offset); }

// 00543EF0 copies +0x24 to a dead scratch word before returning +0x20.
Index grid_lap() {
  const auto *const records = invoke<void *>(model_interface_005385c0(), 0x30);
  [[maybe_unused]] const auto scratch = load<Word>(records, 0x24);
  return load<Index>(records, 0x20);
}

Index model_interface_mode() {
  return load<Index>(model_interface_005385c0(), 0x127e);
} // 005393E0

bool damage_rule_enabled() {
  return (load<Word>(state(0x00beadf4), 0) & 0x100000) != 0;
}

Index first_ordered_lane(Index group) {
  return invoke<Index>(get_track_model_rules_00413e20(), 0x24, group);
}

bool has_order(const Byte *rules, Index lane) {
  const Word offset = 13u * static_cast<Word>(lane);
  return lane != -1 && load<Index>(rules, offset + 0x18c) != -1 &&
         load<Index>(rules, offset + 0x188) != -1;
}

bool has_order(Index lane) {
  return has_order(get_track_model_rules_00413e20(), lane);
}

bool model_progress_precedes(Index first, Index second_lane, float margin) {
  auto *const rules = get_track_model_rules_00413e20();
  auto *const trailing = model(second_lane);
  return invoke<Byte>(rules, 0x40, model(first), trailing, margin) != 0;
}

bool timer_unset(const Byte *timer) {
  return load<Word>(timer, 4) == 0 && load<Word>(timer, 8) == 0xbff00000u;
}

long double timer_now(Byte *timer) { return invoke<long double>(timer, 0); }

void clear_timer(Byte *timer) {
  store(timer, 4, Word{0});
  store(timer, 8, Word{0xbff00000});
}

long double time_remaining(Byte *timer) {
  if (timer_unset(timer))
    return -1.0L;
  if (binding_compare_double(timer_now(timer), timer + 4) == X87Order::greater)
    return 0.0L;
  return binding_subtract_from_double(timer_now(timer), timer + 4);
}

void start_timer(Byte *timer, double interval) {
  binding_store_double(timer + 4,
                       binding_add_double(timer_now(timer), &interval));
}

void start_timer(Byte *timer, float interval) {
  binding_store_double(timer + 4,
                       core::binding_add_float(timer_now(timer), interval));
}

// 004172E0: retain the separate 00534FC0, 00535020 and 00535040 pose checks.
bool pair_lane_valid_004172e0(StartupTrackRules *self, Index lane) {
  auto *const record = model(lane);
  if (!record)
    return false;
  const auto *const pose = load<const Byte *>(record, 0x5ae);
  constexpr float minimum_speed = 5.0f;
  if (!pose || binding_compare_float(load_float(pose, 0x44), minimum_speed) ==
                   X87Order::less)
    return false;
  const auto type = load<Index>(pose, 0x50);
  if (type != 3 && type != 5) {
    const auto *const refreshed = load<const Byte *>(model(lane), 0x5ae);
    if ((!refreshed || load<Index>(refreshed, 0x50) != 5) &&
        load<Index>(pose, 0x50) != 1)
      return false;
  }
  double deadline;
  binding_store_double(
      &deadline,
      binding_add_double(binding_load_double(bytes(self) + 0x45c + 8u * lane),
                         &second));
  if (binding_compare_double(race_clock_00509530(), &deadline) ==
      X87Order::greater)
    return false;
  // Only the +0x59B branch of 0052A6A0 is reached here.
  return !load<Byte>(record, 0x59b) ||
         !invoke<Byte>(load<void *>(record, 0x13a7), 0x28, record);
}

// 00420330 uses the actual paired startup flag and its own timer at +0xF7.
void update_pair_timer_00420330(Byte *rule, Index first, Index second_lane) {
  if (!load<Byte>(rule, 0xc4) || race_mode_005094c0() != 7 ||
      phase(track_session_rules_00415210()) != 7)
    return;
  const auto *session = bytes(track_session_rules_00415210());
  double reference;
  binding_store_double(&reference,
                       binding_load_double(session + 0x45c + 8u * second_lane));
  const auto now = race_clock_00509530();
  auto *const timer = rule + 0xf7;
  constexpr float pair_margin = __builtin_bit_cast(float, Word{0x4120cec4});
  if (compare_extended(
          binding_add_double(binding_load_double(&reference), &second), now) !=
          X87Order::greater ||
      load<Byte>(track_session_rules_00415210(), 0x4061u + first) ||
      first == -1 || second_lane == -1 || !model(first) ||
      !load<void *>(model(first), 0x5ae) || !model(second_lane) ||
      !load<void *>(model(second_lane), 0x5ae) ||
      (!model_progress_precedes(second_lane, first, pair_margin) &&
       has_order(second_lane))) {
    store(timer, 8, Word{0xbff00000});
    store(timer, 4, Word{0});
    return;
  }
  if (!timer_unset(timer) &&
      (binding_compare_double(timer_now(timer), timer + 4) ==
           X87Order::greater ||
       binding_compare_double(
           binding_subtract_from_double(timer_now(timer), timer + 4), &zero) ==
           X87Order::equal)) {
    const Word offset = 4 + 4u * second_lane;
    store(rule, offset, (load<Word>(rule, offset) & ~0xfu) | 3u);
    store(rule, offset,
          (load<Word>(rule, offset) & 0xffff000fu) | 0x10u); // 00534CF0
    const auto kind = invoke<Word>(rule, 0x30, static_cast<Word>(second_lane));
    store(rule, offset,
          (load<Word>(rule, offset) & ~0x20000u) | ((kind & 1u) << 17));
    store(timer, 8, Word{0xbff00000});
    store(timer, 4, Word{0});
  } else if (timer_unset(timer)) {
    start_timer(timer, second);
  }
}

// 0054AE50. Keep each quantized term in ST0 until its own 006C4B28.
Index damage_score_0054ae50(const void *damage) {
  Index result = 0;
  for (unsigned i = 0; i != 11; ++i)
    result += static_cast<Index>(packet_damage_level_00547ff0(damage, i));
  for (unsigned i = 0; i != 4; ++i)
    result += 2 * ((load<Half>(damage, 2) >> (2u * i)) & 3);
  const auto component = [](Index code, float scale) {
    constexpr float unit = 1.0f / 3.0f;
    return truncate(core::binding_multiply_float(
        core::binding_multiply_float(code, unit), scale));
  };
  const Index first = component(load<Half>(damage, 0) >> 14, 20.0f); // 00548420
  const Index second_term =
      component(load<Half>(damage, 2) >> 14, -20.0f); // 00548300
  const Index third =
      component((load<Half>(damage, 2) >> 12) & 3u, -10.0f); // 00548470
  return result + first - second_term - third;
}

Index model_damage_score(const Byte *row) {
  return damage_score_0054ae50(
      get_model_damage_00567120(load<Index>(row, 0x5b2)));
}

void adjust_damage_baselines_004184f0(StartupTrackRules *self,
                                      Index allowance) {
  if (allowance != -1)
    allowance =
        signed_word(static_cast<Word>(truncate(track_length_0051692a())) *
                    static_cast<Word>(allowance)) /
        100;
  for (Word lane = 0; lane < lane_count && allowance != 0; ++lane) {
    const auto *const row = model(static_cast<Index>(lane));
    if (!load<Byte>(row, 0x59a))
      continue;
    const auto score = model_damage_score(row);
    const Word offset = damage_baseline_offset + 4 * lane;
    if (allowance < 0) {
      store(self, offset, score);
      continue;
    }
    const auto baseline = load<Index>(self, offset);
    const auto increase = subtract(score, baseline);
    if (score > baseline && increase >= allowance) {
      store(self, offset, add(baseline, allowance));
      allowance = 0;
    } else {
      store(self, offset, score);
      if (score > baseline)
        allowance = subtract(allowance, increase);
    }
  }
}

void adjust_each_damage_baseline_00418590(StartupTrackRules *self,
                                          Index allowance) {
  for (Word lane = 0; lane < lane_count; ++lane) {
    const auto *const row = model(static_cast<Index>(lane));
    if (!load<Byte>(row, 0x59a))
      continue;
    const auto score = model_damage_score(row);
    const Word offset = damage_baseline_offset + 4 * lane;
    const auto baseline = load<Index>(self, offset);
    store(self, offset,
          score > baseline && subtract(score, baseline) >= allowance
              ? add(baseline, allowance)
              : score);
  }
}

bool excess_damage_004186c0(StartupTrackRules *self) {
  Index total = 0;
  Index maximum = 0;
  for (Word lane = 0; lane < lane_count; ++lane) {
    const auto *const row = model(static_cast<Index>(lane));
    if (!load<Byte>(row, 0x59a) || !load<Byte>(row, 0x1233))
      continue;
    const Index score = model_damage_score(row);
    const Word offset = damage_baseline_offset + 4 * lane;
    if (score < load<Index>(self, offset))
      store(self, offset, score);
    if (valid_model_range_0053a170(model_interface_005385c0(), lane)) {
      const auto *const interface = model_interface_005385c0();
      // 0053A240 copies two credit words to scratch before testing the byte.
      [[maybe_unused]] const auto low_credit =
          load<Word>(interface, 0x290f6 + 8 * lane);
      [[maybe_unused]] const auto high_credit =
          load<Word>(interface, 0x290fa + 8 * lane);
      if (!load<Byte>(interface, 0x290c6 + lane))
        store(self, offset, score);
    }
    const auto increase = subtract(score, load<Index>(self, offset));
    if (increase > maximum)
      maximum = increase;
    total = add(total, increase);
  }
  if (total > 50 || maximum > 10)
    return true;
  const auto lap = grid_lap();
  constexpr float metres_to_km = 0.001f;
  const auto track_km = round_float(
      core::binding_multiply_float(track_length_0051692a(), metres_to_km));
  const auto start_lap = load<Index>(self, 0x3f58);
  if (lap <= add(start_lap, 10))
    return false;
  // The stock roll is an odd 31-bit integer times 2^-31, exactly representable
  // in binary64.
  const auto roll = main_track_rules::server_random_uniform_005f51c0(0);
  constexpr float chance_per_lap_km = 2.0e-8f;
  const auto chance = core::binding_multiply_float(
      core::binding_multiply_float(subtract(lap, start_lap), track_km),
      chance_per_lap_km);
  return compare_extended(chance, roll) == X87Order::greater;
}

bool caution_gate_004185f0(StartupTrackRules *self, Byte &damage,
                           bool immediate) {
  const bool enabled = damage_rule_enabled();
  damage = 0;
  if (!enabled)
    return false;
  damage = excess_damage_004186c0(self);
  if (damage) {
    bool reset = immediate;
    if (!reset && binding_compare_float(load_float(self, 0x3f5c), zero_float) ==
                      X87Order::greater) {
      const auto now = race_clock_00509530();
      reset = compare_extended(load_float(self, 0x3f5c) + 300.0f, now) ==
              X87Order::less;
    }
    if (reset) {
      damage = 0;
      adjust_damage_baselines_004184f0(self, -1);
    }
  }
  const auto mask_offset =
      model_interface_mode() == 5 ? 0x9dcu : 0x9d8u; // 0053D530 / 0053D480
  return damage || load<Word>(race_interface_005385f0(), mask_offset) ||
         load<Byte>(self, 0x12b);
}

const Byte *range(Index index) {
  return track_range_directory_00bdae08 + 0xc +
         segment_stride * static_cast<Word>(index); // 00535D70
}

Index range_count() {
  return load<Index>(track_range_directory_00bdae08, 0);
} // 00535C70

float selected_speed() {
  const auto rate = task_get_rate_005f7760();
  return round_float(static_cast<long double>(rate) *
                     load<float>(selected_model(), 0x1872));
}

bool model_near_range_end_00418800(Index index) {
  auto &head = static_cast<void *volatile &>(active_model_head_00acba94);
  for (auto *record = bytes(head); record;) {
    const auto *const pose = load<const Byte *>(record, 0x5ae);
    const auto target = load<Word>(range(index), 0xf);
    const auto distance = round_float(
        track_pair_forward_wrap_005168ba(load<Word>(pose, 0x3c), target));
    if (has_order(load<Index>(record, 0x5b2))) {
      const auto type = load<Index>(pose, 0x50); // 00535000
      if (type != 2 && type != 4 && distance < 50.0f && distance > ten)
        return true;
    }
    auto *const link = load<Byte *>(record, 4);
    record = link ? link - 4 : nullptr;
    if (record == head)
      break;
  }
  return false;
}

bool is_unbounded_proposal(float proposed) {
  return binding_compare_float(binding_load_float(proposed), unbounded_time) ==
         X87Order::equal;
}

bool is_unbounded_remaining(float remaining) {
  return binding_compare_float(binding_load_float(remaining), long_interval) ==
         X87Order::greater;
}

bool range_timer_drifted(float proposed, float remaining,
                         bool unbounded_remaining) {
  constexpr float one = 1.0f;
  if (unbounded_remaining ||
      binding_compare_float(binding_load_float(remaining), one) !=
          X87Order::greater)
    return false;
  const auto difference = float_magnitude(round_float(
      core::binding_subtract_float(binding_load_float(proposed), remaining)));
  return binding_compare_float(binding_load_float(difference), one) ==
         X87Order::greater;
}

// 004188E0: keep an already-expired timer while a ranked model is approaching
// the range end.
void scan_range_ends_004188e0(StartupTrackRules *self) {
  for (Index index = 0; index < range_count(); ++index) {
    auto *const timer = bytes(self) + 0x85 + 12u * index;
    if ((game_server_model_mode_00509670(-1) == 3 && selected_lap() < 1) ||
        phase(self) == 7 ||
        (race_mode_005094c0() == 7 &&
         game_server_model_mode_00509670(-1) == 6)) {
      if (!timer_unset(timer))
        clear_timer(timer);
      continue;
    }
    const auto position = load<Word>(selected_model(), 0x186a);
    const auto speed = selected_speed();
    const auto target = load<Word>(range(index), 0xf);
    constexpr float minimum_speed = 1.0f;
    const bool moving =
        binding_compare_float(binding_load_float(speed), minimum_speed) ==
        X87Order::greater;
    const auto proposed =
        moving ? round_float(core::binding_divide_float(
                     track_pair_forward_wrap_005168ba(position, target), speed))
               : unbounded_time;
    const auto remaining = round_float(time_remaining(timer));
    const bool unbounded_proposal = is_unbounded_proposal(proposed);
    const bool unbounded_remaining = is_unbounded_remaining(remaining);
    if (timer_unset(timer) || unbounded_proposal != unbounded_remaining ||
        (binding_compare_float(binding_load_float(remaining), zero_float) ==
             X87Order::equal &&
         !model_near_range_end_00418800(index)) ||
        range_timer_drifted(proposed, remaining, unbounded_remaining)) {
      start_timer(timer, proposed);
    }
  }
}

// 00418B00 uses a separate deadline/state row and the corresponding 004FFA80
// pit record.
void scan_range_starts_00418b00(StartupTrackRules *self) {
  auto *const first_timer = bytes(self) + 0x9d;
  for (Index index = 0; index < range_count(); ++index) {
    auto *const timer = first_timer + 12u * index;
    const Word status_offset = range_state_offset + 4u * index;
    if (game_server_model_mode_00509670(-1) == 3) {
      constexpr double threshold = 900000.0;
      if (compare_extended(time_remaining(timer), threshold) == X87Order::less)
        start_timer(timer, static_cast<double>(unbounded_time));
      store(self, status_offset, Index{0});
      continue;
    }
    if (phase(self) == 7 || (race_mode_005094c0() == 7 &&
                             game_server_model_mode_00509670(-1) == 6)) {
      if (!timer_unset(timer))
        clear_timer(timer);
      store(self, status_offset, Index{2});
      continue;
    }
    const auto precise_remaining = time_remaining(timer);
    auto remaining = round_float(precise_remaining);
    const bool expired =
        binding_compare_float(precise_remaining, zero_float) == X87Order::equal;
    const bool unset = timer_unset(timer);
    const auto shift =
        index == 1 && compare_float(load_float(range(1), 0xb), range(0), 0xb) ==
                          X87Order::less
            ? 1
            : 0;
    const auto adjusted_mode = subtract(phase(self), shift);
    if (adjusted_mode <= 0) {
      constexpr float restart_below = 100.0f;
      if (unset || binding_compare_float(binding_load_float(remaining),
                                         restart_below) == X87Order::less)
        start_timer(timer, static_cast<double>(unbounded_time));
      store(self, status_offset, Index{0});
      continue;
    }
    if (adjusted_mode > 2) {
      if (!expired)
        binding_store_double(timer + 4, timer_now(timer));
      store(self, status_offset, Index{2});
      continue;
    }
    const bool waiting =
        !unset && binding_compare_float(binding_load_float(remaining),
                                        zero_float) != X87Order::greater;
    if (waiting) {
      const auto status = load<Index>(self, status_offset);
      if (status == 0) {
        store(self, status_offset,
              model_interface_mode() == 5 ? Index{2} : Index{1});
        continue;
      }
      if (status >= 2)
        continue;
    }
    const auto position = load<Word>(selected_model(), 0x186a);
    const auto speed = selected_speed();
    const auto *const pit_record = state(0x00b6e4f0) + 0x40u * index;
    constexpr float minimum_speed = 1.0f;
    const bool moving =
        binding_compare_float(binding_load_float(speed), minimum_speed) ==
        X87Order::greater;
    if (waiting && !moving)
      continue;
    const auto travel_time =
        moving ? core::binding_divide_float(
                     track_pair_forward_wrap_005168ba(
                         position,
                         __builtin_bit_cast(
                             Word, round_float(load_float(pit_record, 0x34)))),
                     speed)
               : unbounded_time;
    if (waiting) {
      constexpr float close_time = 3.0f;
      if (binding_compare_float(travel_time, close_time) == X87Order::less)
        store(self, status_offset, Index{2});
      continue;
    }
    const auto proposed = moving ? round_float(travel_time) : unbounded_time;
    const bool unbounded_proposal = !moving || is_unbounded_proposal(proposed);
    const bool unbounded_remaining = is_unbounded_remaining(remaining);
    bool replace =
        unset || unbounded_proposal != unbounded_remaining ||
        range_timer_drifted(proposed, remaining, unbounded_remaining);
    auto interval = proposed;
    if (replace)
      remaining = proposed;
    if (index > 0 &&
        compare_extended(remaining, time_remaining(first_timer)) ==
            X87Order::less &&
        remaining < ten) {
      interval = round_float(time_remaining(first_timer));
      replace = true;
    }
    if (replace)
      start_timer(timer, interval);
  }
}

// 00419030, 004190D0, 00419120 and 00419140: mode 6 release gates.
bool first_lane_clear_00419030() {
  if (first_ordered_lane(0) == -1 ||
      binding_compare_float(load_float(model(first_ordered_lane(0)), 0x186a),
                            start_distance) != X87Order::greater)
    return false;
  const auto selected = load<Index>(selected_model(), 0x5b2);
  auto *const lookup = get_track_model_rules_00413e20();
  auto *const comparison = get_track_model_rules_00413e20();
  auto *const trailing = model(selected);
  return invoke<Byte>(comparison, 0x40,
                      model(invoke<Index>(lookup, 0x24, Index{0})), trailing,
                      0.0f) != 0;
}

bool no_recent_other_lane_004190d0(StartupTrackRules *self) {
  constexpr double recent = 10.0;
  for (Word lane = 0; lane < lane_count; ++lane) {
    const auto now = race_clock_00509530();
    if (compare_extended(
            binding_add_double(
                binding_load_double(bytes(self) + 0x15c + 8 * lane), &recent),
            now) == X87Order::greater) {
      auto *const selected = selected_model();
      if (model(static_cast<Index>(lane)) != selected)
        return false;
    }
  }
  return true;
}

bool both_lanes_missing_00419120(StartupTrackRules *self) {
  return load<Index>(self, first_lane_offset) == -1 &&
         load<Index>(self, second_lane_offset) == -1;
}

bool lane_passed_boundary_00419140(StartupTrackRules *self) {
  auto lane = load<Index>(self, first_lane_offset);
  if (lane == -1)
    lane = load<Index>(self, second_lane_offset);
  if (lane == -1)
    return false;
  const auto length = track_length_0051692a();
  const auto boundary = load<float>(self, 0x43cf);
  return compare_track_path_range_0052edd0(load<float>(model(lane), 0x186a),
                                           boundary, length);
}

bool within_caution_advance() {
  if (model_interface_mode() != 5)
    return false;
  const auto *const selected = selected_model();
  const auto *const advance = state(0x00bdd2d0); // road_caution_advance_dlong
  return compare_float(load_float(selected, 0x186a), advance, 0) ==
             X87Order::greater &&
         compare_float(load_float(advance, 0) + 100.0f, selected, 0x186a) ==
             X87Order::greater;
}

void reenter_mode_four(StartupTrackRules *self) {
  store(self, phase_lap_offset, subtract(selected_lap(), 1));
  publish_track_rule_mode_00417fd0(self, 4, 0);
}

bool __thiscall track_rule_pair_valid_00417f50(StartupTrackRules *self) {
  const auto first = load<Index>(self, first_lane_offset);
  return first != -1 && has_order(first) &&
         load<Index>(self, second_lane_offset) != -1 &&
         pair_lane_valid_004172e0(self, first) &&
         pair_lane_valid_004172e0(self, load<Index>(self, second_lane_offset));
}

// Server 004191C0..0041963E; phase jump table at 00419640.
void __thiscall update_track_rule_field_004191c0(StartupTrackRules *self) {
  const auto lap = grid_lap();
  scan_range_ends_004188e0(self);
  scan_range_starts_00418b00(self);
  if (phase(self) != 7) {
    store(self, first_lane_offset, first_ordered_lane(0));
    store(self, second_lane_offset, first_ordered_lane(1));
  } else if (unit_2::track_rule_pair_valid_00417f50(self)) {
    const auto other = load<Index>(self, second_lane_offset);
    update_pair_timer_00420330(startup_flag_rule_0086d200,
                               load<Index>(self, first_lane_offset), other);
  } else {
    store(self, first_lane_offset, Index{-1});
    store(self, second_lane_offset, Index{-1});
  }

  Byte damage = 0;
  switch (phase(self)) {
  case 2:
    if (selected_lap() <= load<Index>(self, phase_lap_offset))
      return;
    if (caution_gate_004185f0(self, damage, true)) {
      store(self, phase_lap_offset,
            add(load<Index>(self, phase_lap_offset), 1));
    } else {
      publish_track_rule_mode_00417fd0(self, 3, 0);
      adjust_damage_baselines_004184f0(self, 50);
    }
    return;
  case 3:
  case 4:
    if (add(lap, 2) >= server_session_laps_00509510())
      return;
    if (selected_lap() > add(load<Index>(self, phase_lap_offset), 1)) {
      if (caution_gate_004185f0(self, damage, true)) {
        store(self, phase_lap_offset,
              add(load<Index>(self, phase_lap_offset), 1));
      } else {
        publish_track_rule_mode_00417fd0(self, 5, 0);
        adjust_damage_baselines_004184f0(self, 50);
      }
    } else if (within_caution_advance() &&
               !caution_gate_004185f0(self, damage, true)) {
      publish_track_rule_mode_00417fd0(self, 5, 0);
    }
    return;
  case 5: {
    const auto distance =
        static_cast<long double>(track_length_0051692a()) * 0.6f;
    auto lower = round_float(distance);
    if (binding_compare_float(distance, start_distance) == X87Order::greater)
      lower = start_distance;
    if (add(lap, 1) >= server_session_laps_00509510())
      return;
    if (caution_gate_004185f0(self, damage, true) && damage_rule_enabled()) {
      reenter_mode_four(self);
      return;
    }
    const auto *const selected = selected_model();
    if (binding_compare_float(load_float(selected, 0x186a), lower) ==
            X87Order::greater &&
        compare_float(static_cast<long double>(track_length_0051692a()) * 0.9f,
                      selected, 0x186a) == X87Order::greater) {
      publish_track_rule_mode_00417fd0(self, 6, 0);
    }
    return;
  }
  case 6: {
    if (add(lap, 1) >= server_session_laps_00509510())
      return;
    auto *const timer = bytes(self) + 0x49;
    const bool other_lanes_clear = no_recent_other_lane_004190d0(self);
    if (other_lanes_clear && timer_unset(timer)) {
      start_timer(timer, 2.0);
      return;
    }
    if (damage_rule_enabled()) {
      if (load<Word>(timer, 4) != 0)
        return;
      if (load<Word>(timer, 8) == 0xbff00000u &&
          (caution_gate_004185f0(self, damage, true) ||
           first_lane_clear_00419030() || both_lanes_missing_00419120(self))) {
        reenter_mode_four(self);
        return;
      }
    }
    if (timer_unset(timer) && lane_passed_boundary_00419140(self))
      start_timer(timer, 2.0);
    return;
  }
  case 7: {
    if (caution_gate_004185f0(self, damage, false)) {
      publish_track_rule_mode_00417fd0(self, 0, damage);
      return;
    }
    auto *const timestamp = bytes(self) + 0x43df;
    if (binding_compare_double(
            subtract_double(race_clock_00509530(), timestamp), &second) ==
        X87Order::greater) {
      double elapsed;
      binding_store_double(&elapsed,
                           subtract_double(race_clock_00509530(), timestamp));
      const auto allowance = truncate(crt_floor_006c4b4f(elapsed));
      binding_store_double(timestamp, binding_add_double(allowance, timestamp));
      adjust_each_damage_baseline_00418590(self, allowance);
    }
    return;
  }
  }
}
} // namespace unit_2
inline bool __thiscall track_rule_pair_valid_00417f50(StartupTrackRules *s) { return unit_2::track_rule_pair_valid_00417f50(s); }
inline void __thiscall update_track_rule_field_004191c0(StartupTrackRules *s) { unit_2::update_track_rule_field_004191c0(s); }

// --- From server_track_rule_lane_restore.cpp ---
namespace unit_3 {


using Byte = std::uint8_t;
using Index = std::int32_t;
using Word = std::uint32_t;
using core::X87Order;
constexpr Index missing = -1;
constexpr Index model_count = 48;
constexpr Word group_offset = 0x188;
constexpr Word position_offset = 0x18c;

#pragma pack(push, 1)
struct ModelRule {
  const void *const *methods;
  Index group;
  Index position;
  Byte pinned;
};
template <class T> struct PackedField {
  T value;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ModelRule) == 13 && offsetof(ModelRule, pinned) == 12), "");

template <class T>
volatile PackedField<T> &live_field(const void *obj, Word offset) {
  return *reinterpret_cast<volatile PackedField<T> *>(
      reinterpret_cast<std::uintptr_t>(obj) + offset);
}

template <class T> T load(const void *obj, Word offset = 0) {
  T value;
  std::memcpy(&value, static_cast<const Byte *>(obj) + offset, sizeof value);
  return value;
}

template <class T> void store(void *obj, Word offset, T value) {
  std::memcpy(static_cast<Byte *>(obj) + offset, &value, sizeof value);
}

template <class R, class... Args>
R invoke(void *receiver, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return load<Method>(load<void *>(receiver), slot)(receiver, args...);
}

Byte *model_row(Index lane) { // 004F5480: unchecked signed index.
  return reinterpret_cast<Byte *>(
      reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
      static_cast<Word>(lane) * 0x2214u);
}

Byte *next_model(const Byte *row) {
  auto *const link = load<Byte *>(row, 4);
  return link ? link - 4 : nullptr;
}

const void *point(const Byte *row) { return load<const void *>(row, 0x5ae); }

X87Order compare_progress(const void *left, const void *right) {
  const auto &a = *reinterpret_cast<const volatile float *>(
      static_cast<const Byte *>(left) + 0x3c);
  const auto &b = *reinterpret_cast<const volatile float *>(
      static_cast<const Byte *>(right) + 0x3c);
  return core::binding_compare_float(core::binding_load_float(a), b);
}

bool assigned(Index lane) {
  const auto *const rules = get_track_model_rules_00413e20();
  const Word offset = 13u * lane;
  return lane != missing &&
         live_field<Index>(rules, position_offset + offset).value != missing &&
         live_field<Index>(rules, group_offset + offset).value != missing;
}

Index rule_coordinate(Index lane, Word offset) {
  const auto *const rules = get_track_model_rules_00413e20();
  return lane >= 0 && lane < model_count
             ? live_field<Index>(rules, offset + 13u * lane).value
             : missing;
}

Index grid_model(const Byte *rules, Index position, Index group) {
  return load<Index>(rules, 4u + 8u * position + 4u * group);
}

Index model_lap(Index lane) {
  const auto *const records =
      invoke<const StartupLapRecords *>(model_interface_005385c0(), 0x30);
  return lap_count_00543ed0(records, lane);
}

Index choose_group(Index lane) {
  if (game_server_model_mode_00509670(-1) == 3) {
    // 00539390 returns the address of the model interface's embedded grid
    // entries.
    const auto *const entries =
        reinterpret_cast<const Byte *>(model_interface_005385c0()) + 0x106c;
    return invoke<Index>(get_track_model_rules_00413e20(), 0x18, entries, lane);
  }
  const auto leader = load<Index>(server_session_interface_005385d0(), 0x2c);
  const auto leader_lap = model_lap(leader);
  auto lap = model_lap(lane);
  if (leader != missing && point(model_row(leader)) &&
      compare_progress(point(model_row(leader)), point(model_row(lane))) ==
          X87Order::less) {
    lap = static_cast<Index>(static_cast<Word>(lap) + 1u);
  }
  return load<Index>(get_track_model_rules_00413e20(), 0x3f4) != 1 &&
                 lap < leader_lap
             ? 1
             : 0;
}

Index append_position(Index group) {
  const auto *const rules = get_track_model_rules_00413e20();
  if (group >= load<Index>(rules, 0x3f4))
    return missing;
  for (Index pos = model_count - 1; pos >= 0; --pos)
    if (grid_model(rules, pos, group) != missing)
      return pos + 1;
  return 0;
}

Index find_position(StartupTrackRules *self, Byte *target, Index group) {
  Byte occupied[model_count]{};
  for (auto *row = next_model(target); row != target; row = next_model(row)) {
    const auto lane = load<Index>(row, 0x5b2);
    if (assigned(lane) && rule_coordinate(lane, group_offset) == group &&
        invoke<Byte>(get_track_model_rules_00413e20(), 0x40, row, target,
                     0.0f)) {
      occupied[rule_coordinate(lane, position_offset)] = 1;
    }
  }
  Index candidate = missing;
  for (Index pos = 0; pos < model_count; ++pos) {
    if (occupied[pos]) {
      candidate = missing;
      continue;
    }
    const auto *const rules = get_track_model_rules_00413e20();
    const auto lane = group >= 0 && group < load<Index>(rules, 0x3f4)
                          ? grid_model(rules, pos, group)
                          : missing;
    if (lane == missing)
      return candidate >= 0 ? candidate : pos;
    if (!load<Byte>(self, 0x4061u + lane) && load<void *>(model_row(lane), 4))
      return pos;
    candidate = pos;
  }
  return candidate;
}

// Server 00416860: thiscall, three stack arguments; lane is read after the
// first getter.
void __thiscall place_track_rule_lane_00416860(StartupTrackRules *self,
                                               Index lane, Index group,
                                               Index position) {
  ModelRule descriptor;
  volatile ModelRule &rule = descriptor;
  rule.methods = track_model_rule_methods_006ebb64;
  rule.pinned = 0;
  rule.position = position;
  rule.group = group;

  auto *const window = get_track_model_rules_00413e20();
  const Index lane_index = static_cast<const volatile Index &>(lane);
  rule.pinned = invoke<Byte>(window, 0x28, lane_index);
  auto *const placement_window = get_track_model_rules_00413e20();
  invoke<void>(placement_window, 0x14, lane_index, &descriptor);

  auto *const flags = reinterpret_cast<volatile Byte *>(
      reinterpret_cast<std::uintptr_t>(self) + static_cast<Word>(lane_index));
  flags[0x3ef0] = 0;
  flags[0x3f20] = 0;
}

// Server 00416EA0: cdecl, one stack argument and no receiver.
void __cdecl rotate_track_rule_lane_00416ea0(Index lane_home) {
  const auto *const coordinates = get_track_model_rules_00413e20();
  const Index lane = static_cast<const volatile Index &>(lane_home);
  const bool valid = lane >= 0 && lane < model_count;
  const Word offset = 0x184u + 13u * static_cast<Word>(lane);
  const Index position =
      valid ? reinterpret_cast<const volatile ModelRule *>(coordinates + offset)
                  ->position
            : missing;
  const auto *const groups = get_track_model_rules_00413e20();
  const Index group =
      valid
          ? reinterpret_cast<const volatile ModelRule *>(groups + offset)->group
          : missing;
  if (position < 0)
    return;

  Word remaining = static_cast<Word>(position) + 1u;
  do {
    const auto *const head_window = get_track_model_rules_00413e20();
    const Index head = group >= 0 && group < load<Index>(head_window, 0x3f4)
                           ? grid_model(head_window, 0, group)
                           : missing;
    const Index tail = append_position(0);
    auto *const placement_window = get_track_model_rules_00413e20();

    ModelRule descriptor;
    volatile ModelRule &scratch = descriptor;
    scratch.methods = track_model_rule_methods_006ebb64;
    scratch.position = tail;
    const auto *const row = reinterpret_cast<const volatile ModelRule *>(
        reinterpret_cast<std::uintptr_t>(placement_window) + 0x184u +
        13u * static_cast<Word>(head));
    const Index head_group = row->group;
    scratch.pinned = row->pinned;
    scratch.group = head_group;
    invoke<void>(placement_window, 0x14, head, &descriptor);
    --remaining;
    scratch.methods = track_model_rule_base_methods_006ebb6c;
  } while (remaining != 0);
}

// Server 00416F90: thiscall, one stack argument; comparisons use stock x87
// ordering.
void __thiscall restore_track_rule_lane_00416f90(StartupTrackRules *self,
                                                 Index lane) {
  const auto *const selected =
      static_cast<void *volatile &>(selected_model_0075fba8);
  const auto selected_lane = load<Index>(selected, 0x5b2);
  auto *const target = model_row(lane);
  ModelRule rule{track_model_rule_methods_006ebb64, missing, missing, 0};
  rule.pinned = invoke<Byte>(get_track_model_rules_00413e20(), 0x28, lane);
  rule.group = choose_group(lane);

  Index baseline = 0;
  if (assigned(selected_lane)) {
    const auto ordering = compare_progress(
        point(target), point(static_cast<const Byte *>(selected)));
    baseline =
        static_cast<Index>(static_cast<Word>(load<Index>(selected, 0x1a8a)) -
                           (ordering == X87Order::greater ? 1u : 0u));
  }
  if (load<Index>(target, 0x1a8a) > baseline) {
    rule.position = append_position(rule.group);
  } else {
    store(target, 0x1a8a, baseline);
    rule.position = find_position(self, target, rule.group);
  }
  invoke<void>(get_track_model_rules_00413e20(), 0x14, lane, &rule);
  store(self, 0x3ef0u + lane, Byte{0});
  store(self, 0x3f20u + lane, Byte{0});
}

// Server 00416940: thiscall, one stack argument.
void __thiscall complete_track_rule_lane_00416940(StartupTrackRules *self,
                                                  Index lane_home) {
  const Index race_mode = race_mode_005094c0();
  const Index lane = static_cast<const volatile Index &>(lane_home);
  const auto field = [self](Word offset) {
    return reinterpret_cast<volatile Byte *>(
        reinterpret_cast<std::uintptr_t>(self) + offset);
  };
  const auto selected = []() {
    return static_cast<void *volatile &>(selected_model_0075fba8);
  };
  const auto adjust_count = [lane](Word delta) {
    auto &count = live_field<Word>(model_row(lane), 0x1a8a);
    count.value = count.value + delta;
  };

  if (!(race_mode == 7 &&
        (game_server_model_mode_00509670(missing) == 4 ||
         (game_server_model_mode_00509670(missing) == 5 &&
          static_cast<Byte>(query_session_lane_0053b1b0(
              server_session_interface_005385d0(), nullptr, lane)))))) {
    if (race_mode_005094c0() != 7)
      return;
    const bool remove_mode = live_field<Index>(self, 0x3f54).value == 7;
    if (!remove_mode && game_server_model_mode_00509670(missing) == 3)
      adjust_count(1);
    if (game_server_model_mode_00509670(missing) != 5 || *field(0x4025u + lane))
      return;
    if (!remove_mode) {
      adjust_count(1);
      if (live_field<Byte>(model_row(lane), 0x1233).value) {
        ::nr2003::core::update_timed_rule_lane_00420680(startup_flag_rule_0086b908, lane, 1);
        ::nr2003::core::update_timed_rule_lane_00420a10(startup_flag_rule_0086f900, lane, 1);
      }
    }
    *field(0x4025u + lane) = 1;
    return;
  }

  const Index initial_mode = live_field<Index>(self, 0x3f54).value;
  if (initial_mode == 7) {
    if (assigned(lane)) {
      invoke<void>(get_track_model_rules_00413e20(), 0x10, lane);
      live_field<Word>(model_row(lane), 0x1a8a).value = 0;
    }
    return;
  }

  adjust_count(1);
  const Index selected_lane = live_field<Index>(selected(), 0x5b2).value;
  if (excludes_pit_pose_00535000(
          live_field<const void *>(model_row(lane), 0x5ae).value)) {
    if (model_row(lane) != selected() && initial_mode == 0)
      adjust_count(Word{0} - 1u);
  } else {
    const Index lap = model_lap(lane);
    const auto rotate_if_ahead = [&]() {
      const Index position = rule_coordinate(lane, position_offset);
      const Index selected_position =
          rule_coordinate(selected_lane, position_offset);
      if (position >= selected_position)
        return false;
      rotate_track_rule_lane_00416ea0(lane);
      return true;
    };
    const auto record_lap_flag = [&]() {
      *field(0x433bu + lane) = lap >= live_field<Index>(self, 0x436b).value;
    };
    if (assigned(lane) && assigned(selected_lane) && rotate_if_ahead())
      record_lap_flag();

    switch (live_field<Index>(self, 0x3f54).value) {
    case 0:
      if (lane == selected_lane)
        break;
      if (lane != live_field<Index>(server_session_interface_005385d0(), 0x28)
                      .value &&
          !*field(0xfbu + lane)) {
        adjust_count(Word{0} - 1u);
        place_track_rule_lane_00416860(self, lane, 0, append_position(0));
        *field(0x433bu + lane) = 0;
      } else {
        live_field<Index>(self, 0x436b).value = lap;
        publish_track_rule_mode_00417fd0(self, 1, 0);
        if (assigned(lane)) {
          place_track_rule_lane_00416860(
              self, selected_lane, 0, rule_coordinate(lane, position_offset));
        } else {
          place_track_rule_lane_00416860(self, selected_lane, 0,
                                         append_position(0));
          place_track_rule_lane_00416860(self, lane, 0, append_position(0));
        }
        *field(0x433bu + lane) = 1;
      }
      break;
    case 1:
      if (lane == selected_lane &&
          live_field<Index>(selected(), 0x1a8a).value > 0) {
        if (track_rule_completion_ready_004168d0(self)) {
          auto &remaining = live_field<Word>(self, 0x3f60);
          remaining.value = remaining.value - 1u;
          publish_track_rule_mode_00417fd0(self, 3, 0);
        } else {
          publish_track_rule_mode_00417fd0(self, 2, 0);
        }
      }
      if (!assigned(lane)) {
        restore_track_rule_lane_00416f90(self, lane);
        rotate_if_ahead();
      }
      record_lap_flag();
      break;
    default:
      if (!assigned(lane))
        restore_track_rule_lane_00416f90(self, lane);
      break;
    }
  }
  if (model_row(lane) != selected())
    *field(0xfbu + lane) = 1;
}

// Server 0041ADE0: ignores the session receiver and forwards the lane to the
// track-session rules object.
void __thiscall complete_session_lane_0041ade0(StartupSession *, Index lane) {
  complete_track_rule_lane_00416940(track_session_rules_00415210(), lane);
}
} // namespace unit_3
inline void __thiscall restore_track_rule_lane_00416f90(StartupTrackRules *s, std::int32_t l) { unit_3::restore_track_rule_lane_00416f90(s, l); }
inline void __thiscall complete_track_rule_lane_00416940(StartupTrackRules *s, std::int32_t l) { unit_3::complete_track_rule_lane_00416940(s, l); }
inline void __thiscall complete_session_lane_0041ade0(StartupSession *s, std::int32_t l) { unit_3::complete_session_lane_0041ade0(s, l); }

// --- From server_track_rule_finalize.cpp ---
namespace unit_4 {


// Server 00542F50 keeps the REP count in DWORDs.
void __thiscall
clear_grid_row_00542f50(network::RecordedGridView *grid, std::uint32_t) {
  using Word = std::uint32_t;
  const auto object = reinterpret_cast<std::uintptr_t>(grid);
  const Word columns =
      network::recording_word(reinterpret_cast<const void *>(object + 4u));
  const Word output =
      network::recording_word(reinterpret_cast<const void *>(object + 0xcu));
  const auto *const row_home =
      static_cast<const volatile Word *>(_AddressOfReturnAddress()) + 1;
  const Word destination = output + 4u * (columns * *row_home);
  __stosd(reinterpret_cast<unsigned long *>(destination), 0, columns);
  grid->reset_00544240();
  grid->recompute_005442c0();
}

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

template <class T> T load(const void *object, Word offset = 0) {
  T value;
  std::memcpy(&value, static_cast<const Byte *>(object) + offset, sizeof value);
  return value;
}

template <class T> void store(void *object, Word offset, T value) {
  std::memcpy(static_cast<Byte *>(object) + offset, &value, sizeof value);
}

template <class R, class... Args>
R invoke(void *receiver, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return load<Method>(load<void *>(receiver), slot)(receiver, args...);
}

void *model_row(Word lane) {
  return rule_model_records_00acbaa0 + 0x2214u * lane;
}

// 00534A50/AB0/B10 differ only in the per-rule predicate slot.
bool any_active_rule(StartupFlagFields *flags, Word slot, Word lane) {
  for (Int i = 0; i < load<Int>(flags, 8); ++i) {
    auto *const rule = load<void **>(flags, 4)[i];
    if (load<Byte>(rule, 0xc4) && invoke<Byte>(rule, slot, lane))
      return true;
  }
  return false;
}

Int model_lap(Word lane) {
  auto *const grid = invoke<void *>(model_interface_005385c0(), 0x30);
  return load<Int>(load<void *>(grid, 0x10), 16u * lane);
}

void clear_penalty_grid_row(Word lane) {
  // Server 0053B050 forwards the lane with [session+0x24] as the grid.
  auto *const grid = load<network::RecordedGridView *>(
      server_session_interface_005385d0(), 0x24);
  clear_grid_row_00542f50(grid, lane);
}

void stamp(StartupTrackRules *self, Word offset) {
  store(self, offset, static_cast<double>(race_clock_00509530()));
}

long double xyz_squared(const void *point, Word offset) {
  const long double x = load<float>(point, offset);
  const long double y = load<float>(point, offset + 4);
  const long double z = load<float>(point, offset + 8);
  return (x * x + y * y) + z * z;
}

// Server 0053D120, called before the phase dispatch in 004157A0.
void __thiscall refresh_track_rule_models_0053d120(StartupTrackRules *self) {
  invoke<void>(model_reset_interface_00bdaa48, 8);
  for (Word lane = 0; lane < 48; ++lane) {
    const void *const row = model_row(lane);
    if (!load<Word>(row, 4))
      continue;
    store(self, 0x12c + lane, Byte{1});
    stamp(self, 0x15c + lane * 8);
    const void *const point = load<void *>(row, 0x5ae);
    if (!point)
      continue;
    const float speed_squared = static_cast<float>(xyz_squared(point, 0x0c));
    if (speed_squared > 6.0f)
      stamp(self, 0x2dc + lane * 8);

    const bool crossing = select_directional_rule_range_005360d0(
        track_range_directory_00bdae08, point, nullptr);
    if (!load<Byte>(self, 0x8dc + lane) && crossing) {
      const Word settings =
          load<Word>(server_zero_state_00760000, 0x00beadf4 - 0x00760000);
      const Byte previous = load<Byte>(self, 0xcb + lane);
      store(self, 0xcb + lane,
            static_cast<Byte>((settings & 0x100000) &&
                                      (load<std::uint16_t>(self, 0xc9) & 0x108)
                                  ? previous & 0xfb
                                  : previous | 4));
    }
    store(self, 0x8dc + lane, static_cast<Byte>(crossing));
    if (load<float>(point, 0x78) < 0.0f)
      continue;
    const long double angular_limit =
        static_cast<long double>(0x1.1df472p-6f) * 240.0f;
    if (angular_limit * angular_limit < xyz_squared(point, 0x8c))
      continue;
    if (load<float>(point, 0x44) > 6.705) {
      const auto product = [point](Word a, Word b) {
        return static_cast<long double>(load<float>(point, a)) *
               load<float>(point, b);
      };
      const long double dot =
          (product(0x70, 0x14) + product(0x10, 0x64)) + product(0xc, 0x58);
      if (dot / std::sqrt(static_cast<long double>(speed_squared)) < 0.71f)
        continue;
    }
    stamp(self, 0x45c + lane * 8);
  }
  for (Word lane = 0; lane < 48; ++lane) {
    const Word flags = 0xcb + lane;
    store(self, flags, static_cast<Byte>(load<Byte>(self, flags) & 4));
    const void *const row = model_row(lane);
    if (!load<Byte>(row, 0x59a))
      continue;
    if (any_active_rule(model_reset_interface_00bdaa48, 0x28, lane)) {
      store(self, flags, static_cast<Byte>(load<Byte>(self, flags) | 2));
      if (query_session_lane_0053b1b0(server_session_interface_005385d0(),
                                      nullptr, lane))
        store(server_session_interface_005385d0(), 0x308 + lane, Byte{0});
      if (model_lap(lane) > -1 &&
          any_active_rule(model_reset_interface_00bdaa48, 0x2c, lane))
        clear_penalty_grid_row(lane);
    } else if (load<Byte>(row, 0x59a) &&
               any_active_rule(model_reset_interface_00bdaa48, 0x30, lane)) {
      store(self, flags, static_cast<Byte>(load<Byte>(self, flags) | 1));
    }
  }
  if (load<std::uint64_t>(self, 0xb5) == 0x412e847fc0000000ULL &&
      game_server_model_mode_00509670(-1) == 3)
    stamp(self, 0xb5);
}

const void *model_point(const void *row) {
  return load<const void *>(row, 0x5ae);
}

bool lane_can_release_004172e0(const StartupTrackRules *self, Word lane) {
  auto *const row = model_row(lane);
  const auto *const point = model_point(row);
  if (!point || load<float>(point, 0x44) < 5.0f)
    return false;
  const Word kind = load<Word>(point, 0x50);
  if (kind != 3 && kind != 5 && kind != 1)
    return false;
  const double time_limit = static_cast<double>(
      static_cast<long double>(load<double>(self, 0x45c + lane * 8)) + 1.0L);
  if (race_clock_00509530() > time_limit)
    return false;
  return !load<Byte>(row, 0x59b) ||
         !invoke<Byte>(load<void *>(row, 0x13a7), 0x28, row);
}
void *first_active_model() {
  return static_cast<void *volatile &>(active_model_head_00acba94);
}

void *next_active_model(void *model) {
  const auto link = load<std::uintptr_t>(model, 4);
  auto *const next = reinterpret_cast<void *>(link ? link - 4 : 0);
  return next == first_active_model() ? nullptr : next;
}

Word point_kind(Int lane) {
  const auto *const point = load<const void *>(model_row(lane), 0x5ae);
  return point ? load<Word>(point, 0x50) : 0;
}

bool ordinary_track_point(Int lane) {
  const Word kind = point_kind(lane);
  return kind == 2 || kind == 4;
}

bool lane_has_rule_positions(Int lane) {
  const auto *const rules = get_track_model_rules_00413e20();
  return lane != -1 && load<Int>(rules, 0x18c + 13u * lane) != -1 &&
         load<Int>(rules, 0x188 + 13u * lane) != -1;
}

bool finalizer_allows_lane(const StartupTrackRules *self, Int lane) {
  return game_server_model_mode_00509670(-1) == 4 ||
         (game_server_model_mode_00509670(-1) == 3 &&
          !load<Byte>(self, 0x4301 + lane));
}

void *finalizer_timer(StartupTrackRules *self, Int lane) {
  return reinterpret_cast<Byte *>(self) + 0x4091 + 12u * lane;
}

void set_finalizer_lane(StartupTrackRules *self, Int lane, Byte state) {
  store(self, 0x4061 + lane, state);
  store(finalizer_timer(self, lane), 4, -1.0);
}

float live_lane_speed_scale() {
  return static_cast<float>(static_cast<long double>(task_get_rate_005f7760()) *
                            60.0f * 0x1.9695dap-7f);
}

Int lane_position(Int lane, Word offset) {
  const auto *const rules = get_track_model_rules_00413e20();
  return lane >= 0 && lane < 48 ? load<Int>(rules, offset + 13u * lane) : -1;
}

Int lane_before(Int rank, Int group) {
  return invoke<Int>(get_track_model_rules_00413e20(), 0x1c, rank, group);
}

bool lane_pair_matches(void *first, void *second, float distance) {
  return invoke<Byte>(get_track_model_rules_00413e20(), 0x40, first, second,
                      distance) != 0;
}

void *selected_model() {
  return static_cast<void *volatile &>(selected_model_0075fba8);
}

void arm_finalizer_timer(void *timer, long double duration) {
  if (load<std::uint64_t>(timer, 4) == 0xbff0000000000000ULL)
    store(timer, 4,
          static_cast<double>(invoke<long double>(timer, 0) + duration));
}

// Server 004173B0.
void __thiscall advance_track_rule_lane_004173b0(StartupTrackRules *self,
                                                 Int lane) {
  auto *const row = model_row(lane);
  const long double threshold =
      static_cast<long double>(live_lane_speed_scale()) * 0x1.419d88p2f;
  if (!lane_has_rule_positions(lane)) {
    store(self, 0x4061 + lane, Byte{1});
    return;
  }
  const Int rank = lane_position(lane, 0x18c);
  const Int group = lane_position(lane, 0x188);
  const Int previous = lane_before(rank, group);
  auto *const timer = finalizer_timer(self, lane);
  if (previous == -1) {
    if (load<Byte>(self, 0x4301 + lane) ||
        (lane_can_release_004172e0(self, lane) &&
         !(threshold > load<float>(model_point(row), 0x44))))
      store(timer, 4, -1.0);
    else
      arm_finalizer_timer(timer, 4.0L);
    return;
  }

  auto *const other = model_row(previous);
  if (!model_point(other) || !lane_pair_matches(other, row, 22.5f) ||
      !(threshold < load<float>(model_point(other), 0x44)) ||
      !(threshold > load<float>(model_point(row), 0x44))) {
    if (lane_can_release_004172e0(self, lane) &&
        (!lane_pair_matches(row, selected_model(), 0.0f) ||
         load<Int>(self, 0x3f54) == 1)) {
      store(timer, 4, -1.0);
      return;
    }
  }
  if (load<std::uint64_t>(timer, 4) == 0xbff0000000000000ULL)
    arm_finalizer_timer(timer, point_kind(lane) == 5 ? 4.0L : 2.0L);
}

// Server 00417640.
void __thiscall reconcile_track_rule_lane_00417640(StartupTrackRules *self,
                                                   Int lane) {
  auto *const row = model_row(lane);
  const float speed_scale = live_lane_speed_scale();
  const Int rank = lane_position(lane, 0x18c);
  const Int group = lane_position(lane, 0x188);
  const Int previous = lane_before(rank, group);
  const auto *rules = get_track_model_rules_00413e20();
  const Int peer = group >= 0 && group < load<Int>(rules, 0x3f4)
                       ? load<Int>(rules, 0xc + 4u * (group + 2u * rank))
                       : -1;
  rules = get_track_model_rules_00413e20();
  Int occupied = -1;
  if (group < load<Int>(rules, 0x3f4)) {
    occupied = 48;
    while (occupied > 0 &&
           load<Int>(rules, 0x4 + 4u * group + 8u * (occupied - 1)) == -1)
      --occupied;
  }
  if (rank == occupied)
    store(self, 0x4061 + lane, Byte{0});

  if (rank == 0 || previous == -1 ||
      previous == load<Int>(selected_model(), 0x5b2)) {
    if (lane_can_release_004172e0(self, lane) &&
        static_cast<long double>(speed_scale) * 0.75L <
            load<float>(model_point(row), 0x44) &&
        !lane_pair_matches(row, selected_model(), 0.0f))
      store(self, 0x4061 + lane, Byte{0});
    return;
  }

  if (load<Int>(self, 0x3f54) >= 6 || peer == -1 ||
      !lane_can_release_004172e0(self, lane))
    return;
  const auto *const point = model_point(row);
  const auto *const preceding = model_point(model_row(previous));
  if (!point || !preceding ||
      !(static_cast<long double>(load<float>(preceding, 0x44)) * 0.75L <
        load<float>(point, 0x44)))
    return;
  auto *const alongside = model_row(peer);
  if (model_point(alongside) && lane_pair_matches(row, alongside, 0.0f) &&
      !lane_pair_matches(row, selected_model(), 0.0f))
    store(self, 0x4061 + lane, Byte{0});
}

// Server 00417940: race-mode lane reconciliation after rule dispatch.
void __thiscall finalize_track_rule_tick_00417940(StartupTrackRules *self) {
  if (race_mode_005094c0() != 7 || load<Int>(self, 0x3f54) == 7)
    return;

  for (auto *car = first_active_model(); car; car = next_active_model(car)) {
    const Int lane = load<Int>(car, 0x5b2);
    if (game_server_model_mode_00509670(-1) == 3 &&
        load<Byte>(self, 0x4301 + lane) && point_kind(lane) != 5 &&
        !ordinary_track_point(lane))
      store(self, 0x4301 + lane, Byte{0});
  }

  if (game_server_model_mode_00509670(-1) != 4) {
    if (game_server_model_mode_00509670(-1) != 3)
      return;
    const double start = load<double>(race_interface_005385f0(), 0xb5);
    if (!(static_cast<long double>(start) + 10.0L < race_clock_00509530()))
      return;
  }

  Byte seen[48]{};
  for (auto *car = first_active_model(); car; car = next_active_model(car)) {
    const Int lane = load<Int>(car, 0x5b2);
    seen[lane] = 1;
    if (lane ==
        load<Int>(static_cast<void *volatile &>(selected_model_0075fba8),
                  0x5b2)) {
      store(self, 0x4061 + lane, Byte{0});
      continue;
    }

    if (ordinary_track_point(lane) ||
        (load<Byte>(self, 0x3f20 + lane) && load<Byte>(self, 0x3ef0 + lane))) {
      if (load<Byte>(self, 0x3f20 + lane) && ordinary_track_point(lane))
        store(self, 0x3f20 + lane, Byte{0});
      if (!lane_has_rule_positions(lane) || !finalizer_allows_lane(self, lane))
        continue;
      ::nr2003::core::update_timed_rule_lane_00420680(
          server_zero_state_00760000 + (0x86b908 - 0x760000), lane, 1);
      ::nr2003::core::update_timed_rule_lane_00420a10(
          server_zero_state_00760000 + (0x86f900 - 0x760000), lane, 1);
      invoke<void>(get_track_model_rules_00413e20(), 0x10, lane);
      set_finalizer_lane(self, lane, 0);
      store(self, 0x42d1 + lane, Byte{0});
      continue;
    }

    if (point_kind(lane) != 5)
      store(self, 0x42d1 + lane, Byte{1});
    if (point_kind(lane) == 5 && load<Byte>(self, 0x42d1 + lane) &&
        lane_has_rule_positions(lane) && finalizer_allows_lane(self, lane))
      set_finalizer_lane(self, lane, 1);

    if (!load<Byte>(self, 0x4061 + lane)) {
      const Int phase = load<Int>(self, 0x3f54);
      if ((phase < 0 || phase > 1 || load<Byte>(self, 0xfb + lane)) &&
          !lane_has_rule_positions(lane))
        restore_track_rule_lane_00416f90(self, lane);
      if (lane_has_rule_positions(lane))
        advance_track_rule_lane_004173b0(self, lane);
    } else if (lane_has_rule_positions(lane) &&
               (point_kind(lane) != 5 || !load<Byte>(self, 0x42d1 + lane))) {
      reconcile_track_rule_lane_00417640(self, lane);
    }

    if (!load<Byte>(self, 0x4061 + lane)) {
      auto *const timer = finalizer_timer(self, lane);
      if (load<std::uint64_t>(timer, 4) != 0xbff0000000000000ULL) {
        const long double first_now = invoke<long double>(timer, 0);
        if (first_now > load<double>(timer, 4)) {
          set_finalizer_lane(self, lane, 1);
        } else {
          const long double second_now = invoke<long double>(timer, 0);
          if (static_cast<long double>(load<double>(timer, 4)) - second_now ==
              0.0L)
            set_finalizer_lane(self, lane, 1);
        }
      }
    }
  }
  for (Int lane = 0; lane < 48; ++lane) {
    if (!seen[lane] && lane_has_rule_positions(lane))
      store(self, 0x4061 + lane, Byte{1});
  }
}
} // namespace unit_4
inline void __thiscall refresh_track_rule_models_0053d120(StartupTrackRules *s) { unit_4::refresh_track_rule_models_0053d120(s); }
inline void __thiscall finalize_track_rule_tick_00417940(StartupTrackRules *s) { unit_4::finalize_track_rule_tick_00417940(s); }

// --- From server_track_rule_lane_tick.cpp ---
namespace unit_5 {



using Byte = std::uint8_t;
using Half = std::uint16_t;
using Word = std::uint32_t;
using Index = std::int32_t;
constexpr Index lane_count = 48;

template<class T> T load(const void* base, Word offset) {
    T value;
    std::memcpy(&value, static_cast<const Byte*>(base) + offset, sizeof value);
    return value;
}

template<class T> void store(void* base, Word offset, T value) {
    std::memcpy(static_cast<Byte*>(base) + offset, &value, sizeof value);
}

template<class R, class... Args> R invoke(void* self, Word slot, Args... args) {
    using Method = R (__thiscall*)(void*, Args...);
    return load<Method>(load<void*>(self, 0), slot)(self, args...);
}

Byte* model(Index lane) {
    // 004F5480 also accepts a signed index and performs no bounds check.
    return reinterpret_cast<Byte*>(reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                                   static_cast<Word>(lane) * 0x2214u);
}

Byte* context(Index lane) { return load<Byte*>(model(lane), 0x138f); }

// The stock callers use 005C3380 with the unfiltered 005C3300 queue lookup.
bool pending_transfer(Byte* queue, Byte kind) {
    for (int index = 0; const auto* record = ::ringbufPeekNFromTail(queue, index); ++index)
        if (load<Byte>(record, 0x21) == kind) return true;
    return false;
}

bool ready_to_submit(Index lane, Byte kind) {
    if (!is_socket_context_005c2800(context(lane))) return false;
    auto* const queue = context(lane) + 0xb6;
    return ::ringbufHead(queue) != nullptr && !pending_transfer(queue, kind);
}

// 00539060, for the zero fifth argument used by every lane-tick transfer.
bool submit_lane_update(Index lane, Byte kind, Word size, const void* data) {
    auto* const record = model(lane);
    if (!load<Byte>(record, 0x59a)) return true;
    auto* const recipient = context(lane);
    if (!recipient) {
        // 0052CE20 dispatches to the live local model controller, not a socket.
        invoke<void>(load<void*>(record, 0x13a3), 0x0c, record, Word{kind}, size, data, Word{0});
        return true;
    }
    if (pending_transfer(recipient + 0xb6, kind)) return false;
    const auto i = context_index_005c2920(context(lane));
    if (load<Index>(server_zero_state_00760000, 0x00be0213u - 0x00760000u +
                                              static_cast<Word>(i) * 0x3ecu) != 3) return false;
    return submit_context_transfer_005c33c0(context(lane), kind, size, data);
}

// 00415A80: the per-lane word in race mode 5, otherwise the common word.
void update_lane_word(StartupTrackRules* self, Index lane) {
    const Half word = load<Half>(self, race_mode_005094c0() == 5 ? 0x436f + 2 * lane : 0xc9);
    const Word sent = 0x1be0 + 2 * lane;
    if (load<Half>(self, sent) != word && ready_to_submit(lane, 0xc4) &&
        submit_lane_update(lane, 0xc4, sizeof word, &word)) store(self, sent, word);
}

#pragma pack(push, 1)
struct RuleTimeUpdate {
    Half row;
    double time;
};
struct CompletionUpdate {
    Word event;
    Byte identity;
};
#pragma pack(pop)
static_assert(sizeof(RuleTimeUpdate) == 10 && sizeof(CompletionUpdate) == 5);

// 00415B20: the x87 comparison skips equal values, but not unordered values.
void update_lane_times(StartupTrackRules* self, Index lane) {
    for (Index row = 11; row >= 0; --row) {
        const Word source = 0x29 + 12 * row;
        const Word sent = 0x9e0 + 8 * (lane + lane_count * row);
        if (load<double>(self, source) == load<double>(self, sent)) continue;
        if (!ready_to_submit(lane, 0xc2)) return;
        const RuleTimeUpdate packet{static_cast<Half>(row), load<double>(self, source)};
        if (submit_lane_update(lane, 0xc2, sizeof packet, &packet))
            store(self, sent, load<double>(self, source));
    }
}

void* flag_rule(StartupFlagFields* flags, Index index) {
    return load<void**>(flags, 4)[index]; // 00534A40
}

bool next_active_flag_rule(Index& index) {
    auto* const flags = model_reset_interface_00bdaa48;
    do {
        ++index;
    } while (index < load<Index>(flags, 8) && !load<Byte>(flag_rule(flags, index), 0xc4));
    return index < load<Index>(flags, 8);
}

Word completion_word(Index index, Index lane) {
    return load<Word>(flag_rule(model_reset_interface_00bdaa48, index), 4 + 4 * lane); // 00534EE0
}

// 00415BF0: test the flag slices in order, then apply the rule's pending-event
// callbacks. The snapshot and the local completion write both require success.
void update_lane_completions(StartupTrackRules* self, Index lane) {
    for (Index row = -1; next_active_flag_rule(row);) {
        const Word sent = 0x2540 + 4 * (lane_count * row + lane);
        if (((completion_word(row, lane) ^ load<Word>(self, sent)) & 0x000fu) == 0 &&
            ((completion_word(row, lane) ^ load<Word>(self, sent)) & 0xfff0u) == 0 &&
            !invoke<Byte>(flag_rule(model_reset_interface_00bdaa48, row), 0, lane)) continue;
        if (!ready_to_submit(lane, 0xc3)) return;
        CompletionUpdate packet{completion_word(row, lane), static_cast<Byte>(row)};
        const Byte pending = invoke<Byte>(flag_rule(model_reset_interface_00bdaa48, row), 0, lane);
        packet.event = (packet.event & ~0x10000u) | ((pending & 1u) << 16);
        if (packet.event & 0x10000u)
            invoke<void>(flag_rule(model_reset_interface_00bdaa48, row), 4, lane);
        if (submit_lane_update(lane, 0xc3, sizeof packet, &packet)) {
            store(self, sent, completion_word(row, lane));
            record_session_completion_00535100(packet.event, packet.identity, lane);
        }
    }
}

// 00415DF0: C5 uses a seven-bit lane index; the native stack byte's high bit is
// indeterminate at entry, and both 0053E390 and Main 0053E880 mask it out.
void update_lane_bytes(StartupTrackRules* self, Index lane) {
    for (Index row = 0; row != lane_count; ++row) {
        const Word sent = 0x1c40 + lane_count * row + lane;
        const Word source = 0xcb + row;
        if (load<Byte>(self, sent) == load<Byte>(self, source)) continue;
        if (!ready_to_submit(lane, 0xc5)) return;
        const Byte packet[]{static_cast<Byte>(row), load<Byte>(self, source)};
        if (submit_lane_update(lane, 0xc5, sizeof packet, packet))
            store(self, sent, load<Byte>(self, source));
    }
}

// 00415ED0: 0053B1B0 returns the lane status in AL, not full EAX.
void update_lane_session_status(StartupTrackRules* self, Index lane) {
    const auto query = [lane] {
        return static_cast<Byte>(query_session_lane_0053b1b0(server_session_interface_005385d0(), nullptr, lane));
    };
    const Word sent = 0x3d40 + lane;
    if (load<Byte>(self, sent) == query() || !ready_to_submit(lane, 0xc6)) return;
    const Byte packet = query();
    if (submit_lane_update(lane, 0xc6, sizeof packet, &packet)) store(self, sent, packet);
}

struct LanePacket {
    Half number;
    Byte reference;
    Byte flags;
};
static_assert(sizeof(LanePacket) == 4);

Byte replace_bits(Byte value, Byte mask, Word replacement) {
    return static_cast<Byte>((value & ~mask) | (replacement & mask));
}

// 00415950/004159C0 ignore and preserve the two high flag bits, respectively.
void publish_lane_packet(StartupTrackRules* self, Index lane, Byte kind,
                         Word sent, const LanePacket& packet) {
    const auto previous = load<LanePacket>(self, sent);
    if (previous.number == packet.number && previous.reference == packet.reference &&
        ((previous.flags ^ packet.flags) & 0x3f) == 0) return;
    if (submit_lane_update(lane, kind, sizeof packet, &packet)) {
        auto accepted = packet;
        accepted.flags = replace_bits(load<Byte>(self, sent + 3), 0x3f, packet.flags);
        store(self, sent, accepted);
    }
}

bool lane_has_order(Index lane) {
    const auto* rules = get_track_model_rules_00413e20();
    return lane != -1 && load<Index>(rules, 0x18c + 13u * lane) != -1 &&
                        load<Index>(rules, 0x188 + 13u * lane) != -1;
}

Index lane_order_value(Index lane, Word field) {
    const auto* rules = get_track_model_rules_00413e20();
    return lane >= 0 && lane < lane_count ? load<Index>(rules, field + 13u * lane) : -1;
}

bool has_lane_car(Index lane) {
    return model(lane) && load<void*>(model(lane), 0x5ae);
}

Index order_reference(Index rank, Index group) {
    return invoke<Index>(get_track_model_rules_00413e20(), 0x1c, rank, group);
}

bool models_match(Index first, Index second) {
    return invoke<Byte>(get_track_model_rules_00413e20(), 0x40, model(first), model(second), 0.0f) != 0;
}

void clear_lane_packet(LanePacket& packet) {
    packet.number = 0xfc19;
    packet.reference = 0x31;
    packet.flags &= 0xc0;
}

void identify_lane(StartupTrackRules* self, LanePacket& packet, Index lane) {
    packet.number = load<Half>(model(lane), 0x1222);
    packet.reference = replace_bits(packet.reference, 0xbf,
                                    (static_cast<Word>(lane) & 0x3f) | (load<Byte>(self, 0x4061 + lane) << 7));
}

bool lane_deadline_elapsed(const double* start) {
    static constexpr double delay = 10.0;
    const long double clock = race_clock_00509530();
    return (static_cast<long double>(*start) + static_cast<long double>(delay)) < clock;
}

bool lane_gap_below_limit(Word first, Word second) {
    static constexpr float limit = 20.0f;
    return track_pair_forward_wrap_005168ba(first, second) < static_cast<long double>(limit);
}

bool restrict_laps(StartupTrackRules* self, Index lane) {
    const Word row = load<Word>(load<void*>(model(lane), 0x21e8), 0);
    const Word mode = load<Word>(self, 0x4333 + 4 * row);
    return mode == 2 || (mode == 1 && load<Byte>(self, 0x433b + lane) != 0);
}

bool special_order_lane(StartupTrackRules* self, Index lane) {
    return lane == load<Index>(self, 0x43d7) ||
           (lane == load<Index>(self, 0x43d3) && game_server_model_mode_00509670(-1) == 3);
}

// 00415F70, 00415FF2–0041631F.
void update_primary_order(StartupTrackRules* self, Index lane) {
    const Word sent = 0x3d70 + 4 * lane;
    auto packet = load<LanePacket>(self, sent);
    if (!has_lane_car(lane)) return;
    const Index rank = lane_order_value(lane, 0x18c);
    const Index group = lane_order_value(lane, 0x188);
    Index reference = -1;
    if (lane_has_order(lane) && (rank != 0 || special_order_lane(self, lane))) {
        packet.flags &= ~0x20;
        const Index first = load<Index>(self, 0x43d7);
        if (!special_order_lane(self, lane)) {
            reference = order_reference(rank, group);
        } else {
            const auto start = load<double>(race_interface_005385f0(), 0xb5);
            if (lane_deadline_elapsed(&start)) {
                if (lane == first && (reference = load<Index>(self, 0x43d3)) != -1)
                    packet.flags |= 0x20;
                else
                    reference = load<Index>(selected_model_0075fba8, 0x5b2);
            }
        }
    }
    if (reference == -1) clear_lane_packet(packet);
    else if (has_lane_car(reference)) {
        identify_lane(self, packet, reference);
        packet.reference = replace_bits(packet.reference, 0x40, models_match(reference, lane) ? 0 : 0x40);
    }
    if (lane_has_order(lane)) {
        packet.flags |= 0x08;
        const Byte lane_flag = invoke<Byte>(get_track_model_rules_00413e20(), 0x28, lane);
        packet.flags = replace_bits(packet.flags, 0x12, (lane_flag << 4) | (static_cast<Word>(group) << 1));
    } else {
        packet.flags &= ~0x18;
    }
    packet.flags = replace_bits(packet.flags, 0x04,
                               load<Index>(get_track_model_rules_00413e20(), 0x3f4) < 2 ? 4 : 0);
    packet.flags = replace_bits(packet.flags, 1, restrict_laps(self, lane));
    publish_lane_packet(self, lane, 0xca, sent, packet);
}

Index last_group_rank(Index group) {
    const auto* rules = get_track_model_rules_00413e20();
    if (group >= load<Index>(rules, 0x3f4)) return -2;
    for (Index rank = lane_count - 1; rank >= 0; --rank)
        if (load<Index>(rules, 0x04 + 4 * group + 8 * rank) != -1) return rank;
    return -1;
}

Index next_group_lane(Index rank, Index group) {
    if (rank == last_group_rank(group)) return -1;
    const auto* rules = get_track_model_rules_00413e20();
    return group >= 0 && group < load<Index>(rules, 0x3f4)
        ? load<Index>(rules, 0x0c + 4 * group + 8 * rank) : -1;
}

Index special_secondary_reference(StartupTrackRules* self, Index lane, Index rank, Index group) {
    if (load<Index>(self, 0x3f54) >= 6) return -1;
    const auto* car_link = load<const Byte*>(model(lane), 4);
    if (!car_link || reinterpret_cast<std::uintptr_t>(car_link) == 4 || !load<Byte>(self, 0x4061 + lane))
        return -1;
    const Index other = load<Index>(car_link - 4, 0x5b2);
    if (other == load<Index>(selected_model_0075fba8, 0x5b2) || !models_match(other, lane)) return -1;
    if (!lane_gap_below_limit(load<Word>(load<void*>(model(lane), 0x5ae), 0x3c),
                              load<Word>(load<void*>(model(other), 0x5ae), 0x3c))) return -1;
    if (group != lane_order_value(other, 0x188) || rank >= lane_order_value(other, 0x18c)) return -1;
    return other;
}

// 00415F70, 0041635B–0041679E.
void update_secondary_order(StartupTrackRules* self, Index lane) {
    const Word sent = 0x3e30 + 4 * lane;
    auto packet = load<LanePacket>(self, sent);
    Index reference = -1;
    if (lane_has_order(lane)) {
        const Index rank = lane_order_value(lane, 0x18c);
        const Index group = lane_order_value(lane, 0x188);
        reference = next_group_lane(rank, group);
        const Index alternate = special_secondary_reference(self, lane, rank, group);
        if (alternate != -1) reference = alternate;
        const Index ahead = order_reference(rank, group);
        if (has_lane_car(lane) && reference != -1 && has_lane_car(reference) &&
            (alternate != -1 || ahead == -1 || (has_lane_car(ahead) && models_match(ahead, reference)))) {
            identify_lane(self, packet, reference);
            if (alternate != -1) packet.reference |= 0x40;
            else {
                const bool adjust = load<Index>(self, 0x3f54) <= 1 &&
                    reference == load<Index>(selected_model_0075fba8, 0x5b2);
                if (adjust) store(selected_model_0075fba8, 0x1a8a,
                                  load<Word>(selected_model_0075fba8, 0x1a8a) - 1u);
                packet.reference = replace_bits(packet.reference, 0x40, models_match(reference, lane) ? 0x40 : 0);
                if (adjust) store(selected_model_0075fba8, 0x1a8a,
                                  load<Word>(selected_model_0075fba8, 0x1a8a) + 1u);
            }
        }
    }
    if (reference == -1) clear_lane_packet(packet);
    packet.flags &= 0xc0;
    publish_lane_packet(self, lane, 0xcb, sent, packet);
}

void update_lane_order(StartupTrackRules* self, Index lane) {
    if (race_mode_005094c0() != 7 ||
        (load<Index>(self, 0x3f54) == 7 && lane != load<Index>(self, 0x43d7))) return;
    if (ready_to_submit(lane, 0xca)) update_primary_order(self, lane);
    if (ready_to_submit(lane, 0xcb)) update_secondary_order(self, lane);
}

// Server 004167B0–00416845, track-rule table 006EBCF8 + 0x24.
void __thiscall update_track_rule_lanes_004167b0(StartupTrackRules* self) {
    const long double clock = race_clock_00509530();
    store<double>(self, 0x1c, static_cast<double>(clock + static_cast<long double>(load<double>(self, 0x14))));
    // 004167BD–004167F5 only computes and discards 0054AE50's damage score.
    // The damage accessor and score readers have no memory writes.
    for (Index lane = 0; lane != lane_count; ++lane) {
        if (!load<Byte>(model(lane), 0x59a)) continue;
        update_lane_word(self, lane);
        update_lane_times(self, lane);
        update_lane_completions(self, lane);
        update_lane_bytes(self, lane);
        update_lane_session_status(self, lane);
        update_lane_order(self, lane);
    }
}

} // namespace unit_5
inline void __thiscall update_track_rule_lanes_004167b0(StartupTrackRules *s) { unit_5::update_track_rule_lanes_004167b0(s); }

// --- From server_track_rule_tick.cpp ---
namespace unit_6 {


// Remaining race-phase providers take the same live track-rule receiver.

using Byte = std::uint8_t;
using Word = std::uint32_t;
using Int = std::int32_t;

template <class T> T read(const void *base, Word offset) {
  T value;
  std::memcpy(&value, static_cast<const Byte *>(base) + offset, sizeof value);
  return value;
}

template <class T> void put(void *base, Word offset, T value) {
  std::memcpy(static_cast<Byte *>(base) + offset, &value, sizeof value);
}

template <class R, class... Args>
R invoke(void *receiver, Word slot, Args... args) {
  using Method = R(__thiscall *)(void *, Args...);
  return read<Method>(read<void *>(receiver, 0), slot)(receiver, args...);
}

Byte *timer(StartupTrackRules *self, Word offset) {
  return reinterpret_cast<Byte *>(self) + offset;
}

bool timer_unset(const Byte *clock) {
  return read<std::uint64_t>(clock, 4) == 0xbff0000000000000ULL;
}

// Timer slot zero returns its clock reading in ST0. Several checks sample it
// twice.
long double timer_now(Byte *clock) { return invoke<long double>(clock, 0); }

void start_timer(Byte *clock, double interval) {
  put(clock, 4, static_cast<double>(timer_now(clock) + interval));
}

bool timer_expired(Byte *clock) {
  if (timer_unset(clock))
    return false;
  const long double first = timer_now(clock);
  if (first > read<double>(clock, 4))
    return true;
  const long double second = timer_now(clock);
  return read<double>(clock, 4) - second == 0.0;
}

// +30h takes no stack arguments. The scratch outputs belong to the
// following grid getters (00543EF0 / 00543F20), not this virtual call.
void *lap_records() { return invoke<void *>(model_interface_005385c0(), 0x30); }

void *model_row(Word lane) {
  return rule_model_records_00acbaa0 + 0x2214u * lane;
}

bool dedicated() { return static_cast<Byte>(mode_0056ddc0()) != 0; }

// Server 0053A0A0 searches the live ten-byte model slot rows.
Int find_model_slot(Word lane) {
  const auto *model = model_interface_005385c0();
  if (!read<Byte>(model, 0x127c))
    return -1;
  for (Int slot = 0; slot < 48; ++slot) {
    const Word row = 0x1074 + 10u * slot;
    if (read<Byte>(model, row + 1) == lane &&
        read<Byte>(model, row) == read<Byte>(model_row(lane), 0x122a))
      return slot;
  }
  return -1;
}
bool session_lane(Word lane) {
  return read<Byte>(server_session_interface_005385d0(), 0x308 + lane) != 0;
}

void set_session_lane(Word lane, bool active) {
  put(server_session_interface_005385d0(), 0x308 + lane,
      static_cast<Byte>(active));
}

bool any_session_lane() {
  auto *const session = server_session_interface_005385d0();
  for (Word lane = 0; lane < 48; ++lane)
    if (read<Byte>(session, 0x308 + lane))
      return true;
  return false;
}

// 0041A760: poll active but disconnected lanes at two-second intervals.
bool retire_session_lanes(StartupTrackRules *self, Byte require_seen,
                          double seconds) {
  auto *const clock = timer(self, 0x4055);
  if (!timer_unset(clock)) {
    const long double first = timer_now(clock);
    if (!(first > read<double>(clock, 4))) {
      const long double second = timer_now(clock);
      if (read<double>(clock, 4) - second > 0.0)
        return false;
    }
  }
  start_timer(clock, 2.0);
  if (!(race_mode_005094c0() == 6 &&
        game_server_model_mode_00509670(-1) == 5) &&
      !(race_mode_005094c0() == 7 && game_server_model_mode_00509670(-1) == 4))
    return false;

  Int remaining = 0;
  for (Word lane = 0; lane < 48; ++lane)
    remaining += session_lane(lane);
  for (Word lane = 0; lane < 48; ++lane) {
    if (!session_lane(lane) || read<Word>(model_row(lane), 4))
      continue;
    const double seen = read<double>(self, 0x15c + 8 * lane);
    const double marked = read<double>(self, 0x75c + 8 * lane);
    const double last = seen > marked ? seen : marked;
    if ((!require_seen || read<Byte>(self, 0x12c + lane)) &&
        race_clock_00509530() - last > seconds)
      --remaining;
  }
  if (remaining <= 0)
    for (Word lane = 0; lane < 48; ++lane)
      set_session_lane(lane, false);
  if (dedicated())
    set_session_lane(read<Word>(self, 0x43db), false);
  return true;
}

void set_initial_rule_bits(StartupTrackRules *self) {
  put(self, 0xc9,
      static_cast<std::uint16_t>((read<std::uint16_t>(self, 0xc9) & 0xfef3) |
                                 0x200));
}

// 00419A80; also the phase transition at the end of 00419710.
void initialize_phase_clock(StartupTrackRules *self) {
  if (!timer_unset(timer(self, 0x25)))
    return;
  put(self, 0x29, 0.0);
  reset_race_session_clock_005096e0(4);
}

// 00419760.
void phase_00419760(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x55);
  if (timer_unset(clock)) {
    const double interval = session_seconds_005094f0();
    start_timer(clock, interval);
    void *model = nullptr;
    while (next_enabled_model_004f5a80(&model))
      if (read<Byte>(model, 0x1233) &&
          (!dedicated() ||
           read<Word>(model, 0x122e) != read<Word>(self, 0x43db)))
        set_session_lane(read<Word>(model, 0x122e), true);
  }
  if (timer_expired(clock)) {
    put(server_session_interface_005385d0(), 0x34, Word{2}); // 0053B130.
    reset_race_session_clock_005096e0(5);
  }
}

// 00543F20 returns the +30h duration; its two output words are unused here.
void phase_00419860(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x61);
  if (timer_unset(clock)) {
    const double duration = read<double>(lap_records(), 0x30);
    start_timer(clock, duration < 20.0    ? 20.0
                       : duration > 480.0 ? 480.0
                                          : duration);
    put(self, 0xc9, static_cast<Byte>(read<Byte>(self, 0xc9) | 0x10));
  }
  retire_session_lanes(self, 0, 10.0);
  if (timer_expired(clock) || !any_session_lane())
    reset_race_session_clock_005096e0(6);
}

void phase_00419960(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x6d);
  if (timer_unset(clock)) {
    const long double scaled =
        static_cast<long double>(read<double>(lap_records(), 0x30)) * 1.25;
    start_timer(clock, scaled < 10.0   ? 10.0
                       : scaled > 30.0 ? 30.0
                                       : static_cast<double>(scaled));
    void *model = nullptr;
    while (next_enabled_model_004f5a80(&model))
      set_session_lane(read<Word>(model, 0x122e), false);
  }
  if (timer_expired(clock))
    put(self, 0x24, Byte{1});
}

bool qualifies_at_line(void *model, long double within) {
  const float distance = read<float>(read<void *>(model, 0x5ae), 0x3c);
  return static_cast<long double>(track_length_0051692a()) - within < distance;
}

// 00419AB0.
void phase_00419ab0(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x55);
  if (timer_unset(clock)) {
    const double interval = session_seconds_005094f0();
    start_timer(clock, interval);
    void *model = nullptr;
    while (next_enabled_model_004f5a80(&model)) {
      if (!read<Byte>(model, 0x1233))
        continue;
      const Word lane = read<Word>(model, 0x122e);
      if (!dedicated() || lane != read<Word>(self, 0x43db))
        set_session_lane(lane, true);
      put(self, 0x436f + 2 * lane, std::uint16_t{0x200});
    }
  }
  for (auto *model = static_cast<void *volatile &>(active_model_head_00acba94);
       model;) {
    const Int lane = read<Int>(model, 0x5b2);
    const void *const laps = lap_records();
    const Int lap =
        lane < 0 ? -1 : read<Int>(read<void *>(laps, 0x10), 16u * lane);
    const Word offset = 0x436f + 2u * lane;
    if (session_lane(lane) &&
        !read<Byte>(server_session_interface_005385d0(), 0x398 + lane) &&
        qualifies_at_line(model, 200.0L)) {
      if (lap == -1)
        put(self, offset, std::uint16_t{4});
      else if (lap ==
               static_cast<Int>(
                   static_cast<Word>(server_session_laps_00509510()) - 2u))
        put(self, offset, std::uint16_t{2});
      else if (lap ==
               static_cast<Int>(
                   static_cast<Word>(server_session_laps_00509510()) - 1u))
        put(self, offset, std::uint16_t{0x201});
    } else {
      put(self, offset, static_cast<Byte>(read<Byte>(self, offset) & 0xf9));
    }
    if (session_lane(lane) && lap >= server_session_laps_00509510())
      set_session_lane(lane, false);
    const auto link = read<std::uintptr_t>(model, 4);
    model = link ? reinterpret_cast<void *>(link - 4u) : nullptr;
    if (model == static_cast<void *volatile &>(active_model_head_00acba94))
      break;
  }
  if (timer_expired(clock) || !any_session_lane()) {
    for (Word lane = 0; lane < 48; ++lane)
      set_session_lane(lane, false);
    reset_race_session_clock_005096e0(6);
  }
}

void phase_0041a460(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x61);
  if (timer_unset(clock)) {
    const long double scaled =
        static_cast<long double>(read<double>(lap_records(), 0x30)) * 1.5;
    const double duration = static_cast<double>(scaled);
    start_timer(clock, scaled < 20.0      ? 20.0
                       : duration > 480.0 ? 480.0
                                          : duration);
    put(self, 0xc9,
        static_cast<std::uint16_t>((read<std::uint16_t>(self, 0xc9) & 0xfffd) |
                                   1));
  }
  update_track_rule_field_004191c0(self);
  bool done = true;
  for (Word lane = 0; lane < 48 && done; ++lane)
    if (read<Byte>(model_row(lane), 0x59a) && session_lane(lane) &&
        race_clock_00509530() - read<double>(self, 0x2dc + 8 * lane) < 30.0)
      done = false;
  if (done || timer_expired(clock)) {
    put(self, 0xc9, static_cast<Byte>(read<Byte>(self, 0xc9) & 0xfe));
    reset_race_session_clock_005096e0(6);
  }
}

// 0053B1D0 tail-calls 00543450 on the session's penalty grid.
void clear_penalized_laps(Word lane, Int count) {
  auto *const grid = read<network::RecordedGridView *>(
      server_session_interface_005385d0(), 0x24);
  constexpr double cutoff = __builtin_bit_cast(double, 0x4110624dd1eb851fULL);
  Int column = grid->last_column_before_00543f10(cutoff, lane);
  for (Int cleared = 0; column >= 0 && cleared < count; ++cleared, --column) {
    const Word index =
        (lane << (read<Word>(grid, 8) & 31)) + static_cast<Word>(column);
    put(read<void *>(grid, 0xc), index * 4u, Word{0x80000000});
    grid->reset_column_00544220(column);
  }
  grid->recompute_005442c0();
}

void phase_0041a5d0(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x6d);
  if (timer_unset(clock)) {
    set_initial_rule_bits(self);
    start_timer(clock, 604800.0);
    for (Word lane = 0; lane < 48; ++lane) {
      set_session_lane(lane, false);
      for (Int row = 0; row < read<Int>(model_reset_interface_00bdaa48, 8);
           ++row) {
        const auto *rule =
            read<void **>(model_reset_interface_00bdaa48, 4)[row];
        if (!read<Byte>(rule, 0xc4))
          continue;
        const Word penalty = read<Word>(rule, 4 + lane * 4);
        const Word amount = (penalty >> 4) & 0xfff;
        switch (penalty & 0xf) {
        case 3:
        case 7:
          clear_penalized_laps(lane, 1);
          break;
        case 4: {
          const auto divisor = *reinterpret_cast<const volatile float *>(
              server_zero_state_00760000 + (0x00b8eacc - 0x00760000));
          const double ratio =
              static_cast<double>(static_cast<long double>(amount) / divisor);
          // 006C4C1E rounds upward; 006C4B28 then truncates to the integer
          // count.
          const auto rounded = static_cast<std::int64_t>(std::ceil(ratio));
          clear_penalized_laps(lane, static_cast<Int>(rounded));
          break;
        }
        case 5:
          clear_penalized_laps(lane, amount);
          break;
        }
      }
    }
  }
  update_track_rule_field_004191c0(self);
  if (timer_expired(clock))
    put(self, 0x24, Byte{1});
}

void phase_00419d00(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x6d);
  if (timer_unset(clock))
    start_timer(clock, 5.0);
  if (timer_expired(clock))
    put(self, 0x24, Byte{1});
}

void phase_00419d70(StartupTrackRules *self) {
  auto *const clock = timer(self, 0x25);
  if (timer_unset(clock)) {
    set_initial_rule_bits(self);
    start_timer(clock,
                read<Byte>(model_interface_005385c0(), 0x10327) ? 60.0 : 300.0);
  }
  bool all_ready = true;
  for (Word lane = 0; lane < 48; ++lane) {
    if (!read<Byte>(model_row(lane), 0x59a) || read<Byte>(self, 0x12c + lane))
      continue;
    if (find_model_slot(lane) > -1 &&
        (!dedicated() || lane != read<Word>(self, 0x43db)))
      all_ready = false;
  }
  if (all_ready && !timer_unset(clock)) {
    const long double first = timer_now(clock);
    if (!(first > read<double>(clock, 4))) {
      const long double second = timer_now(clock);
      if (read<double>(clock, 4) - second > 2.0)
        start_timer(clock, 2.0);
    }
  }
  if (timer_expired(clock))
    reset_race_session_clock_005096e0(2);
}

// 0041A070: race timer, armed flag window, and lap-triggered transitions.
void phase_0041a070(StartupTrackRules *self) {
  auto *const race = timer(self, 0x55);
  const auto reference = [] {
    return read<float>(server_zero_state_00760000, 0x00b8eacc - 0x00760000);
  };
  if (timer_unset(race)) {
    start_timer(race, session_seconds_005094f0());
    start_timer(timer(self, 0xbd), static_cast<double>(reference() * 1.25L));
    void *model = nullptr;
    while (next_enabled_model_004f5a80(&model)) {
      if (read<Byte>(model, 0x1233) &&
          (!dedicated() ||
           read<Word>(model, 0x122e) != read<Word>(self, 0x43db)))
        set_session_lane(read<Word>(model, 0x122e), true);
    }
  }
  if (timer_expired(timer(self, 0x49))) {
    put(self, 0xc9,
        static_cast<std::uint16_t>((read<std::uint16_t>(self, 0xc9) & 0xfcf7) |
                                   4));
    start_timer(timer(self, 0x79), static_cast<double>(reference() * 0.5L));
    put(self, 0x4d, -1.0);
    publish_track_rule_mode_00417fd0(self, 7, 0);
    put(self, 0x43df, static_cast<double>(race_clock_00509530()));
    invoke<void>(self, 0x24);
  }
  if (timer_expired(timer(self, 0x79))) {
    put(self, 0xc9, static_cast<Byte>(read<Byte>(self, 0xc9) & 0xfb));
    put(self, 0x7d, -1.0);
  }
  update_track_rule_field_004191c0(self);
  const Int lap = read<Int>(lap_records(), 0x20);
  const auto found_at_line = [lap] {
    for (auto *model =
             static_cast<void *volatile &>(active_model_head_00acba94);
         model;) {
      const Int lane = read<Int>(model, 0x122e);
      const void *const laps = lap_records();
      const Int model_lap =
          lane < 0 ? -1 : read<Int>(read<void *>(laps, 0x10), 16u * lane);
      if (lap == model_lap && qualifies_at_line(model, 400.0L))
        return true;
      const auto link = read<std::uintptr_t>(model, 4);
      model = link ? reinterpret_cast<void *>(link - 4u) : nullptr;
      if (model == static_cast<void *volatile &>(active_model_head_00acba94))
        break;
    }
    return false;
  };
  if (static_cast<Int>(static_cast<Word>(lap) + 2u) ==
          server_session_laps_00509510() &&
      !(read<Byte>(self, 0xc9) & 2) && found_at_line())
    put(self, 0xc9,
        static_cast<std::uint16_t>(read<std::uint16_t>(self, 0xc9) | 2));
  if (timer_expired(race)) {
    put(server_session_interface_005385d0(), 0x34, Word{2});
    reset_race_session_clock_005096e0(5);
  }
  if (static_cast<Int>(static_cast<Word>(lap) + 1u) ==
          server_session_laps_00509510() &&
      found_at_line()) {
    put(server_session_interface_005385d0(), 0x34, Word{1});
    reset_race_session_clock_005096e0(5);
  }
  constexpr Word poll_toggle = 0x0086b00c - 0x00760000;
  const Word toggle = read<Word>(server_zero_state_00760000, poll_toggle);
  if (retire_session_lanes(self, toggle ? 1 : 0, toggle ? 60.0 : 180.0))
    put(server_zero_state_00760000, poll_toggle,
        read<Word>(server_zero_state_00760000, poll_toggle) ^ 1u);
  if (!any_session_lane()) {
    put(server_session_interface_005385d0(), 0x34, Word{2});
    reset_race_session_clock_005096e0(5);
  }
}

void phase_00419eb0(StartupTrackRules *self) {
  const bool alternate =
      (read<Word>(server_zero_state_00760000, 0x00beadf4 - 0x00760000) &
       0x180) != 0;
  auto *const clock = timer(self, alternate ? 0x31 : 0x49);
  if (timer_unset(clock))
    start_timer(clock,
                static_cast<double>(
                    main_track_rules::server_random_uniform_005f51c0(0) * 3.0L + 8.5));
  if (!timer_expired(clock))
    return;
  invoke<void>(get_track_model_rules_00413e20(), 0xc);
  reset_race_session_clock_005096e0(alternate ? 3 : 4);
  if (!alternate)
    phase_0041a070(self);
}

void phase_0041a000(StartupTrackRules *self) {
  if (timer_expired(timer(self, 0x49))) {
    reset_race_session_clock_005096e0(4);
    phase_0041a070(self);
  } else {
    update_track_rule_field_004191c0(self);
  }
}

Int next_word(Int value) {
  return static_cast<Int>(static_cast<Word>(value) + 1u);
}

// Server 004157A0, track-rule table 006EBCF8 +20h. The secondary phases are
// selected only for the seven modes listed in the stock jump table at 004158FC.
void __thiscall update_track_rules_004157a0(StartupTrackRules *self) {
  const long double elapsed = race_clock_00509530();
  put(self, 0x0c, static_cast<double>(elapsed + read<double>(self, 4)));
  refresh_track_rule_models_0053d120(self);
  switch (race_mode_005094c0()) {
  case 1:
  case 2:
  case 3:
  case 4:
  case 6:
    switch (game_server_model_mode_00509670(-1)) {
    case 1:
      if (race_mode_005094c0() == 2)
        set_initial_rule_bits(self);
      initialize_phase_clock(self);
      break;
    case 4:
      phase_00419760(self);
      break;
    case 5:
      phase_00419860(self);
      break;
    case 6:
      phase_00419960(self);
      break;
    }
    break;
  case 5:
    switch (game_server_model_mode_00509670(-1)) {
    case 1:
      initialize_phase_clock(self);
      break;
    case 4:
      phase_00419ab0(self);
      break;
    case 6:
      phase_00419d00(self);
      break;
    }
    break;
  case 7:
    switch (game_server_model_mode_00509670(-1)) {
    case 1:
      phase_00419d70(self);
      break;
    case 2:
      phase_00419eb0(self);
      break;
    case 3:
      phase_0041a000(self);
      break;
    case 4:
      phase_0041a070(self);
      break;
    case 5:
      phase_0041a460(self);
      break;
    case 6:
      phase_0041a5d0(self);
      break;
    }
    break;
  }

  // 00543EF0 copies the +24h word to a scratch output and returns +20h.
  const Int lap = read<Int>(lap_records(), 0x20);
  if (lap > read<Int>(self, 0x3f50)) {
    const Int mode = read<Int>(self, 0x3f54);
    if (mode == 6 || mode == 7) {
      if (lap == next_word(read<Int>(self, 0x9d4)))
        put(self, 0x9d0, read<Word>(self, 0x9d0) + 1u);
    } else if (lap > next_word(read<Int>(self, 0x3f58))) {
      put(self, 0x9d4, lap);
      put(self, 0x9d0, read<Word>(self, 0x9d0) + 1u);
    }
  }
  finalize_track_rule_tick_00417940(self);
  put(self, 0x3f50, lap);
}
} // namespace unit_6
inline bool __thiscall track_rule_completion_ready_004168d0(StartupTrackRules *s) { return unit_1::track_rule_completion_ready_004168d0(s); }
inline void __thiscall update_track_rules_004157a0(StartupTrackRules *s) { unit_6::update_track_rules_004157a0(s); }

// --- From server_track_rule_reset.cpp ---
namespace unit_7 {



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
  static constexpr float cutoff_scale = 0.5f;
  return !(static_cast<long double>(track_length_0051692a()) *
               static_cast<long double>(cutoff_scale) >
           static_cast<long double>(*position));
}

void set_qualification_lane(std::int32_t lane, bool rejected) {
  field<std::int32_t>(rule_model_records_00acbaa0 + lane * 0x2214u, 0x1a8a) =
      rejected ? -1 : 0;
}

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
  static constexpr double clock_delay = 2.0;
  field<double>(timer, 4) =
      static_cast<double>(invoke<long double>(timer, 0) +
                          static_cast<long double>(clock_delay));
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

const TrackRuleMethods track_rule_methods_006eccf8 = {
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

} // namespace unit_7
inline void __thiscall reset_track_rules_00415500(StartupTrackRules *s) { unit_7::reset_track_rules_00415500(s); }

inline const void *track_rule_vtable_006eccf8() {
  return &unit_7::track_rule_methods_006eccf8;
}

#undef server_zero_state_00760000
#undef model_reset_interface_00bdaa48
#undef rule_model_records_00acbaa0
#undef active_model_head_00acba94
#undef selected_model_0075fba8
#undef track_range_directory_00bdae08
#undef startup_flag_rule_0086b908
#undef startup_flag_rule_0086d200
#undef startup_flag_rule_0086f900
#undef track_model_rule_methods_006ebb64
#undef track_model_rule_base_methods_006ebb6c

} // namespace main_track_rules
#pragma pop_macro("interface")
#endif // !defined(NR2003_BUILD_SERVER_INITIALIZERS)
