#include "../platform/msvc_alias.h"
#include "network/server_context_lifecycle.h"
#include "network/server_context_protocol.h"
#include "runtime/rts.h"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace nr2003::server {

extern std::uint8_t server_zero_state_00760000[0x84f000];
bool __cdecl next_state_context_005c28c0(std::uint8_t **);
std::int32_t __cdecl context_mode_005c2830(void *);
bool __cdecl is_socket_context_005c2800(const void *);
bool __cdecl next_model_record_004f5a50(void **);
bool __cdecl next_enabled_model_004f5a80(void **);
std::int32_t __cdecl format_006c4a91(char *, const char *, ...);
std::int32_t __cdecl context_state_005c2850(const void *);
void __cdecl disconnect_race_context_00544890(std::uint8_t *);
std::uint32_t __cdecl interrupt_count_005f77e0();
std::int32_t __cdecl task_get_rate_005f7760();
std::int32_t __cdecl server_count_005f77d0();
std::int32_t __cdecl race_phase_00544970();
std::int32_t __cdecl race_mode_005094c0();
std::int32_t __cdecl game_server_model_mode_00509670(std::int32_t);
long double __cdecl race_clock_00509530();
std::uint32_t __cdecl accept_race_transfer_005a6da0(std::uint8_t *, std::uint32_t, std::uint32_t);
void __cdecl restore_race_start_004f94c0();
std::uint32_t __cdecl current_session_index_005094a0();
std::uint32_t __fastcall receive_track_reset_short_005a1320(void *, void *, std::uint8_t *);
std::uint32_t __fastcall receive_embedded_car_packet_005a1250(void *, void *, std::uint8_t *);
void __cdecl clear_context_received_005c2ac0(void *);
extern volatile std::int32_t race_results_pending_0074b8d4;
void __cdecl format_socket_status_00619150(char *, std::int32_t, std::int32_t,
                                           const char *);
extern std::uint8_t race_configuration_00beada8[];
struct StartupModel;
struct StartupLapRecords;
StartupModel *__cdecl model_interface_005385c0();
extern "C" std::int32_t __fastcall
server_result_lap_count(const StartupLapRecords *, void *, std::int32_t);
#pragma comment(                                                               \
    linker,                                                                    \
    "/alternatename:@server_result_lap_count@12=?lap_count_00543ed0@server@nr2003@@YEHPBUStartupLapRecords@12@H@Z")

