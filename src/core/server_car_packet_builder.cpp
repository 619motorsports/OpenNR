#pragma runtime_checks("", off)
#include "embedded_car_interface.h"
#include "game_server_status_packets.h"
#include "graphics/main_model_render_selection.h"
#include "network/server_context_protocol.h"

namespace nr2003::server {
extern std::uint8_t rule_model_records_00acbaa0[];
extern std::uint8_t server_zero_state_00760000[0x84f000];

bool __cdecl in_server_005f83a0();
std::uint32_t __cdecl server_simulation_tick_00546350();
std::int32_t __cdecl background_count_005f77c0();
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
std::int32_t __cdecl pack_track_reset_value_005be5d0(const void *, float);
std::uint32_t __cdecl car_packet_flag_00554c30();
float __cdecl car_packet_load_float_00554ab0();
float __cdecl car_packet_clamped_rate_00554a20();
std::uint32_t __cdecl car_packet_style_00554b70();
std::uint32_t __cdecl car_packet_motion_above_cutoff_00554bd0();
std::uint32_t __cdecl car_packet_motion_z_small_00554bb0();
std::uint32_t __cdecl car_packet_motion_x_small_00554b90();
std::uint32_t __cdecl
car_packet_control_mode_005a1d60(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl car_packet_mode_005a18f0();

namespace {
using Word = std::uint32_t;
using core::server_packet_field;

constexpr Word zero_base = 0x00760000u;
enum : Word {
  revision_offset = 0x00c0720cu - zero_base,
  position_descriptor = 0x00e0a774u - zero_base,
  blend_descriptor = 0x00e0a74cu - zero_base,
  rate_descriptor = 0x00e0a730u - zero_base,
};

constexpr Word insert_bits(Word previous, Word bits, Word mask) {
  return ((previous ^ bits) & mask) ^ previous;
}
} // namespace

// Server 005A1B50..005A1D5A. Neither caller consumes an EAX result.
__declspec(noinline) void __cdecl
build_embedded_car_packet_005a1b50(void *output) {
  const auto index = selected_model_index_0055a610();
  // Capture the pointer independently of the incoming word used as scratch.
  auto *const packet =
      static_cast<std::uint8_t *>(static_cast<void *volatile &>(output));

  set_packet_count_005c3180(packet, 0x20u);
  const auto header = server_packet_field<std::uint8_t>(packet, 0);
  server_packet_field<std::uint16_t>(packet, 0) =
      static_cast<std::uint16_t>((header & 0x3fu) | 0xc0u);

  const bool in_server = in_server_005f83a0();
  const auto tick = in_server ? server_simulation_tick_00546350()
                              : static_cast<Word>(background_count_005f77c0());
  const auto count = count10_005ce6c0(tick);
  auto &timing = server_packet_field<std::uint16_t>(packet, 2);
  timing = static_cast<std::uint16_t>(insert_bits(timing, count, 0x03ffu));

  auto *const model =
      in_server
          ? reinterpret_cast<std::uint8_t *>(
                reinterpret_cast<std::uintptr_t>(rule_model_records_00acbaa0) +
                index * 0x2214u)
          : static_cast<std::uint8_t *>(model_render_record_00562a80(index));
  auto *const frame = server_packet_field<std::uint8_t *>(model, 0x5ae);
  auto &state = server_packet_field<Word>(packet, 0x3c);
  const auto before_row = state;
  const auto row = server_packet_field<Word>(model, 0x5b2);
  state = insert_bits(before_row, row, 0x7fu);

  Word packed;
  // Copy the exact Float32 bits into the original caller home and pack
  // argument.
  __asm {
        push index
        call model_render_record_00562a80
        add esp, 4
        mov ecx, dword ptr [eax + 1510h]
        mov output, ecx
        push ecx
        push offset server_zero_state_00760000 + position_descriptor
        call pack_track_reset_value_005be5d0
        add esp, 8
        mov packed, eax
  }
  timing =
      static_cast<std::uint16_t>(insert_bits(timing, packed << 10, 0x7c00u));
  const auto flag = car_packet_flag_00554c30();
  timing = static_cast<std::uint16_t>((timing & 0x7fffu) ^ (flag << 15));

  __asm {
        sub esp, 4
        call car_packet_load_float_00554ab0
        fstp dword ptr [esp]
        push offset server_zero_state_00760000 + blend_descriptor
        call pack_track_reset_value_005be5d0
        add esp, 8
        mov packed, eax
  }
  const auto packed_blend = insert_bits(state, packed << 7, 0x3f80u);
  state = packed_blend;
  const auto revision =
      server_packet_field<Word>(server_zero_state_00760000, revision_offset);
  state = (packed_blend & 0x7fffffffu) | (revision << 31);

  const auto style = car_packet_style_00554b70();
  state = insert_bits(state, style << 14, 0x1c000u);

  const auto above = car_packet_motion_above_cutoff_00554bd0();
  const auto z = car_packet_motion_z_small_00554bb0();
  const auto x = car_packet_motion_x_small_00554b90();
  const auto control = car_packet_control_mode_005a1d60(x, z, above);
  state = insert_bits(state, control << 17, 0x60000u);

  __asm {
        sub esp, 4
        call car_packet_clamped_rate_00554a20
        fstp dword ptr [esp]
        push offset server_zero_state_00760000 + rate_descriptor
        call pack_track_reset_value_005be5d0
        add esp, 8
        mov packed, eax
  }
  state = insert_bits(state, packed << 19, 0x1ff80000u);

  const auto mode = car_packet_mode_005a18f0();
  state = insert_bits(state, mode << 29, 0x60000000u);

  server_packet_field<Word>(packet, 0x38) =
      server_packet_field<Word>(frame, 0x54);
  server_packet_field<Word>(packet, 0x04) =
      server_packet_field<Word>(frame, 0x00);
  server_packet_field<Word>(packet, 0x08) =
      server_packet_field<Word>(frame, 0x04);
  server_packet_field<Word>(packet, 0x0c) =
      server_packet_field<Word>(frame, 0x08);
  server_packet_field<Word>(packet, 0x10) =
      server_packet_field<Word>(frame, 0x7c);
  server_packet_field<Word>(packet, 0x14) =
      server_packet_field<Word>(frame, 0x80);
  server_packet_field<Word>(packet, 0x18) =
      server_packet_field<Word>(frame, 0x84);
  server_packet_field<Word>(packet, 0x1c) =
      server_packet_field<Word>(frame, 0x88);
  server_packet_field<Word>(packet, 0x20) =
      server_packet_field<Word>(frame, 0x0c);
  server_packet_field<Word>(packet, 0x24) =
      server_packet_field<Word>(frame, 0x10);
  server_packet_field<Word>(packet, 0x28) =
      server_packet_field<Word>(frame, 0x14);
  server_packet_field<Word>(packet, 0x2c) =
      server_packet_field<Word>(frame, 0x8c);
  server_packet_field<Word>(packet, 0x30) =
      server_packet_field<Word>(frame, 0x90);
  server_packet_field<Word>(packet, 0x34) =
      server_packet_field<Word>(frame, 0x94);
}
} // namespace nr2003::server
