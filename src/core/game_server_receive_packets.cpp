#include "../platform/msvc_alias.h"
#include "game_server_receive.h"
#if defined(NR2003_SERVER_FOREGROUND)
#include "../graphics/main_model_render_selection.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
std::uint32_t __fastcall
accept_grouped_three_005a0270(void *, void *, std::uint32_t, std::uint32_t,
                              std::uint32_t, std::uint32_t, std::uint32_t,
                              std::uint32_t, std::uint32_t);
std::uint32_t __fastcall
accept_grouped_two_005a0480(void *, void *, std::uint32_t, std::uint32_t,
                            std::uint32_t, std::uint32_t, std::uint32_t,
                            std::uint32_t);
std::uint32_t __fastcall
receive_track_reset_three_005a1390(void *, void *, std::uint32_t, std::uint32_t,
                                   std::uint32_t, std::uint32_t);
std::uint32_t __fastcall receive_track_reset_two_005a13e0(void *, void *,
                                                          std::uint32_t,
                                                          std::uint32_t,
                                                          std::uint32_t);
#else
#include "../network/recording_result_state.h"
#include "../network/recording_session_results.h"
#include "../physics/coefficient_table.h"
#include "../physics/model_damage_totals.h"
#include "../physics/model_initialize.h"
#include "../physics/model_wear.h"
#include "../physics/pit_lane_query.h"
#include "../physics/track_frame.h"
#include "game_server_lobby.h"
#include "game_server_model_prepare.h"
#include "game_server_model_release.h"
#include "game_server_phases.h"
#include "game_server_session_control.h"
#include "game_server_session_transition.h"
#include "short_model_decode.h"
#include <cstring>
#include <intrin.h>

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
#endif

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;

#if defined(NR2003_SERVER_FOREGROUND)
using core::server_packet_field;
constexpr auto *packet_storage = server_zero_state_00760000;
constexpr Word packet_base = 0x00760000u;
constexpr Word grouped_rate_address = 0x00c07814u;
constexpr Word grouped_rows_address = 0x00c07818u;
constexpr auto grouped_model = model_render_record_00562a80;
constexpr auto grouped_tick = count10_005ce6c0;

__forceinline void accept_three(Byte *row, Word index, Word position,
                                Word lateral, Word heading, Word tick,
                                Word rate, Word mode) {
  accept_grouped_three_005a0270(row, nullptr, index, position, lateral, heading,
                                tick, rate, mode);
}
__forceinline void accept_two(Byte *row, Word index, Word position,
                              Word lateral, Word tick, Word rate, Word mode) {
  accept_grouped_two_005a0480(row, nullptr, index, position, lateral, tick,
                              rate, mode);
}
__forceinline void receive_three(Byte *model, Word tick, Word position,
                                 Word lateral, Word heading) {
  receive_track_reset_three_005a1390(model, nullptr, tick, position, lateral,
                                     heading);
}
__forceinline void receive_two(Byte *model, Word tick, Word position,
                               Word lateral) {
  receive_track_reset_two_005a13e0(model, nullptr, tick, position, lateral);
}
#else
constexpr auto *packet_storage = main_zero_state_00761000;
constexpr Word packet_base = 0x00761000u;
constexpr Word grouped_rate_address = 0x00c087a4u;
constexpr Word grouped_rows_address = 0x00c087a8u;
constexpr auto grouped_model = server_model_interface_00562f70;
constexpr auto grouped_tick = network::count10_005cebb0;

__forceinline void accept_three(Byte *row, Word index, Word position,
                                Word lateral, Word heading, Word tick,
                                Word rate, Word mode) {
  reinterpret_cast<ShortModelAuxiliary *>(row)->accept_grouped_three_005a0760(
      index, position, lateral, heading, tick, rate, mode);
}
__forceinline void accept_two(Byte *row, Word index, Word position,
                              Word lateral, Word tick, Word rate, Word mode) {
  reinterpret_cast<ShortModelAuxiliary *>(row)->accept_grouped_two_005a0970(
      index, position, lateral, tick, rate, mode);
}
__forceinline void receive_three(Byte *model, Word tick, Word position,
                                 Word lateral, Word heading) {
  reinterpret_cast<TrackResetReceiver *>(model)->receive_three_005a1880(
      tick, position, lateral, heading);
}
__forceinline void receive_two(Byte *model, Word tick, Word position,
                               Word lateral) {
  reinterpret_cast<TrackResetReceiver *>(model)->receive_two_005a18d0(
      tick, position, lateral);
}
#endif