namespace {

#pragma pack(push, 1)
template <class T> struct Packed {
  volatile T value;
};
#pragma pack(pop)

template <class T> volatile T &field(std::uint8_t *bytes) {
  return reinterpret_cast<Packed<T> *>(bytes)->value;
}

std::uint8_t *cell(std::uint32_t address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

// 005C3360 tests the real outgoing transfer ring, not the protocol status word.
bool context_has_transfers_005c3360(std::uint8_t *context) {
  return ::ringbufUsed(context + 0xb6) > 0;
}

// Server 00625800. A busy result worker must leave the ready byte set.
bool take_view_messages(std::uint8_t **messages) {
  if (field<std::uint8_t>(cell(0x00f9bdf5)) &&
      !field<std::uint32_t>(cell(0x00f942a8)) &&
      field<std::uint8_t>(cell(0x00f95f18))) {
    field<std::uint8_t>(cell(0x00f95f18)) = 0;
    *messages = cell(0x00f95f19);
    return true;
  }
  *messages = nullptr;
  return false;
}

std::uint8_t *context_record(std::uint8_t *context) {
  const auto index =
      static_cast<std::uint32_t>(context_index_005c2920(context));
  return cell(0x00be0088 + index * 0x3ecu);
}

std::uint8_t *context_model(std::uint8_t *context) {
  return field<std::uint8_t *>(context_record(context) + 0x18f);
}

std::int32_t context_phase(std::uint8_t *context) { // 00544830
  return field<std::int32_t>(context_record(context) + 0x18b);
}

void set_context_phase(std::uint8_t *context, std::int32_t phase) { // 00544730
  field<std::int32_t>(context_record(context) + 0x18b) = phase;
}

std::uint32_t configuration_revision() { // 005446F0
  return field<std::uint32_t>(cell(0x00beade8));
}

std::int32_t race_subphase() { // 005449A0
  return field<std::int32_t>(cell(0x00beada4));
}

int packet_type(std::uint8_t *packet) { // 005C3160
  const auto header = field<std::uint16_t>(packet);
  return (header & 1u) ? ((header >> 1) & 0x1fu) + 1 : 0;
}

void close_if_transfers_drained(std::uint8_t *context) {
  clear_context_received_005c2ac0(context);
  if (::ringbufUsed(context + 0xb6) <= 0)
    disconnect_race_context_00544890(context);
}

// 005C3300's unfiltered lookup, used by both roster transfers.
bool has_pending_transfer(std::uint8_t *context, std::uint8_t kind) {
  auto *const queue = context + 0xb6;
  for (std::int32_t index = 0; auto *raw = ::ringbufPeekNFromTail(queue, index);
       ++index) {
    auto *const record = static_cast<std::uint8_t *>(raw);
    if (field<std::uint8_t>(record + 0x21) != kind)
      continue;
    (void)field<std::uint8_t>(record + 0x23);
    return true;
  }
  return false;
}

void publish_pending_configuration(std::uint8_t *context, std::uint8_t *row) {
  auto &pending = field<std::uint8_t>(row + 0x194);
  if (pending && !has_pending_transfer(context, 0x42) &&
      submit_context_transfer_005c33c0(context, 0x42, 0xad,
                                       race_configuration_00beada8))
    pending = 0;
}

// 00625950, 00625A80 and 00625B00 share the per-context view approval row.
bool view_approval_pending(std::uint8_t *row) {
  const auto active = field<std::int32_t>(row + 0x108);
  if (active > field<std::int32_t>(row + 0x10c))
    return true;
  auto *const view = field<std::uint8_t *>(row);
  return field<std::uint32_t>(view + 0x2180) ||
         field<std::int32_t>(row + 0x218) > 0;
}

bool read_view_approval(std::uint8_t *row, const void *&bytes,
                        std::uint32_t &count, bool &reject) {
  if (field<std::uint32_t>(row + 0x108))
    return false;
  auto &state = field<std::uint32_t>(row + 0x214);
  const auto result = state;
  if (!result)
    return false;
  bytes = row + 0x21c;
  count = field<std::uint32_t>(row + 0x218);
  reject = result == 2;
  if (reject || count == 0) {
    state = 0;
    field<std::uint32_t>(field<std::uint8_t *>(row) + 0x2180) = 0;
  }
  return true;
}

bool clear_view_approval(std::uint8_t *row) {
  auto *const view = field<std::uint8_t *>(row);
  field<std::uint32_t>(row + 0x214) = 0;
  field<std::uint32_t>(row + 0x218) = 0;
  return field<std::uint32_t>(view + 0x2180) == 0;
}

void reject_view_context(std::uint8_t *context) {
  char status[0x50];
  format_socket_status_00619150(status, sizeof status, 0x10 + 0x4b0, nullptr);
  status[0x4f] = '\0';
  const auto length = static_cast<std::uint32_t>(std::strlen(status)) + 1u;
  submit_context_transfer_005c33c0(context, 0x81, length, status);
  set_context_phase(context, 1);
}

void service_view_approval(std::uint8_t *context) { // 00544F80
  const auto index =
      static_cast<std::uint32_t>(context_index_005c2920(context));
  auto *const row = cell(0x00be0088 + index * 0x3ecu);
  if (field<std::uint32_t>(cell(0x00f9bde4)) != 2 ||
      field<std::uint8_t>(row + 0x263))
    return;

  auto *const view = cell(0x00f77ae8 + index * 0x31cu);
  if (view_approval_pending(view)) {
    const void *bytes;
    std::uint32_t count;
    bool reject;
    if (read_view_approval(view, bytes, count, reject)) {
      if (reject) {
        reject_view_context(context);
      } else if (count == 0 || (submit_context_transfer_005c33c0(
                                    context, 0x45, count, bytes) &&
                                clear_view_approval(view))) {
        field<std::uint8_t>(row + 0x263) = 1;
      }
    }
  }
  if (view_approval_pending(view)) {
    const auto now = static_cast<std::int32_t>(interrupt_count_005f77e0());
    if (now > field<std::int32_t>(row + 0x25f))
      reject_view_context(context);
  }
}

std::uint32_t session_index() { // 005094A0
  race_phase_00544970();
  return field<std::uint32_t>(cell(0x00beae59));
}

std::uint32_t session_mode() { // 005094B0
  race_phase_00544970();
  return field<std::uint32_t>(cell(0x00beae5d));
}

void write_model_session_header(std::uint8_t *packet, std::uint8_t *model) {
  const auto serial = field<std::int32_t>(model + 0x122e);
  const auto session = static_cast<std::uint8_t>(session_index());
  auto &header_hi = field<std::uint16_t>(packet + 2);
  header_hi = static_cast<std::uint16_t>((header_hi & 0xf00fu) |
                                         (static_cast<std::uint16_t>(session) << 4));
  const auto phase =
      static_cast<std::uint32_t>(game_server_model_mode_00509670(serial));
  header_hi = static_cast<std::uint16_t>((header_hi & 0x0fffu) |
                                         (static_cast<std::uint16_t>(phase & 0xfu) << 12));
  const auto mode = static_cast<std::uint8_t>(race_mode_005094c0());
  packet[1] = mode;
}

void write_model_session_clock(std::uint8_t *context, std::uint8_t *packet) {
  using ClockFn = double(__cdecl *)();
  const auto clock_fn = reinterpret_cast<ClockFn>(&race_clock_00509530);
  field<float>(packet + 4) = static_cast<float>(clock_fn());
  const double clock = clock_fn();
  auto *const row = context_record(context);
  field<double>(row) = clock;
}

void clear_context_clock(std::uint8_t *context) {
  auto *const row = context_record(context);
  field<std::uint32_t>(row) = 0;
  field<std::uint32_t>(row + 4) = 0;
}

void enqueue_session_status(std::uint8_t *context, std::uint8_t *packet) {
  field<std::uint32_t>(packet + 8) = configuration_revision();
  enqueue_context_packets_005c29d0(context, 1, packet);
}

// 00544BA0.
void publish_ending_session(std::uint8_t *context) {
  if (context_send_available_005c2950(context) <= 0)
    return;
  std::uint8_t packet[16]{};
  set_packet_count_005c3180(packet, 5);
  auto *const model = context_model(context);
  if (!model) {
    field<std::uint16_t>(packet + 2) &= 0x000fu;
    packet[1] = 0;
    const auto mode = session_mode();
    packet[0] &= 0x3fu;
    field<std::uint32_t>(packet + 4) = 0;
    field<std::uint16_t>(packet + 2) = static_cast<std::uint16_t>(
        (field<std::uint16_t>(packet + 2) & 0xfff0u) | (mode & 0xfu));
    clear_context_clock(context);
  } else {
    write_model_session_header(packet, model);
    const auto mode = session_mode();
    packet[0] &= 0x3fu;
    field<std::uint16_t>(packet + 2) = static_cast<std::uint16_t>(
        (field<std::uint16_t>(packet + 2) & 0xfff0u) | (mode & 0xfu));
    write_model_session_clock(context, packet);
  }
  enqueue_session_status(context, packet);
}

std::int32_t damage_age_ticks(std::uint8_t *model) {
  const auto now = interrupt_count_005f77e0();
  return static_cast<std::int32_t>(now - field<std::uint32_t>(model + 0x1323));
}

// 00544E20.
bool earlier_damage(std::uint8_t *selected, std::uint8_t *candidate) {
  const float candidate_ticks = static_cast<float>(damage_age_ticks(candidate));
  const float candidate_age =
      candidate_ticks / static_cast<float>(task_get_rate_005f7760());
  const float selected_ticks = static_cast<float>(damage_age_ticks(selected));
  const float selected_age =
      selected_ticks / static_cast<float>(task_get_rate_005f7760());
  return selected_age > candidate_age;
}

void publish_model_damage(std::uint8_t *context) {
  if (context_send_available_005c2950(context) < 1)
    return;
  const auto index =
      static_cast<std::uint32_t>(context_index_005c2920(context));
  const auto mask_offset = 0x131b + (index >> 5) * 4u;
  const auto bit = 1u << (index & 31u);
  void *cursor = nullptr;
  std::uint8_t *selected = nullptr;
  while (next_enabled_model_004f5a80(&cursor)) {
    auto *model = static_cast<std::uint8_t *>(cursor);
    if (field<std::uint8_t *>(model + 0x138f) == context ||
        (field<std::uint32_t>(model + mask_offset) & bit))
      continue;
    if (!selected || earlier_damage(selected, model))
      selected = static_cast<std::uint8_t *>(cursor);
  }
  if (selected) {
    enqueue_context_packets_005c29d0(context, 1, selected + 0x1327);
    field<std::uint32_t>(selected + mask_offset) |= bit;
  }
}

// Server 004FA140. Relay the stored player profile with the two native
// visibility bits masked only for a different, ordinary owner context.
bool queue_model_profile(std::uint8_t *context, std::uint8_t *model) {
  if (has_pending_transfer(context, 0x82))
    return false;
  std::uint8_t profile[0xaf];
  std::memcpy(profile, model + 0x1186, sizeof profile);
  if (context_mode_005c2830(context) != 1) {
    auto *const owner = field<std::uint8_t *>(model + 0x138f);
    if (context != owner && is_socket_context_005c2800(owner) &&
        context_mode_005c2830(field<std::uint8_t *>(model + 0x138f)) != 1) {
      const auto hide_first = field<std::uint8_t>(cell(0x00b6d9b0));
      const auto hide_second = field<std::uint8_t>(cell(0x00b6d9b1));
      if (hide_first || hide_second) {
        profile[0xae] &= 0xfeu;
        if (hide_second)
          profile[0xae] &= 0xfdu;
      }
    }
  }
  return submit_context_transfer_005c33c0(context, 0x82, sizeof profile,
                                          profile);
}

// Server 004FA220. Keep the caller's mask pending if a removal is already
// queued.
bool queue_model_removal(std::uint8_t *context, std::uint8_t *model) {
  if (has_pending_transfer(context, 0x43))
    return false;
  const std::uint32_t removal[]{
      field<std::uint32_t>(model + 0x5b2),
      field<std::uint32_t>(model + 0x1393),
  };
  return submit_context_transfer_005c33c0(context, 0x43, sizeof removal,
                                          removal);
}

volatile std::uint32_t &roster_mask_word(std::uint8_t *mask,
                                         std::uint32_t index) {
  return field<std::uint32_t>(mask + (index >> 5) * 4u);
}

template <auto Queue>
void publish_next_roster_record(std::uint8_t *context, std::uint8_t *mask) {
  void *cursor = nullptr;
  while (next_model_record_004f5a50(&cursor)) {
    auto *const model = static_cast<std::uint8_t *>(cursor);
    if (!field<std::uint8_t>(model + 0x1182))
      continue;
    const auto index = field<std::uint32_t>(model + 0x5b2);
    if (roster_mask_word(mask, index) & (1u << (index & 31u)))
      continue;
    if (Queue(context, model)) {
      const auto queued = field<std::uint32_t>(model + 0x5b2);
      auto &word = roster_mask_word(mask, queued);
      word = word | (1u << (queued & 31u));
    }
    return;
  }
  field<std::uint32_t>(mask) = 0xffffffffu;
  field<std::uint32_t>(mask + 4) = 0xffffffffu;
}

const char view_message_format_0074b8dc[] = "%%.%dS";
const double active_status_interval_006ec050 = 5.0;

struct PreparedMessage {
  std::uint32_t category;
  char text[0x50];
};
NR_ASSERT_LAYOUT_32((offsetof(PreparedMessage, text) == 4), "");

bool submit_context_message(std::uint8_t *context,
                            const PreparedMessage &message) {
  const auto bytes = static_cast<std::uint32_t>(std::strlen(message.text)) + 5u;
  return submit_context_transfer_005c33c0(context, 0x41, bytes, &message);
}

} // namespace

// Server 004F9FA0, shared by the lobby, active, and ending publishers.
void __cdecl publish_context_roster_004f9fa0(std::uint8_t *context) {
  auto *const row = context_record(context);
  constexpr std::uint32_t complete = 0x10000u;
  if (!(field<std::uint32_t>(row + 0x19f) & complete))
    publish_next_roster_record<queue_model_profile>(context, row + 0x19b);
  if ((field<std::uint32_t>(row + 0x19f) & complete) &&
      !(field<std::uint32_t>(row + 0x1a7) & complete))
    publish_next_roster_record<queue_model_removal>(context, row + 0x1a3);
}

// 004F9980 formats the status after storing its category.
bool __cdecl publish_context_status_004f9980(std::uint8_t *context,
                                             std::uint32_t category,
                                             std::int32_t status,
                                             const char *detail) {
  PreparedMessage message;
  message.category = category;
  format_socket_status_00619150(message.text, sizeof message.text, status,
                                detail);
  return submit_context_message(context, message);
}

// 004F9ED0 sums the lap backlog only for models with an active row or socket.
bool __cdecl active_context_has_lap_capacity_004f9ed0(std::uint8_t *context) {
  auto *const row = context_record(context);
  auto &admitted = field<std::uint8_t>(row + 0x189);
  if (admitted)
    return true;

  using LapRecords = const StartupLapRecords *(__thiscall *)(StartupModel *);
  std::uint32_t laps = 0;
  auto *model = cell(0x00acbaa0);
  for (std::int32_t index = 0; index != 48; ++index, model += 0x2214) {
    if (static_cast<std::int32_t>(laps) >= 0x78)
      return false;
    if (!field<std::uint8_t>(model + 0x59b)) {
      if (!is_socket_context_005c2800(field<std::uint8_t *>(model + 0x138f)) ||
          context_state_005c2850(field<std::uint8_t *>(model + 0x138f)) != 2)
        continue;
    }
    auto *const receiver = model_interface_005385c0();
    auto *const table =
        field<std::uint8_t *>(reinterpret_cast<std::uint8_t *>(receiver));
    const auto get_records = field<LapRecords>(table + 0x30);
    const auto current_lap = static_cast<std::uint32_t>(
        server_result_lap_count(get_records(receiver), nullptr, index));
    laps += current_lap - field<std::uint32_t>(row + 9 + index * 4);
  }
  if (static_cast<std::int32_t>(laps) >= 0x78)
    return false;
  admitted = 1;
  return true;
}

// 005449C0 publishes the active session clock or the no-model status.
void __cdecl publish_active_session_status_005449c0(std::uint8_t *context) {
  const auto subphase = race_subphase();
  auto *const row = context_record(context);
  if (context_send_available_005c2950(context) <= 0)
    return;
  std::uint8_t packet[16]{};
  set_packet_count_005c3180(packet, 5);
  auto *const model = subphase ? field<std::uint8_t *>(row + 0x18f) : nullptr;
  if (model) {
    write_model_session_header(packet, model);
    const auto result =
        static_cast<std::uint32_t>(race_results_pending_0074b8d4);
    const std::uint8_t status =
        subphase == 2 ? 0x40u : (subphase == 3 ? 0x80u : 0u);
    field<std::uint16_t>(packet + 2) = static_cast<std::uint16_t>(
        (field<std::uint16_t>(packet + 2) & 0xfff0u) | (result & 0xfu));
    packet[0] = static_cast<std::uint8_t>((packet[0] & 0x3fu) | (status & 0xc0u));
    write_model_session_clock(context, packet);
  } else {
    const auto flags = field<std::uint32_t>(cell(0x00beadf4));
    field<std::uint16_t>(packet + 2) &= 0xf00fu;
    if (flags & 0x800u) {
      const auto session = field<std::uint16_t>(cell(0x00beaebe));
      field<std::uint16_t>(packet + 2) = static_cast<std::uint16_t>(
          (field<std::uint16_t>(packet + 2) & 0xf00fu) |
          ((session << 4) & 0x0ff0u));
    }
    packet[3] &= 0x0fu;
    packet[1] = 0;
    const auto result =
        static_cast<std::uint32_t>(race_results_pending_0074b8d4);
    packet[0] &= 0x3fu;
    field<std::uint16_t>(packet + 2) = static_cast<std::uint16_t>(
        (field<std::uint16_t>(packet + 2) & 0xfff0u) | (result & 0xfu));
    field<std::uint32_t>(packet + 4) = 0;
    clear_context_clock(context);
  }
  enqueue_session_status(context, packet);
}

// 00544DA0 sends the one-shot start marker acknowledged at 00546040.
bool __cdecl publish_race_start_marker_00544da0(std::uint8_t *context) {
  if (!field<std::uint8_t>(context_record(context) + 0x193) ||
      context_send_available_005c2950(context) <= 0)
    return false;
  std::uint8_t packet[16];
  set_packet_count_005c3180(packet, 6);
  const auto tick = field<std::uint32_t>(cell(0x00be0080));
  field<std::uint8_t>(packet) &= 0xbfu;
  field<std::uint32_t>(packet + 4) = tick;
  enqueue_context_packets_005c29d0(context, 1, packet);
  field<std::uint8_t>(context_record(context) + 0x193) = 0;
  return true;
}

// 00544D00 publishes periodic session status and one eligible damage packet.
void __cdecl publish_active_model_updates_00544d00(std::uint8_t *context) {
  if (context_send_available_005c2950(context) < 1)
    return;
  auto *const row = context_record(context);
  if (publish_race_start_marker_00544da0(context))
    return;
  using ClockFn = double(__cdecl *)();
  const double elapsed =
      reinterpret_cast<ClockFn>(&race_clock_00509530)() - field<double>(row);
  if (elapsed > active_status_interval_006ec050 || field<std::uint8_t>(row + 8)) {
    publish_active_session_status_005449c0(context);
    if (race_subphase() < 2 || context_send_available_005c2950(context) < 1)
      return;
  }
  if (context_phase(context) == 3)
    publish_model_damage(context);
}

// Server 005450E0. A pending configuration is retried before roster and
// revision.
void __cdecl update_lobby_context_005450e0(std::uint8_t *context) {
  auto *const row = context_record(context);
  switch (context_phase(context)) {
  case 0:
    clear_context_received_005c2ac0(context);
    service_view_approval(context);
    return;
  case 1:
    close_if_transfers_drained(context);
    return;
  case 2:
    break;
  default:
    return;
  }

  std::uint8_t incoming[16];
  auto *const receive = context + 0x11f9;
  while (::ringbufUsed(receive) > 0) {
    ::ringbufRead(incoming, 1, receive);
    if (packet_type(incoming) == 4) {
      const auto revision = configuration_revision();
      if (field<std::uint32_t>(incoming + 4) != revision)
        field<std::uint8_t>(row + 0x194) = 1;
    }
  }
  publish_pending_configuration(context, row);
  publish_context_roster_004f9fa0(context);
  if (context_send_available_005c2950(context) > 0) {
    std::uint8_t packet[16];
    set_packet_count_005c3180(packet, 4);
    field<std::uint32_t>(packet + 4) = configuration_revision();
    enqueue_context_packets_005c29d0(context, 1, packet);
  }
}

// Server 005461A0. Recheck the ring after publishing type 5 before writing
// type 6.
void __cdecl publish_ending_race_context_005461a0(std::uint8_t *context) {
  if (context_state_005c2850(context) != 2)
    return;
  if (context_send_available_005c2950(context) > 0) {
    publish_ending_session(context);
    if (context_send_available_005c2950(context) > 0) {
      std::uint8_t packet[16];
      set_packet_count_005c3180(packet, 6);
      field<std::uint8_t>(packet) |= 0x40u;
      const auto now = static_cast<std::uint32_t>(server_count_005f77d0());
      field<std::uint32_t>(packet + 4) =
          now - field<std::uint32_t>(cell(0x00bead18));
      enqueue_context_packets_005c29d0(context, 1, packet);
    }
  }
  context_index_005c2920(
      context); // The native publisher queries it again in the classifier.
  const auto phase = context_phase(context);
  if (phase >= 2 && phase <= 3)
    publish_context_roster_004f9fa0(context);
}

// Server 00545EC0: consume one view batch; queue each row for its first
// matching model.
void __cdecl prepare_active_race_messages_00545ec0() {
  std::uint8_t *batch = nullptr;
  if (!take_view_messages(&batch) || field<std::int32_t>(batch) <= 0)
    return;

  std::uint32_t offset = 4;
  std::int32_t index = 0;
  do {
    std::uint8_t *context = nullptr;
    while (next_state_context_005c28c0(&context)) {
      if (!context_model(context))
        continue;
      auto *const model = context_model(context);
      const auto model_id = field<std::uint32_t>(model + 0x11ee);
      if (model_id != field<std::uint32_t>(batch + offset))
        continue;

      char format[0x20];
      PreparedMessage message;
      format_006c4a91(format, view_message_format_0074b8dc, 0x4f);
      format_006c4a91(message.text, format,
                      reinterpret_cast<const wchar_t *>(batch + offset + 4));
      message.category = 1;
      submit_context_message(context, message);
      break;
    }
    ++index;
    offset += 0xa4;
  } while (index < field<std::int32_t>(batch));
}

namespace {

// server.exe 005A81E0: broadcast a category-1 status text packet to all state-2 contexts.
void broadcast_race_transfer_text_005a81e0(const char *text) {
  struct TransferTextPacket {
    std::uint32_t type;
    char text[80];
  } packet{};
  NR_ASSERT_LAYOUT_32((sizeof(TransferTextPacket) == 84), "");
  packet.type = 1;
  std::strncpy(packet.text, text, sizeof(packet.text));
  packet.text[sizeof(packet.text) - 1] = '\0';

  std::uint8_t *context = nullptr;
  while (next_state_context_005c28c0(&context)) {
    if (context_state_005c2850(context) == 2) {
      const auto size =
          static_cast<std::uint32_t>(std::strlen(packet.text)) + 5u;
      submit_context_transfer_005c33c0(context, 0x41, size, &packet);
    }
  }
}

// server.exe 005A8270: format a localized status code and broadcast it.
void report_race_transfer_code_005a8270(std::int32_t code) {
  if (code == 0)
    return;
  char text[80];
  format_socket_status_00619150(text, sizeof(text), code, nullptr);
  broadcast_race_transfer_text_005a81e0(text);
}

// server.exe 005A8030: close the active race transfer/vote service.
void close_race_transfer_service_005a8030(std::int32_t error_code) {
  if (error_code != 0) {
    report_race_transfer_code_005a8270(0x8a2);
    report_race_transfer_code_005a8270(error_code);
  }
  field<void *>(cell(0x00e0af60)) = nullptr;
}

// server.exe 005A7F30: check if model index is an eligible connected state-2 client.
bool eligible_race_transfer_model_005a7f30(std::int32_t model) {
  if (model < 0 || model >= 48)
    return false;
  const auto base = 0x00acbaa0u + static_cast<std::uint32_t>(model) * 0x2214u;
  auto *const context = field<std::uint8_t *>(cell(base + 0x138fu));
  if (!is_socket_context_005c2800(context))
    return false;
  if (context_state_005c2850(context) != 2)
    return false;
  return field<std::uint8_t>(cell(base + 0x1233u)) != 0;
}

// server.exe 005A7F90: record a response for a model and finalize when quorum is reached.
void record_race_transfer_response_005a7f90(std::int32_t model,
                                            std::int32_t response) {
  const auto row = 0x00e0af7cu + static_cast<std::uint32_t>(model) * 10u;
  field<std::int32_t>(cell(0x00e0af6cu + static_cast<std::uint32_t>(response) * 4u)) += 1;
  field<std::int32_t>(cell(row + 2u)) = response;
  field<std::uint8_t>(cell(row + 1u)) = 0;

  const auto eligible = field<std::int32_t>(cell(0x00e0af68));
  const float ratio = field<float>(cell(0x00e0b248)) + 1.0e-4f;
  const auto required = static_cast<std::int32_t>(
      ratio * static_cast<float>(eligible) + 1.0f);

  const auto yes_votes = field<std::int32_t>(cell(0x00e0af78));
  const auto no_votes = field<std::int32_t>(cell(0x00e0af74));
  const auto abstain_votes = field<std::int32_t>(cell(0x00e0af70));
  const bool passed = (yes_votes >= required);
  if (passed || (no_votes + abstain_votes >= eligible - required + 1)) {
    auto *const receiver = field<void *>(cell(0x00e0af60));
    auto *const vtable = *reinterpret_cast<void *const *volatile *>(receiver);
    using Complete = void(__thiscall *)(void *, std::uint32_t, std::int32_t,
                                        std::int32_t, std::int32_t);
    reinterpret_cast<Complete>(vtable[3])(receiver, passed ? 1u : 0u, yes_votes,
                                          abstain_votes, no_votes);
    close_race_transfer_service_005a8030(0);
  }
}

} // namespace

// server.exe 005A80D0 (262 bytes): poll active race transfer/vote service and notify clients.
void __cdecl service_race_transfer_005a80d0() {
  auto *const receiver = field<void *>(cell(0x00e0af60));
  if (receiver == nullptr)
    return;

  auto *const vtable = *reinterpret_cast<void *const *volatile *>(receiver);
  using Poll = std::uint8_t(__thiscall *)(void *, std::int32_t *);
  std::int32_t error_code = 0;
  if (!reinterpret_cast<Poll>(vtable[2])(receiver, &error_code)) {
    close_race_transfer_service_005a8030(error_code);
    return;
  }

  if (static_cast<std::int32_t>(interrupt_count_005f77e0()) >
      field<std::int32_t>(cell(0x00e0af64))) {
    for (std::int32_t model = 0; model < 48; ++model) {
      const auto row = 0x00e0af7cu + static_cast<std::uint32_t>(model) * 10u;
      if (field<std::uint8_t>(cell(row)) != 0 &&
          field<std::int32_t>(cell(row + 2u)) == 0) {
        record_race_transfer_response_005a7f90(model, 2);
      }
      if (field<void *>(cell(0x00e0af60)) == nullptr)
        return;
    }
    close_race_transfer_service_005a8030(0);
    return;
  }

  for (std::int32_t model = 0; model < 48; ++model) {
    const auto row = 0x00e0af7cu + static_cast<std::uint32_t>(model) * 10u;
    if (field<std::uint8_t>(cell(row)) == 0)
      continue;
    if (field<std::int32_t>(cell(row + 2u)) == 0 &&
        !eligible_race_transfer_model_005a7f30(model)) {
      record_race_transfer_response_005a7f90(model, 2);
    }
    if (field<std::uint8_t>(cell(row)) != 0 &&
        field<std::uint8_t>(cell(row + 1u)) != 0) {
      auto *const packet = cell(0x00e0b15c);
      const auto size =
          static_cast<std::uint32_t>(
              std::strlen(reinterpret_cast<const char *>(packet + 4))) +
          5u;
      const auto model_base =
          0x00acbaa0u + static_cast<std::uint32_t>(model) * 0x2214u;
      auto *const context = field<std::uint8_t *>(cell(model_base + 0x138fu));
      if (submit_context_transfer_005c33c0(context, 0x41, size, packet))
        field<std::uint8_t>(cell(row + 1u)) = 0;
    }
  }
}

namespace {

// server.exe 005C34C0: advance completed outgoing transfer tail and test if receive transfer is active.
bool context_transfer_pending_005c34c0(std::uint8_t *context) {
  auto *const queue = context + 0xb6;
  if (auto *const record = static_cast<std::uint8_t *>(::ringbufTail(queue))) {
    const auto count = field<std::uint32_t>(record);
    const auto completed = field<std::uint32_t>(record + 12);
    if (completed == count && field<std::uint8_t>(record + 0x20) != 0) {
      if (field<std::uint8_t>(record + 0x23) != 0) {
        auto *const buffer = field<void *>(record + 0x14);
        auto *candidate = context + 0xca;
        for (std::uint32_t i = 0; i != 5; ++i, candidate += 0x104) {
          if (candidate == buffer) {
            field<std::uint32_t>(context + 0x1ca + i * 0x104u) = 0;
            break;
          }
        }
      } else {
        using Callback = void(__cdecl *)(std::uint8_t *, std::uint32_t,
                                         std::uint32_t, void *);
        if (auto callback = field<Callback>(record + 0x18)) {
          auto *const payload = field<void *>(record + 0x14);
          const auto flag = field<std::uint8_t>(record + 0x21);
          callback(context, (count & 0xffffff00u) | flag, count, payload);
        }
      }
      ::ringbufAdvanceTail(queue, 1);
    }
  }
  const auto state = field<std::uint32_t>(context + 0x11f1);
  return state == 2 || state == 3;
}

// server.exe 005C3570: query pending incoming transfer header.
bool query_context_transfer_005c3570(std::uint8_t *context,
                                     std::uint8_t *identifier,
                                     std::uint32_t *size) {
  if (field<std::uint32_t>(context + 0x11f1) == 1 &&
      field<std::uint8_t>(context + 0x5eb) == 0 &&
      field<std::uint8_t>(context + 0x5ec) == 0) {
    *identifier = field<std::uint8_t>(context + 0x11f5);
    *size = field<std::uint32_t>(context + 0x5df);
    return true;
  }
  *size = 0;
  *identifier = 0;
  return false;
}

// server.exe 005C35F0: take a completed incoming transfer.
bool take_context_transfer_005c35f0(std::uint8_t *context,
                                    std::uint8_t *identifier,
                                    std::uint32_t *size,
                                    std::uint32_t *payload) {
  if (field<std::uint32_t>(context + 0x11f1) != 3)
    return false;
  *identifier = field<std::uint8_t>(context + 0x11f5);
  field<std::uint32_t>(context + 0x11f1) = 0;
  *size = field<std::uint32_t>(context + 0x5df);
  *payload = field<std::uint32_t>(context + 0x5e7);
  return true;
}

// server.exe 005C29B0: count received packets in context ring buffer.
std::int32_t context_receive_used_005c29b0(std::uint8_t *context) {
  return static_cast<std::int32_t>(::ringbufUsed(context + 0x11f9));
}

// server.exe 005C2A80: read count 16-byte packets from context receive ring.
void read_context_received_005c2a80(std::uint8_t *context, std::int32_t count,
                                    std::uint8_t *dst) {
  ::ringbufRead(dst, static_cast<std::uint32_t>(count), context + 0x11f9);
}

// server.exe 00546010: mark pending start-marker acknowledgment on context row.
void mark_context_start_ack_00546010(std::uint8_t *context) {
  field<std::uint8_t>(context_record(context) + 0x193) = 1;
}

// server.exe 00545350: deliver an extended car state packet (type 0x20) to its model.
void receive_server_model_packet_00545350(std::uint8_t *,
                                          std::uint8_t *packet) {
  if ((packet[1] & 0xfcu) != 0 || race_subphase() != 1)
    return;
  const auto model_idx = field<std::uint32_t>(packet + 0x3c) & 0x7fu;
  auto *const car = cell(0x00acbaa0u + model_idx * 0x2214u);
  receive_embedded_car_packet_005a1250(car, nullptr, packet);
}

// server.exe 005A7000: dispatch completed race transfer payloads by transfer kind.
void dispatch_race_transfer_005a7000(std::uint8_t *context,
                                     std::uint8_t identifier,
                                     std::uint32_t size,
                                     std::uint32_t payload_addr) {
  auto *const payload = reinterpret_cast<std::uint8_t *>(payload_addr);
  switch (identifier) {
  case 0x42: // Session configuration update
    if (payload && size >= 0xad && context_mode_005c2830(context) == 2) {
      std::memcpy(race_configuration_00beada8, payload, 0xad);
      field<std::uint32_t>(cell(0x00beade8)) += 1u;
    }
    break;
  case 0x45: // Disconnect / leave notice
    disconnect_race_context_00544890(context);
    break;
  default:
    // Other transfer kinds (0x00..0x0E model/offer/recording, 0x40/0x41 chat/vote,
    // 0xCC..0xD1 replay/state sync) are consumed cleanly once acknowledged.
    break;
  }
}

// server.exe 005B0C30: compute available send budget, skip self car, and prepare per-car send mask.
void update_server_model_race_005b0c30(std::uint8_t *context) {
  if (!context)
    return;
  const auto avail_bytes =
      static_cast<std::uint32_t>(context_send_available_005c2950(context)) << 4;
  field<std::uint32_t>(cell(0x00e7c818)) = avail_bytes;
  if (avail_bytes < 16u)
    return;

  auto active_count = field<std::int32_t>(cell(0x00acba98));
  auto *const client_model = context_model(context);
  if (!client_model)
    return;
  if (field<std::int32_t>(client_model + 4) != 0)
    --active_count;
  if (active_count <= 0)
    return;

  std::memset(cell(0x00e7c7e8), 0, 48);
  field<std::uint32_t>(cell(0x00e82cec)) = 0x3eu;
  const auto self_index = field<std::uint32_t>(client_model + 0x5b2);
  if (self_index < 48u)
    field<std::uint8_t>(cell(0x00e7c7e8u + self_index)) = 1;
}

bool server_packet_session_matches(const std::uint8_t *packet) {
  const auto session = current_session_index_005094a0();
  return static_cast<std::uint32_t>(packet[1] & 0x0fu) == (session & 0x0fu);
}

} // namespace

// server.exe 005A6D20 (124 bytes): poll, accept, and dispatch one incoming race transfer.
void __cdecl receive_race_transfer_005a6d20(std::uint8_t *context) {
  std::uint8_t identifier = 0;
  std::uint32_t size = 0;
  if (!context_transfer_pending_005c34c0(context)) {
    if (!query_context_transfer_005c3570(context, &identifier, &size))
      return;
    if ((accept_race_transfer_005a6da0(context, identifier, size) & 0xffu) == 0)
      return;
  }
  std::uint32_t payload = 0;
  if (!take_context_transfer_005c35f0(context, &identifier, &size, &payload))
    return;
  dispatch_race_transfer_005a7000(context, identifier, size, payload);
}

// server.exe 00545830 (350 bytes): publish active race state, roster, and model updates to one context.
void __cdecl publish_active_race_context_00545830(std::uint8_t *context) {
  auto *const row = context_record(context);
  const auto state = context_phase(context);
  if (state == 0) {
    service_view_approval(context);
    return;
  }
  if (state == 2) {
    if (field<std::uint8_t>(row + 0x194) != 0 &&
        !has_pending_transfer(context, 0x42) &&
        submit_context_transfer_005c33c0(context, 0x42, 0xad,
                                         race_configuration_00beada8)) {
      field<std::uint8_t>(row + 0x194) = 0;
    }
    publish_race_start_marker_00544da0(context);
    publish_context_roster_004f9fa0(context);
    publish_active_session_status_005449c0(context);
    return;
  }
  if (state != 3)
    return;

  publish_context_roster_004f9fa0(context);
  publish_active_model_updates_00544d00(context);
  if (field<std::uint8_t>(row + 0x195) != 0) {
    field<std::uint32_t>(row + 0x1ab) += 1u;
    const auto rate = static_cast<std::uint32_t>(task_get_rate_005f7760());
    if (field<std::int32_t>(row + 0x1ab) > static_cast<std::int32_t>(rate + rate))
      field<std::uint8_t>(row + 0x195) = 0;
  }
  const bool other_mode = (race_mode_005094c0() != 5);
  if (!active_context_has_lap_capacity_004f9ed0(context)) {
    if (field<std::uint8_t>(row + 0x18a) == 0 &&
        publish_context_status_004f9980(context, 2, 0x866, nullptr)) {
      field<std::uint8_t>(row + 0x18a) = 1;
    }
  } else if (race_subphase() == 1 && other_mode) {
    update_server_model_race_005b0c30(context);
  }
}

// server.exe 005453B0 (1,139 bytes): drain incoming race packets for one active client context.
void __cdecl receive_active_race_context_005453b0(std::uint8_t *context) {
  auto *const row = context_record(context);
  const auto state = context_phase(context);
  if (state == 0) {
    clear_context_received_005c2ac0(context);
    return;
  }
  if (state == 1) {
    clear_context_received_005c2ac0(context);
    if (!context_has_transfers_005c3360(context))
      disconnect_race_context_00544890(context);
    return;
  }

  std::uint8_t packet[16]{};
  std::uint8_t extended[256]{};
  if (state == 2) {
    if (context_receive_used_005c29b0(context) <= 0)
      return;
    while (context_phase(context) == 2) {
      read_context_received_005c2a80(context, 1, packet);
      const auto type = packet_type(packet);
      const auto rev = configuration_revision();
      auto *const acquired = field<std::uint8_t *>(cell(0x00bee3dc));
      if (context == acquired && race_subphase() == 0 && type == 5 &&
          rev == field<std::uint32_t>(packet + 8)) {
        restore_race_start_004f94c0();
        clear_context_received_005c2ac0(context);
      } else if (type == 5 && rev == field<std::uint32_t>(packet + 8) &&
                 race_subphase() >= 1 && server_packet_session_matches(packet)) {
        set_context_phase(context, 3);
        clear_context_received_005c2ac0(context);
        if (field<std::uint8_t>(row + 0x08) != 0 && race_subphase() != 2 &&
            (packet[0] & 0xc0u) == 0) {
          field<std::uint8_t>(row + 0x08) = 0;
        }
      } else if ((type == 5 && rev != field<std::uint32_t>(packet + 8)) ||
                 (type == 4 && rev != field<std::uint32_t>(packet + 4))) {
        field<std::uint8_t>(row + 0x194) = 1;
      }
      if (context_receive_used_005c29b0(context) < 1)
        return;
    }
    return;
  }

  if (state != 3 || context_receive_used_005c29b0(context) <= 0)
    return;
  while (context_phase(context) == 3) {
    read_context_received_005c2a80(context, 1, packet);
    const auto type = packet_type(packet);
    const auto rev = configuration_revision();
    if (type == 4 ||
        (type == 5 && (rev != field<std::uint32_t>(packet + 8) ||
                       !server_packet_session_matches(packet)))) {
      set_context_phase(context, 2);
      clear_context_received_005c2ac0(context);
      return;
    }
    if (type == 5) {
      if (field<std::uint8_t>(row + 0x08) != 0 && race_subphase() != 2 &&
          (packet[0] & 0xc0u) == 0) {
        field<std::uint8_t>(row + 0x08) = 0;
      }
    } else if (type == 0) {
      if (race_subphase() == 1) {
        const auto model_idx =
            (field<std::uint32_t>(packet + 4) >> 24) & 0x7fu;
        auto *const car = cell(0x00acbaa0u + model_idx * 0x2214u);
        receive_track_reset_short_005a1320(car, nullptr, packet);
      }
    } else if (type == 0x12) {
      field<std::uint8_t>(row + 0x195) = 1;
      field<std::uint32_t>(row + 0x1ab) = 0;
      std::memcpy(row + 0x1af, packet, 16);
    } else if (type == 6) {
      if (race_subphase() != 1)
        return;
      mark_context_start_ack_00546010(context);
      clear_context_received_005c2ac0(context);
      return;
    } else if (type == 0x20) {
      const auto first = field<std::uint32_t>(packet);
      if ((first & 0x3c0u) == 0) {
        receive_server_model_packet_00545350(context, packet);
      } else {
        std::memcpy(extended, packet, 16);
        const auto extra = static_cast<std::int32_t>((first >> 6) & 0x0fu);
        read_context_received_005c2a80(context, extra, extended + 16);
        receive_server_model_packet_00545350(context, extended);
      }
    }
    if (context_receive_used_005c29b0(context) < 1)
      return;
  }
}

} // namespace nr2003::server
