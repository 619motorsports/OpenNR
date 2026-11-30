#include "background_queue_dispatch.h"
#include "crt_wide_copy.h"
#include "graphics/main_model_render_selection.h"
#include "network/context_status_ratio.h"
#include "series_flag.h"

#include <cstdint>
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
#include "game_server_track_wrap.h"
#include "network/context_protected.h"
#define STATE_PROVIDER(main, server) server
#else
#include "embedded_car_interface.h"
#include "game_background.h"
#include "game_server_model_prepare.h"
#include "game_server_session_step.h"
#include "game_server_session_transition.h"
#include "game_server_track_reactions.h"
#include "game_server_track_updates.h"
#include "interface_startup.h"
#include "network/communication.h"
#include "network/context_transfers.h"
#include "network/record_controller_finish.h"
#include "network/record_controller_phase.h"
#include "network/recording_events.h"
#include "network/recording_playback.h"
#include "network/recording_playback_reset.h"
#include "network/recording_playback_results.h"
#include "network/recording_result_state.h"
#include "network/session_activation.h"
#include "network/session_protected_double.h"
#include "network/socket_service.h"
#include "physics/pit_lane_query.h"
#include "session_voice_load.h"
#include "task_scheduler.h"
#include "vehicle_state_startup.h"
#define STATE_PROVIDER(main, server) main
#endif

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
extern core::background_queue::
    Callback volatile game_background_bind_queue_0074cb60;
std::int32_t __cdecl game_background_phase_0055a0b0();
std::int32_t __cdecl context_state_005c2850(const void *);
std::int32_t __cdecl task_get_rate_005f7760();
float __cdecl task_rate_adjust_005f7630();
bool __cdecl recording_ready_00500310();
bool __cdecl recording_playing_00501f70();
std::uint8_t __cdecl model_frame_enabled_00551390();
const std::uint8_t *__cdecl background_configuration_0055a190();
std::uint8_t *__cdecl background_recorder_00538630();
extern std::uint8_t *volatile track_notify_rows_007483e0;
void __cdecl write_track_position_005f53e0(void *, const void *);
std::uint32_t __cdecl transform_replay_vector_005f6830(float *, const float *,
                                                       const float *);
std::int32_t __cdecl first_nonzero_class_004233c0();
extern std::uint32_t car_configuration_map_00724ab8[];
extern std::uint8_t car_template_head_00726280[];
struct StartupRecords;
struct StartupInterface86aea0;
struct StartupInterface7a5a08;
extern StartupRecords *volatile records_interface_00bdfea8;
extern StartupInterface86aea0 *volatile startup_slot_00bdfeb4;
extern StartupInterface7a5a08 *volatile startup_slot_00bdfeb8;
struct TrackRangeDirectory;
extern std::uint8_t track_range_directory_00bdae08[];
extern "C" std::uint8_t __fastcall
state_read_track_range_00536170(TrackRangeDirectory *, void *, const void *,
                                std::int32_t, void *);
// ECX carries the receiver; EDX is unused, with the same three callee-popped
// stack arguments.
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@state_read_track_range_00536170@20=?test_track_range_00536170@server@nr2003@@YEEPAUTrackRangeDirectory@12@PBXHPAX@Z")
std::uint32_t __cdecl recorded_result_class_00594a20(std::uint32_t);
void __cdecl read_entry_list_0059dc70(void **, std::uint32_t);
void __cdecl read_results_0059ddb0(void **, std::uint32_t);
void __cdecl read_current_laps_0059e050(void **, std::uint32_t);
void __cdecl read_weather_0059e330(void **, std::uint32_t);
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
using network::context_latency_005c32d0;
using network::context_state_005c2d40;
using network::context_status_ratio_005c3320;
using network::recorded_rate_adjust_005f7b20;
using network::task_rate_005f7c50;
std::int32_t __cdecl background_session_row_0055a6b0();
extern std::uint8_t secondary_session_mode_00c0819a;
extern std::uint8_t secondary_session_pending_00c0819b;
std::int32_t __cdecl background_track_key_0055a6f0();
void __cdecl read_entry_list_0059e160(void **, std::uint32_t);
void __cdecl read_results_0059e2a0(void **, std::uint32_t);
void __cdecl read_current_laps_0059e540(void **, std::uint32_t);
void __cdecl read_weather_0059e820(void **, std::uint32_t);
#endif

std::uint8_t *__cdecl apply_setup_calibration_00425ad0(std::uint8_t *);
std::uint32_t __cdecl refresh_live_setup_00425c20(std::uint8_t *);