constexpr std::uint8_t *packet_cell(Word address) {
  return packet_storage + (address - packet_base);
}

// Main 00516E3A / Server 0051694A: one range load, signed comparisons, wrapped
// arithmetic.
Word wrap_grouped_position(Word position) {
#if defined(NR2003_SERVER_FOREGROUND)
  const auto limit =
      server_packet_field<std::int32_t>(packet_cell(0x00b9bc24u), 0);
#else
  const auto limit = static_cast<const volatile std::int32_t &>(
      nr::physics::track_word_00b9cbb4);
#endif
  const auto range = static_cast<Word>(limit);
  while (static_cast<std::int32_t>(position) < 0)
    position += range;
  while (static_cast<std::int32_t>(position) >= limit)
    position -= range;
  return position;
}

// Main 005A3140/005A3190 and Server 005A2C50/005A2CA0 forward only the
// model to their common reset (005A3150 / 005A2C60).
void __cdecl clear_grouped_model_state(Byte *model) {
  const auto flags = server_packet_field<Word>(model, 0x14fc);
  server_packet_field<Word>(model, 0x1508) = 0;
  server_packet_field<Word>(model, 0x150c) = 0;
  server_packet_field<Word>(model, 0x1510) = 0;
  server_packet_field<Word>(model, 0x1514) = 0;
  server_packet_field<Word>(model, 0x1554) = 0;
  server_packet_field<Word>(model, 0x14fc) = flags & 0xffffff07u;
  server_packet_field<std::uint8_t>(model, 0x14fb) = 0;
}

} // namespace

