#if defined(NR2003_SERVER_FOREGROUND)

#include "game_main.h"
#include "menus/player_target_reset.h"
#include "network/tapi_static_startup.h"
#include "runtime/rts.h"
#include "runtime/rts_startup.h"
#include "session_race_cleanup.h"

namespace nr2003::server {

extern volatile std::uint32_t session_window_mode_0072b328;
extern std::uint8_t server_zero_state_00760000[0x84f000];
const void *startup_integer_methods();

std::uint32_t __cdecl
begin_session_window_0060dfd0(std::uint32_t width, std::uint32_t height,
                              std::uint32_t format, std::uint32_t mode,
                              std::uint32_t options, std::uint32_t adapter);
void __cdecl prepare_session_profile_00454db0();
std::uint32_t __cdecl begin_session_resources_00582c80();
std::uint32_t __cdecl begin_session_models_00584db0();
std::uint32_t __cdecl begin_session_views_00453190();
std::uint32_t __cdecl save_session_player_00444fc0();
void __cdecl end_session_views_004531a0();
void __cdecl end_session_models_00584ed0();
void __cdecl end_session_resources_00582ce0();
void __cdecl end_session_window_0060e2d0();

std::uint32_t __cdecl initialize_game_session_0043ea00();
void __cdecl end_game_session_stages_0043eac0();

namespace {
template <class T> volatile T &session_cell(unsigned address) {
  return *reinterpret_cast<volatile T *>(server_zero_state_00760000 +
                                         (address - 0x00760000));
}

using ReleaseSessionResource = void(__thiscall *)(void *, std::uint32_t);
} // namespace

// Server 004514D0 uses the same named RTS imports as Main.
void __cdecl prepare_session_topics_004514d0() {
  core::SeriesIntegerProfile profile;
  auto &mask = session_cell<std::uint32_t>(0x00897984);
  const auto *description = reinterpret_cast<const char *>(
      server_zero_state_00760000 + (0x0089d46a - 0x00760000));
  core::construct_profile_005cfd02(&profile.value, nullptr, 0, "SPCC",
                                   "topic_mask", description, 2, 2);
  const auto value = mask;
  static_cast<volatile core::SeriesIntegerProfile &>(profile).destination =
      const_cast<std::uint32_t *>(&mask);
  static_cast<volatile core::SeriesIntegerProfile &>(profile).default_value =
      value;
  static_cast<volatile core::SeriesIntegerProfile &>(profile).current_value =
      value;
  static_cast<volatile core::SeriesProfileValue &>(profile.value).table =
      static_cast<void **>(const_cast<void *>(startup_integer_methods()));
  ::fileChDir(::fileGetHomeDir());
  ::ProfileManager::Load(0, "core.ini");
  profile.value.destroy_005cfcd2();
}

// Server 00463D00 clears the file word even when the close fails.
std::uint32_t __cdecl close_session_profile_file_00463d00() {
  auto &file = session_cell<PapyFile *>(0x008b4a80);
  auto *const open_file = file;
  const bool closed =
      !open_file || static_cast<int>(::fileClose(open_file)) != 0;
  file = nullptr;
  return closed;
}

// Server 00463B40 reloads the profile object after closing its file.
void __cdecl close_session_profile_resource_00463b40() {
  auto &resource = session_cell<void *>(0x008b4978);
  if (!resource)
    return;
  close_session_profile_file_00463d00();
  if (auto *const object = resource) {
    auto *const table = *static_cast<void **volatile *>(object);
    reinterpret_cast<ReleaseSessionResource>(table[0])(object, 1);
  }
  resource = nullptr;
}

// Server 004C14F0 uses slot one of the shared resource.
void __cdecl close_session_shared_resource_004c14f0() {
  auto &resource = session_cell<void *>(0x008d0298);
  if (auto *const object = resource) {
    auto *const table = *static_cast<void **volatile *>(object);
    reinterpret_cast<ReleaseSessionResource>(table[1])(object, 1);
    resource = nullptr;
  }
}

// Server 005CF8C0 jumps through the ProfileManager::SetDefaults import.
std::int32_t __cdecl reset_session_profile_defaults_005cf8c0() {
  return static_cast<std::int32_t>(::ProfileManager::SetDefaults());
}

// Server 0043E9F0..0043E9FB.
std::uint32_t __cdecl begin_game_session_0043e9f0() {
  return initialize_game_session_0043ea00() != 0;
}

// Server 0043EA00..0043EA95.
std::uint32_t __cdecl initialize_game_session_0043ea00() {
  const auto mode = session_window_mode_0072b328;
  const volatile auto &configuration = game_configuration_0072b310;
  std::uint32_t width = 800, height = 600;
  if (mode != 0) {
    height = static_cast<std::uint32_t>(configuration.height);
    width = static_cast<std::uint32_t>(configuration.width);
  }
  const auto adapter = static_cast<std::uint32_t>(configuration.adapter);
  const auto option = static_cast<std::uint32_t>(configuration.window_option);
  // Each SETNE replaces only the low byte of the original option word.
  const auto option_high = option & 0xffffff00u;
  const auto option_word =
      option_high | static_cast<std::uint32_t>(option != 0);
  const auto mode_word = option_high | static_cast<std::uint32_t>(mode != 0);
  const auto format = static_cast<std::uint32_t>(configuration.depth);
  if (begin_session_window_0060dfd0(width, height, format, mode_word,
                                    option_word, adapter) != 1)
    return 0;

  prepare_session_profile_00454db0();
  reset_session_profile_defaults_005cf8c0();
  if (begin_session_resources_00582c80() == 1) {
    if (begin_session_models_00584db0() == 1) {
      prepare_session_topics_004514d0();
      if (begin_session_views_00453190() != 0)
        return 1;
      end_session_models_00584ed0();
    }
    end_session_resources_00582ce0();
  }
  end_session_window_0060e2d0();
  return 0;
}

// Server 0043EAA0..0043EABD.
void __cdecl end_game_session_0043eaa0() {
  save_session_player_00444fc0();
  reset_profile_targets_0045ab30();
  close_session_race_005869c0();
  close_session_profile_resource_00463b40();
  close_session_shared_resource_004c14f0();
  end_game_session_stages_0043eac0();
}

// Server 0043EAC0..0043EAD3 is the teardown suffix.
void __cdecl end_game_session_stages_0043eac0() {
  end_session_views_004531a0();
  end_session_models_00584ed0();
  end_session_resources_00582ce0();
  end_session_window_0060e2d0();
}

} // namespace nr2003::server

