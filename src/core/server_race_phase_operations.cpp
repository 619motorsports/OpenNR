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
  const auto session = session_index();
  __asm {
        mov ecx, packet
        mov edx, dword ptr [ecx + 2]
        and edx, 0xfffff00f
        movzx eax, byte ptr session
        shl eax, 4
        xor eax, edx
        mov word ptr [ecx + 2], ax
  }
  const auto phase =
      static_cast<std::uint32_t>(game_server_model_mode_00509670(serial));
  __asm {
        mov ecx, packet
        mov edx, dword ptr [ecx + 2]
        and edx, 0xfff
        mov eax, phase
        shl eax, 12
        xor eax, edx
        mov word ptr [ecx + 2], ax
  }
  const auto mode = static_cast<std::uint8_t>(race_mode_005094c0());
  __asm {
        mov ecx, packet
        mov al, byte ptr mode
        movzx edx, byte ptr [ecx]
        mov dh, al
        mov word ptr [ecx], dx
  }
}

void write_model_session_clock(std::uint8_t *context, std::uint8_t *packet) {
  double clock;
  __asm {
        call race_clock_00509530
        mov eax, packet
        fstp dword ptr [eax + 4]
        call race_clock_00509530
        fstp qword ptr clock
  }
  auto *const row = context_record(context);
  __asm {
        mov eax, row
        fld qword ptr clock
        fstp qword ptr [eax]
  }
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

// 00544BA0. The header setter preserves unrelated bits in the stack record.
void publish_ending_session(std::uint8_t *context) {
  if (context_send_available_005c2950(context) <= 0)
    return;
  std::uint8_t packet[16];
  set_packet_count_005c3180(packet, 5);
  auto *const model = context_model(context);
  if (!model) {
    __asm {
            lea ecx, packet
            and word ptr [ecx + 2], 0xf
            mov byte ptr [ecx + 1], 0
    }
    const auto mode = session_mode();
    __asm {
            lea ecx, packet
            mov dl, byte ptr [ecx + 2]
            and byte ptr [ecx], 0x3f
            mov eax, mode
            xor al, dl
            and eax, 0xf
            mov dword ptr [ecx + 4], 0
            xor word ptr [ecx + 2], ax
    }
    clear_context_clock(context);
  } else {
    write_model_session_header(packet, model);
    const auto mode = session_mode();
    __asm {
            lea ecx, packet
            mov dl, byte ptr [ecx + 2]
            and byte ptr [ecx], 0x3f
            mov eax, mode
            xor al, dl
            and eax, 0xf
            xor word ptr [ecx + 2], ax
    }
    write_model_session_clock(context, packet);
  }
  enqueue_session_status(context, packet);
}

std::int32_t damage_age_ticks(std::uint8_t *model) {
  const auto now = interrupt_count_005f77e0();
  return static_cast<std::int32_t>(now - field<std::uint32_t>(model + 0x1323));
}

// 00544E20 compares the current candidate's binary32 age with the previous
// selection's x87 age, retaining the first candidate on ties or unordered.
bool earlier_damage(std::uint8_t *selected, std::uint8_t *candidate) {
  float candidate_ticks;
  float candidate_age;
  float selected_ticks;
  const auto count = damage_age_ticks(candidate);
  __asm {
        fild dword ptr count
        fstp dword ptr candidate_ticks
  }
  const auto rate = task_get_rate_005f7760();
  __asm {
        fild dword ptr rate
        fdivr dword ptr candidate_ticks
        fstp dword ptr candidate_age
  }
  const auto previous = damage_age_ticks(selected);
  __asm {
        fild dword ptr previous
        fstp dword ptr selected_ticks
  }
  const auto previous_rate = task_get_rate_005f7760();
  unsigned status;
  __asm {
        fild dword ptr previous_rate
        fdivr dword ptr selected_ticks
        fcomp dword ptr candidate_age
        fnstsw ax
        and eax, 0x4100
        mov status, eax
  }
  return status == 0;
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
static_assert(offsetof(PreparedMessage, text) == 4);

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
  std::uint8_t packet[16];
  set_packet_count_005c3180(packet, 5);
  auto *const model = subphase ? field<std::uint8_t *>(row + 0x18f) : nullptr;
  if (model) {
    write_model_session_header(packet, model);
    const auto result =
        static_cast<std::uint32_t>(race_results_pending_0074b8d4);
    const std::uint16_t status =
        subphase == 2 ? 0x40u : (subphase == 3 ? 0x80u : 0);
    __asm {
            mov eax, result
            xor al, byte ptr [packet + 2]
            and eax, 0xf
            xor word ptr [packet + 2], ax
            movzx eax, word ptr status
            xor al, byte ptr packet
            and eax, 0xc0
            xor word ptr packet, ax
    }
    write_model_session_clock(context, packet);
  } else {
    const auto flags = field<std::uint32_t>(cell(0x00beadf4));
    __asm {
        and word ptr [packet + 2], 0xf00f
    }
    if (flags & 0x800u) {
      const auto session = field<std::uint16_t>(cell(0x00beaebe));
      __asm {
                movzx edx, word ptr session
                shl edx, 4
                xor edx, dword ptr [packet + 2]
                and edx, 0xff0
                xor word ptr [packet + 2], dx
      }
    }
    std::uint16_t header;
    __asm {
            mov ax, word ptr packet
            and byte ptr [packet + 3], 0xf
            xor ah, ah
            mov word ptr header, ax
    }
    const auto result =
        static_cast<std::uint32_t>(race_results_pending_0074b8d4);
    __asm {
            mov eax, result
            xor al, byte ptr [packet + 2]
            and eax, 0xf
            mov cx, word ptr header
            and cl, 0x3f
            mov word ptr packet, cx
            xor word ptr [packet + 2], ax
            mov dword ptr [packet + 4], 0
    }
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
  const auto *const interval = &active_status_interval_006ec050;
  unsigned status;
  __asm {
        call race_clock_00509530
        mov eax, row
        fsub qword ptr [eax]
        mov eax, interval
        fcomp qword ptr [eax]
        fnstsw ax
        and eax, 0x4100
        mov status, eax
  }
  if (status == 0 || field<std::uint8_t>(row + 8)) {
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

} // namespace nr2003::server