// Main 005B0E60 / Server 005B0970. Both counts are inclusive: zero means one.
#if defined(NR2003_SERVER_FOREGROUND)
void __cdecl receive_grouped_model_packet_005b0970(std::uint8_t *seen,
                                                   std::uint8_t *packet) {
#else
namespace {
void __cdecl receive_grouped_model_packet_005b0e60(std::uint8_t *seen,
                                                   std::uint8_t *packet) {
#endif
  const Word base_tick =
      (server_packet_field<std::uint16_t>(packet, 2) >> 4u) & 0x3ffu;
  auto *group = packet + 4;
  Word group_index = 0;
  do {
    const auto group_word = server_packet_field<std::int16_t>(group, 0);
    const Word base_lateral = (static_cast<Word>(group_word) & ~0x1fu) << 4u;
    Word position =
        static_cast<Word>(server_packet_field<std::uint8_t>(group, 2)) << 16u;
    const bool three = (server_packet_field<std::uint16_t>(group, 0) & 1u) != 0;
    const Word stride = three ? 7u : 6u;
    auto *row = group + 3;
    Word row_index = 0;
    do {
      const Word index = server_packet_field<std::uint8_t>(row, 4) & 0x7fu;
      auto *model = static_cast<Byte *>(grouped_model(index));
      if (server_packet_field<std::uint8_t>(model, 0x59a)) {
        const Word distance = server_packet_field<std::uint16_t>(row, 0);
        position = wrap_grouped_position(position + distance);
        Word flags, lateral;
        Word heading = 0;
        if (three) {
          lateral =
              base_lateral +
              static_cast<Word>(server_packet_field<std::int16_t>(row, 2));
          flags = server_packet_field<std::uint16_t>(row, 4);
          const Word low = server_packet_field<std::uint8_t>(row, 6);
          heading = (static_cast<Word>(static_cast<std::int16_t>(flags) >> 6) &
                     ~0xffu) |
                    low;
        } else {
          flags = server_packet_field<std::uint16_t>(row, 4);
          lateral =
              base_lateral +
              static_cast<Word>(server_packet_field<std::int16_t>(row, 2));
        }
        const auto tick_delta = static_cast<std::int16_t>(flags << 3u) >> 10;
        const auto tick =
            grouped_tick(base_tick + static_cast<Word>(tick_delta) - 23u);
        const Word mode = static_cast<Word>(
            static_cast<std::int16_t>(server_packet_field<std::uint16_t>(row, 4)
                                      << 2u) >>
            15);
        const auto rate =
            server_packet_field<Word>(packet_cell(grouped_rate_address), 0);
        auto *aux = packet_cell(grouped_rows_address) + index * 0x32cu;
        if (three) {
          accept_three(aux, index, position, lateral, heading, tick, rate,
                       mode);
          clear_grouped_model_state(model);
          receive_three(model, tick, position, lateral, heading);
        } else {
          accept_two(aux, index, position, lateral, tick, rate, mode);
          clear_grouped_model_state(model);
          receive_two(model, tick, position, lateral);
        }
        server_packet_field<std::uint8_t>(seen, index) = 1;
      }
      ++row_index;
      row += stride;
    } while (row_index <=
             ((server_packet_field<std::uint8_t>(group, 0) >> 1u) & 0xfu));
    group = row;
    ++group_index;
  } while (group_index <=
           (server_packet_field<std::uint8_t>(packet, 2) & 0xfu));
}
#if !defined(NR2003_SERVER_FOREGROUND)
}

// Main 0055C420..0055C4A9. The three index reads straddle the native model
// calls.
void __cdecl phase_four_provider_0055c420(std::uint8_t *packet) {
  auto *seen = packet_cell(0x00c08138);
  switch (server_packet_field<std::uint16_t>(packet, 0) >> 10u) {
  case 0: {
    const auto model_index = server_packet_field<Word>(packet, 0x3c) & 0x7fu;
    auto *model = server_model_interface_00562f70(model_index);
    if (!server_packet_field<std::uint8_t>(model, 0x59a))
      return;
    const auto row_index = server_packet_field<Word>(packet, 0x3c) & 0x7fu;
    const auto rate = server_packet_field<Word>(packet_cell(0x00c087a4), 0);
    auto *decoder = reinterpret_cast<ServerModelDecoder *>(
        packet_cell(0x00c087a8) + row_index * 0x32cu);
    decoder->decode_extended_005a0390(packet, rate);
    decode_extended_model_state_005a2db0(model, packet);
    reinterpret_cast<ServerModelReceiver *>(model)->receive_extended_005a1740(
        packet);
    const auto seen_index = server_packet_field<Word>(packet, 0x3c) & 0x7fu;
    server_packet_field<std::uint8_t>(seen, seen_index) = 1;
    break;
  }
  case 1:
    receive_grouped_model_packet_005b0e60(seen, packet);
    break;
  }
}

// Main 0055B2F0..0055B34B. The caller marks the model seen after this returns.
void __cdecl accept_live_short_model_0055b2f0(std::uint8_t *packet) {
  const auto model_index = server_packet_field<std::uint8_t>(packet, 7) & 0x7fu;
  auto *model = server_model_interface_00562f70(model_index);
  if (!server_packet_field<std::uint8_t>(model, 0x59a))
    return;
  const auto row_index = server_packet_field<std::uint8_t>(packet, 7) & 0x7fu;
  const auto rate = server_packet_field<Word>(packet_cell(0x00c087a4), 0);
  auto *decoder = reinterpret_cast<ServerModelDecoder *>(
      packet_cell(0x00c087a8) + row_index * 0x32cu);
  decoder->decode_short_005a0590(packet, rate);
  decode_short_model_state_005a2fd0(model, packet);
  reinterpret_cast<ServerModelReceiver *>(model)->receive_short_005a1810(
      packet);
}

static bool packet_session_matches(std::uint8_t *packet) {
  const auto session = game_server_session_index_00509990();
  const auto encoded = server_packet_field<std::uint32_t>(packet, 2);
  return static_cast<std::int32_t>(session) ==
         (static_cast<std::int16_t>(encoded << 4) >> 8);
}

// NR2003.exe 00545840, 83 bytes. The decoder takes the original FLOAT bits on
// the stack.
void __cdecl receive_server_model_packet_00545840(std::uint8_t *,
                                                  std::uint8_t *packet) {
  if ((server_packet_field<std::uint8_t>(packet, 1) & 0xFC) != 0)
    return;
  if (game_server_phase_count_00544e90() != 1)
    return;
  const auto rate = *reinterpret_cast<volatile std::uint32_t *>(
      &nr::physics::model_task_rate_00b32e1c);
  const auto index = server_packet_field<std::uint32_t>(packet, 0x3C) & 0x7F;
  auto *decoder = reinterpret_cast<ServerModelDecoder *>(
      reinterpret_cast<std::uintptr_t>(
          nr::physics::model_aux_records_00b32e20) +
      index * 0x32Cu);
  decoder->decode_extended_005a0390(packet, rate);
  const auto model = server_packet_field<std::uint32_t>(packet, 0x3C) & 0x7F;
  auto *receiver = reinterpret_cast<ServerModelReceiver *>(
      nr::physics::get_model_record_004f5970(model));
  receiver->receive_extended_005a1740(packet);
}

// NR2003.exe 005458A0, 1050 bytes. Packet reads and repeated queries retain
// their native order.
void __cdecl update_server_phase_two_context_005458a0(std::uint8_t *context) {
  const auto index =
      static_cast<std::uint32_t>(network::context_index_005c2e10(context));
  const auto state = game_server_record_state_00544d20(context);
  if (state == 0) {
    network::clear_context_received_005c2fb0(context);
    return;
  }
  if (state == 1) {
    network::clear_context_received_005c2fb0(context);
    if (static_cast<std::uint8_t>(
            network::context_has_transfers_005c3850(context)) == 0)
      disconnect_game_server_model_00544d80(context);
    return;
  }
  // The short packet decoder can read into the following native scratch area.
  struct {
    std::uint8_t packet[16];
    std::uint8_t extended[256];
  } local;
  NR_ASSERT_LAYOUT_32((sizeof(local) == 272), "");
  auto *packet = local.packet;
  if (state == 2) {
    if (network::context_receive_used_005c2ea0(context) <= 0)
      return;
    while (game_server_record_state_00544d20(context) == 2) {
      network::read_context_received_005c2f70(context, 1, packet);
      if (context == game_server_context_00bef36c &&
          game_server_phase_count_00544e90() == 0 &&
          network::packet_type_005c3650(packet) == 5 &&
          game_server_sequence_00544be0() ==
              server_packet_field<std::uint32_t>(packet, 8)) {
        prepare_server_model_session_004f99b0();
        network::clear_context_received_005c2fb0(context);
      } else if (network::packet_type_005c3650(packet) == 5 &&
                 game_server_sequence_00544be0() ==
                     server_packet_field<std::uint32_t>(packet, 8) &&
                 game_server_phase_count_00544e90() >= 1 &&
                 packet_session_matches(packet)) {
        set_game_server_record_state_00544c20(context, 3);
        network::clear_context_received_005c2fb0(context);
        if (server_record_field<std::uint8_t>(index, -0x187) != 0 &&
            game_server_phase_count_00544e90() != 2 &&
            (server_packet_field<std::uint8_t>(packet, 0) & 0xC0) == 0)
          server_record_field<std::uint8_t>(index, -0x187) = 0;
      } else if ((network::packet_type_005c3650(packet) == 5 &&
                  game_server_sequence_00544be0() !=
                      server_packet_field<std::uint32_t>(packet, 8)) ||
                 (network::packet_type_005c3650(packet) == 4 &&
                  game_server_sequence_00544be0() !=
                      server_packet_field<std::uint32_t>(packet, 4))) {
        server_record_field<std::uint8_t>(index, 5) = 1;
      }
      if (network::context_receive_used_005c2ea0(context) < 1)
        return;
    }
    return;
  }
  if (state != 3 || network::context_receive_used_005c2ea0(context) <= 0)
    return;
  while (game_server_record_state_00544d20(context) == 3) {
    network::read_context_received_005c2f70(context, 1, packet);
    if (network::packet_type_005c3650(packet) == 4 ||
        (network::packet_type_005c3650(packet) == 5 &&
         (game_server_sequence_00544be0() !=
              server_packet_field<std::uint32_t>(packet, 8) ||
          !packet_session_matches(packet)))) {
      set_game_server_record_state_00544c20(context, 2);
      network::clear_context_received_005c2fb0(context);
      return;
    }
    if (network::packet_type_005c3650(packet) == 5) {
      if (server_record_field<std::uint8_t>(index, -0x187) != 0 &&
          game_server_phase_count_00544e90() != 2 &&
          (server_packet_field<std::uint8_t>(packet, 0) & 0xC0) == 0)
        server_record_field<std::uint8_t>(index, -0x187) = 0;
    } else if (network::packet_type_005c3650(packet) == 0) {
      if (game_server_phase_count_00544e90() == 1) {
        const auto rate = *reinterpret_cast<volatile std::uint32_t *>(
            &nr::physics::model_task_rate_00b32e1c);
        const auto model = server_packet_field<std::uint8_t>(packet, 7) & 0x7F;
        auto *decoder = reinterpret_cast<ServerModelDecoder *>(
            reinterpret_cast<std::uintptr_t>(
                nr::physics::model_aux_records_00b32e20) +
            model * 0x32Cu);
        decoder->decode_short_005a0590(packet, rate);
        const auto received_model =
            (server_packet_field<std::uint32_t>(packet, 4) >> 24) & 0x7F;
        auto *receiver = reinterpret_cast<ServerModelReceiver *>(
            nr::physics::get_model_record_004f5970(received_model));
        receiver->receive_short_005a1810(packet);
      }
    } else if (network::packet_type_005c3650(packet) != 0x10) {
      if (network::packet_type_005c3650(packet) == 0x12) {
        const auto first = server_packet_field<std::uint32_t>(packet, 0);
        const auto second = server_packet_field<std::uint32_t>(packet, 4);
        server_record_field<std::uint8_t>(index, 6) = 1;
        server_record_field<std::uint32_t>(index, 0x1C) = 0;
        server_record_field<std::uint32_t>(index, 0x20) = first;
        const auto third = server_packet_field<std::uint32_t>(packet, 8);
        server_record_field<std::uint32_t>(index, 0x24) = second;
        const auto fourth = server_packet_field<std::uint32_t>(packet, 12);
        server_record_field<std::uint32_t>(index, 0x28) = third;
        server_record_field<std::uint32_t>(index, 0x2C) = fourth;
      } else if (network::packet_type_005c3650(packet) == 6) {
        if (game_server_phase_count_00544e90() != 1)
          return;
        set_server_pending_packet_00546500(context);
        network::clear_context_received_005c2fb0(context);
        return;
      } else if (network::packet_type_005c3650(packet) == 0x20) {
        const auto first = server_packet_field<std::uint32_t>(packet, 0);
        if ((first & 0x3C0) == 0) {
          receive_server_model_packet_00545840(context, packet);
        } else {
          auto *extended = local.extended;
          const auto third = server_packet_field<std::uint32_t>(packet, 8);
          const auto second = server_packet_field<std::uint32_t>(packet, 4);
          server_packet_field<std::uint32_t>(extended, 0) = first;
          server_packet_field<std::uint32_t>(extended, 8) = third;
          server_packet_field<std::uint32_t>(extended, 4) = second;
          const auto fourth = server_packet_field<std::uint32_t>(packet, 12);
          server_packet_field<std::uint32_t>(extended, 12) = fourth;
          network::read_context_received_005c2f70(context, (first >> 6) & 0xF,
                                                  extended + 16);
          receive_server_model_packet_00545840(context, extended);
        }
      }
    }
    if (network::context_receive_used_005c2ea0(context) < 1)
      return;
  }
}

namespace {
// Main 005416D0: initializes StageLapRecorder coefficients from race configuration.
void initialize_lap_recorder_005416d0(Byte *recorder) {
  const auto *const coeffs = nr::physics::coefficient_records_0074aa70;
  server_packet_field<double>(recorder, 0x88) = static_cast<double>(coeffs[81].value);
  server_packet_field<double>(recorder, 0x90) = static_cast<double>(coeffs[82].value);
  server_packet_field<double>(recorder, 0x98) = static_cast<double>(coeffs[83].value);

  auto *const cfg = static_cast<Byte *>(nr::physics::race_configuration_00544bf0());
  const auto mode = server_packet_field<Word>(cfg, 0x50) & 3u;
  constexpr double mode_bias = 6.0;                   // Main 006EF808
  constexpr double mode_scale = 0x1.5555555555555p-3; // Main 006F5468 (1/6)
  constexpr float reduced_scale = 0x1.99999ap-3f;     // Main 006E9824 (0.2f)
  constexpr double span_bias = 16.0;                  // Main 006EF730
  const double mult = (static_cast<double>(mode) + mode_bias) * mode_scale;
  server_packet_field<double>(recorder, 0xa0) = static_cast<double>(coeffs[118].value) * mult;
  server_packet_field<double>(recorder, 0xa8) = static_cast<double>(coeffs[119].value);
  server_packet_field<double>(recorder, 0xb0) = static_cast<double>(coeffs[120].value) * mult;
  server_packet_field<double>(recorder, 0xb8) = static_cast<double>(coeffs[121].value);

  const auto full_scale = static_cast<Byte>((server_packet_field<Word>(cfg, 0x4c) >> 20) & 1u);
  server_packet_field<Byte>(recorder, 0xe8) = full_scale;
  double c122 = static_cast<double>(coeffs[122].value);
  if (full_scale == 0) {
    c122 = static_cast<double>(coeffs[122].value * reduced_scale);
    server_packet_field<Byte>(recorder, 0xe8) = 1;
  }
  server_packet_field<double>(recorder, 0xc0) = c122;
  const float track_ref = server_packet_field<float>(packet_cell(0x00b8fa5cu), 0);
  server_packet_field<double>(recorder, 0xc8) =
      (server_packet_field<double>(recorder, 0x98) + span_bias) / static_cast<double>(track_ref);
  server_packet_field<double>(recorder, 0xd0) = static_cast<double>(coeffs[123].value);
  server_packet_field<double>(recorder, 0xd8) = static_cast<double>(coeffs[124].value);
  server_packet_field<double>(recorder, 0xe0) = static_cast<double>(coeffs[125].value);
}

// Main 0050F190: clears pending track target, initializes lap recorder, and selects active model.
void reset_race_start_0050f190() {
  server_packet_field<Byte>(packet_cell(0x00bd79b8u), 0) = 0;
  initialize_lap_recorder_005416d0(packet_cell(0x00be0ed0u));
  nr::physics::select_active_model_00401850();
}

// Main 00538BA0 + 00538C00: resets all server/model/session/race/simulation/named interfaces.
void reset_server_interfaces_00538c00() {
  using ResetFn = void(__thiscall *)(void *);
  auto call_reset = [](void *iface) {
    auto *const vtable = *reinterpret_cast<void **const *>(iface);
    reinterpret_cast<ResetFn>(vtable[0])(iface);
  };
  call_reset(nr::physics::model_interface_00538ab0());
  call_reset(server_session_interface_00538ac0());
  call_reset(nr::physics::race_interface_00538ae0());
  call_reset(server_simulation_interface_00538ad0());

  for (Word i = 0; i < 0x1au; ++i) {
    auto *const named = static_cast<Byte *>(server_named_interface_00538af0(i));
    server_packet_field<Word>(named, 0x24) = i;
    server_packet_field<Word>(named, 0x28) = 0;
  }
  auto *const named0 = static_cast<Byte *>(server_named_interface_00538af0(0));
  server_packet_field<Word>(named0, 0x28) = 2;
  server_packet_field<Word>(named0, 0x2e) = 0;
  server_packet_field<float>(named0, 0x32) = nr::physics::track_length_00516e1a();

  for (Word i = 0; i < 0x1au; ++i) {
    auto *const named = static_cast<Byte *>(server_named_interface_00538af0(i));
    server_packet_field<Word>(named, 0x24) = i;
    call_reset(named);
  }
  server_packet_field<Word>(server_interface_mode_00be0e64, 0) = 0;
  server_interface_session_0074c6f4 = 0xffffffffu;
}

// Main 0056CA20: looks up a series car profile by case-insensitive filename.
void *series_car_by_name_0056ca20(const char *name) {
  auto *const entries = server_packet_field<Byte *>(packet_cell(0x00c5c2e8u), 0);
  if (name == nullptr)
    return entries ? server_packet_field<void *>(entries, 1) : nullptr;
  auto *const count_ptr = server_packet_field<std::int32_t *>(packet_cell(0x00c5ca24u), 0);
  if (count_ptr == nullptr || entries == nullptr)
    return nullptr;
  const auto count = *count_ptr;
  for (std::int32_t i = 0; i < count; ++i) {
    auto *const candidate = server_packet_field<const char *>(entries, static_cast<Word>(i * 5 + 1));
    if (candidate != nullptr && ::_stricmp(name, candidate) == 0)
      return const_cast<char *>(candidate);
  }
  return nullptr;
}

// Main 0053A6C0: copies a 0x208-byte stage result into the model interface and refreshes states.
void import_stage_result_0053a6c0(void *iface, Word stage, const void *source) {
  auto *const dst = reinterpret_cast<network::SessionResults *>(iface)->row_00539860(stage);
  __movsd(reinterpret_cast<unsigned long *>(dst),
          reinterpret_cast<const unsigned long *>(source), 0x82);
  network::refresh_recorded_result_states_00594fd0(dst);
  server_packet_field<Byte>(static_cast<Byte *>(iface), 0x1274u + stage) = 1;
}

// Main 0053A700: copies a 0x208-byte overall result into the model interface and refreshes states.
void import_overall_result_0053a700(void *iface, const void *source) {
  auto *const dst = reinterpret_cast<ModelPrepareInterface *>(iface)->rows_00539880();
  __movsd(reinterpret_cast<unsigned long *>(dst),
          reinterpret_cast<const unsigned long *>(source), 0x82);
  network::refresh_recorded_result_states_00594fd0(dst);
  server_packet_field<Byte>(static_cast<Byte *>(iface), 0x127cu) = 1;
}
} // namespace

// Main 004F99B0..004F9CCF, 800 bytes: resets race start and interfaces, restores
// saved session roster/results when mode == 1, and selects the target session.
void __cdecl prepare_server_model_session_004f99b0() {
  reset_race_start_0050f190();
  reset_server_interfaces_00538c00();
  server_packet_field<Word>(server_session_switch_count_00b63928, 0) = 0;
  set_server_phase_count_00544ea0(1u);

  const auto session_mode = server_packet_field<Word>(packet_cell(0x00bebde5u), 0);
  if (session_mode == 0) {
    select_server_session_00509630(0);
    return;
  }
  if (session_mode != 1)
    return;

  auto roster_count = server_packet_field<std::int32_t>(packet_cell(0x00bebe56u), 0);
  auto *roster = server_packet_field<Byte *>(packet_cell(0x00bebe5eu), 0);
  for (std::int32_t i = 0; i < roster_count; ++i, roster += 0xaf) {
    const auto index = server_packet_field<Word>(roster, 0xa8);
    const auto selected = server_packet_field<Word>(packet_cell(0x00bebe4au), 0);
    auto *const model = static_cast<Byte *>(nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(index)));
    if (index == selected) {
      auto *const saved = packet_cell(0x00bef23bu);
      auto *const source = model + 0x1186;
      __movsd(reinterpret_cast<unsigned long *>(saved),
              reinterpret_cast<const unsigned long *>(source), 0x2b);
      server_packet_field<std::uint16_t>(saved, 172) = server_packet_field<std::uint16_t>(source, 172);
      server_packet_field<Byte>(saved, 174) = server_packet_field<Byte>(source, 174);

      auto *const owner = server_packet_field<Byte *>(model, 0x138f);
      clear_server_model_004f5ef0(model);
      install_server_model_004f5e70(roster, owner);
      mark_server_model_removed_004f7fe0(owner, index);

      const auto client_idx = network::context_index_005c2e10(owner);
      auto *const row = packet_cell(0x00be1018u) + static_cast<Word>(client_idx) * 0x3ecu;
      const auto lane = (index >> 5u) * 4u;
      const auto bit = Word{1} << (index & 0x1fu);
      server_packet_field<Word>(row, 0x19bu + lane) &= ~bit;
      server_packet_field<Word>(row, 0x19fu) &= 0xfffeffffu;
      const auto old_removed = server_packet_field<Word>(row, 0x1a3u + lane);
      if ((old_removed & bit) == 0)
        server_packet_field<Word>(row, 0x1a3u + lane) = old_removed | bit;
    } else {
      auto *const name = reinterpret_cast<char *>(roster + 0x70);
      auto *const profile = series_car_by_name_0056ca20(name);
      auto *const weights = reinterpret_cast<ModelPreparationWeights *>(model + 0x16be);
      if (profile != nullptr) {
        auto *const data = static_cast<char *>(profile);
        weights->initialize_004f76b0(model, server_packet_field<Word>(static_cast<Byte *>(profile), 0xdd),
                                     data + 0x29, data + 0x39);
        weights->configure_004f7820(profile);
      } else {
        weights->initialize_004f76b0(model, server_packet_field<Word>(roster, 0x9c),
                                     reinterpret_cast<const char *>(roster),
                                     reinterpret_cast<const char *>(roster + 0x10));
        __stosd(reinterpret_cast<unsigned long *>(name), 0, 8);
        if (server_packet_field<Word>(roster, 0x94) == 0) {
          weights->set_component_004f7a20(9, 0x43020000u, 0);
          weights->set_component_004f7a20(10, 0x42340000u, 0);
          weights->set_component_004f7a20(1, 0x40400000u, 0);
          nr::physics::selected_model_00760b38 = model;
        }
      }
      install_server_model_004f5e70(roster, nullptr);
      server_packet_field<Byte>(model, 0x59b) = 1;
      mark_server_model_removed_004f7fe0(nullptr, index);
    }
    roster_count = server_packet_field<std::int32_t>(packet_cell(0x00bebe56u), 0);
    server_packet_field<Word>(model, 0x21ec) = 0;
  }

  const auto selected = server_packet_field<Word>(packet_cell(0x00bebe4au), 0);
  auto *const selected_model =
      static_cast<Byte *>(nr::physics::get_model_record_004f5970(static_cast<std::int32_t>(selected)));
  auto *const owner = server_packet_field<Byte *>(selected_model, 0x138f);
  const auto client_idx = network::context_index_005c2e10(owner);
  auto *const row = packet_cell(0x00be1018u) + static_cast<Word>(client_idx) * 0x3ecu;
  server_packet_field<Word>(row, 0x19bu) = 0xffffffffu;
  server_packet_field<Word>(row, 0x19fu) = 0xffffffffu;
  server_packet_field<Word>(row, 0x19bu + (selected >> 5u) * 4u) &= ~(Word{1} << (selected & 0x1fu));
  server_packet_field<Word>(row, 0x19fu) &= 0xfffeffffu;

  std::int32_t stage = 0;
  auto stage_count = server_packet_field<std::int32_t>(packet_cell(0x00bebe4eu), 0);
  for (; stage < stage_count; ++stage) {
    const auto idx = static_cast<Word>(stage);
    auto *const src = server_packet_field<Byte *>(packet_cell(0x00bebe62u), 0) + idx * 0x208u;
    import_stage_result_0053a6c0(nr::physics::model_interface_00538ab0(), idx, src);
    stage_count = server_packet_field<std::int32_t>(packet_cell(0x00bebe4eu), 0);
  }
  if (server_packet_field<Word>(packet_cell(0x00bebe52u), 0) != 0) {
    auto *const src = server_packet_field<Byte *>(packet_cell(0x00bebe62u), 0) +
                      static_cast<Word>(stage) * 0x208u;
    import_overall_result_0053a700(nr::physics::model_interface_00538ab0(), src);
  }
  advance_server_generation_00544b90();
  select_server_session_00509630(server_packet_field<Word>(packet_cell(0x00bebe4eu), 0));
}
#endif
}