namespace {
constexpr auto &image =
    STATE_PROVIDER(main_zero_state_00761000, server_zero_state_00760000);
constexpr unsigned image_base = STATE_PROVIDER(0x00761000, 0x00760000);
constexpr auto phase = STATE_PROVIDER(game_background_phase_0055a5a0,
                                      game_background_phase_0055a0b0);
constexpr auto selected_model = STATE_PROVIDER(selected_server_model_0055ab00,
                                               selected_model_index_0055a610);
constexpr auto model_at = STATE_PROVIDER(server_model_interface_00562f70,
                                         model_render_record_00562a80);

constexpr std::uint8_t *cell(unsigned address) {
  return image + (address - image_base);
}

#pragma pack(push, 1)
template <class T> struct PackedCell {
  T value;
};
#pragma pack(pop)

template <class T> volatile T &field(const void *address, unsigned offset = 0) {
  return reinterpret_cast<volatile PackedCell<T> *>(
             const_cast<std::uint8_t *>(
                 static_cast<const std::uint8_t *>(address)) +
             offset)
      ->value;
}

bool in_live_phase() {
  const auto current = phase();
  return current == 4 || current == 5;
}

// Main 005358B0 / Server 005353C0: copy the trailer before the 125 packed rows.
void copy_penalty_log(std::uint8_t *target, std::uint8_t *source) {
  field<std::uint32_t>(target, 0x3e8) = field<std::uint32_t>(source, 0x3e8);
  field<std::uint32_t>(target, 0x3ec) = field<std::uint32_t>(source, 0x3ec);
  for (unsigned row = 0; row != 125; ++row, target += 8, source += 8) {
    field<std::uint32_t>(target) = field<std::uint32_t>(source);
    field<std::uint8_t>(target, 4) = field<std::uint8_t>(source, 4);
    field<std::uint8_t>(target, 5) = field<std::uint8_t>(source, 5);
    field<std::uint16_t>(target, 6) = field<std::uint16_t>(source, 6);
  }
}

#if defined(NR2003_SERVER_FOREGROUND)
std::uint8_t *volatile *context_home() {
  return reinterpret_cast<std::uint8_t *volatile *>(cell(0x00c07204));
}

#else
std::uint8_t *volatile *context_home() {
  return &game_background_context_00c08194;
}
#endif

constexpr float track_distance_zero = 0.0f;
// Both comparison wrappers consume the unrounded distance from ST0.
bool positive_track_distance(std::uint32_t from, std::uint32_t to) {
  unsigned short status;
  __asm {
        push to
        push from
        call STATE_PROVIDER(track_pair_wrap_00516d3a, track_pair_wrap_0051684a)
        fcomp dword ptr [track_distance_zero]
        add esp, 8
        fnstsw ax
        mov status, ax
  }
  return (status & 0x4100) == 0;
}

using Word = std::uint32_t;
using Bytes = std::uint8_t;

#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto session_configuration = background_configuration_0055a190;
constexpr auto *recorded_session = cell(0x00e55d78);
void *session_race() { return startup_slot_00bdfeb4; }              // 00538640
void *session_records() { return records_interface_00bdfea8; }      // 00538610
Word live_session_index() { return field<Word>(cell(0x00c05848)); } // 00566D70
Word live_session_row() { return field<Word>(cell(0x00c0584c)); }   // 00566D80
Word live_session_stage() { return field<Word>(cell(0x00c05850)); } // 00566DF0
std::int32_t live_session_kind() { // 00566D90 -> 0055A210
  const auto *mode =
      live_session_index() == 0xffffffffu
          ? nullptr
          : reinterpret_cast<const Bytes *>(
                reinterpret_cast<std::uintptr_t>(cell(0x00c05a05)) +
                live_session_index() * 8u);
  return field<std::int16_t>(mode);
}
// Server 0053DEA0 uses the live selected model and the current recorder lane.
bool selected_model_in_track_range() {
  const auto index = selected_model();
  if (!field<Word>(model_at(index), 4))
    return false;
  // The first recorder read is zero-extended; the native signed -1 check cannot
  // reject it.
  static_cast<void>(field<Bytes>(background_recorder_00538630(), 0x453));
  const auto *pose = field<Bytes *>(model_at(index), 0x5ae);
  const auto lane = field<Bytes>(background_recorder_00538630(), 0x453);
  return state_read_track_range_00536170(
             reinterpret_cast<TrackRangeDirectory *>(
                 track_range_directory_00bdae08),
             nullptr, pose, lane, nullptr) != 0;
}
bool allow_configuration_eligibility() {
  if (!model_frame_enabled_00551390())
    return true;
  static_cast<void>(startup_slot_00bdfeb8); // 00538650
  return selected_model_in_track_range();
}
bool live_session_start_allowed() {
  return field<Bytes>(cell(0x00c0720a)) && field<Bytes>(cell(0x00c0720b));
}
#else
constexpr auto session_configuration = background_configuration_0055a680;
auto *const recorded_session = network::recording_reset_words_00e56d08;
void *session_race() {
  return field<void *>(startup_interface_slot_00be0e44);
} // 00538B30
void *session_records() {
  return field<void *>(startup_interface_slot_00be0e38);
} // 00538B00
constexpr auto live_session_index = network::selected_recorded_session_00567260;
constexpr auto live_session_row = background_session_row_0055a6b0;
constexpr auto live_session_stage = network::record_controller_stage_0055a730;
constexpr auto live_session_kind = network::selected_session_kind_00567280;
bool allow_configuration_eligibility() {
  if (!network::model_frame_enabled_00551880())
    return true;
  static_cast<void>(field<void *>(startup_interface_slot_00be0e48)); // 00538B40
  const auto index = selected_model();
  if (!field<Word>(model_at(index), 4))
    return false;
  static_cast<void>(
      field<Bytes>(server_background_interface_00538b20(), 0x453));
  auto *const pose = field<Bytes *>(model_at(index), 0x5ae);
  const auto lane = field<Bytes>(server_background_interface_00538b20(), 0x453);
  return nr::physics::pit_lane_map_00bdbd98.contains_00536660(pose, lane,
                                                              nullptr) != 0;
}
bool live_session_start_allowed() {
  return static_cast<const volatile Bytes &>(secondary_session_mode_00c0819a) &&
         static_cast<const volatile Bytes &>(
             secondary_session_pending_00c0819b);
}
#endif

std::int32_t session_kind(const Bytes *configuration, Word index) {
  return field<std::int16_t>(reinterpret_cast<const void *>(
      reinterpret_cast<std::uintptr_t>(configuration) + 0x6du + 8u * index));
}

Word live_configuration_session_index() {
#if defined(NR2003_SERVER_FOREGROUND)
  return live_session_index();
#else
  return network::selected_session_mode_index_0055a6a0();
#endif
}

void copy_session_clock(Bytes *target, const Bytes *source) {
  __asm {
        mov ecx, source
        mov edx, target
        fld qword ptr [ecx]
        fstp qword ptr [edx]
  }
}

void store_live_session_time(Bytes *target) {
  if (session_race()) {
    auto *const race = session_race();
    static const double zero = 0.0;
    Bytes keep_time;
    __asm {
            mov ecx, race
            mov eax, [ecx]
            call dword ptr [eax + 30h]
            mov edx, target
            fst qword ptr [edx]
            fcomp qword ptr [zero]
            fnstsw ax
            test ah, 5
            setp al
            mov keep_time, al
    }
    if (keep_time) return;
  }
  field<Word>(target) = 0;
  field<Word>(target, 4) = 0;
}

const Bytes *recorded_duration_field() {
  const auto *const configuration = session_configuration();
  const auto index = field<std::int32_t>(recorded_session, 8);
  return index < 0 || index >= field<std::int32_t>(configuration, 0x67)
             ? nullptr
             : configuration + 0x6f + 8u * static_cast<Word>(index);
}

void store_recorded_session_time(Bytes *target) {
  static const double margin = 5.0, unbounded = 604800.0;
  auto *const elapsed = recorded_session;
  const auto *const duration = recorded_duration_field();
  unsigned short status;
  __asm {
        mov ecx, duration
        test ecx, ecx
        je unconfigured_compare
        fld dword ptr [ecx]
        jmp compare_duration
    unconfigured_compare:
        fldz
    compare_duration:
        fadd qword ptr [margin]
        fcomp qword ptr [unbounded]
        fnstsw ax
        mov status, ax
  }
  if ((status & 0x4100) == 0) {
    copy_session_clock(target, elapsed);
    return;
  }
  const auto *const fresh_duration = recorded_duration_field();
  double stored_duration;
  __asm {
        mov ecx, fresh_duration
        test ecx, ecx
        je unconfigured_value
        fld dword ptr [ecx]
        jmp round_duration
    unconfigured_value:
        fldz
    round_duration:
        fstp qword ptr stored_duration
        mov ecx, elapsed
        mov edx, target
        fld qword ptr [ecx]
        fsubr qword ptr stored_duration
        fstp qword ptr [edx]
  }
}

Bytes *session_grid(void *records) {
  using GetGrid = Bytes *(__thiscall *)(void *);
  return field<GetGrid>(field<const void *>(records), 0x30)(records);
}

Word session_current_lap() {
  if (!session_records() || !session_grid(session_records()))
    return 0;
  auto *const grid = session_grid(session_records());
  // 005443E0 / 00543EF0 also write the +0x24 word to a dead local.
  static_cast<void>(field<Word>(grid, 0x24));
  return field<Word>(grid, 0x20);
}

// Main 006F79A0 / Server 006F69A0: the keyboard getter indexes 12-byte
// descriptors.
struct KeyDescriptor {
  char name[8];
  Word text_id;
};
static_assert(sizeof(KeyDescriptor) == 12);

constexpr auto key_descriptors = [] {
  struct Table {
    KeyDescriptor keys[256];
  };
  Table table{{
      {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119},
      {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119},
      {"BKSP", 1057},  {"TAB", 1058},   {"NoKey", 1119}, {"NoKey", 1119},
      {"KP_5", 1059},  {"ENTER", 1060}, {"NoKey", 1119}, {"NoKey", 1119},
      {"LSHFT", 1061}, {"LCTRL", 1062}, {"LALT", 1063},  {"PAUSE", 1064},
      {"CAPLK", 1065}, {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119},
      {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119}, {"ESC", 1066},
      {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119},
      {"SPACE", 1067}, {"PGUP", 1068},  {"PGDN", 1069},  {"END", 1070},
      {"HOME", 1071},  {"LEFT", 1072},  {"UP", 1073},    {"RIGHT", 1074},
      {"DOWN", 1075},  {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119},
      {"PRSCR", 1076}, {"INS", 1077},   {"DEL", 1078},   {"NoKey", 1119},
      {"0", 1119},     {"1", 1119},     {"2", 1119},     {"3", 1119},
      {"4", 1119},     {"5", 1119},     {"6", 1119},     {"7", 1119},
      {"8", 1119},     {"9", 1119},     {"NoKey", 1119}, {"NoKey", 1119},
      {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119}, {"NoKey", 1119},
      {"NoKey", 1119}, {"A", 1119},     {"B", 1119},     {"C", 1119},
      {"D", 1119},     {"E", 1119},     {"F", 1119},     {"G", 1119},
      {"H", 1119},     {"I", 1119},     {"J", 1119},     {"K", 1119},
      {"L", 1119},     {"M", 1119},     {"N", 1119},     {"O", 1119},
      {"P", 1119},     {"Q", 1119},     {"R", 1119},     {"S", 1119},
      {"T", 1119},     {"U", 1119},     {"V", 1119},     {"W", 1119},
      {"X", 1119},     {"Y", 1119},     {"Z", 1119},     {"LWIN", 1079},
      {"RWIN", 1080},  {"MENU", 1081},  {"NoKey", 1119}, {"NoKey", 1119},
  }};
  constexpr char printable[] =
      "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~"
      "\241\242\243\244\245\246\247\250\252\272\262\263\264\265\277"
      "\300\301\302\303\304\305\306\307\310\311\312\313\314\315\316\317"
      "\320\321\322\323\324\325\326\331\332\333\334\335\337\377";
  static_assert(sizeof(printable) == 0xad - 0x60 + 1);
  for (unsigned i = 0; i < sizeof(printable) - 1; ++i) {
    table.keys[0x60 + i].name[0] = printable[i];
    table.keys[0x60 + i].text_id = 1119;
  }
  for (unsigned i = 0xad; i < 256; ++i)
    table.keys[i] = {"NoKey", 1119};
  constexpr KeyDescriptor special[] = {
      {"KPGUP", 1082}, {"KPGDN", 1083}, {"KEND", 1084},  {"KHOME", 1085},
      {"KLEFT", 1086}, {"KUP", 1087},   {"KRITE", 1088}, {"KDOWN", 1089},
      {"KINS", 1090},  {"KDEL", 1091},  {"KSLSH", 1092}, {"KSTAR", 1093},
      {"KMNUS", 1094}, {"KPLUS", 1095}, {"KENTR", 1096}, {"BKTAB", 1097},
      {"RSHFT", 1098}, {"RCTRL", 1099}, {"RALT", 1100},  {"NUMLK", 1101},
      {"SCRLK", 1102}, {"F1", 1103},    {"F2", 1104},    {"F3", 1105},
      {"F4", 1106},    {"F5", 1107},    {"F6", 1108},    {"F7", 1109},
      {"F8", 1110},    {"F9", 1111},    {"F10", 1112},   {"F11", 1113},
      {"F12", 1114},   {"F13", 1115},   {"F14", 1116},   {"F15", 1117},
      {"F16", 1118}};
  static_assert(sizeof(special) / sizeof(*special) == 0xd5 - 0xb0);
  for (unsigned i = 0; i < sizeof(special) / sizeof(*special); ++i) {
    table.keys[0xb0 + i] = special[i];
  }
  return table;
}();

constexpr char modifiers_names[8][4] = {"   ", "  A", " C ", " CA",
                                        "S  ", "S A", "SC ", "SCA"};
constexpr char axis_names[32][4] = {
    "0<",  "0>",  "1<",  "1>",  "2<",  "2>",  "3<",  "3>",  "4<",  "4>",  "5<",
    "5>",  "6<",  "6>",  "7<",  "7>",  "8<",  "8>",  "9<",  "9>",  "10<", "10>",
    "11<", "11>", "12<", "12>", "13<", "13>", "14<", "14>", "15<", "15>"};
constexpr char invalid_button_name[] = "?", invalid_axis_name[] = "?";
constexpr auto *input_profiles = cell(STATE_PROVIDER(0x00d37cb8, 0x00d36d28));
constexpr auto *capture = cell(STATE_PROVIDER(0x00d37c18, 0x00d36c88));
constexpr auto *pending_input = capture + 0x65;
constexpr auto *input_changed = cell(STATE_PROVIDER(0x00d3b025, 0x00d3a095));
constexpr auto *input_filters = cell(STATE_PROVIDER(0x00d3b028, 0x00d3a098));
constexpr auto *input_empty_names =
    cell(STATE_PROVIDER(0x00d3b02d, 0x00d3a09d));
constexpr auto *input_button_names =
    cell(STATE_PROVIDER(0x00d39520, 0x00d38590));
constexpr int input_profile_count = 215;
constexpr int input_profile_size = 0x1d, control_row_size = 0x15;

Bytes *input_profile(std::int32_t index) {
  return reinterpret_cast<Bytes *>(
      reinterpret_cast<std::uintptr_t>(input_profiles) +
      static_cast<Word>(index) * input_profile_size);
}

const char *format_buttons(const Bytes *profile) {
  const auto address = reinterpret_cast<std::uintptr_t>(profile);
  const auto base = reinterpret_cast<std::uintptr_t>(input_profiles);
  std::uintptr_t index;
  if (address >= base &&
      address <= base + (input_profile_count - 1) * input_profile_size)
    index = (address - base) / input_profile_size;
  else if (profile == pending_input)
    index = input_profile_count;
  else
    return invalid_button_name;

  // The stock formatter appends into the live bank without a slot-length bound.
  auto *const name = input_button_names + 32 * index;
  field<Bytes>(name) = 0;
  for (unsigned bit = 0; bit != 32; ++bit) {
    if (!(field<Word>(profile, 0x14) & (1u << bit)))
      continue;
    const auto separator = field<Bytes>(name)
                               ? static_cast<Bytes>(',')
                               : field<Bytes>(input_empty_names, 2);
    auto *tail = name;
    while (field<Bytes>(tail))
      ++tail;
    if (separator)
      field<Bytes>(tail++) = separator;
    if (bit >= 10)
      field<Bytes>(tail++) = static_cast<Bytes>('0' + bit / 10);
    field<Bytes>(tail++) = static_cast<Bytes>('0' + bit % 10);
    field<Bytes>(tail) = 0;
  }
  return reinterpret_cast<const char *>(name);
}

// Main 0057AFF0 / Server 0057AB00; the capture row writes editable to a dead
// stack slot.
void format_control_row(Bytes *row, const Bytes *profile,
                        volatile Bytes &editable) {
  field<Word>(row) = field<Word>(profile, 0x10);
  editable = field<Word>(profile, 0xc) != 0;
  field<Word>(row, 0xc) = field<Word>(profile, 8);
  const auto type = field<Word>(profile, 0x10);
  Word modifiers = 0;
  switch (type) {
  case 1: {
    const auto axis = field<Word>(profile, 0x14) & 0x7fffffffu;
    field<const char *>(row, 4) =
        axis < 16 ? axis_names[2 * axis + (field<Bytes>(profile, 0x1c) != 0)]
                  : invalid_axis_name;
    field<Word>(row, 0x10) = field<Word>(profile, 0x14);
    break;
  }
  case 2:
    field<const char *>(row, 4) = format_buttons(profile);
    field<Word>(row, 0x10) = field<Word>(profile, 0x14);
    modifiers = field<Word>(profile, 0x18);
    break;
  case 4:
    field<const char *>(row, 4) =
        key_descriptors.keys[field<Word>(profile, 0x14) & 0xff].name;
    field<Word>(row, 0x10) = field<Word>(profile, 0x14);
    modifiers = field<Word>(profile, 0x18);
    break;
  default:
    field<const char *>(row, 4) =
        reinterpret_cast<const char *>(input_empty_names);
    field<const char *>(row, 8) =
        reinterpret_cast<const char *>(input_empty_names + 1);
    return;
  }
  const unsigned modifier = (modifiers & 0x300000u ? 1u : 0u) |
                            (modifiers & 0xc0000u ? 2u : 0u) |
                            (modifiers & 0x30000u ? 4u : 0u);
  field<const char *>(row, 8) = modifiers_names[modifier];
}

bool find_unmapped_control(volatile std::int32_t &result, std::int32_t first) {
  for (; first < input_profile_count; ++first) {
    const auto *const profile = input_profile(first);
    if (!field<Word>(profile, 0xc) || !field<Word>(profile, 8) ||
        field<Word>(profile, 0x10))
      continue;
    result = first;
    return true;
  }
  return false;
}

std::int32_t class_control_limit() {
  const auto car_class = first_nonzero_class_004233c0();
  const auto map = reinterpret_cast<std::uintptr_t>(STATE_PROVIDER(
      car_configuration_map_00725ab8, car_configuration_map_00724ab8));
  const auto *const configuration =
      field<const Bytes *>(reinterpret_cast<const void *>(
          map + 4u * (6u * static_cast<Word>(car_class) + 4u)));
  const auto template_index = field<Word>(configuration);
  const auto *const templates = field<const Bytes *const *>(
      STATE_PROVIDER(car_template_head_00727280, car_template_head_00726280));
  return static_cast<std::int32_t>(
      field<Word>(templates[template_index], 0x44) + 0xfu);
}

Word active_capture_word(unsigned offset, Word inactive = 0u) {
  const auto active = field<Bytes>(capture, 0x8e);
  const auto value = field<Word>(capture, offset);
  return active ? value : inactive;
}

constexpr auto *black_box_auxiliary =
    cell(STATE_PROVIDER(0x00bd1130, 0x00bd01a0));

#if defined(NR2003_SERVER_FOREGROUND)
bool out_of_car_model_has_links(const void *model) {
  return field<Bytes *>(model, 4) != nullptr;
}

constexpr unsigned model_pose_offset = 0x5ae;
constexpr unsigned pose_track_position = 0x3c;
constexpr float out_of_car_one = 1.0f;

// Server 00550220 rounds the scaled position to float before FISTP.
const Bytes *track_lane_sample(Word position, Word lane) {
  const auto *const scale = cell(0x00bf5e68);
  float scaled;
  __asm {
    mov eax, scale
    fld dword ptr [eax]
    fmul dword ptr position
  }
  const auto *const row =
      field<const Bytes *>(track_notify_rows_007483e0, 4u * lane);
  Word index;
  __asm {
    fstp dword ptr scaled
    fld dword ptr scaled
    fistp dword ptr index
  }
  return reinterpret_cast<const Bytes *>(reinterpret_cast<std::uintptr_t>(row) +
                                         0x1cu * index + 0x14u);
}

// 005501D0 also samples a track boundary. 0059EBA0 consumes only the position,
// but the boundary calculation still runs when the selected model is linked.
bool read_out_of_car_track_position(Word *position, float *boundary) {
  auto *const model = model_at(selected_model());
  if (!out_of_car_model_has_links(model))
    return false;
  const auto *const pose = field<const Bytes *>(model, model_pose_offset);
  const Word position_word = field<Word>(pose, pose_track_position);
  __asm {
    fld dword ptr position_word
    mov eax, position
    fstp dword ptr [eax]
  }
  const auto *const left = track_lane_sample(position_word, 1);
  float left_value;
  __asm {
    mov eax, left
    fld dword ptr [eax]
    fstp dword ptr left_value
  }
  const auto *const right = track_lane_sample(position_word, 2);
  float right_value;
  __asm {
    mov eax, right
    fld dword ptr [eax]
    fstp dword ptr right_value
  }
  const auto *const center = track_lane_sample(position_word, 0);
  constexpr float margin = 0.7f;
  // Return the selected boundary as the original 005501D0 caller does.
  __asm {
    mov ecx, center
    fld dword ptr [ecx]
    fld dword ptr left_value
    fsubr st(0), st(1)
    fld dword ptr right_value
    fsub st(0), st(2)
    fcompp
    fnstsw ax
    and ax, 4100h
    fstp st(0)
    jnz left_boundary
    fld dword ptr right_value
    fsub dword ptr margin
    jmp store_boundary
  left_boundary:
    fld dword ptr left_value
    fadd dword ptr margin
  store_boundary:
    mov ecx, boundary
    fstp dword ptr [ecx]
  }
  return true;
}

const Bytes *traffic_neighbor(const Bytes *model, unsigned offset) {
  const auto *const link = field<const Bytes *>(model, offset);
  return link ? link - 4 : nullptr;
}

enum class TrafficCheck : unsigned { continue_scan, stop_scan, too_close };

// Both directions compare the unrounded wrapped distance in ST0. Behind the
// selected car the speed also sets the closing-distance limit.
TrafficCheck check_traffic(Word from, Word to, const Bytes *model,
                           bool behind) {
  const float distance_limit = behind ? 150.0f : 10.0f;
  constexpr float speed_limit = 4.5f;
  constexpr float closing_time = 5.0f;
  Word magnitude;
  TrafficCheck result;
  __asm {
    push to
    push from
    call track_pair_forward_wrap_005168ba
    add esp, 8
    fcom dword ptr distance_limit
    fnstsw ax
    test ah, 5
    jp stop_scan
    mov eax, model
    mov eax, dword ptr [eax + 5aeh]
    cmp behind, 0
    jne behind_car

    fstp st(0)
    fld dword ptr [eax + 44h]
    fstp dword ptr magnitude
    and dword ptr magnitude, 7fffffffh
    fld dword ptr magnitude
    fcomp dword ptr speed_limit
    fnstsw ax
    jmp compare_speed

  behind_car:
    fld dword ptr [eax + 44h]
    fcom dword ptr speed_limit
    fnstsw ax
    test ax, 4100h
    jnz pop_pair
    fld dword ptr closing_time
    fmul st(0), st(1)
    fcomp st(2)
    fnstsw ax
  pop_pair:
    fstp st(0)
    fstp st(0)

  compare_speed:
    xor edx, edx
    test ax, 4100h
    jnz traffic_done
    mov edx, 2
    jmp traffic_done
  stop_scan:
    fstp st(0)
    mov edx, 1
  traffic_done:
    mov result, edx
  }
  return result;
}

// Server 0059EBA0 returns moving (2), no linked model (1), traffic (3), or
// clear (0).
Word out_of_car_traffic(const float *speed) {
  const auto *const model =
      static_cast<const Bytes *>(model_at(selected_model()));
  constexpr float stationary_limit = 2.5f;
  unsigned short status;
  __asm {
    mov eax, speed
    fld dword ptr [eax]
    fcomp dword ptr stationary_limit
    fnstsw ax
    mov status, ax
  }
  if ((status & 0x4100u) == 0) return 2;
  Word position;
  float boundary;
  if (!read_out_of_car_track_position(&position, &boundary))
    return 1;
  constexpr unsigned directions[]{4u, 8u};
  for (const auto offset : directions) {
    const bool behind = offset == 8;
    for (auto *neighbor = traffic_neighbor(model, offset); neighbor != model;
         neighbor = traffic_neighbor(neighbor, offset)) {
      const auto *const pose =
          field<const Bytes *>(neighbor, model_pose_offset);
      const auto other = field<Word>(pose, pose_track_position);
      const auto state =
          check_traffic(behind ? other : position, behind ? position : other,
                        neighbor, behind);
      if (state == TrafficCheck::too_close)
        return 3;
      if (state == TrafficCheck::stop_scan)
        break;
    }
  }
  return 0;
}

bool auxiliary_track_range(const void *point, Bytes *status) {
  return state_read_track_range_00536170(
             reinterpret_cast<TrackRangeDirectory *>(
                 track_range_directory_00bdae08),
             nullptr, point, field<std::int32_t>(black_box_auxiliary, 0x65),
             status) != 0;
}

// Server 005210D0 measures four contact points for the fixed garage control.
void refresh_auxiliary_contact() {
  auto &contact = field<float>(black_box_auxiliary, 0x104);
  auto &valid = field<Bytes>(black_box_auxiliary, 0x108);
  const auto *const model = field<const Bytes *>(black_box_auxiliary, 0x89);
  contact = 0.0f;
  valid = 1;
  const auto *const pose = field<const Bytes *>(model, model_pose_offset);
  if (!pose)
    return;
  if (!field<Bytes>(black_box_auxiliary, 0x8d)) {
    if (auxiliary_track_range(pose, nullptr))
      contact = 1.0f;
    else
      valid = 0;
    return;
  }

  constexpr float offsets[4][3] = {{2.0f, 1.0f, 0.0f},
                                   {2.0f, -1.0f, 0.0f},
                                   {-2.0f, 1.0f, 0.0f},
                                   {-2.0f, -1.0f, 0.0f}};
  constexpr float contact_step = 0.251f;
  auto *const contact_word = black_box_auxiliary + 0x104;
  unsigned long point[0x16];
  __movsd(point, reinterpret_cast<const unsigned long *>(pose), 0x16);
  const auto *const axes = reinterpret_cast<const float *>(pose + 0x58);
  // The native caller reuses this stack byte. The range routine only writes it
  // after its point-kind gate, so do not clear it between samples.
  Bytes status;
  for (const auto &offset : offsets) {
    float center[3];
    transform_replay_vector_005f6830(center, axes, offset);
    __asm {
      lea eax, center
      mov ecx, pose
      fld dword ptr [eax]
      fadd dword ptr [ecx]
      fld dword ptr [eax + 4]
      fadd dword ptr [ecx + 4]
      fld dword ptr [eax + 8]
      fadd dword ptr [ecx + 8]
      fxch st(2)
      fstp dword ptr [eax]
      fstp dword ptr [eax + 4]
      fstp dword ptr [eax + 8]
    }
    write_track_position_005f53e0(point, center);
    if (auxiliary_track_range(point, &status)) {
      __asm {
        mov eax, contact_word
        fld dword ptr [eax]
        fadd dword ptr contact_step
        fstp dword ptr [eax]
      }
    }
    Bytes sample_valid;
    __asm {
      mov al, status
      mov sample_valid, al
    }
    if (!sample_valid) valid = 0;
  }
}

// Server 005244E0 passes 00BD01A0 to 005234A0.
bool out_of_car_auxiliary_needs_attention() {
  using DamagePacket = const Bytes *(__thiscall *)(const Bytes *);
  const auto *model = field<const Bytes *>(black_box_auxiliary, 0x89);
  const auto packet_reader = field<DamagePacket>(field<const void *>(model), 4);
  const auto *const packet = packet_reader(model);
  if (!packet)
    return false;
  const auto damage = field<std::uint16_t>(packet, 2);
  unsigned damaged = 0;
  for (unsigned shift = 0; shift != 8; shift += 2)
    damaged += ((damage >> shift) & 3u) != 0;
  if (damaged > 1)
    return true;

  model = field<const Bytes *>(black_box_auxiliary, 0x89);
  if (const auto *const pose = field<const Bytes *>(model, model_pose_offset)) {
    unsigned short status;
    __asm {
      mov eax, pose
      fld dword ptr [eax + 78h]
      fcomp dword ptr [track_distance_zero]
      fnstsw ax
      mov status, ax
    }
    if ((status & 0x0500u) == 0x0100u) return true;
  }

  auto *const lock = const_cast<Bytes *>(model) + 0x524;
  lock_protected_005f53a0(lock);
  const auto *const encoded = field<const Word *>(model, 0x518);
  const auto *const mask = field<const Word *>(model, 0x520);
  const Word decoded[] = {field<Word>(encoded) ^ field<Word>(mask),
                          field<Word>(encoded, 4) ^ field<Word>(mask, 4)};
  unlock_protected_005f53b0(lock);
  constexpr float damage_limit = 0.0001f;
  unsigned short status;
  __asm {
    fld qword ptr decoded
    fcomp dword ptr damage_limit
    fnstsw ax
    mov status, ax
  }
  if ((status & 0x0500u) == 0x0100u) return true;

  refresh_auxiliary_contact();
  auto *const contact = black_box_auxiliary + 0x104;
  __asm {
    mov eax, contact
    fld dword ptr [eax]
    fcomp dword ptr out_of_car_one
    fnstsw ax
    mov status, ax
  }
  if (!(status & 0x0100u)) return false;
  return (field<Word>(packet, 0xc) & 0x3fu) == 0x3fu ||
         (field<Bytes>(packet, 0xe) & 0x80u) != 0;
}

void store_out_of_car_speed(Bytes *target, const Bytes *pose) {
  __asm {
    mov eax, pose
    fld dword ptr [eax + 14h]
    fld dword ptr [eax + 10h]
    fld dword ptr [eax + 0ch]
    fld st(0)
    fmul st(0), st(1)
    fld st(2)
    fmul st(0), st(3)
    faddp st(1), st(0)
    fld st(3)
    fmul st(0), st(4)
    faddp st(1), st(0)
    fsqrt
    mov eax, target
    fstp dword ptr [eax]
    fstp st(0)
    fstp st(0)
    fstp st(0)
  }
}
#endif
void write_black_box_controls(Bytes *target, [[maybe_unused]] Word flags) {
#if defined(NR2003_SERVER_FOREGROUND)
  // 00525620 dispatches 005233E0 on the fixed auxiliary object.
  field<Word>(target, 1) = field<Word>(black_box_auxiliary, 0xd6);
  field<Word>(target, 5) = 0;
  if (field<Bytes>(black_box_auxiliary, 0xd2))
    field<Word>(target, 5) = 1;
  if (field<Bytes>(black_box_auxiliary, 0xd3))
    field<Word>(target, 5) = field<Word>(target, 5) | 2u;
  for (unsigned offset = 9; offset != 0x25; offset += 4)
    field<Word>(target, offset) =
        field<Word>(black_box_auxiliary, 0xda + offset - 9);
  field<Bytes>(target, 0x25) = field<Bytes>(black_box_auxiliary, 0x11e);
  auto *const value = black_box_auxiliary + 0x11f;
  __asm {
        mov ecx, value
        fld dword ptr [ecx]
        fcomp dword ptr [track_distance_zero]
        fnstsw ax
        test ah, 44h
        setp al
        mov edx, target
        mov byte ptr [edx + 26h], al
  }
#else
  reinterpret_cast<VehicleAuxiliaryControl *>(black_box_auxiliary)
      ->write_controls_005238d0(target, flags);
#endif
}

Bytes *black_box_grid() {
  auto *const records = session_records();
#if defined(NR2003_SERVER_FOREGROUND)
  // 00539390 is an address calculation, not a nullable load.
  return reinterpret_cast<Bytes *>(reinterpret_cast<std::uintptr_t>(records) +
                                   0x106cu);
#else
  return reinterpret_cast<ModelPrepareInterface *>(records)->rows_00539880();
#endif
}

void copy_black_box_grid(Bytes *target, const Bytes *source) {
  __movsd(reinterpret_cast<unsigned long *>(target),
          reinterpret_cast<const unsigned long *>(source), 0x82);
  for (unsigned index = 0; index != 48; ++index, target += 10) {
    const auto flags = field<Word>(target, 4);
    field<Word>(target) = 0;
    field<Word>(target, 4) = flags & ~0x3ffu;
  }
}

constexpr auto *replay_flags = cell(STATE_PROVIDER(0x00b8f15c, 0x00b8e1cc));
constexpr auto *replay_count = cell(STATE_PROVIDER(0x00b8e586, 0x00b8d5f6));
constexpr auto *replay_cursor = cell(STATE_PROVIDER(0x00b8e596, 0x00b8d606));
constexpr auto *replay_oldest = cell(STATE_PROVIDER(0x00b70dbc, 0x00b6fe2c));

bool replay_ready() {
#if defined(NR2003_SERVER_FOREGROUND)
  return recording_ready_00500310();
#else
  return static_cast<std::uint8_t>(
             nr::physics::default_model_ready_00500800()) != 0;
#endif
}

bool replay_playing() {
#if defined(NR2003_SERVER_FOREGROUND)
  return recording_playing_00501f70();
#else
  return static_cast<std::uint8_t>(
             nr::physics::check_default_model_00502460()) != 0;
#endif
}

// Main 00501E40 / Server 00501950 use the ring's current logical origin.
std::int32_t replay_marker_direction() {
  if (!field<Word>(replay_cursor))
    return 0;
  const auto marker = field<Word>(replay_cursor, 0x1f);
  if (!marker)
    return 0;
  const auto current = field<Word>(replay_cursor, 8);
  if (!current || marker == current)
    return 0;
  const auto origin = field<Word>(replay_oldest);
  const bool before =
      current > marker ? (marker < origin ? current < origin : current > origin)
                       : (marker >= origin && current < origin);
  return before ? -1 : 1;
}

// Main 00500860 / Server 00500370. A direct speed rereads the live word.
void store_replay_speed(Bytes *target) {
  const bool playing = replay_playing();
  auto *const speed = replay_cursor + 0x14;
  const auto value = playing ? field<std::int32_t>(speed) : 0;
  if (!value) {
    __asm {
            mov edx, target
            fld dword ptr [track_distance_zero]
            fstp dword ptr [edx]
    }
  } else if (!field<Bytes>(speed, 4)) {
    __asm {
            mov ecx, speed
            mov edx, target
            fild dword ptr [ecx]
            fstp dword ptr [edx]
    }
  } else {
    const Word divisor = static_cast<Word>(value) + (value < 0 ? -1u : 1u);
    static constexpr float one = 1.0f;
    __asm {
            fild dword ptr divisor
            fdivr dword ptr [one]
            mov edx, target
            fstp dword ptr [edx]
    }
  }
}

// Main 00500900 / Server 00500410 reread both integers after the guards.
void store_replay_fraction(Bytes *target) {
  if (field<std::int32_t>(replay_count) <= 0 ||
      !field<Word>(replay_cursor, 8)) {
    __asm {
            mov edx, target
            fld dword ptr [track_distance_zero]
            fstp dword ptr [edx]
    }
    return;
  }
  auto *const remaining = replay_cursor + 0xc;
  auto *const total = replay_count;
  static constexpr float one = 1.0f;
  __asm {
        mov ecx, remaining
        mov edx, total
        fild dword ptr [ecx]
        fild dword ptr [edx]
        fsub dword ptr [one]
        fdivp st(1), st(0)
        mov edx, target
        fstp dword ptr [edx]
  }
}

#define METER_STATE                                                            \
  STATE_PROVIDER(context_state_005c2d40, context_state_005c2850)
#define METER_RATE STATE_PROVIDER(task_rate_005f7c50, task_get_rate_005f7760)
#define METER_LATENCY                                                          \
  STATE_PROVIDER(context_latency_005c32d0, context_latency_005c2de0)
#define METER_RATIO                                                            \
  STATE_PROVIDER(context_status_ratio_005c3320, context_status_ratio_005c2e30)
#define METER_ADJUST                                                           \
  STATE_PROVIDER(recorded_rate_adjust_005f7b20, task_rate_adjust_005f7630)

// Main 005C3290 / Server 005C2DA0. Return the unrounded quotient in ST0.
__declspec(naked) float __cdecl context_tick_delay(const std::uint8_t *) {
  __asm {
        push ecx
        push dword ptr [esp + 8]
        call METER_STATE
        add esp, 4
        cmp eax, 2
        jne no_delay
        mov ecx, [esp + 8]
        movzx eax, byte ptr [ecx + 22h]
        mov [esp + 8], eax
        fild dword ptr [esp + 8]
        fstp dword ptr [esp]
        call METER_RATE
        mov [esp + 8], eax
        fild dword ptr [esp + 8]
        fdivr dword ptr [esp]
        pop ecx
        ret
    no_delay:
        fldz
        pop ecx
        ret
  }
}

// Main 005C33B0 / Server 005C2EC0. Only the tick count rounds before division.
__declspec(naked) float __cdecl context_count_delay(const std::uint8_t *) {
  __asm {
        push ecx
        push dword ptr [esp + 8]
        call METER_STATE
        add esp, 4
        cmp eax, 2
        jne no_delay
        mov ecx, [esp + 8]
        fild dword ptr [ecx + 52h]
        fstp dword ptr [esp]
        call METER_RATE
        mov [esp + 8], eax
        fild dword ptr [esp + 8]
        fdivr dword ptr [esp]
        pop ecx
        ret
    no_delay:
        fldz
        pop ecx
        ret
  }
}
} // namespace

