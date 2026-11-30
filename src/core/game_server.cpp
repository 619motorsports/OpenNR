#include "game_server.h"
#include "../network/communication.h"
#include "../network/discovery_api.h"
#include "../network/discovery_startup.h"
#include "../network/session_contexts.h"
#include "../physics/model_initialize.h"
#include "crt_curve_math.h"
#include "crt_formatted_output.h"
#include "game_server_discovery_advertisement.h"
#include "game_server_discovery_storage.h"
#include "game_startup_text.h"
#include "session_model_lifetime.h"
#include <cstring>

namespace nr2003::network {
std::int32_t __cdecl task_rate_005f7c50();
std::int32_t __cdecl interrupt_count_005f7cd0();
} // namespace nr2003::network

namespace nr2003::core {
extern std::uint8_t server_messages_enabled_00f9cd85[];
extern std::uint8_t server_discovery_initial_00f9cd8d[];
extern std::uint8_t server_discovery_pending_00f9cd8e[];
extern std::uint32_t game_view_deadline_00f99a7c;

alignas(4) char game_server_begin_text_0074c8fc[4] = "SV";
alignas(4) char game_server_end_text_0074c900[4] = "SV";
// NR2003.exe 00547350, 13 bytes.
void __cdecl prepare_game_server_discovery_00547350() {
  network::set_discovery_payload_005cd240(nullptr, 0);
}

// NR2003.exe 006248E0, 84 bytes.
void __cdecl end_game_server_view_006248e0() {
  auto *const snapshot = reinterpret_cast<volatile std::uint32_t *>(
      server_discovery_snapshot_00f78858);
  snapshot[0] = 0;
  snapshot[1] = 0;
  *reinterpret_cast<volatile std::uint8_t *>(
      server_discovery_snapshot_pending_00f9cd86) = 0;
  snapshot[2] = 0;
  *reinterpret_cast<volatile std::uint32_t *>(
      server_discovery_payload_size_00f9cd88) = 0;
  snapshot[3] = 0;
  *reinterpret_cast<volatile std::uint8_t *>(server_discovery_mode_00f9cd8c) =
      0;
  *reinterpret_cast<volatile std::uint8_t *>(server_messages_enabled_00f9cd85) =
      0;
  *reinterpret_cast<volatile std::uint8_t *>(
      server_discovery_initial_00f9cd8d) = 1;
  *reinterpret_cast<volatile std::uint8_t *>(
      server_discovery_pending_00f9cd8e) = 0;

  const auto task_rate =
      static_cast<std::uint32_t>(network::task_rate_005f7c50());
  const auto interrupt_count =
      static_cast<std::uint32_t>(network::interrupt_count_005f7cd0());
  game_view_deadline_00f99a7c = interrupt_count + 8u * task_rate;
}

// NR2003.exe 00625DC0, 82 bytes.
std::uint8_t __cdecl
acquire_server_discovery_00625dc0(void **message, std::int32_t *payload_size,
                                  std::uint8_t *pending) {
  if (*static_cast<volatile std::uint8_t *>(server_messages_enabled_00f9cd85) ==
      0)
    return 0;
  if (acquire_task_signal_005f8f3e(startup_log_signal_007566fc) == 0)
    return 0;

  const auto size = *reinterpret_cast<volatile std::int32_t *>(
      server_discovery_payload_size_00f9cd88);
  if (size <= 0) {
    release_task_signal_005f8f51(startup_log_signal_007566fc);
    return 0;
  }

  *payload_size = size;
  *message = server_discovery_payload_00f786d8;
  *pending = *static_cast<volatile std::uint8_t *>(
      server_discovery_snapshot_pending_00f9cd86);
  return 1;
}

// NR2003.exe 00625E20, 28 bytes. Only the low release byte is consumed.
void __cdecl release_server_discovery_00625e20(std::uint32_t accepted) {
  if (static_cast<std::uint8_t>(accepted) != 0) {
    *static_cast<volatile std::uint8_t *>(
        server_discovery_snapshot_pending_00f9cd86) = 0;
  }
  release_task_signal_005f8f51(startup_log_signal_007566fc);
}

// NR2003.exe 005469C0, 224 bytes.
void __cdecl format_server_discovery_sessions_005469c0(char *output, int,
                                                       std::int32_t count,
                                                       const void *sessions) {
  format_006c4f81(output, advertisement_format_0074c8a4, count);
  if (count <= 0)
    return;

  const auto *record = static_cast<const std::uint8_t *>(sessions);
  for (std::int32_t index = 0; index < count; ++index, record += 8) {
    std::int16_t type;
    std::int16_t value;
    std::memcpy(&type, record, sizeof(type));
    std::memcpy(&value, record + 2, sizeof(value));

    char category = '?';
    switch (type) {
    case 2:
      category = 'T';
      break;
    case 3:
      category = 'C';
      break;
    case 4:
      category = 'P';
      break;
    case 5:
      category = 'Q';
      break;
    case 6:
      category = 'O';
      break;
    case 7:
      category = 'R';
      break;
    }

    char entry[16];
    if (value == 0x7fff) {
      float floating_value;
      std::memcpy(&floating_value, record + 4, sizeof(floating_value));
      const auto converted =
          crt_ftol_double(static_cast<double>(floating_value));
      std::int32_t integer;
      std::memcpy(&integer, &converted, sizeof(integer));
      format_006c4f81(entry, advertisement_format_0074c8b0,
                      static_cast<int>(category), integer);
    } else {
      format_006c4f81(entry, advertisement_format_0074c8a8,
                      static_cast<int>(category), static_cast<int>(value));
    }
    std::strcat(output, entry);
  }
}

// NR2003.exe 00546C20, 270 bytes.
void __cdecl format_server_discovery_options_00546c20(char *output, int,
                                                      const void *options) {
  const auto *const record = static_cast<const std::uint8_t *>(options);
  std::uint32_t flags;
  std::uint32_t value_0c;
  std::uint32_t value_10;
  std::memcpy(&flags, record + 8, sizeof(flags));
  std::memcpy(&value_0c, record + 0x0c, sizeof(value_0c));
  std::memcpy(&value_10, record + 0x10, sizeof(value_10));

  const char marker_y = (flags & 0x00100000) != 0 ? 'Y' : '-';
  const char marker_f = (record[0x20] & 1) != 0 ? 'F' : '-';
  const char marker_a = (flags & 0x02000000) != 0 ? 'A' : '-';
  const char marker_i = record[0x22] != 0 ? 'I' : '-';
  const char marker_s = (flags & 0x40000000) != 0 ? 'S' : '-';
  const char marker_d = (flags & 0x00060000) != 0 ? 'D' : '-';
  const char marker_conditional = (flags & 0x00080000) != 0
                                      ? ((flags & 0x20000000) != 0 ? 'B' : 'V')
                                      : ((flags & 0x20000000) != 0 ? 'D' : '-');
  const char marker_m = (flags & 0x00200000) != 0 ? 'M' : '-';
  const char marker_l = (record[0x0b] & 1) != 0 ? 'L' : '-';
  const char marker_w = value_10 == 0 ? 'W' : '-';
  const char type = static_cast<char>('1' + (value_0c & 3));

  format_006c4f81(output, advertisement_format_0074c8b8,
                  static_cast<int>((flags >> 22) & 3),
                  static_cast<int>(marker_y), static_cast<int>(marker_f),
                  static_cast<int>(marker_a), static_cast<int>(marker_i),
                  static_cast<int>(marker_s), static_cast<int>(marker_d),
                  static_cast<int>(marker_conditional),
                  static_cast<int>(marker_m), static_cast<int>(marker_l),
                  static_cast<int>(marker_w), static_cast<int>(type));
}

// NR2003.exe 00624940, 156 bytes.
std::uint8_t __cdecl publish_server_discovery_00624940(const void *snapshot,
                                                       const void *payload,
                                                       std::uint32_t size,
                                                       std::uint32_t mode) {
  if (acquire_task_signal_005f8f3e(startup_log_signal_007566fc) == 0)
    return 0;

  std::uint8_t published = 0;
  if (static_cast<std::int32_t>(size) <= 0x180) {
    std::memcpy(server_discovery_payload_00f786d8, payload, size);
    *reinterpret_cast<volatile std::uint32_t *>(
        server_discovery_payload_size_00f9cd88) = size;
    if (std::memcmp(snapshot, server_discovery_snapshot_00f78858, 16) != 0) {
      const auto *const snapshot_bytes =
          static_cast<const std::uint8_t *>(snapshot);
      auto *const stored_snapshot = reinterpret_cast<volatile std::uint32_t *>(
          server_discovery_snapshot_00f78858);
      std::uint32_t first;
      std::uint32_t second;
      std::uint32_t third;
      std::uint32_t fourth;
      std::memcpy(&first, snapshot_bytes, sizeof(first));
      std::memcpy(&second, snapshot_bytes + 4, sizeof(second));
      stored_snapshot[0] = first;
      std::memcpy(&third, snapshot_bytes + 8, sizeof(third));
      stored_snapshot[1] = second;
      std::memcpy(&fourth, snapshot_bytes + 12, sizeof(fourth));
      *static_cast<volatile std::uint8_t *>(
          server_discovery_snapshot_pending_00f9cd86) = 1;
      stored_snapshot[2] = third;
      stored_snapshot[3] = fourth;
    }
    *static_cast<volatile std::uint8_t *>(server_discovery_mode_00f9cd8c) =
        static_cast<std::uint8_t>(mode);
    published = 1;
  }

  release_task_signal_005f8f51(startup_log_signal_007566fc);
  return published;
}

// Main 004F5A20 jumps to the model release routine at 004346F0.
void __cdecl close_game_server_004f5a20() {
  release_background_models_004346f0();
}

// NR2003.exe 00546F80, 672 bytes. Preserve repeated phase and context reads.
void __cdecl task_callback_00546f80() {
  test_stack_usage_begin_005cfda4(game_server_begin_text_0074c8fc, 0x3C00);
  reset_game_control_word_00567704(1, 3);
  set_game_server_phase_00544e70(0);
  *reinterpret_cast<volatile std::uint32_t *>(game_server_reset_00bebe46) = 0;
  server_sleep_005f7fa0();
  while (foreground_running_005f7c80()) {
    if (!background_running_005f7c90())
      break;
    if (network::acquire_alternative_context_005c2940(
            const_cast<std::uint8_t **>(&game_server_context_00bef36c))) {
      bind_game_server_context_004fa760(game_server_context_00bef36c);
      const auto index = static_cast<std::uint32_t>(
          network::context_index_005c2e10(game_server_context_00bef36c));
      const auto record =
          reinterpret_cast<std::uintptr_t>(game_server_records_00be11a7) +
          index * 1004u + 0xC8u;
      if (prepare_game_server_channel_005cf120(
              reinterpret_cast<void *>(record))) {
        std::uint32_t options[38];
        options[0] = 1;
        copy_game_server_options_00544d50(game_server_context_00bef36c,
                                          options);
        prepare_game_server_004f8d90();
        if (network::discovery_enabled_005cc7b0())
          prepare_game_server_discovery_00547350();
        reset_game_server_counter_00547240();
        initialize_game_server_session_0056e680(game_server_session_00bebd38);
        activate_game_server_00547230();
        nr::physics::initialize_model_records_004f5990();
        auto *statistics = reinterpret_cast<volatile std::uint32_t *>(
            game_server_statistics_00bef2ea);
        for (std::uint32_t i = 0; i != 27; ++i)
          statistics[i] = 0;
        bool view_started = false;
        initialize_server_phase_service_005a81b0();
        *static_cast<volatile std::uint8_t *>(game_server_end_00bef364) = 0;
        do {
          if (!foreground_running_005f7c80())
            break;
          if (game_control_word_005676f0() != 0x77F)
            reset_game_control_word_00567704(1, 3);
          visit_server_socket_contexts_00544e20(
              update_game_server_socket_00547270);
          visit_server_state_contexts_00544de0(
              update_game_server_state_00546860);
          update_game_server_views_004fadd0();
          const auto state =
              network::context_state_005c2d40(game_server_context_00bef36c);
          if (state == 2) {
            update_game_session_0057abc0();
            if (!view_started && game_server_view_active_0061f420()) {
              begin_game_server_view_00624780();
              view_started = true;
            }
            update_game_background_0055c830();
            switch (static_cast<std::uint32_t>(game_server_phase_00544e60())) {
            case 0:
              set_game_server_phase_00544e70(1);
              break;
            case 1:
              game_server_phase_one_00545760();
              break;
            case 2:
              game_server_phase_two_00546200();
              break;
            case 3:
              game_server_phase_three_00546720();
              break;
            }
            if ((network::discovery_enabled_005cc7b0() ||
                 game_server_view_ready_0061d950()) &&
                game_server_phase_00544e60() != 0)
              update_game_server_discovery_00547360();
          } else if (state > 2 && state <= 4) {
            *static_cast<volatile std::uint8_t *>(game_server_end_00bef364) = 1;
          }
          update_game_server_00547750();
          server_sleep_005f7fa0();
        } while (*static_cast<volatile std::uint8_t *>(
                     game_server_end_00bef364) == 0);
        if (game_server_phase_00544e60() >= 2 &&
            game_server_phase_00544e60() <= 3)
          close_game_server_models_004f9cd0();
        if (network::discovery_enabled_005cc7b0()) {
          prepare_game_server_discovery_00547350();
          network::close_discovery_sockets_005cc900();
        }
        set_game_server_phase_00544e70(0);
        visit_server_state_contexts_00544de0(
            network::close_alternative_context_005c2a20);
        std::uint8_t *context;
        do {
          server_sleep_005f7fa0();
          context = nullptr;
        } while (network::next_state_context_005c2db0(&context));
        if (view_started && game_server_view_active_0061f420())
          end_game_server_view_006248e0();
        close_game_server_004f5a20();
        visit_server_socket_contexts_00544e20(
            close_game_server_socket_00547250);
      }
      visit_server_socket_contexts_00544e20(
          network::release_alternative_context_005c29d0);
    }
  }
  test_stack_usage_end_005cfd80(game_server_end_text_0074c900, 0x3C00);
}

} // namespace nr2003::core
