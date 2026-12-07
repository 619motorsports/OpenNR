#include "../platform/msvc_alias.h"
#include "game_main.h"
#include "game_server_phases.h"
#include "game_server_session_configure.h"
#include "network/server_context_lifecycle.h"
#include "network/server_context_protocol.h"
#include "runtime/rts.h"
#include "server_race_restore_providers.h"
#include "series_flag.h"
#include "session_result_native_startup.h"
#include "task_thread.h"
#include <intrin.h>
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr2003::core {
// The Server entries at 00567200 and 00567214 have the same x87 bodies.
std::uint32_t __cdecl game_control_word_005676f0();
void __cdecl reset_game_control_word_00567704(std::uint32_t, std::uint32_t);
} // namespace nr2003::core

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
extern std::uint8_t socket_contexts_00f0c708[44][0x128d];
extern core::TaskScheduler task_scheduler_00f711c4;
extern void *active_model_head_00acba94;
extern volatile std::int32_t active_model_count_00acba98;
extern void *selected_model_0075fba8;
extern std::uint8_t dedicated_mode_veto_00c5e489;
extern std::uint8_t dedicated_mode_default_00c5c3ee;
extern std::uint8_t dedicated_mode_override_00c5e495;
extern volatile LONG startup_log_signal_00755764;
struct StartupLogPath {
  std::uint32_t session_checksum[4];
  char directory[0x104];
};
extern StartupLogPath startup_log_path_00f778c8;

// Source-backed providers in the dedicated image (except the shared x87 bodies
// above).
bool __cdecl foreground_running_005f7790();
bool __cdecl background_running_005f77a0();
std::int32_t __cdecl task_get_rate_005f7760();
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl server_count_005f77d0();
std::int32_t __cdecl context_state_005c2850(const void *);
std::int32_t __cdecl context_mode_005c2830(void *);
void *__cdecl context_socket_005c2940(const void *);
bool __cdecl next_state_context_005c28c0(std::uint8_t **);
std::int32_t __cdecl prepare_race_channel_005cec30(void *packed_socket_slot);
void __cdecl release_loopback_server_005cedd0(void *);
void __cdecl close_tcp_race_socket_005c4ec0(void *);
void __cdecl destroy_serial_socket_005ca9d0(void *);
void __cdecl destroy_tapi_connection_005c85d0(void *);
std::uint8_t __cdecl discovery_enabled_005cc2c0();
void __cdecl close_discovery_sockets_005cc410();
std::uint32_t __cdecl set_discovery_payload_005ccd50(const void *,
                                                     std::uint32_t);
std::int32_t __cdecl discovery_socket_count_005cc2f0();
std::uint16_t __cdecl socket_port_005c7b00();
std::uint32_t __cdecl mode_0056ddc0();
float __cdecl session_seconds_005094f0();
long double __cdecl race_clock_00509530();
void __cdecl format_server_discovery_sessions_005464d0(char *, int, int,
                                                       const void *);
void __cdecl format_server_discovery_options_00546730(char *, int,
                                                      const void *);
void __cdecl initialize_session_configuration_0056e190(std::uint8_t *);
void __cdecl update_game_session_0057a6d0();
void __cdecl update_game_background_0055c340();
void *__fastcall reset_model_aux_0059f5a0(void *);
std::int32_t __cdecl race_phase_00544970();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
bool __cdecl recording_playing_00501f70();
std::uint64_t __cdecl task_cpu_rate_005f7ac0();
std::uint64_t __cdecl rdtsc_005cf80c();
bool __cdecl next_enabled_model_004f5a80(void **);
void __cdecl initialize_session_packets_00551310();
void __fastcall end_model_bank_session_00578140(void *);
void __cdecl release_background_models_004346f0();
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
std::uint32_t *__cdecl server_launch_limits_0074def0();
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
void __cdecl update_race_views_004fa8e0();
void __cdecl service_race_statistics_00547260();
struct StartupModel;
StartupModel *__cdecl model_interface_005385c0();
struct StartupSession;
struct StartupSimulation;
struct StartupTrackRules;
struct StartupNamedRecord797ae8;
extern StartupSession *volatile session_interface_00bdfe9c;
extern StartupSimulation *volatile simulation_interface_00bdfea0;
extern StartupTrackRules *volatile track_rules_interface_00bdfea4;
extern StartupNamedRecord797ae8 *volatile *volatile startup_slot_00bdfec8;

// Server-specific reconstruction dependencies; no calls to stock process
// addresses.
void __cdecl advertise_race_00546e70();
void __cdecl update_session_track_timing_0050edf0();
std::uint32_t __cdecl copy_session_model_00433cb0(std::uint32_t, void *,
                                                  void *);
void __fastcall prepare_race_track_model_00529780(void *, void *, void *);
void __cdecl receive_race_transfer_005a6d20(std::uint8_t *);
void __cdecl service_race_transfer_005a80d0();
void __cdecl update_lobby_context_005450e0(std::uint8_t *);
void __cdecl receive_active_race_context_005453b0(std::uint8_t *);
void __cdecl publish_active_race_context_00545830(std::uint8_t *);
void __cdecl publish_ending_race_context_005461a0(std::uint8_t *);
void __cdecl prepare_active_race_messages_00545ec0();
void __cdecl advance_race_simulation_00545dc0();
void __cdecl select_race_session_00509140(std::uint32_t);
bool __fastcall reserve_view_text_00630a40(void *, void *, std::uint32_t, bool);
bool __fastcall parse_view_endpoint_00638890(void *, void *, const void *);
void __cdecl close_race_models_004f97e0();
void __cdecl visit_state_contexts_005448f0(void(__cdecl *)(std::uint8_t *));
void __cdecl reset_race_model_auxiliaries();
void __cdecl reset_context_race_timer_00544800(std::uint8_t *);
void __cdecl end_race_session_005093a0();
void __cdecl reset_race_session_clock_005096e0(std::uint32_t);
void __cdecl return_context_to_lobby_00544760(std::uint8_t *);
void __cdecl disconnect_race_context_00544890(std::uint8_t *);

// Linker aliases share the exact arena cells with the startup and telemetry
// providers.
extern volatile std::int32_t race_clock_mode_00beada0;
extern std::uint8_t race_configuration_00beada8[];
volatile std::int32_t race_results_pending_0074b8d4 = 1;
volatile std::int32_t race_service_percent_00750b2c = 50;
volatile std::uint16_t race_view_port_00755700 = 0xffff;
volatile std::uint32_t race_view_start_tick_00755760 = 0x7fffffff;

