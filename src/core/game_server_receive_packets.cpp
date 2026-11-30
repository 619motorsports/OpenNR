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
#include "../physics/model_damage_totals.h"
#include "../physics/model_initialize.h"
#include "short_model_decode.h"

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
  static_assert(sizeof(local) == 272);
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
#endif
}