// Main 005351A0 / Server 00534CB0: read both DWORDs once. The low nibble
// takes precedence over bits 4..15; the upper half is not part of the order.
extern "C" std::uint32_t __cdecl
STATE_PROVIDER(rank_word_greater_005351a0,
               rank_word_greater_00534cb0)(const void *candidate,
                                           const void *best) {
  const auto candidate_word = field<Word>(candidate);
  const auto best_word = field<Word>(best);
  const auto candidate_kind = candidate_word & 0xfu;
  const auto best_kind = best_word & 0xfu;
  if (candidate_kind != best_kind)
    return candidate_kind > best_kind;
  return (candidate_word & 0xfff0u) > (best_word & 0xfff0u);
}

// Main 0053E310 / Server 0053DE20. ECX is an opaque receiver on entry and
// the best DWORD on exit; EAX returns the slot index. The first probe at
// +0x20 has index -1, followed by the 32 indexed slots at +0x24..+0xa0.
// The caller at 0041B217 supplies ESI but does not establish its class.
extern "C" __declspec(naked) std::int32_t __fastcall
STATE_PROVIDER(select_rank_slot_0053e310,
               select_rank_slot_0053de20)(const void *) {
  __asm {
    push ecx
    mov eax, dword ptr [esp]
    push ebp
    push esi
    and eax, 0ffff0000h
    push edi
    or ebp, -1
    mov dword ptr [esp + 0ch], eax
    or edi, -1
    lea esi, [ecx + 20h]
  rank_probe:
    test byte ptr [esi + 2], 1
    jne rank_advance
    lea eax, [esp + 0ch]
    push eax
    push esi
    call STATE_PROVIDER(rank_word_greater_005351a0, rank_word_greater_00534cb0)
    add esp, 8
    test al, al
    je rank_advance
    mov ecx, dword ptr [esi] // Reload the winner after the comparison.
    mov ebp, edi
    mov dword ptr [esp + 0ch], ecx
  rank_advance:
    inc edi
    add esi, 4
    cmp edi, 20h
    jl rank_probe
    pop edi
    mov eax, ebp
    pop esi
    pop ebp
    pop ecx
    ret
  }
}