#else

#include "../menus/player_target_reset.h"
#include "game_main.h"
#include "game_session_lifecycle.h"

namespace nr2003::core {
namespace {
std::uint32_t configuration_word(const std::int32_t &value) {
  return *reinterpret_cast<const volatile std::uint32_t *>(&value);
}
} // namespace

// Main 0043E9F0..0043E9FB returns a complete zero-or-one DWORD.
std::uint32_t __cdecl begin_game_session_0043e9f0() {
  return initialize_game_session_0043ea00() != 0;
}

// Main 0043EA00..0043EA95. Each failed stage releases only its completed
// predecessors.
std::uint32_t __cdecl initialize_game_session_0043ea00() {
  const auto mode = session_window_mode_0072c328;
  std::uint32_t width = 800, height = 600;
  if (mode != 0) {
    height = configuration_word(game_configuration_0072c310.height_0072c320);
    width = configuration_word(game_configuration_0072c310.width_0072c31c);
  }
  const auto adapter =
      configuration_word(game_configuration_0072c310.value_0072c310);
  const auto option =
      configuration_word(game_configuration_0072c310.option_0072c318);
  const auto option_word =
      (option & 0xffffff00u) | static_cast<std::uint32_t>(option != 0);
  const auto mode_word =
      (option & 0xffffff00u) | static_cast<std::uint32_t>(mode != 0);
  const auto format =
      configuration_word(game_configuration_0072c310.value_0072c324);
  if (begin_session_window_0060e4c0(width, height, format, mode_word,
                                    option_word, adapter) != 1)
    return 0;

  prepare_session_profile_00454db0();
  reset_session_profile_defaults_005cfdb0();
  if (begin_session_resources_00583170() == 1) {
    if (begin_session_models_005852a0() == 1) {
      prepare_session_topics_004514d0();
      if (begin_session_views_00453190() != 0)
        return 1;
      end_session_models_005853c0();
    }
    end_session_resources_005831d0();
  }
  end_session_window_0060e7c0();
  return 0;
}

// Main 0043EAA0..0043EABD and 0043EAC0..0043EAD3 form one teardown path.
void __cdecl end_game_session_0043eaa0() {
  save_session_player_00444fc0();
  reset_player_targets_0045ab30();
  close_session_race_00586eb0();
  close_session_profile_resource_00463b40();
  close_session_shared_resource_004c1590();
  end_session_views_004531a0();
  end_session_models_005853c0();
  end_session_resources_005831d0();
  end_session_window_0060e7c0();
}
} // namespace nr2003::core