namespace {

NR_ASSERT_LAYOUT_32((sizeof(void *) == 4), "");
NR_ASSERT_LAYOUT_32((offsetof(core::TaskScheduler, server) == 0x44), ""); // 00F71208

constexpr unsigned model_count = 48;
constexpr std::uint32_t model_stride = 0x2214;
constexpr std::uint32_t auxiliary_stride = 0x32c;
constexpr std::uint32_t context_record_stride = 0x3ec;
constexpr std::size_t option_words = 0x26;
using ContextCallback = void(__cdecl *)(std::uint8_t *);
using SocketTimeout = float(__cdecl *)(void *);

// The image's context and race banks have native unaligned 16- and 32-bit
// cells.
#pragma pack(push, 1)
template <class T> struct Packed {
  T value;
};
#pragma pack(pop)

std::uint8_t *cell(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

template <class T> volatile T &at(void *address) {
  return reinterpret_cast<volatile Packed<T> *>(address)->value;
}

template <class T> volatile T &image(std::uint32_t address) {
  return at<T>(cell(address));
}

std::uint32_t record_offset(const std::uint8_t *context) {
  return static_cast<std::uint32_t>(context_index_005c2920(context)) *
         context_record_stride;
}
std::uint8_t *context_row(const std::uint8_t *context) {
  return cell(0x00be0088 + record_offset(context));
}

std::uint8_t *race_model(std::uint32_t index) {
  return cell(0x00acbaa0 + index * model_stride);
}

std::uint8_t *race_model_auxiliary(std::uint32_t index) {
  return cell(0x00b31e90 + index * auxiliary_stride);
}

std::int32_t race_subphase() {
  return image<std::int32_t>(0x00beada4); // 005449A0.
}

void clear_words(std::uint32_t address, std::size_t count) {
  for (std::size_t i = 0; i != count; ++i, address += 4)
    image<std::uint32_t>(address) = 0;
}

std::uint8_t *&acquired_context_slot() {
  return reinterpret_cast<Packed<std::uint8_t *> *>(cell(0x00bee3dc))->value;
}

std::uint8_t *acquired_context() { return image<std::uint8_t *>(0x00bee3dc); }

void server_sleep_005f7ab0() {
  // 005F8D40 is the dedicated build of the same TaskThread sleep body.
  task_scheduler_00f711c4.server.sleep_005f9230();
}

// 005C2870 uses the claimed byte; 005C28C0 uses the independent +1 status word.
bool next_claimed_context_005c2870(std::uint8_t **cursor) {
  const auto last =
      reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[43]);
  auto next =
      *cursor ? reinterpret_cast<std::uintptr_t>(*cursor) +
                    sizeof socket_contexts_00f0c708[0]
              : reinterpret_cast<std::uintptr_t>(socket_contexts_00f0c708[1]);
  for (; next <= last; next += sizeof socket_contexts_00f0c708[0]) {
    *cursor = reinterpret_cast<std::uint8_t *>(next);
    if (at<std::uint8_t>(*cursor) != 0)
      return true;
  }
  *cursor = nullptr;
  return false;
}

// Both visitors start with a fresh cursor and fetch the next live row after the
// callback.
void visit_claimed_contexts_00544930(ContextCallback callback) {
  std::uint8_t *cursor = nullptr;
  while (next_claimed_context_005c2870(&cursor))
    callback(cursor);
}

void set_race_phase_00544980(std::int32_t phase) {
  image<std::int32_t>(0x00beada4) = 0;
  race_clock_mode_00beada0 = phase;
}

void clear_race_context_record_004fa270(std::uint8_t *context) {
  clear_words(0x00be0088 + record_offset(context), context_record_stride / 4);
}

void copy_race_context_options_00544860(std::uint8_t *context,
                                        const std::uint32_t *options) {
  auto *const destination = cell(0x00be0247 + record_offset(context));
  // Only the first word is defined. Copy the rest as bytes.
  std::memcpy(destination, options, option_words * sizeof *options);
}

void initialize_race_result_004f88a0() {
  image<std::uint8_t>(0x00beae69) = 0;
  image<std::uint32_t>(0x00beaea9) = 0;
  for (std::uint32_t i = 0; i != 4; ++i) {
    image<std::uint8_t>(0x00beaead + i) = 0xff;
    image<std::uint8_t>(0x00beaeb1 + i) = 0xff;
  }
  image<std::uint8_t>(0x00beaeb5) = 0;
}

void clear_race_discovery_00546e60() {
  set_discovery_payload_005ccd50(nullptr, 0);
}
void initialize_race_models_004f54a0() {
  for (std::uint32_t i = 0; i != model_count; ++i) {
    auto *const record = race_model(i);
    at<std::uint8_t>(record + 0x59a) = 0;
    at<std::uint8_t>(record + 0x1182) = 0;
    at<std::uint32_t>(record + 0x5b2) = i;
    at<void *>(record + 0x138f) = nullptr;
  }
  reset_race_model_auxiliaries();
}

void initialize_race_service_005a7cc0() {
  clear_words(0x00e0af60, 0x94);
  const auto percent = race_service_percent_00750b2c;
  if (percent < 50)
    race_service_percent_00750b2c = 50;
  else if (percent > 99)
    race_service_percent_00750b2c = 99;
  image<float>(0x00e0b248) = static_cast<float>(
      static_cast<double>(race_service_percent_00750b2c) * 0.01f);
}

bool race_view_mode_0061ef30() { return image<std::uint32_t>(0x00f9bde4) == 2; }

std::uint8_t race_view_ready_0061d460() {
  return image<std::uint8_t>(0x00f9bdc2);
}

void end_race_view_006243f0() {
  auto &checksum = startup_log_path_00f778c8.session_checksum;
  static_cast<volatile std::uint32_t &>(checksum[0]) = 0;
  static_cast<volatile std::uint32_t &>(checksum[1]) = 0;
  image<std::uint8_t>(0x00f9bdf6) = 0;
  static_cast<volatile std::uint32_t &>(checksum[2]) = 0;
  image<std::uint32_t>(0x00f9bdf8) = 0;
  static_cast<volatile std::uint32_t &>(checksum[3]) = 0;
  image<std::uint8_t>(0x00f9bdfc) = 0;
  image<std::uint8_t>(0x00f9bdf5) = 0;
  image<std::uint8_t>(0x00f9bdfd) = 1;
  image<std::uint8_t>(0x00f9bdfe) = 0;
  const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
  image<std::uint32_t>(0x00f98aec) = interrupt_count_005f77e0() + rate * 8u;
}

void __cdecl release_race_context_005c24e0(std::uint8_t *context) {
  at<std::uint8_t>(context) = 0;
  at<std::uint32_t>(context + 9) = 0;
}

void __cdecl close_race_context_transport_00546d60(std::uint8_t *context) {
  auto *const socket =
      static_cast<std::uint8_t *>(context_socket_005c2940(context));
  // 005C3110 differs from the client-side 005C3060 in the TCP case.
  switch (at<std::uint32_t>(socket)) {
  case 1:
    release_loopback_server_005cedd0(socket);
    break;
  case 2:
    close_tcp_race_socket_005c4ec0(socket);
    break;
  case 3:
    destroy_serial_socket_005ca9d0(socket);
    break;
  case 4:
    destroy_tapi_connection_005c85d0(socket);
    break;
  }
}

bool race_accepts_new_context_005095c0() {
  switch (race_phase_00544970()) {
  case 0:
  case 1:
    return true;
  case 2:
    if (image<std::int32_t>(0x00beada4) < 1)
      return true;
    if (image<std::int32_t>(0x00beada4) < 2) {
      auto *const model =
          reinterpret_cast<std::uint8_t *>(model_interface_005385c0());
      return at<std::uint8_t>(model + 0x127c) == 0; // 00539360, ECX receiver.
    }
    break;
  }
  return false;
}

bool race_accepts_pending_context_00509610() {
  switch (race_phase_00544970()) {
  case 0:
  case 1:
    return true;
  case 2:
    if (image<std::int32_t>(0x00beada4) < 1)
      return true;
    return image<std::int32_t>(0x00beada4) < 2;
  default:
    return false;
  }
}

void __cdecl update_claimed_race_context_00546d80(std::uint8_t *context) {
  const auto index =
      static_cast<std::uint32_t>(context_index_005c2920(context));
  const auto offset = index * context_record_stride;
  auto *const socket = image<std::uint8_t *>(0x00be02df + offset);
  if (context_state_005c2850(context) == 0 &&
      (race_accepts_new_context_005095c0() ||
       race_accepts_pending_context_00509610())) {
    // 005C2FF0 and 005C2FE0 tail-dispatch through the table at socket+4.
    // The receiver is a stack argument; the float results return in ST0.
    const auto close_timeout =
        at<SocketTimeout>(at<std::uint8_t *>(socket + 4) + 4)(socket);
    const auto connect_timeout =
        at<SocketTimeout>(at<std::uint8_t *>(socket + 4))(socket);
    attach_alternative_context_005c24f0(context, connect_timeout, close_timeout,
                                        socket);
    image<std::uint32_t>(0x00be0213 + record_offset(context)) = 0;
    image<std::uint32_t>(0x00be02e7 + offset) = 0xffffffffu;
    image<std::uint8_t>(0x00be02eb + offset) =
        context_mode_005c2830(context) == 1;
    if (race_view_mode_0061ef30() &&
        image<std::uint8_t>(0x00be02eb + offset) == 0) {
      // 00625A10 publishes the new sequence number in the selected view row.
      const auto serial = image<std::uint32_t>(0x00f98adc) + 1u;
      image<std::uint32_t>(0x00f98adc) = serial;
      image<std::uint32_t>(0x00f77bf4 + index * 0x31c) = serial;
    }
  } else if (context_state_005c2850(context) == 1 &&
             !race_accepts_new_context_005095c0() &&
             !race_accepts_pending_context_00509610()) {
    close_race_context_005c2530(context);
    image<std::uint32_t>(0x00be0213 + record_offset(context)) = 1;
  }
}

// Server 00538830 visits named receivers before the four race interfaces.
void finish_race_interfaces_00538830() {
  using Method = void(__thiscall *)(void *);
  const auto finish = [](void *receiver) {
    at<Method>(at<std::uint8_t *>(receiver) + 0xc)(receiver);
  };
  for (unsigned i = 0; i != 26; ++i)
    finish(startup_slot_00bdfec8[i]);
  finish(simulation_interface_00bdfea0);
  finish(track_rules_interface_00bdfea4);
  finish(session_interface_00bdfe9c);
  finish(model_interface_005385c0());
}

// Server 00538880 and 005388F0 use the same receiver order.
void notify_race_model(std::uint32_t index, unsigned slot) {
  if (race_phase_00544970() != 2 || race_subphase() < 1)
    return;
  using Method = void(__thiscall *)(void *, std::uint32_t);
  const auto notify = [index, slot](void *receiver) {
    at<Method>(at<std::uint8_t *>(receiver) + slot)(receiver, index);
  };
  notify(model_interface_005385c0());
  notify(session_interface_00bdfe9c);
  notify(track_rules_interface_00bdfea4);
  notify(simulation_interface_00bdfea0);
  for (unsigned i = 0; i != 26; ++i)
    notify(startup_slot_00bdfec8[i]);
}

// 00578A30 clears the session pin and unlinks an otherwise unpinned bank entry.
void unpin_race_bank_model_00578a30(std::uint32_t index) {
  if (auto *entry = image<std::uint8_t *>(0x00c73e90 + 0x9870 + index * 4u)) {
    at<std::uint8_t>(entry + 0x5a) = 0;
    entry = image<std::uint8_t *>(0x00c73e90 + 0x9870 + index * 4u);
    auto *const back = at<std::uint8_t **>(entry + 0x54);
    if (!back || at<std::uint8_t>(entry + 0x59) ||
        at<std::uint8_t>(entry + 0x5a))
      return;
    at<std::uint8_t *>(back) = at<std::uint8_t *>(entry + 0x50);
    if (auto *const next = at<std::uint8_t *>(entry + 0x50))
      at<std::uint8_t **>(next + 0x54) = at<std::uint8_t **>(entry + 0x54);
    at<std::uint8_t *>(entry + 0x50) = nullptr;
    at<std::uint8_t **>(entry + 0x54) = nullptr;
  }
}

// Links at +4 and +8 point to another model's link field, not to its base.
void unlink_race_model_004f5bd0(std::uint8_t *model) {
  unpin_race_bank_model_00578a30(at<std::uint32_t>(model + 0x5b2));
  const auto model_from_link = [](std::uint8_t *link) {
    return link ? link - 4 : nullptr;
  };
  auto &head = static_cast<void *volatile &>(active_model_head_00acba94);
  auto *const previous = model_from_link(at<std::uint8_t *>(model + 4));
  if (previous == model) {
    head = nullptr;
  } else {
    if (head == model)
      head = model_from_link(at<std::uint8_t *>(model + 4));
    const auto next_link = at<std::uint8_t *>(model + 8);
    at<std::uint8_t *>(model_from_link(at<std::uint8_t *>(model + 4)) + 8) =
        next_link;
    const auto previous_link = at<std::uint8_t *>(model + 4);
    at<std::uint8_t *>(model_from_link(at<std::uint8_t *>(model + 8)) + 4) =
        previous_link;
  }
  active_model_count_00acba98 = active_model_count_00acba98 - 1;
  at<std::uint8_t *>(model + 4) = nullptr;
}

void deactivate_race_model_004f5a00(std::uint8_t *model) {
  if (at<std::uint8_t *>(model + 4))
    unlink_race_model_004f5bd0(model);
  notify_race_model(at<std::uint32_t>(model + 0x122e), 0x1c); // 005388F0.
  const auto index = at<std::uint32_t>(model + 0x5b2);
  auto *const receiver =
      reinterpret_cast<std::uint8_t *>(model_interface_005385c0());
  auto &assignment = at<std::int32_t>(receiver + 0x28e76 + index * 4u);
  const auto lane = assignment;
  if (lane >= 0 && lane < 100)
    at<std::uint32_t>(receiver + 0x28f36 + lane * 4u) = 0x7f;
  assignment = 0x7ffffffe;
  at<std::uint8_t>(model + 0x59a) = 0;
  at<void *>(model + 0x138f) = nullptr;
}

void remove_race_model_004f8790(std::uint8_t *model, std::uint32_t reason) {
  if (reason)
    at<std::uint32_t>(model + 0x1393) = reason;
  std::uint8_t *context = nullptr;
  while (next_state_context_005c28c0(&context)) {
    if (context_state_005c2850(context) != 2)
      continue;
    auto *const row = context_row(context);
    if (at<std::uint8_t *>(row + 0x18f) == model)
      continue;
    const auto index = at<std::uint32_t>(model + 0x5b2);
    auto &removed = at<std::uint32_t>(row + 0x1a3 + (index >> 5) * 4u);
    removed = removed & ~(1u << (index & 31));
    auto &slot_flags = at<std::uint32_t>(row + 0x1a7);
    slot_flags = slot_flags & 0xfffeffffu;
    const auto current_index = at<std::uint32_t>(model + 0x5b2);
    auto &retained = at<std::uint32_t>(row + 0x19b + (current_index >> 5) * 4u);
    const auto bit = 1u << (current_index & 31);
    if (!(retained & bit))
      retained = retained | bit;
  }
  deactivate_race_model_004f5a00(model);
}

// Server 004F55C0. The 0054AED0 constructor decodes an empty damage packet.
void restore_model_activation_004f55c0(std::uint8_t *model) {
  auto &serial = image<std::int32_t>(0x00b3b6e4);
  const auto saved_serial = at<std::int32_t>(model + 0x122a);
  if (serial < saved_serial)
    serial = saved_serial;
  const auto index = at<std::uint32_t>(model + 0x5b2);
  at<std::uint32_t>(model + 0x122e) = index;
  auto *const packet = model + 0x1327;
  std::memset(packet, 0, 0x68);
  set_packet_count_005c3180(packet, 16);
  at<std::uint32_t>(packet + 4) = index & 0x7f;
  at<std::uint32_t>(model + 0x1323) = interrupt_count_005f77e0();
  at<std::uint32_t>(model + 0x131b) = 0;
  at<std::uint32_t>(model + 0x131f) = 0;
  at<std::uint32_t>(model + 0x131b) = 0xffffffffu;
  at<std::uint32_t>(model + 0x131f) = 0xffffffffu;
  const auto driver = at<std::uint8_t>(model + 0x1232);
  at<std::uint8_t>(model + 0x59a) = 1;
  at<std::uint8_t>(model + 0x59b) = driver;
  at<std::uint8_t>(model + 0x1182) = 1;
  at<std::uint8_t>(model + 0x1183) = 0;
  at<void *>(model + 0x138f) = nullptr;
  at<std::uint32_t>(model + 0x5b6) = 11; // 005A1240.
  using InitializeModel = void(__thiscall *)(void *);
  at<InitializeModel>(at<void *>(model))(model);
  notify_race_model(at<std::uint32_t>(model + 0x5b2), 0x14); // 00538880.
  const auto auxiliary_index = at<std::uint32_t>(model + 0x5b2);
  auto *const auxiliary = race_model_auxiliary(auxiliary_index);
  reset_model_aux_0059f5a0(auxiliary);
  at<std::uint32_t>(auxiliary + 0x270) = auxiliary_index;
  const auto copy_index = at<std::uint32_t>(model + 0x5b2);
  copy_session_model_00433cb0(copy_index, model + 0x58e,
                              race_model_auxiliary(copy_index) + 0xcc);
  if ((race_phase_00544970() == 2 && race_subphase() >= 1) ||
      race_phase_00544970() > 2)
    prepare_race_track_model_00529780(model, nullptr, model);
}

// 004F5980 restores the saved profile before publishing the context owner.
void restore_race_model_004f5980(std::uint8_t *profile, std::uint8_t *owner) {
  auto *const model = race_model(at<std::uint32_t>(profile + 0xa8));
  std::uint8_t statistics[0xe6]{};
  const auto copy_text = [](std::uint8_t *out, const std::uint8_t *in,
                            unsigned size) {
    core::copy_n_006c4b00(reinterpret_cast<char *>(out),
                          reinterpret_cast<const char *>(in), size);
  };
  // Server 00411A50 builds the restored statistics profile.
  std::memcpy(statistics, profile, 0x24);
  copy_text(statistics + 0x24, profile + 0x24, 0x43);
  at<std::uint32_t>(statistics + 0x68) = at<std::uint32_t>(profile + 0x68);
  at<std::uint32_t>(statistics + 0x6c) = at<std::uint32_t>(profile + 0x6c);
  copy_text(statistics + 0x70, profile + 0x70, 0x1f);
  copy_text(statistics + 0x90,
            reinterpret_cast<const std::uint8_t *>(series_directory_0056bbd0(-1)),
            0x1f);
  at<std::uint32_t>(statistics + 0xb0) = at<std::uint32_t>(profile + 0x9c);
  std::memcpy(statistics + 0xb4, profile + 0x90, 0xc);
  at<std::uint16_t>(statistics + 0xc0) = at<std::uint16_t>(profile + 0xa2);
  at<std::uint16_t>(statistics + 0xc2) = at<std::uint16_t>(profile + 0xa0);
  at<std::uint16_t>(statistics + 0xe4) = at<std::uint16_t>(profile + 0xac);
  std::memcpy(model + 0x1235, statistics, sizeof statistics);
  std::memcpy(model + 0x1186, profile, 0xaf);
  restore_model_activation_004f55c0(model);
  at<std::uint8_t *>(model + 0x138f) = owner;
}

void mark_model_removed(std::uint8_t *row, std::uint32_t index) {
  const auto lane = (index >> 5) * 4u;
  const auto bit = 1u << (index & 31);
  auto &retained = at<std::uint32_t>(row + 0x19b + lane);
  retained = retained & ~bit;
  auto &flags = at<std::uint32_t>(row + 0x19f);
  flags = flags & 0xfffeffffu;
  auto &removed = at<std::uint32_t>(row + 0x1a3 + lane);
  if (!(removed & bit))
    removed = removed | bit;
}

void notify_peer_model_removal_004f7af0(std::uint8_t *owner,
                                        std::uint32_t index) {
  std::uint8_t *context = nullptr;
  while (next_state_context_005c28c0(&context)) {
    if (context == owner || context_state_005c2850(context) != 2)
      continue;
    auto *const row = context_row(context);
    mark_model_removed(row, index);
    at<std::uint32_t>(row + 9 + index * 4u) = 0xffffffffu;
    at<std::uint32_t>(row + 0xc9 + index * 4u) = 0xffffffffu;
  }
}

// 005462F0 moves all auxiliary tick pairs to the current Server clock domain.
void return_to_race_subphase_one_005462f0() {
  image<std::int32_t>(0x00beada4) = 1;
  race_phase_00544970(); // 00509570.
  const auto previous = image<std::uint32_t>(0x00beae65);
  const auto shift =
      static_cast<std::uint32_t>(server_count_005f77d0()) - previous;
  for (unsigned i = 0; i != model_count; ++i) {
    auto *const slot = race_model_auxiliary(i);
    at<std::uint32_t>(slot + 0x314) =
        count10_005ce6c0(at<std::uint32_t>(slot + 0x314) + shift);
    at<std::uint32_t>(slot + 0x318) =
        count10_005ce6c0(at<std::uint32_t>(slot + 0x318) + shift);
  }
}

void clear_driver_race_models_004f9440() {
  void *cursor = nullptr;
  while (next_enabled_model_004f5a80(&cursor)) {
    auto *const model = static_cast<std::uint8_t *>(cursor);
    if (!at<std::uint8_t>(model + 0x59b))
      continue;
    remove_race_model_004f8790(model, 0);
    at<std::uint32_t>(static_cast<std::uint8_t *>(cursor) + 0x21e8) = 0;
  }
}

__declspec(noinline) std::uint32_t next_race_revision_005446d0() {
  auto &previous = image<std::uint32_t>(0x00bee3e0);
  std::uint32_t revision;
  do {
    revision = static_cast<std::uint32_t>(rdtsc_005cf80c());
  } while (!revision || revision == previous);
  previous = revision;
  return revision;
}

// Server 004F9290..004F9348. The iterator borrows the configuration
// argument's stack slot; the original source remains live in a separate value.
#pragma runtime_checks("", off)
__declspec(noinline) void __cdecl
apply_race_configuration_004f9290(void *, std::uint32_t *) {
  auto *const homes =
      static_cast<volatile std::uint32_t *>(_AddressOfReturnAddress()) + 1;
  auto *const flag = reinterpret_cast<std::uint32_t *>(homes[1]);
  auto *const source = reinterpret_cast<std::uint8_t *>(homes[0]);
  const bool remote = at<std::uint32_t>(flag) != 0;
  if (remote) {
    const auto current_revision = image<std::uint32_t>(0x00beade8);
    const auto incoming_revision = at<std::uint32_t>(source + 0x40);
    if (current_revision == incoming_revision) {
      homes[0] = 0;
      auto **const cursor =
          reinterpret_cast<std::uint8_t **>(const_cast<std::uint32_t *>(homes));
      while (next_state_context_005c28c0(cursor)) {
        if (context_state_005c2850(
                reinterpret_cast<std::uint8_t *>(homes[0])) == 2) {
          const auto offset =
              record_offset(reinterpret_cast<std::uint8_t *>(homes[0]));
          image<std::uint8_t>(0x00be021c + offset) = 1;
        }
      }
    }
  }

  __movsd(reinterpret_cast<unsigned long *>(cell(0x00beada8)),
          reinterpret_cast<const unsigned long *>(source), 43);
  image<std::uint8_t>(0x00beae54) = at<std::uint8_t>(source + 172);
  if (!remote)
    image<std::uint32_t>(0x00beade8) = next_race_revision_005446d0();
  image<std::uint32_t>(0x00beae55) = at<std::uint32_t>(flag);
}
#pragma runtime_checks("", restore)

// Server 004FA7C0..004FA7CC.
__declspec(noinline) void __cdecl clear_race_model_preparation_004fa7c0() {
  image<std::uint32_t>(0x00b6d9b8) = 0;
  image<std::uint32_t>(0x00b6d9bc) = 0;
}

// Server 004F94A0..004F94BE.
__declspec(noinline) void __cdecl finalize_race_configuration_004f94a0() {
  clear_race_model_preparation_004fa7c0();
  set_race_phase_00544980(2);
  reinterpret_cast<ServerSessionConfiguration *>(cell(0x00e0aaa8))
      ->apply_005a3710(cell(0x00beada8));
}

bool enforce_lobby_limits_0056dc40() {
  return !static_cast<volatile std::uint8_t &>(dedicated_mode_veto_00c5e489) &&
         (image<std::uint8_t>(0x00c5e488) ||
          static_cast<volatile std::uint8_t &>(
              dedicated_mode_default_00c5c3ee) ||
          static_cast<volatile std::uint8_t &>(
              dedicated_mode_override_00c5e495)) &&
         image<std::uint8_t>(0x00c5e48a);
}

void refresh_race_limits_004f88d0() {
  image<std::uint8_t>(0x00beae69) = 0;
  auto &latency = image<float>(0x00c5e48c);
  const auto minimum = latency < 0.0f;
  if (minimum)
    latency = 0.0f;
  image<float>(0x00beaea9) = minimum ? 0.0f : latency;
  auto *const limits = reinterpret_cast<volatile std::int32_t *>(
      server_launch_limits_0074def0());
  auto &low = image<std::int32_t>(0x00c5e490);
  const auto bound_rating = [](volatile std::int32_t &value,
                               volatile std::int32_t &opposite) {
    const auto rating = value;
    if (rating < 0 || opposite < 0)
      return 0xffu;
    if (rating <= 10)
      return static_cast<unsigned>(rating);
    value = 10;
    return 10u;
  };
  for (unsigned i = 0; i != 4; ++i) {
    image<std::uint8_t>(0x00beaead + i) =
        static_cast<std::uint8_t>(bound_rating(low, limits[4]));
    image<std::uint8_t>(0x00beaeb1 + i) =
        static_cast<std::uint8_t>(bound_rating(limits[4], low));
  }
  const auto minimum_laps = limits[5];
  if (minimum_laps > 255)
    limits[5] = 255;
  image<std::uint8_t>(0x00beaeb5) = static_cast<std::uint8_t>(
      minimum_laps <= 0 ? 0 : (minimum_laps > 255 ? 255 : minimum_laps));
}

void poll_lobby_context_00545220(std::uint8_t *context) {
  const auto state = context_state_005c2850(context);
  if (state == 2) {
    receive_race_transfer_005a6d20(context);
    if (race_phase_00544970() == 1)
      update_lobby_context_005450e0(context);
  } else if (state == 3 || state == 4) {
    disconnect_race_context_00544890(context);
  }
}

void poll_active_race_context_005457e0(std::uint8_t *context) {
  const auto state = context_state_005c2850(context);
  if (state == 2) {
    receive_race_transfer_005a6d20(context);
    if (race_phase_00544970() == 2)
      receive_active_race_context_005453b0(context);
  } else if (state == 3 || state == 4) {
    disconnect_race_context_00544890(context);
  }
}

void flush_active_race_context_00545970(std::uint8_t *context) {
  if (context_state_005c2850(context) == 2)
    publish_active_race_context_00545830(context);
}

void poll_ending_race_context_00546160(std::uint8_t *context) {
  const auto state = context_state_005c2850(context);
  if (state == 2) {
    receive_race_transfer_005a6d20(context);
    clear_context_received_005c2ac0(context);
  } else if (state == 3 || state == 4) {
    disconnect_race_context_00544890(context);
  }
}

bool remaining_sessions_require_players_00545c80() {
  if (static_cast<volatile std::uint8_t &>(dedicated_mode_veto_00c5e489) ||
      !(static_cast<volatile std::uint8_t &>(
            dedicated_mode_override_00c5e495) ||
        static_cast<volatile std::uint8_t &>(dedicated_mode_default_00c5c3ee)))
    return false;
  if (race_mode_005094c0() != 5 && race_mode_005094c0() != 6)
    return false;
  const auto session = current_session_index_005094a0();
  if (!at<std::uint8_t>(
          reinterpret_cast<std::uint8_t *>(model_interface_005385c0()) +
          0x1274 + session))
    return false;
  std::uint8_t *context = nullptr;
  while (next_state_context_005c28c0(&context)) {
    if (context_mode_005c2830(context) != 1 &&
        context_state_005c2850(context) == 2)
      return false;
  }
  return true;
}

void check_race_resume_timeout_00509580() {
  const auto rate = task_get_rate_005f7760();
  auto &pending = image<std::uint8_t>(0x00b8e260);
  if (image<std::int32_t>(0x00beae65) <= rate || !pending)
    return;
  pending = 0;
  if (race_phase_00544970() == 2 && race_subphase() == 1) {
    image<std::int32_t>(0x00bead18) = server_count_005f77d0();
    set_race_phase_00544980(3); // 00545FF0.
    image<std::int32_t>(0x00beada4) = 1;
  }
}

struct ViewText {
  std::uint32_t allocator;
  char *data;
  std::uint32_t length;
  std::uint32_t capacity;
  ~ViewText() {
    if (!data)
      return;
    auto &references = *reinterpret_cast<unsigned char *>(data - 1);
    if (references)
      --references;
    else
      ::_memFree(&references);
  }
};
NR_ASSERT_LAYOUT_32((sizeof(ViewText) == 0x10 && offsetof(ViewText, data) == 4), "");

const char race_stack_begin_0074b964[] = "SV";
const char race_stack_end_0074b968[] = "SV";

} // namespace