// Slot 0x04: Main 00751400 / Server 00750468, no releasers.
void __cdecl STATE_PROVIDER(read_session_info_0059df30,
                            read_session_info_0059da40)(void **output,
                                                        Word argument) {
  const auto current = phase();
  const bool force_replay =
      argument && field<Bytes>(reinterpret_cast<const void *>(argument));
  auto *const target = cell(STATE_PROVIDER(0x00dacec8, 0x00dabf38));
  if (!force_replay && (current == 4 || current == 5)) {
    field<Word>(target) = live_session_index();
    field<Word>(target, 4) = live_session_row();
    field<Word>(target, 8) = live_session_stage();
    field<std::int32_t>(target, 0xc) = live_session_kind();
    copy_session_clock(target + 0x10,
                       cell(STATE_PROVIDER(0x00c067e4, 0x00c05854)));
    store_live_session_time(target + 0x18);
    const auto index = live_configuration_session_index();
    field<std::int32_t>(target, 0x20) =
        session_kind(session_configuration(), index);
    field<Word>(target, 0x24) = session_current_lap();
    field<Word>(target, 0x28) = field<Word>(session_configuration(), 0x40);
    field<Bytes>(target, 0x2c) =
        allow_configuration_eligibility() &&
        (!(field<Bytes>(session_configuration(), 0x64) & 1u) ||
         live_session_start_allowed());
    field<std::uint16_t>(target, 0x2d) =
        field<std::uint16_t>(session_race(), 0x2c);
  } else if (current == 1 || force_replay) {
    field<Word>(target) = field<Word>(recorded_session, 8);
    field<Word>(target, 4) = field<Word>(recorded_session, 0xc);
    field<Word>(target, 8) = field<Word>(recorded_session, 0x10);
    field<Word>(target, 0xc) = field<Word>(recorded_session, 0x14);
    copy_session_clock(target + 0x10, recorded_session);
    store_recorded_session_time(target + 0x18);
    field<Word>(target, 0x24) = 0;
    const auto last = field<std::int32_t>(session_configuration(), 0x67) - 1u;
    field<std::int32_t>(target, 0x20) =
        session_kind(session_configuration(), last);
    field<Word>(target, 0x28) = field<Word>(session_configuration(), 0x40);
    field<Bytes>(target, 0x2c) = 0;
    field<std::uint16_t>(target, 0x2d) = 0;
  } else {
    *output = nullptr;
    return;
  }
  *output = target;
}