#endif

#include "background_state_acquire.h"
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
#include "graphics/main_model_render_selection.h"

namespace nr2003::server {
struct StartupRecords;
struct StartupInterface76a1b0;
struct StartupInterface86aea0;
struct StartupInterface7a5a08;
struct StartupInterface86ae78;
struct StartupNamedRecord7bd4a0;
extern StartupRecords *volatile records_interface_00bdfea8;
extern StartupInterface76a1b0 *volatile startup_slot_00bdfeac;
extern StartupInterface86aea0 *volatile startup_slot_00bdfeb4;
extern StartupInterface7a5a08 *volatile startup_slot_00bdfeb8;
extern StartupInterface86ae78 *volatile startup_slot_00bdfebc;
extern StartupNamedRecord7bd4a0 *volatile *volatile startup_slot_00bdfecc;
extern volatile std::int32_t race_results_pending_0074b8d4;
std::uint8_t *__cdecl background_recorder_00538630();
std::uint32_t __cdecl advance_race_results_pending_005446a0();
std::int32_t __cdecl task_get_rate_005f7760();
bool __cdecl in_server_005f83a0();
void *__fastcall reset_model_aux_0059f5a0(void *);
void __fastcall
clear_background_state_0059b5f0(core::BackgroundStateServicePrefix *);
} // namespace nr2003::server
#else
#include "background_configuration_file.h"
#include "background_state_update.h"
#include "game_background.h"
#include "game_server_session_control.h"
#include "game_server_status_packets.h"
#include "network/record_controller_finish.h"
#include "network/recording_result_state.h"
#include "network/session_result_native_construction.h"
#include "network/socket_service.h"
#include "physics/model_initialize.h"
#include "task_scheduler.h"

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
#endif

#pragma runtime_checks("", off)
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

#pragma pack(push, 1)
template <class T> struct FinishField {
  T value;
};
#pragma pack(pop)