std::uint32_t __cdecl current_session_index_005094a0() {
  race_phase_00544970();
  return image<std::uint32_t>(0x00beae59);
}

// Server 004F9E60..004F9EB5. Reuse the incoming context slot as the live flag.
#pragma runtime_checks("", off)
__declspec(noinline) void __cdecl receive_race_status_004f9e60(std::uint8_t *,
                                                               void *) {
  if (race_phase_00544970() != 1)
    return;
  auto *const homes =
      static_cast<volatile std::uint32_t *>(_AddressOfReturnAddress()) + 1;
  const auto offset = record_offset(reinterpret_cast<std::uint8_t *>(homes[0]));
  auto *const model = image<std::uint8_t *>(0x00be0217 + offset);
  if ((at<std::uint8_t>(model + 0x1234) & 1u) == 0)
    return;

  auto *const payload = reinterpret_cast<std::uint8_t *>(homes[1]);
  homes[0] = 1;
  auto *const configuration = at<void *>(payload + 0x10);
  apply_race_configuration_004f9290(configuration,
                                    const_cast<std::uint32_t *>(homes));
  finalize_race_configuration_004f94a0();
}
#pragma runtime_checks("", restore)

// Server 00544710..00544724: forward DWORD copy, including overlap.
void __cdecl copy_race_model_options_00544710(const void *source) {
  __movsd(reinterpret_cast<unsigned long *>(cell(0x00bead38)),
          static_cast<const unsigned long *>(source), 24);
}