// Slot 0x0D: Main 007514CC / Server 00750534, no releasers.
void __cdecl STATE_PROVIDER(read_nearby_opponents_0059e610,
                            read_nearby_opponents_0059e120)(void **output,
                                                            Word) {
  if (!in_live_phase()) {
    *output = nullptr;
    return;
  }
  auto *const own =
      static_cast<Bytes *>(model_at(static_cast<Word>(selected_model())));
  auto *const own_pose = own ? field<Bytes *>(own, 0x5ae) : nullptr;
  if (!own_pose) {
    *output = nullptr;
    return;
  }
  auto *const target = cell(STATE_PROVIDER(0x00db1910, 0x00db0980));
  field<Word>(target, 0x480) = field<Word>(own_pose, 0x3c);
  field<Word>(target, 0x484) = field<Word>(field<Bytes *>(own, 0x5ae), 0x44);
  field<Word>(target, 0x488) = selected_model();
  for (unsigned side = 0; side != 2; ++side) {
    const unsigned link_offset = side == 0 ? 4 : 8;
    const auto model_from_link = [](Bytes *link) {
      return link ? reinterpret_cast<Bytes *>(
                        reinterpret_cast<std::uintptr_t>(link) - 4u)
                  : nullptr;
    };
    auto *model = model_from_link(field<Bytes *>(own, link_offset));
    auto *row = target + 0x240 * side;
    for (unsigned index = 0; index != 48; ++index, row += 12) {
      field<Word>(row, 8) = 0xffffffffu;
      if (!model)
        continue;
      auto *const pose = field<Bytes *>(model, 0x5ae);
      if (pose && model != own) {
        const auto own_position = field<Word>(target, 0x480);
        const auto opponent_position = field<Word>(pose, 0x3c);
        if (positive_track_distance(own_position, opponent_position) ==
            (side == 0)) {
          field<Word>(row) = field<Word>(field<Bytes *>(model, 0x5ae), 0x3c);
          field<Word>(row, 4) = field<Word>(field<Bytes *>(model, 0x5ae), 0x44);
          field<Word>(row, 8) = field<Word>(model, 0x5b2);
          model = model_from_link(field<Bytes *>(model, link_offset));
          continue;
        }
      }
      model = nullptr;
    }
  }
  *output = target;
}