template <class T = Word>
volatile T &finish_field(void *base, Word offset = 0) {
  return reinterpret_cast<volatile FinishField<T> *>(
             reinterpret_cast<Word>(base) + offset)
      ->value;
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace target = nr2003::server;
Byte *finish_cell(Word address) {
  return target::server_zero_state_00760000 + (address - 0x00760000u);
}
constexpr Word live_session = 0x00beae59, replay_session = 0x00c05848;
constexpr Word list_head = 0x00c077d8, list_count = 0x00c077dc,
               auxiliary_rows = 0x00c07818;
constexpr auto in_server = target::in_server_005f83a0;
constexpr auto advance_generation =
    target::advance_race_results_pending_005446a0;
constexpr auto task_rate = target::task_get_rate_005f7760;
constexpr auto selected_model = target::selected_model_index_0055a610;
constexpr auto reset_auxiliary_row = target::reset_model_aux_0059f5a0;
Word generation() {
  return static_cast<Word>(target::race_results_pending_0074b8d4);
} // 005446C0
void *first_object() { return target::records_interface_00bdfea8; }
void *second_object() { return target::startup_slot_00bdfeac; }
constexpr auto recorder_object = target::background_recorder_00538630;
void *race_object() { return target::startup_slot_00bdfeb4; }
void *model_object() { return target::startup_slot_00bdfeb8; }
void *controller_object() { return target::startup_slot_00bdfebc; }
void *named_record(Word index) { return target::startup_slot_00bdfecc[index]; }
#else
namespace target = nr2003::core;
namespace network = nr2003::network;
Byte *finish_cell(Word address) {
  return target::main_zero_state_00761000 + (address - 0x00761000u);
}
constexpr Word live_session = 0x00bebde9, replay_session = 0x00c067d8;
constexpr Word list_head = 0x00c08768, list_count = 0x00c0876c,
               auxiliary_rows = 0x00c087a8;
constexpr auto in_server = target::in_server_005f8890;
constexpr auto advance_generation = target::advance_server_generation_00544b90;
constexpr auto task_rate = network::task_rate_005f7c50;
constexpr auto selected_model = target::selected_server_model_0055ab00;
constexpr auto reset_auxiliary_row = nr::physics::initialize_model_aux_0059fa90;
constexpr auto generation = target::game_server_mode_00544bb0;
constexpr auto first_object = target::background_first_object_00538b00;
constexpr auto second_object = target::background_second_object_00538b10;
constexpr auto recorder_object = target::server_background_interface_00538b20;
constexpr auto race_object = network::client_race_interface_00538b30;
constexpr auto model_object = target::background_model_interface_00538b40;
constexpr auto controller_object = network::record_controller_receiver_00538b50;
constexpr auto named_record = target::background_record_interface_00538b90;
#endif

// Main 005BF4F0 / Server 005BF000. The mode and rate calls precede the later
// source reads.
__declspec(noinline) void __fastcall restore_finish_session(Byte *descriptor) {
  const bool server = in_server();
  const Word index = finish_field(descriptor, 8);
  if (server) {
    finish_field(finish_cell(live_session)) = index;
    finish_field(finish_cell(live_session), 4) = advance_generation();
    finish_field(finish_cell(live_session), 8) = finish_field(descriptor, 0xc);
    finish_field(finish_cell(live_session), 0xcu) =
        finish_field(descriptor, 0x10);
    return;
  }
  finish_field(finish_cell(replay_session)) = index;
  finish_field(finish_cell(replay_session), 4) = generation();
  finish_field(finish_cell(replay_session), 8) = finish_field(descriptor, 0xc);
  const auto rate = task_rate();
  const auto quotient = finish_field<std::int32_t>(descriptor, 0x10) / rate;
  Word words[2];
  __asm {
        fild dword ptr [quotient]
        fstp qword ptr [words]
  }
  finish_field(finish_cell(replay_session), 0xc) = words[0];
  finish_field(finish_cell(replay_session), 0x10) = words[1];
}

template <class T = Word>
void copy_lanes(void *target, Byte *source, Word first, Word end) {
  for (Word offset = first; offset != end; offset += sizeof(T))
    finish_field<T>(target, offset) = finish_field<T>(source, offset);
}

void copy_forward_words(Byte *target, const Byte *source, Word count) {
  __movsd(reinterpret_cast<unsigned long *>(target),
          reinterpret_cast<const unsigned long *>(source), count);
}

struct FinishSnapshotCopy {
  __declspec(noinline) void *__thiscall
  header(Byte *source); // Main 005C1D50 / 005C1F20; Server 005C1860 / 005C1A30
  __declspec(noinline) void *__thiscall
  recorder(Byte *source); // Main 005C1CB0 / Server 005C17C0
  __declspec(noinline) void *__thiscall
  model_flags(Byte *source); // Main 005C1D90 / Server 005C18A0
  __declspec(noinline) void *__thiscall
  named(Byte *source); // Main 005C1E50 / Server 005C1960
#if defined(NR2003_SERVER_FOREGROUND)
  __declspec(noinline) void *__thiscall model(Byte *);      // Server 005C15B0
  __declspec(noinline) void *__thiscall pair(Byte *source); // Server 005C1A10
#endif
};

void *__thiscall FinishSnapshotCopy::header(Byte *source) {
  copy_lanes(this, source, 4, 0x24);
  return this;
}

void *__thiscall FinishSnapshotCopy::recorder(Byte *source) {
  copy_lanes(this, source, 4, 0x24);
  copy_lanes<Byte>(this, source, 0x24, 0x224);
  copy_lanes(this, source, 0x224, 0x228);
  copy_lanes<Byte>(this, source, 0x228, 0x428);
  copy_lanes(this, source, 0x428, 0x42c);
  return this;
}

void *__thiscall FinishSnapshotCopy::model_flags(Byte *source) {
  copy_lanes(this, source, 4, 0x2ac);
  copy_lanes<Byte>(this, source, 0x2ac, 0x2af);
  return this;
}

void *__thiscall FinishSnapshotCopy::named(Byte *source) {
  copy_lanes(this, source, 4, 0x2c);
  copy_lanes<std::uint16_t>(this, source, 0x2c, 0x2e);
  copy_lanes(this, source, 0x2e, 0x36);
  copy_lanes<std::uint16_t>(this, source, 0x36, 0x3a);
  copy_lanes<Byte>(this, source, 0x3a, 0x3b);
  copy_lanes(this, source, 0x3b, 0x8b);
  copy_lanes(this, source, 0x8f, 0x9b);
  return this;
}

#if defined(NR2003_SERVER_FOREGROUND)
void *__thiscall FinishSnapshotCopy::model(Byte *) {
  auto *const home =
      reinterpret_cast<volatile Word *>(_AddressOfReturnAddress()) + 1;
  auto *const source = reinterpret_cast<Byte *>(home[0]);
  auto *const target = reinterpret_cast<Byte *>(this);
  const auto copy_chunks = [&](Word offset, Word count) {
    home[0] = count;
    do {
      copy_forward_words(target + offset, source + offset, 0x82);
      offset += 0x208;
      count = home[0] - 1u;
      home[0] = count;
    } while (count);
  };
  copy_lanes(this, source, 4, 0x2c);
  copy_chunks(0x2c, 9);
  copy_lanes<Byte>(this, source, 0x1274, 0x127e);
  copy_lanes(this, source, 0x127e, 0x1286);
  copy_lanes<Byte>(this, source, 0x1286, 0x1287);
  copy_chunks(0x1287, 44);
  copy_lanes<Byte>(this, source, 0x6be7, 0x10328);
  return this;
}

void *__thiscall FinishSnapshotCopy::pair(Byte *source) {
  copy_lanes(this, source, 4, 0xc);
  return this;
}
#endif

// Main 005C0270 / Server 005BFD80 are byte-identical. Each getter reads its
// live slot.
__declspec(noinline) void __fastcall restore_finish_snapshot(Byte *snapshot) {
  auto *source = snapshot + 8;
  auto *target = static_cast<Byte *>(static_cast<void *>(first_object()));
#if defined(NR2003_SERVER_FOREGROUND)
  reinterpret_cast<FinishSnapshotCopy *>(target)->model(source);
#else
  reinterpret_cast<network::SessionInterfaceCopy *>(target)->model_005c1aa0(
      source);
#endif
  for (Word offset = 0x10328; offset != 0xa46c0; offset += 0x18b44)
    copy_forward_words(target + offset, source + offset, 0x62d1);
  for (Word offset = 0xa46c0; offset != 0xac960; offset += 0x1054)
    copy_forward_words(target + offset, source + offset, 0x415);
  copy_lanes(target, source, 0xac960, 0xac968);
  copy_lanes<Byte>(target, source, 0xac968, 0xac969);
  copy_lanes(target, source, 0xac969, 0xac971);
  copy_lanes<Byte>(target, source, 0xac971, 0xac972);
  copy_forward_words(target + 0xac972, source + 0xac972, 8);
  copy_lanes(target, source, 0xac992, 0xac99a);
  copy_lanes<Byte>(target, source, 0xac99a, 0xac9a2);

  source = snapshot + 0xac9aa;
  auto *const second = second_object();
  reinterpret_cast<FinishSnapshotCopy *>(second)->header(source);
  copy_lanes(second, source, 0x24, 0xe8);

  source = snapshot + 0xaca92;
  target = static_cast<Byte *>(static_cast<void *>(recorder_object()));
  reinterpret_cast<FinishSnapshotCopy *>(target)->recorder(source);
  copy_lanes(target, source, 0x42c, 0x43c);
  copy_lanes<Byte>(target, source, 0x43c, 0x440);
  copy_lanes(target, source, 0x440, 0x450);
  copy_lanes<Byte>(target, source, 0x450, 0x453);
  copy_forward_words(target + 0x453, source + 0x453, 6);
  copy_lanes<std::uint16_t>(target, source, 0x46b, 0x46d);
  copy_forward_words(target + 0x46d, source + 0x46d, 6);
  copy_lanes<std::uint16_t>(target, source, 0x485, 0x487);
  copy_lanes(target, source, 0x487, 0x48b);
  copy_lanes<Byte>(target, source, 0x48b, 0x48d);
  copy_lanes(target, source, 0x48d, 0x93d);
  copy_lanes<Byte>(target, source, 0x93d, 0x96d);
  copy_lanes(target, source, 0x96d, 0x9f1);
  copy_forward_words(target + 0x9f1, source + 0x9f1, 0x2603);

  source = snapshot + 0xb6c8f;
  target = static_cast<Byte *>(static_cast<void *>(race_object()));
  reinterpret_cast<FinishSnapshotCopy *>(target)->named(source);
  for (Word offset = 0x9b; offset != 0x137; offset += 0xc) {
#if defined(NR2003_SERVER_FOREGROUND)
    reinterpret_cast<FinishSnapshotCopy *>(target + offset)
        ->pair(source + offset);
#else
    reinterpret_cast<network::SessionInterfaceCopy *>(target + offset)
        ->pair_005c1f00(source + offset);
#endif
  }
  copy_lanes<Byte>(target, source, 0x137, 0x167);

  auto *const model_source = snapshot + 0xb6df6;
  reinterpret_cast<FinishSnapshotCopy *>(model_object())
      ->model_flags(model_source);
  auto *const controller = controller_object();
  reinterpret_cast<FinishSnapshotCopy *>(controller)
      ->header(snapshot + 0xb70a5);
  source = snapshot + 0xb70c9;
  for (Word index = 0; index != 26; ++index, source += 0x9b) {
    auto *const row_source = source;
    reinterpret_cast<FinishSnapshotCopy *>(named_record(index))
        ->named(row_source);
  }
}

Word finish_node(Word link) { return link ? link - 4u : 0; }
Word finish_link(Word node) { return node ? node + 4u : 0; }

// Main 0059BFE0 / Server 0059BAF0. A removal restarts the live list from its
// head.
__declspec(noinline) void __fastcall
prepare_finish_recording(nr2003::core::BackgroundStateServicePrefix *service) {
  if (auto *descriptor = finish_field<Byte *>(service, 0xb))
    restore_finish_session(descriptor);
  if (auto *snapshot = finish_field<Byte *>(service, 0x3b))
    restore_finish_snapshot(snapshot);

  auto &head = finish_field(finish_cell(list_head));
  auto &count = finish_field(finish_cell(list_count));
  Word current = head;
  while (current) {
    auto *const row = reinterpret_cast<void *>(current);
    const Word identity = finish_field(row, 0x5b2);
    if (identity == static_cast<Word>(selected_model())) {
      current = finish_node(finish_field(row, 4));
      if (current == head)
        break;
      continue;
    }
    const Word next = finish_node(finish_field(row, 4));
    if (next == current) {
      const Word prior_count = count;
      head = 0;
      count = prior_count - 1u;
    } else {
      if (current == head)
        head = next;
      const Word previous = finish_link(finish_node(finish_field(row, 8)));
      finish_field(reinterpret_cast<void *>(finish_node(finish_field(row, 4))),
                   8) = previous;
      const Word following = finish_link(finish_node(finish_field(row, 4)));
      finish_field(reinterpret_cast<void *>(finish_node(finish_field(row, 8))),
                   4) = following;
      count = count - 1u;
    }
    finish_field(row, 4) = 0;
    current = head;
  }

  auto *row = finish_cell(auxiliary_rows);
  for (Word index = 0; index != 48; ++index, row += 0x32c) {
    if (index == static_cast<Word>(selected_model()))
      continue;
    reset_auxiliary_row(row);
    finish_field(row, 0x270) = 0;
  }
}
} // namespace

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
// Server 0059BC20, jumped to by 005B64BF.
__declspec(naked) void __cdecl finish_client_recording_0059bc20() {
  __asm {
        call acquire_background_state_service_0059b2b0
        mov ecx, eax
        call prepare_finish_recording
        call acquire_background_state_service_0059b2b0
        mov ecx, eax
        jmp clear_background_state_0059b5f0
  }
}
} // namespace nr2003::server
#else
namespace nr2003::core {
// Main 0059C110, jumped to by 005B69AF.
__declspec(naked) void __cdecl finish_client_recording_0059c110() {
  __asm {
        call acquire_background_state_service_0059b7a0
        mov ecx, eax
        call prepare_finish_recording
        call acquire_background_state_service_0059b7a0
        mov ecx, eax
        jmp BackgroundStateUpdateView::clear_0059bae0
  }
}
} // namespace nr2003::core
#endif
#pragma runtime_checks("", restore)