std::uint32_t __cdecl advance_race_results_pending_005446a0() {
  const auto next =
      static_cast<std::uint32_t>(race_results_pending_0074b8d4) + 1u;
  race_results_pending_0074b8d4 = static_cast<std::int32_t>(next);
  if (next <= 15u)
    return next;
  race_results_pending_0074b8d4 = 1;
  return 1;
}

// Server 004F94C0. The transfer header stays live across provider callbacks.
void __cdecl restore_race_start_004f94c0() {
  reset_race_start_0050eca0();
  reset_race_interfaces_00538710();
  image<std::uint32_t>(0x00b62998) = 0;
  set_race_subphase_005449b0(1);

  switch (image<std::uint32_t>(0x00beae55)) {
  case 0:
    select_race_session_00509140(0);
    return;
  case 1:
    break;
  default:
    return;
  }

  auto roster_count = image<std::int32_t>(0x00beaec6);
  auto *roster = image<std::uint8_t *>(0x00beaece);
  for (std::int32_t i = 0; i < roster_count; roster += 0xaf) {
    const auto index = at<std::uint32_t>(roster + 0xa8);
    const auto selected = image<std::uint32_t>(0x00beaeba);
    auto *const model = race_model(index);
    if (index == selected) {
      auto *const saved = cell(0x00bee2ab);
      auto *const source = model + 0x1186;
      // Forward MOVSD/MOVSW/MOVSB, including for overlapping records.
      __movsd(reinterpret_cast<unsigned long *>(saved),
              reinterpret_cast<const unsigned long *>(source), 43);
      at<std::uint16_t>(saved + 172) = at<std::uint16_t>(source + 172);
      at<std::uint8_t>(saved + 174) = at<std::uint8_t>(source + 174);

      auto *const owner = at<std::uint8_t *>(model + 0x138f);
      deactivate_race_model_004f5a00(model);
      restore_race_model_004f5980(roster, owner);
      notify_peer_model_removal_004f7af0(owner, index);

      auto *const row = context_row(owner);
      const auto lane = (index >> 5) * 4u;
      const auto bit = 1u << (index & 31);
      auto &retained = at<std::uint32_t>(row + 0x19b + lane);
      retained = retained & ~bit;
      auto &flags = at<std::uint32_t>(row + 0x19f);
      flags = flags & 0xfffeffffu;
      auto &removed = at<std::uint32_t>(row + 0x1a3 + lane);
      const auto old_removed = removed;
      if (!(old_removed & bit))
        removed = old_removed | bit;
    } else {
      auto *const name = reinterpret_cast<char *>(roster + 0x70);
      auto *const profile = series_car_by_name_0056c530(name);
      auto *const weights =
          reinterpret_cast<AuxiliarySetupWeights *>(model + 0x16be);
      if (profile) {
        auto *const data = reinterpret_cast<char *>(profile);
        weights->initialize_004f71c0(model, at<std::uint32_t>(data + 0xdd),
                                     data + 0x29, data + 0x39);
        weights->apply_profile_004f7330(profile);
      } else {
        weights->initialize_004f71c0(model, at<std::uint32_t>(roster + 0x9c),
                                     reinterpret_cast<char *>(roster),
                                     reinterpret_cast<char *>(roster + 0x10));
        __stosd(reinterpret_cast<unsigned long *>(name), 0, 8);
        if (at<std::uint32_t>(roster + 0x94) == 0) {
          weights->set_weight_004f7530(9, 0x43020000u, 0);
          weights->set_weight_004f7530(10, 0x42340000u, 0);
          weights->set_weight_004f7530(1, 0x40400000u, 0);
          static_cast<void *volatile &>(selected_model_0075fba8) = model;
        }
      }
      restore_race_model_004f5980(roster, nullptr);
      at<std::uint8_t>(model + 0x59b) = 1;
      notify_peer_model_removal_004f7af0(nullptr, index);
    }
    roster_count = image<std::int32_t>(0x00beaec6);
    ++i;
    at<std::uint32_t>(model + 0x21ec) = 0;
  }

  auto *const selected_model = race_model(image<std::uint32_t>(0x00beaeba));
  auto *const owner = at<std::uint8_t *>(selected_model + 0x138f);
  auto *const row = context_row(owner);
  at<std::uint32_t>(row + 0x19b) = 0xffffffffu;
  auto &flags = at<std::uint32_t>(row + 0x19f);
  flags = 0xffffffffu;
  const auto selected = image<std::uint32_t>(0x00beaeba);
  auto &retained = at<std::uint32_t>(row + 0x19b + (selected >> 5) * 4u);
  retained = retained & ~(1u << (selected & 31));
  flags = flags & 0xfffeffffu;

  constexpr std::uint32_t result_stride = 0x208;
  std::int32_t stage = 0;
  auto stage_count = image<std::int32_t>(0x00beaebe);
  for (; stage < stage_count; ++stage) {
    const auto index = static_cast<std::uint32_t>(stage);
    auto *const source =
        image<std::uint8_t *>(0x00beaed2) + index * result_stride;
    auto *const results =
        reinterpret_cast<ServerResults *>(model_interface_005385c0());
    results->import_stage_result_0053a1d0(index, source);
    stage_count = image<std::int32_t>(0x00beaebe);
  }
  if (image<std::uint32_t>(0x00beaec2)) {
    auto *const source = image<std::uint8_t *>(0x00beaed2) +
                         static_cast<std::uint32_t>(stage) * result_stride;
    auto *const results =
        reinterpret_cast<ServerResults *>(model_interface_005385c0());
    results->import_overall_result_0053a210(source);
  }
  advance_race_results_pending_005446a0();
  select_race_session_00509140(image<std::uint32_t>(0x00beaebe));
}