// Slot 0x10: Main 0075150C / Server 00750574, no releasers.
void __cdecl STATE_PROVIDER(read_replay_state_0059e8d0,
                            read_replay_state_0059e3e0)(void **output, Word) {
  phase();
  if (!replay_ready()) {
    *output = nullptr;
    return;
  }
  auto *const target = cell(STATE_PROVIDER(0x00db1fb0, 0x00db1020));
  field<Bytes>(target) =
      replay_playing() && field<std::int32_t>(replay_cursor, 0x10) >= 0;
  field<Bytes>(target, 1) =
      field<Bytes>(replay_flags) &&
      field<Bytes>(cell(STATE_PROVIDER(0x00b71de5, 0x00b70e55)));
  field<Bytes>(target, 2) =
      field<Bytes>(replay_flags) && field<Word>(replay_cursor, 0x1f);
  field<Bytes>(target, 3) = field<Bytes>(replay_cursor, 0x1e);
  field<std::int32_t>(target, 4) = replay_marker_direction();
  store_replay_speed(target + 8);
  store_replay_fraction(target + 0xc);
  const auto playing = replay_playing();
  const auto remaining = field<Word>(replay_cursor, 0xc);
  field<Word>(target, 0x10) = playing ? remaining : 0;
  const auto ready = replay_ready();
  const auto count = field<Word>(replay_count);
  field<Word>(target, 0x14) = ready ? count : 0;
  const auto initialized = field<Bytes>(replay_flags);
  const auto mode = field<Word>(cell(STATE_PROVIDER(0x00b715c4, 0x00b70634)));
  field<Word>(target, 0x18) = initialized ? mode : 0;
  *output = target;
}

// Slot 0x11: Main 00751524 / Server 0075058C, no releasers.
void __cdecl STATE_PROVIDER(read_control_mapping_0059e960,
                            read_control_mapping_0059e470)(void **output,
                                                           Word) {
  auto *const target = cell(STATE_PROVIDER(0x00dd5098, 0x00dd4108));
  auto *const pending_row = target + input_profile_count * control_row_size;
  auto *const status = pending_row + control_row_size;
  if (field<Bytes>(input_changed)) {
    auto *row = target;
    for (int index = 0; index != input_profile_count;
         ++index, row += control_row_size)
      format_control_row(row, input_profile(index), field<Bytes>(row, 0x14));
    auto &unmapped = field<std::int32_t>(status, 8);
    field<Bytes>(status, 0xc) = find_unmapped_control(unmapped, 0);
    const auto limit = class_control_limit();
    if (field<Bytes>(status, 0xc)) {
      for (;;) {
        const auto index = unmapped;
        if (index <= limit || index > 0x15)
          break;
        const bool found = find_unmapped_control(unmapped, index + 1);
        field<Bytes>(status, 0xc) = found;
        if (!found)
          break;
      }
    }
    field<Word>(status, 4) = field<Word>(status, 4) + 1u;
    field<Bytes>(input_changed) = 0;
  }
  field<Word>(status) = field<Word>(input_filters);
  const auto active = field<Bytes>(capture, 0x8e);
  field<Bytes>(status, 0xd) = active;
  if (active) {
    field<Word>(status, 0xe) = active_capture_word(0x44);
    field<Word>(status, 0x12) = active_capture_word(0x40, input_profile_count);
    field<Word>(status, 0x16) = active_capture_word(0x86);
    field<Word>(status, 0x1a) = active_capture_word(0x8a);
    volatile Bytes editable;
    format_control_row(pending_row, pending_input, editable);
  }
  *output = target;
}