void __cdecl disconnect_race_context_00544890(std::uint8_t *context) {
  close_race_context_005c2530(context);
  auto *const row = context_row(context);
  auto &model = at<std::uint8_t *>(row + 0x18f);
  if (model) {
    remove_race_model_004f8790(model, at<std::uint32_t>(context + 0x1289));
    model = nullptr;
  }
}

void __cdecl visit_state_contexts_005448f0(ContextCallback callback) {
  std::uint8_t *cursor = nullptr;
  while (next_state_context_005c28c0(&cursor))
    callback(cursor);
}

void __cdecl reset_race_model_auxiliaries() {
  auto &rate = image<float>(0x00b31e8c);
  rate = static_cast<float>(task_get_rate_005f7760());
  image<float>(0x00b31e88) =
      static_cast<float>(1.0 / static_cast<double>(rate));
  for (std::uint32_t i = 0; i != model_count; ++i) {
    auto *const slot = race_model_auxiliary(i);
    reset_model_aux_0059f5a0(slot);
    at<std::uint32_t>(slot + 0x270) = i;
    at<std::uint32_t>(slot + 0x328) = 5000;
  }
}

void __cdecl reset_context_race_timer_00544800(std::uint8_t *context) {
  at<double>(context_row(context)) = -5.0;
}

void __cdecl reset_race_session_clock_005096e0(std::uint32_t ticks) {
  race_phase_00544970();
  image<std::uint32_t>(0x00beae61) = ticks;
  visit_state_contexts_005448f0(reset_context_race_timer_00544800);
}

void __cdecl end_race_session_005093a0() {
  race_phase_00544970();
  if (race_subphase() >= 2 && race_subphase() <= 3) {
    return_to_race_subphase_one_005462f0();
    image<std::uint8_t>(0x00b8e260) = 1;
  }
  update_session_track_timing_0050edf0();
  finish_race_interfaces_00538830();
  void *cursor = nullptr;
  while (next_enabled_model_004f5a80(&cursor)) {
    auto *const model = static_cast<std::uint8_t *>(cursor);
    if (at<std::uint8_t *>(model + 4))
      unlink_race_model_004f5bd0(model);
  }
  reset_race_model_auxiliaries();
  initialize_session_packets_00551310();
  end_model_bank_session_00578140(cell(0x00c73e90));
  reset_race_session_clock_005096e0(0);
}

void __cdecl return_context_to_lobby_00544760(std::uint8_t *context) {
  if (at<std::int32_t>(context_row(context) + 0x18b) == 3)
    at<std::int32_t>(context_row(context) + 0x18b) = 2;
}

// Server 00546370 reads at most one diagnostic from the local message queue.
void __cdecl receive_race_context_00546370(std::uint8_t *context) {
  char frame[0x280];
  auto *const message = frame;
  auto *const line = frame + 0x80;
  unsigned long category;
  if (!reinterpret_cast<messageQueue *>(context + 0x86)
           ->read(&category, message, 0x80))
    return;

  if (!at<std::uint8_t *>(context_row(context) + 0x18f)) {
    format_006c4a91(line, "%schannel[%d]...", message,
                    context_index_005c2920(context));
  } else {
    auto *const profile =
        at<std::uint8_t *>(context_row(context) + 0x18f) + 0x1186;
    auto *const display_name = reinterpret_cast<const char *>(profile + 0x24);
    auto *const surname = reinterpret_cast<const char *>(profile + 0x10);
    auto *const name = frame + 0x180;
    if (*display_name)
      format_006c4a91(name, "%s", display_name);
    else if (const auto first = at<std::int8_t>(profile))
      format_006c4a91(name, "%c %s", first, surname);
    else
      format_006c4a91(name, "%s", surname);
    auto *const clipped = frame + 0x100;
    core::copy_n_006c4b00(clipped, name, 0x7f);
    clipped[0x7f] = 0;
    format_006c4a91(line, "%schannel[%s]...", message, clipped);
  }
  if (auto *queue = image<messageQueue *>(0x00beaeb6))
    queue->write(1, line); // 004FA6D0.
}

// Server 00624290. The endpoint parser remains a separate transport dependency.
void __cdecl begin_race_view_00624290() {
  startup_log_signal_00755764 = -1;
  image<std::uint32_t>(0x00f98ae0) = interrupt_count_005f77e0();
  image<std::uint8_t>(0x00f9bdfd) = 0;
  image<std::uint8_t>(0x00f9bdff) = 0;
  auto &pending = image<std::uint8_t *>(0x00f77ac9);
  if (auto *const connection = pending) {
    if (InterlockedDecrement(
            reinterpret_cast<volatile LONG *>(connection + 4)) <= 0) {
      using DeletingDestructor = void *(__thiscall *)(void *, unsigned);
      at<DeletingDestructor>(at<void *>(connection))(connection, 1);
    }
    pending = nullptr;
  }

  {
    auto *const endpoint = reinterpret_cast<const char *>(cell(0x00f9be3e));
    const auto length = static_cast<std::uint32_t>(std::strlen(endpoint));
    ViewText text{0, nullptr, 0, 0};
    if (reserve_view_text_00630a40(&text, nullptr, length, true)) {
      std::memcpy(text.data, endpoint, length);
      text.length = length;
      text.data[length] = 0;
    }
    parse_view_endpoint_00638890(cell(0x00f779e0), nullptr, &text);
  }
  const auto port = race_view_port_00755700;
  clear_words(0x00f77a08, 0x30);
  image<std::uint8_t>(0x00f77ac8) = 0;
  image<std::uint16_t>(0x00f77acd) = port;
  image<std::uint32_t>(0x00f98aec) = 0x7fffffffu;
  race_view_start_tick_00755760 = interrupt_count_005f77e0();
  image<std::uint8_t>(0x00f9bdf5) = 1;
}

// Server 00545270 drops retired model rows only after every live context
// acknowledged them.
void __cdecl race_phase_one_00545270() {
  visit_state_contexts_005448f0(poll_lobby_context_00545220);
  for (unsigned index = 0; index != model_count; ++index) {
    auto *const model = race_model(index);
    if (at<std::uint8_t>(model + 0x59a) || !at<std::uint8_t>(model + 0x1182))
      continue;
    std::uint8_t *context = nullptr;
    while (next_state_context_005c28c0(&context)) {
      if (context_state_005c2850(context) != 2)
        continue;
      const auto mask =
          at<std::uint32_t>(context_row(context) + 0x1a3 + (index >> 5) * 4u);
      if (!(mask & (1u << (index & 31))))
        break;
    }
    if (!context)
      at<std::uint8_t>(model + 0x1182) = 0;
  }
  service_race_transfer_005a80d0();
}