// Slots 0x14: Main name cell 00751568 / Server 007505D0. Both release cells are
// null.
void __cdecl STATE_PROVIDER(read_car_telemetry_0059ee20,
                            read_car_telemetry_0059e930)(void **output,
                                                         std::uint32_t) {
  if (!in_live_phase()) {
    *output = nullptr;
    return;
  }
  auto *const model = static_cast<std::uint8_t *>(
      model_at(static_cast<std::uint32_t>(selected_model())));
  if (!field<std::uint32_t>(model, 4)) {
    *output = nullptr;
    return;
  }
  auto *const velocity = field<const std::uint8_t *>(model, 0x5ae) + 0xc;
  auto *const target = cell(STATE_PROVIDER(0x00e0ae6c, 0x00e09edc));
  __asm {
        mov ecx, velocity
        mov edx, target
        fld dword ptr [ecx + 8]
        fld dword ptr [ecx + 4]
        fld dword ptr [ecx]
        fld st(0)
        fmul st(0), st(1)
        fld st(2)
        fmul st(0), st(3)
        faddp st(1), st(0)
        fld st(3)
        fmul st(0), st(4)
        faddp st(1), st(0)
        fsqrt
        fstp dword ptr [edx]
        fstp st(0)
        fstp st(0)
        fstp st(0)
  }
  field<std::uint32_t>(target, 4) = field<std::uint32_t>(model, 0x14fc) & 7u;
  *output = target;
}

// Slots 0x17: Main 007515AC / Server 00750614, no releasers.
void __cdecl STATE_PROVIDER(read_audio_levels_0059f200,
                            read_audio_levels_0059ed10)(void **output,
                                                        std::uint32_t) {
  auto *const target = cell(STATE_PROVIDER(0x00dacef8, 0x00dabf68));
  auto *const home = context_home();
  const auto *const context = *home;
  if (context && METER_STATE(context) == 2) {
    __asm {
            mov eax, home
            push dword ptr [eax]
            call METER_LATENCY
            mov eax, home
            mov ecx, [eax]
            fadd st(0), st(0)
            push ecx
            mov edx, target
            fstp dword ptr [edx + 4]
            call context_tick_delay
            mov eax, home
            mov ecx, [eax]
            fadd st(0), st(0)
            push ecx
            mov edx, target
            fstp dword ptr [edx]
            call METER_RATIO
            mov eax, home
            mov ecx, [eax]
            mov edx, target
            fstp dword ptr [edx + 8]
            push ecx
            call context_count_delay
            mov edx, target
            fstp dword ptr [edx + 10h]
            add esp, 10h
    }
  } else {
    field<std::uint32_t>(target, 4) = 0;
    field<std::uint32_t>(target) = 0;
    field<std::uint32_t>(target, 8) = 0x3f800000;
    field<std::uint32_t>(target, 0x10) = 0;
  }
  __asm {
        call METER_ADJUST
        mov edx, target
        fstp dword ptr [edx + 0ch]
  }
  *output = target;
}

#if !defined(NR2003_SERVER_FOREGROUND)
namespace {
// Main 00540FA0 keeps both live reads of the stage.
__declspec(noinline) bool
background_driver_available_00540fa0(const void *recorder) {
  if (phase() != 4 || game_background_request_0055a5c0() != 0 ||
      network::controller_stage_thunk_005672e0() <= 0 ||
      network::controller_stage_thunk_005672e0() >= 5 ||
      field<std::int32_t>(recorder, 0x438) != 0 ||
      field<Bytes>(recorder, 0x43f) != 0)
    return false;
  const auto *const configuration = session_configuration();
  const auto track = field<std::int32_t>(recorder, 0x96d);
  if (track != field<std::int32_t>(configuration, 0x40))
    return false;
  const auto driver = selected_model();
  if (driver < 0)
    return false;
  auto *const model = model_at(driver);
  using ReadStatus = const void *(__thiscall *)(void *);
  const auto *const table = field<const Bytes *>(model);
  const auto *const status = field<ReadStatus>(table, 4)(model);
  if (field<std::uint32_t>(status, 0xc) & 0xfc00u)
    return false;
  const auto race = reinterpret_cast<std::uintptr_t>(
      network::client_race_interface_00538b30());
  return !(field<Bytes>(reinterpret_cast<const void *>(race + driver), 0x137) &
           2u);
}
} // namespace

// Main 0059DDC0: refresh each recorder field from the current interface.
void __cdecl read_background_state_0059ddc0(void **output, std::uint32_t) {
  if (!background_running_005f7c90()) {
    *output = nullptr;
    return;
  }
  auto *const snapshot = cell(0x00e0b598);
  field<std::int32_t>(snapshot, 0) = phase();
  field<std::int32_t>(snapshot, 4) = game_background_request_0055a5c0();
  const auto current = field<std::int32_t>(snapshot, 0);
  field<Bytes>(snapshot, 16) =
      current >= 3 && current <= 5 ? field<Bytes>(cell(0x00c06d30)) : 0;
  auto *const context = context_home();
  field<std::int32_t>(snapshot, 8) =
      network::valid_context_005c2cf0(*context)
          ? network::context_mode_005c2d20(*context)
          : 0;
  field<Word>(snapshot, 12) = field<Word>(input_filters);
  field<Bytes>(snapshot, 17) = network::model_frame_enabled_00551880();
  field<Bytes>(snapshot, 18) = background_driver_available_00540fa0(
      server_background_interface_00538b20());
  field<std::int32_t>(snapshot, 19) =
      field<std::int32_t>(server_background_interface_00538b20(), 0x438);
  field<Bytes>(snapshot, 23) =
      field<Bytes>(server_background_interface_00538b20(), 0x43d);
  field<Bytes>(snapshot, 24) =
      field<std::uint32_t>(server_background_interface_00538b20(), 0x42c) !=
      0xc3fa0000u;
  *output = snapshot;
}
#endif

// Main 0059EDD0 / Server 0059E8E0: one recorder byte, then active and track
// records.
void __cdecl STATE_PROVIDER(read_car_setup_0059edd0,
                            read_car_setup_0059e8e0)(void **output,
                                                     std::uint32_t) {
  if (!in_live_phase()) {
    *output = nullptr;
    return;
  }

  constexpr auto recorder = STATE_PROVIDER(server_background_interface_00538b20,
                                           background_recorder_00538630);
  static constexpr unsigned setup_size = 0xefd;
  auto *const target = cell(STATE_PROVIDER(0x00dacf18, 0x00dabf88));
  auto *const active = target + 1;
  auto *const track = active + setup_size;
  const auto copy_and_calibrate = [](Bytes *destination, const Bytes *source) {
    __movsd(reinterpret_cast<unsigned long *>(destination),
            reinterpret_cast<const unsigned long *>(source), setup_size / 4);
    field<Bytes>(destination, setup_size - 1) =
        field<Bytes>(source, setup_size - 1);
    apply_setup_calibration_00425ad0(destination);
  };

  field<Bytes>(target) = field<Bytes>(recorder(), 0x43e);
  copy_and_calibrate(active, cell(STATE_PROVIDER(0x00c055c0, 0x00c04630)));
  refresh_live_setup_00425c20(active);
  copy_and_calibrate(track, cell(STATE_PROVIDER(0x00c03350, 0x00c023c0)));
  *output = target;
}

// Main 00540260 / Server 0053FD70 compare the recorder's inspection key.
// The pointer getter repeats the comparison on a fresh receiver.
void __cdecl STATE_PROVIDER(read_track_inspection_0059eeb0,
                            read_track_inspection_0059e9c0)(void **output,
                                                            std::uint32_t) {
  constexpr auto recorder = STATE_PROVIDER(server_background_interface_00538b20,
                                           background_recorder_00538630);
  const auto matches_inspection = [](const void *receiver) {
    const auto *const configuration = session_configuration();
    const auto key = field<Word>(receiver, 0x96d);
    return key == field<Word>(configuration, 0x40);
  };
  if (phase() < 4 || !recorder() || !matches_inspection(recorder())) {
    *output = nullptr;
    return;
  }
  auto *const target = cell(STATE_PROVIDER(0x00daceb8, 0x00dabf28));
  static_cast<void>(recorder());
  static_cast<void>(recorder());
  field<std::uint16_t>(target, 2) =
      field<std::uint16_t>(cell(STATE_PROVIDER(0x00be0dee, 0x00bdfe5e)));
  static_cast<void>(recorder());
  field<std::uint16_t>(target) =
      field<std::uint16_t>(cell(STATE_PROVIDER(0x00be0dec, 0x00bdfe5c)));
  auto *const receiver = static_cast<Bytes *>(recorder());
  field<Bytes *>(target, 4) =
      matches_inspection(receiver) ? receiver + 0x971 : nullptr;
  *output = target;
}