// Server 00545D10 resamples phase after callbacks that can advance it.
void __cdecl race_phase_two_00545d10() {
  prepare_active_race_messages_00545ec0();
  visit_state_contexts_005448f0(poll_active_race_context_005457e0);
  if (race_phase_00544970() == 2 && race_subphase() >= 1)
    check_race_resume_timeout_00509580();
  if (race_phase_00544970() == 2) {
    if (race_subphase() >= 1) {
      if (at<std::uint8_t>(
              reinterpret_cast<std::uint8_t *>(track_rules_interface_00bdfea4) +
              0x24)) {
        const auto last = image<std::uint32_t>(0x00beae0f) - 1u;
        if (current_session_index_005094a0() != last &&
            !remaining_sessions_require_players_00545c80()) {
          end_race_session_005093a0();
          select_race_session_00509140(current_session_index_005094a0() + 1u);
        } else {
          close_race_models_004f97e0();
        }
        service_race_transfer_005a80d0();
        return;
      }
      advance_race_simulation_00545dc0();
    }
    visit_state_contexts_005448f0(flush_active_race_context_00545970);
  }
  service_race_transfer_005a80d0();
}

// Server 00546230 flushes the ending phase only if receive did not move it on.
void __cdecl race_phase_three_00546230() {
  visit_state_contexts_005448f0(poll_ending_race_context_00546160);
  if (race_phase_00544970() == 3)
    visit_state_contexts_005448f0(publish_ending_race_context_005461a0);
  service_race_transfer_005a80d0();
}

// Server 004F97E0. A pre-start phase 2 skips the active session's teardown.
void __cdecl close_race_models_004f97e0() {
  if (race_phase_00544970() != 2 || race_subphase() >= 1) {
    end_race_session_005093a0();
    image<std::uint8_t>(0x00b8e260) = 0; // 00509480.
    release_race_interfaces_00538780();
    auto &selected = static_cast<void *volatile &>(selected_model_0075fba8);
    if (selected)
      selected = nullptr; // 0050ECC0 -> 004018B0.
  }

  clear_driver_race_models_004f9440();
  set_race_phase_00544980(1);
  image<std::uint32_t>(0x00beade8) = next_race_revision_005446d0();
  visit_state_contexts_005448f0(return_context_to_lobby_00544760);

  auto &restored = image<std::uint32_t>(0x00beae55);
  if (restored) {
    const auto index = image<std::uint32_t>(0x00beaeba);
    auto *const model = race_model(index);
    auto *const owner = at<std::uint8_t *>(model + 0x138f);
    deactivate_race_model_004f5a00(model);
    restore_race_model_004f5980(cell(0x00bee2ab), owner);
    notify_peer_model_removal_004f7af0(owner, index);
    mark_model_removed(context_row(owner), index);
    restored = 0;
  }
  if (!enforce_lobby_limits_0056dc40())
    return;
  std::uint8_t *context = nullptr;
  while (next_state_context_005c28c0(&context)) {
    auto *const row = context_row(context);
    if (context_mode_005c2830(context) == 1)
      continue;
    auto *const model = at<std::uint8_t *>(row + 0x18f);
    if (model && !(at<std::uint8_t>(model + 0x1234) & 2))
      disconnect_race_context_00544890(context);
  }
  refresh_race_limits_004f88d0();
}

// server.exe 00546A90..00546D2F, __cdecl TaskFunction (no arguments, no
// result).
void __cdecl task_callback_00546a90() {
  ::testStackUsageBegin(race_stack_begin_0074b964, 0x3c00ul);
  core::reset_game_control_word_00567704(1, 3);
  set_race_phase_00544980(0);
  image<std::uint32_t>(0x00beaeb6) = 0;
  server_sleep_005f7ab0();

  while (foreground_running_005f7790()) {
    if (!background_running_005f77a0())
      break;
    if (!acquire_alternative_context_005c2450(&acquired_context_slot()))
      continue;

    clear_race_context_record_004fa270(acquired_context());
    const auto channel = cell(0x00be02df + record_offset(acquired_context()));
    if (prepare_race_channel_005cec30(channel) != 0) {
      std::uint32_t options[option_words];
      options[0] = 1;
      copy_race_context_options_00544860(acquired_context(), options);
      initialize_race_result_004f88a0();
      if (discovery_enabled_005cc2c0())
        clear_race_discovery_00546e60();
      image<std::uint32_t>(0x00bee3e0) = 0; // 00546D50
      initialize_session_configuration_0056e190(race_configuration_00beada8);
      race_results_pending_0074b8d4 = 1; // 00546D40
      initialize_race_models_004f54a0();
      clear_words(0x00bee35a, 0x1b);
      bool view_started = false;
      initialize_race_service_005a7cc0();
      auto &session_ended = image<std::uint8_t>(0x00bee3d4);
      session_ended = 0;

      do {
        if (!foreground_running_005f7790())
          break;
        if (core::game_control_word_005676f0() != 0x77f)
          core::reset_game_control_word_00567704(1, 3);
        visit_claimed_contexts_00544930(update_claimed_race_context_00546d80);
        visit_state_contexts_005448f0(receive_race_context_00546370);
        update_race_views_004fa8e0();
        const auto state = context_state_005c2850(acquired_context());
        if (state == 2) {
          update_game_session_0057a6d0();
          if (!view_started && race_view_mode_0061ef30()) {
            begin_race_view_00624290();
            view_started = true;
          }
          update_game_background_0055c340();
          switch (race_phase_00544970()) {
          case 0:
            set_race_phase_00544980(1);
            break;
          case 1:
            race_phase_one_00545270();
            break;
          case 2:
            race_phase_two_00545d10();
            break;
          case 3:
            race_phase_three_00546230();
            break;
          }
          if ((discovery_enabled_005cc2c0() || race_view_ready_0061d460()) &&
              race_phase_00544970() != 0) {
            advertise_race_00546e70();
          }
        } else if (state > 2 && state <= 4) {
          session_ended = 1;
        }
        service_race_statistics_00547260();
        server_sleep_005f7ab0();
      } while (session_ended == 0);

      if (race_phase_00544970() >= 2 && race_phase_00544970() <= 3)
        close_race_models_004f97e0();
      if (discovery_enabled_005cc2c0()) {
        clear_race_discovery_00546e60();
        close_discovery_sockets_005cc410();
      }
      set_race_phase_00544980(0);
      visit_state_contexts_005448f0(close_race_context_005c2530);
      std::uint8_t *cursor;
      do {
        server_sleep_005f7ab0();
        cursor = nullptr;
      } while (next_state_context_005c28c0(&cursor));
      if (view_started && race_view_mode_0061ef30())
        end_race_view_006243f0();
      release_background_models_004346f0(); // 004F5530 jumps to 004346F0.
      visit_claimed_contexts_00544930(close_race_context_transport_00546d60);
    }
    visit_claimed_contexts_00544930(release_race_context_005c24e0);
  }
  ::testStackUsageEnd(race_stack_end_0074b968, 0x3c00ul);
}

namespace {

// server.exe 005469B0 (85 bytes): format 4 paired bytes and 1 trailing byte as hex.
void format_race_discovery_limits_005469b0(char *output, const std::uint8_t *first,
                                           const std::uint8_t *second,
                                           std::uint8_t trailing) {
  for (int i = 0; i != 4; ++i, output += 4)
    format_006c4a91(output, "%02x%02x", first[i], second[i]);
  format_006c4a91(output, "%02x", trailing);
}

// server.exe 00624450: publish discovery payload and 16-byte checksum header under spinlock 00755764.
bool publish_race_discovery_00624450(const std::uint32_t *header,
                                     const char *payload,
                                     std::uint32_t payload_size,
                                     std::uint8_t locked) {
  bool published = false;
  if (::InterlockedExchange(&startup_log_signal_00755764, 1) == 0) {
    if (static_cast<std::int32_t>(payload_size) <= 0x180) {
      std::memcpy(cell(0x00f77748), payload, payload_size);
      image<std::uint32_t>(0x00f9bdf8) = payload_size;
      if (std::memcmp(startup_log_path_00f778c8.session_checksum, header, 16) != 0) {
        std::memcpy(startup_log_path_00f778c8.session_checksum, header, 16);
        image<std::uint8_t>(0x00f9bdf6) = 1;
      }
      image<std::uint8_t>(0x00f9bdfc) = locked;
      published = true;
    }
    ::InterlockedExchange(&startup_log_signal_00755764, 0);
  }
  return published;
}

} // namespace

// server.exe 00546E70 (995 bytes): format and publish server discovery advertisement.
void __cdecl advertise_race_00546e70() {
  if (discovery_socket_count_005cc2f0() <= 0 && race_view_ready_0061d460() == 0)
    return;

  std::int32_t total_sockets = 0;
  std::int32_t active_mode_count = 0;
  std::int32_t connected_count = 0;
  std::uint8_t *socket_context = nullptr;
  while (next_claimed_context_005c2870(&socket_context)) {
    ++total_sockets;
    if (context_mode_005c2830(socket_context) == 2)
      ++active_mode_count;
    if (context_state_005c2850(socket_context) == 2)
      ++connected_count;
  }

  if (static_cast<std::uint8_t>(mode_0056ddc0()) != 0) {
    if (total_sockets > 0)
      --total_sockets;
    if (connected_count > 0)
      --connected_count;
  }
  if (active_mode_count <= 0)
    return;

  const auto socket_port = socket_port_005c7b00();
  // server.exe 005C6630: call 005C7B00; inc eax; ret.
  const auto discovery_port = static_cast<std::uint16_t>(socket_port + 1u);

  // server.exe 004F8A60 returns 0x00BEAE69.
  auto *const limits = cell(0x00beae69);
  const bool has_password =
      limits[0] != '\0' && limits[0] != '/' && limits[0] != '=';
  // server.exe 006EFE78 = 1000.0f.
  const auto difficulty_pct = static_cast<std::int32_t>(
      at<float>(limits + 0x40) * 1000.0f);

  const bool in_session = (race_phase_00544970() == 2 && race_subphase() >= 1);

  const char *track_name = nullptr;
  const char *track_dir = nullptr;
  char sessions_text[64]{};
  char options_text[32]{};
  std::uint32_t session_index = 0;
  char remaining_unit = ' ';
  std::int32_t remaining_value = 0;

  auto *const session_cfg = race_configuration_00beada8;
  if (at<std::int32_t>(session_cfg + 64) != 0) {
    track_name = reinterpret_cast<const char *>(session_cfg);
    track_dir = reinterpret_cast<const char *>(session_cfg + 32);
    const auto session_count = at<std::int32_t>(session_cfg + 103);
    format_server_discovery_sessions_005464d0(sessions_text, 64, session_count,
                                              session_cfg + 107);
    format_server_discovery_options_00546730(options_text, 32,
                                             session_cfg + 68);
    if (in_session) {
      session_index = current_session_index_005094a0();
      const auto lap_limit =
          at<std::int16_t>(session_cfg + 109 + session_index * 8u);
      bool used_laps = false;
      if (lap_limit != 0x7fff) {
        auto *const iface = model_interface_005385c0();
        using GetLapRecords = void *(__thiscall *)(void *);
        auto *const get_lap_records = reinterpret_cast<GetLapRecords>(
            (*reinterpret_cast<void *const *volatile *>(iface))[0x30 / 4]);
        if (void *const lap_records = get_lap_records(iface)) {
          remaining_unit = 'L';
          // server.exe 00543EF0 reads [ecx + 0x20] as completed laps.
          const auto completed = at<std::int32_t>(
              static_cast<std::uint8_t *>(lap_records) + 0x20);
          const auto clamped = completed < 0 ? 0 : completed;
          remaining_value = static_cast<std::int32_t>(lap_limit) - clamped;
          used_laps = true;
        }
      }
      if (!used_laps) {
        remaining_unit = 'S';
        const double seconds = static_cast<double>(session_seconds_005094f0());
        const double elapsed = static_cast<double>(race_clock_00509530());
        remaining_value = static_cast<std::int32_t>(seconds - elapsed);
        if (remaining_value < 0)
          remaining_value = 0;
      }
    }
  } else {
    track_name = reinterpret_cast<const char *>(cell(0x00bee3e4));
    track_dir = reinterpret_cast<const char *>(cell(0x00bee3e5));
    sessions_text[0] = '\0';
    options_text[0] = '\0';
  }

  char limits_text[20]{};
  format_race_discovery_limits_005469b0(limits_text, limits + 68, limits + 72,
                                        limits[76]);

  const char *host_name = reinterpret_cast<const char *>(cell(0x00bead38));
  auto *const host_ctx = acquired_context();
  auto *const host_model =
      at<std::uint8_t *>(context_row(host_ctx) + 0x18f);
  if (host_name[0] == '\0' && host_model != nullptr) {
    const auto *const alias =
        reinterpret_cast<const char *>(host_model + 0x11aa);
    host_name =
        alias[0] != '\0' ? alias : reinterpret_cast<const char *>(host_model + 0x1196);
  }

  // server.exe 006F3164 = 1.1f; track grip scalar at 00B8EACC.
  const auto track_grip = static_cast<std::int32_t>(
      image<float>(0x00b8eacc) * 1.1f);

  const char limits_flag = enforce_lobby_limits_0056dc40() ? 'y' : 'n';
  const char dedicated_flag =
      static_cast<std::uint8_t>(mode_0056ddc0()) != 0 ? 'y' : 'n';

  char advertisement[256]{};
  format_006c4a91(
      advertisement,
      "%s\x01%d\x01%d\x01%s\x01%s\x01%s\x01%s\x01%s\x01%d/%d\x01%s\x01%s\x01%c"
      "\x01%d\x01%c%d\x01%c\x01%c\x01%c\x01%d\x01%s\x01%d",
      ::productVersionString(), static_cast<std::uint32_t>(socket_port),
      static_cast<std::uint32_t>(discovery_port), host_name,
      reinterpret_cast<const char *>(cell(0x00bead38) + 32),
      reinterpret_cast<const char *>(cell(0x00bead38) + 16), track_name,
      track_dir, connected_count, total_sockets, sessions_text, options_text,
      in_session ? 'y' : 'n', session_index, remaining_unit, remaining_value,
      dedicated_flag, limits_flag, has_password ? 'y' : 'n', difficulty_pct,
      limits_text, track_grip);

  const auto payload_size =
      static_cast<std::uint32_t>(std::strlen(advertisement) + 1);
  if (discovery_socket_count_005cc2f0() > 0)
    set_discovery_payload_005ccd50(advertisement, payload_size);

  if (race_view_ready_0061d460() != 0) {
    std::uint32_t snapshot_header[4]{};
    snapshot_header[0] = at<std::uint32_t>(session_cfg + 64);
    snapshot_header[1] = in_session ? session_index : 0xffffffffu;
    snapshot_header[2] = static_cast<std::uint32_t>(connected_count);
    std::uint8_t locked = 0;
    if (in_session) {
      const auto mode = race_mode_005094c0();
      if (mode == 7 || mode == 5 || mode == 6)
        locked = 1;
    }
    publish_race_discovery_00624450(snapshot_header, advertisement,
                                    payload_size, locked);
  }
}

namespace {

// server.exe 00545990: advance one simulation tick of the active server race session.
void step_server_session_00545990() {
  update_session_track_timing_0050edf0();
  update_race_views_004fa8e0();
}

} // namespace

// server.exe 00545DC0 (254 bytes): advance race simulation subphase 1 (single tick)
// or subphase 2 (time-budgeted fast-forward loop using 0.4 / 0.65 CPU scale factors).
void __cdecl advance_race_simulation_00545dc0() {
  const auto subphase = race_subphase();
  if (subphase == 1) {
    step_server_session_00545990();
    return;
  }
  if (subphase != 2)
    return;

  const bool playing = recording_playing_00501f70();
  const double cycles = static_cast<double>(
      static_cast<std::int64_t>(task_cpu_rate_005f7ac0()));
  const auto rate = task_get_rate_005f7760();
  // server.exe 006EC6D0 = 0.4, 006F44C8 = 0.65.
  const double scale = playing ? 0.4 : 0.65;
  const auto budget = rate > 0
      ? static_cast<std::uint64_t>((cycles / static_cast<double>(rate)) * scale)
      : 0ull;

  std::uint64_t elapsed = 0;
  if (budget != 0) {
    for (;;) {
      const auto before = rdtsc_005cf80c();
      step_server_session_00545990();
      const auto after = rdtsc_005cf80c();
      const auto delta = after - before;
      elapsed += delta;
      if (elapsed + delta >= budget)
        break;
    }
  }

  if (race_mode_005094c0() == 7 && game_server_model_mode_00509670(-1) == 6)
    return_to_race_subphase_one_005462f0();
}

} // namespace nr2003::server