// Slot 0x19: Main 0059EAC0 / Server 0059E5D0, no releaser.
void __cdecl STATE_PROVIDER(read_spcc_text_0059eac0,
                            read_spcc_text_0059e5d0)(void **output,
                                                     std::uint32_t) {
  *output = nullptr;
  if (!in_live_phase())
    return;
  auto *const target =
      reinterpret_cast<wchar_t *>(cell(STATE_PROVIDER(0x00e0b198, 0x00e0a208)));
  // 00453150 -> 00454930 reads the voice text ready byte.
  const auto ready = STATE_PROVIDER(session_voice_text_ready_008a19bd,
                                    field<std::uint8_t>(cell(0x008a0a2d)));
  const auto *const text =
      STATE_PROVIDER(session_voice_text_008a1a48,
                     reinterpret_cast<const wchar_t *>(cell(0x008a0ab8)));
  STATE_PROVIDER(crt_wide_copy_006c5ac2,
                 crt_wide_copy_006c55d2)(target, ready ? text : nullptr);
  *output = target;
}

// Slot 0x1A: Main 007515F0 / Server 00750658, no releasers.
void __cdecl STATE_PROVIDER(read_black_box_0059eb00,
                            read_black_box_0059e610)(void **output,
                                                     Word argument) {
  *output = nullptr;
  auto *const target = cell(STATE_PROVIDER(0x00e0ae78, 0x00e09ee8));
  auto **const session = reinterpret_cast<void **>(target + 0x30e);
  auto **const entries = reinterpret_cast<void **>(target + 0x312);
  auto **const laps = reinterpret_cast<void **>(target + 0xfd);
  auto **const results = reinterpret_cast<void **>(target + 0x30a);
  auto **const opponents = reinterpret_cast<void **>(target + 0x316);
  auto **const weather = reinterpret_cast<void **>(target + 0x31a);
  field<void *>(session) = nullptr;
  field<void *>(entries) = nullptr;
  field<void *>(laps) = nullptr;
  field<void *>(results) = nullptr;
  field<void *>(opponents) = nullptr;
  field<void *>(weather) = nullptr;
  if (!in_live_phase())
    return;

  field<Bytes>(target) = field<Word>(black_box_auxiliary, 0x93) == 1;
  field<std::int32_t>(target, 0x27) = live_session_kind();
  field<Word>(target, 0x2f) = live_session_row();
  field<Word>(target, 0x2b) = live_session_index();
#if defined(NR2003_SERVER_FOREGROUND)
  field<Word>(target, 0x33) = field<Word>(cell(0x00c059da));
#else
  field<std::int32_t>(target, 0x33) = background_track_key_0055a6f0();
#endif
  field<Bytes>(target, 0x31e) =
      field<Bytes>(session_configuration(), 0x64) & 1u;
  field<std::uint16_t>(target, 0xf7) =
      field<std::uint16_t>(session_race(), 0x2c);
  using RaceWord = Word(__thiscall *)(void *);
  auto *const race = session_race();
  field<Word>(target, 0xf9) =
      field<RaceWord>(field<const void *>(race), 0x34)(race);

  const auto flags = field<Word>(reinterpret_cast<const void *>(argument));
  if (flags & 0x9u)
    STATE_PROVIDER(read_session_info_0059df30,
                   read_session_info_0059da40)(session, 0);
  if (flags & 0x7u)
    STATE_PROVIDER(read_entry_list_0059e160, read_entry_list_0059dc70)(entries,
                                                                       0);
  if (flags & 0x5u)
    STATE_PROVIDER(read_current_laps_0059e540, read_current_laps_0059e050)(laps,
                                                                           0);
  if (flags & 0x7u) {
    STATE_PROVIDER(read_results_0059e2a0, read_results_0059ddb0)(results, 0);
    for (Word index = 0; index != 48; ++index)
      field<Word>(target, 0x37 + 4 * index) =
          STATE_PROVIDER(network::recorded_result_class_00594f10,
                         recorded_result_class_00594a20)(index);
  }
  if ((flags & 2u) && field<Word>(target, 0x27) == 7) {
    const auto *const result = field<const Bytes *>(results);
    if (!result || field<std::int32_t>(result, 0x1f6) < 1) {
      if (const auto *const grid = black_box_grid())
        copy_black_box_grid(target + 0x101, grid);
    }
  }
  if (flags & 4u)
    STATE_PROVIDER(read_nearby_opponents_0059e610,
                   read_nearby_opponents_0059e120)(opponents, 0);
  if (flags & 0x5e8u)
    write_black_box_controls(target, flags);
  if (flags & 1u)
    STATE_PROVIDER(read_weather_0059e820, read_weather_0059e330)(weather, 0);
  *output = target;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Slot 0x16: lockedstOutOfCarInfo has no releaser.
void __cdecl read_out_of_car_info_0059ea40(void **output, Word) {
  if (!in_live_phase()) {
    *output = nullptr;
    return;
  }

  const auto *const configuration = session_configuration();
  const auto index = live_session_index();
  const auto *const model = model_at(selected_model());
  auto *const target = cell(0x00dee050);
  field<Bytes>(target, 9) =
      field<std::int16_t>(reinterpret_cast<const void *>(
          reinterpret_cast<std::uintptr_t>(configuration) + 8u * index +
          0x6b)) == 7;
  if (model_frame_enabled_00551390() &&
      out_of_car_model_has_links(model_at(selected_model()))) {
    store_out_of_car_speed(target,
                           field<const Bytes *>(model, model_pose_offset));
    field<Word>(target, 4) =
        out_of_car_traffic(reinterpret_cast<const float *>(target));
    static_cast<void>(startup_slot_00bdfeb8); // 00538650 -> 0053DEA0
    field<Bytes>(target, 8) = selected_model_in_track_range();
    field<Bytes>(target, 0xa) =
        live_session_kind() != 7 ||
        (static_cast<std::int32_t>(live_session_stage()) >= 4 &&
         !field<Bytes>(startup_slot_00bdfeb8, 0x2ac));
    field<Bytes>(target, 0xb) = out_of_car_auxiliary_needs_attention();
  } else {
    field<Word>(target) = 0;
    field<Word>(target, 4) = 0;
    field<Bytes>(target, 8) = 1;
    field<Bytes>(target, 0xa) = 0;
    field<Bytes>(target, 0xb) = 0;
  }
  *output = target;
}
#endif

// Slots 0x1B: Main 00751608 / Server 00750670, no releasers.
void __cdecl STATE_PROVIDER(read_penalty_log_0059ed90,
                            read_penalty_log_0059e8a0)(void **output,
                                                       std::uint32_t) {
  if (!in_live_phase()) {
    *output = nullptr;
    return;
  }
  auto *const target = cell(STATE_PROVIDER(0x00daed18, 0x00dadd88));
  auto *const source = cell(STATE_PROVIDER(0x00bdb5e0, 0x00bda650));
  *static_cast<volatile std::uint8_t *>(target) =
      field<std::uint8_t>(source, 0x3f0);
  copy_penalty_log(target + 1, source);
  *output = target;
}

#if defined(NR2003_SERVER_FOREGROUND)
// Slot 0x1D (007506A8). 0059D820 dispatches command 5; 0059D8B0 clears via 6.
void __cdecl read_ejected_players_0059d820(void **output,
                                           std::uint32_t argument) {
  struct QueueView {
    const unsigned long *rows;
    std::int32_t count;
  };
  static_assert(sizeof(QueueView) == 8);
  const auto clear = *reinterpret_cast<const volatile std::uint8_t *>(argument);
  QueueView view;
  game_background_bind_queue_0074cb60(5, &view);
  auto &count = field<std::int32_t>(cell(0x00dd4048));
  if (view.count != count) {
    count = view.count;
    if (view.count > 0x400)
      count = view.count = 0x400;
    auto *const target = cell(0x00db1048);
    __movsd(reinterpret_cast<unsigned long *>(target), view.rows,
            (static_cast<std::uint32_t>(view.count) * 140u) / 4);
    *output = target;
  }
  if (clear) {
    count = 0;
    game_background_bind_queue_0074cb60(6, nullptr);
  }
}
#endif
} // namespace nr2003::core / nr2003::server

#undef METER_ADJUST
#undef METER_RATIO
#undef METER_LATENCY
#undef METER_RATE
#undef METER_STATE
#undef STATE_PROVIDER
