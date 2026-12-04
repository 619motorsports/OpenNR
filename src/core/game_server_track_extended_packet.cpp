#include "game_server_track_extended.h"
#include "graphics/main_model_render_selection.h"
#include "network/context_protected.h"
#include <cstring>

// The Server TU is compiled through the extended-x87 lane; the Main TU uses
// the normal x86 C++ compiler. Keep provider calls on the owning edition.

#if defined(NR2003_SERVER_TRACK_RESET)
#include "game_server_track_dependencies.h"
#include "network/server_context_protocol.h"
#include "x87_integer.h"
#include "x87_trig.h"
#else
#include "car_packet_queries.h"
#include "embedded_car_interface.h"
#include "game_server_session_step.h"
#include "network/record_controller_finish.h"
#include "network/recording_events.h"
#include "network/recording_handler_startup.h"
#include "network/session_protected_double.h"
#include "network/socket_service.h"
#include "physics/track_surface_population.h"
#endif

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl quantize_track_reset_position_0051690a(float);
std::int32_t __cdecl pack_track_reset_value_005be5d0(const void *, float);

namespace {
using core::binding_load_float;
using core::binding_multiply_float;
using core::binding_truncate_integer;
using core::track_reset_field;
constexpr auto extract_angles = extract_track_frame_angles_005f6fd0;
constexpr float speed_scale_006f5f1c = 0x1.45ca48p+9f;

template <std::uint32_t Address>
constexpr const auto *descriptor =
    server_zero_state_00760000 + (Address - 0x00760000);

__forceinline float bits_to_float(std::uint32_t word) {
  float value;
  std::memcpy(&value, &word, sizeof(value));
  return value;
}

std::uint32_t pack_word(const void *desc, std::uint32_t word) {
  return static_cast<std::uint32_t>(
      pack_track_reset_value_005be5d0(desc, bits_to_float(word)));
}

__forceinline std::uint32_t truncate_angle_word(long double value) {
  return static_cast<std::uint32_t>(binding_truncate_integer(value));
}
} // namespace

// Server 005A2040, 489 bytes, returns the final packed dword in EAX.
__declspec(noinline) std::uint32_t __cdecl
build_track_reset_extended_005a2040(void *packet, void *input_arg,
                                    void *model_arg) {
#else
namespace nr2003::core {
namespace {
constexpr auto extract_angles = extract_track_frame_angles_005f74c0;

__forceinline float bits_to_float(std::uint32_t word) {
  float value;
  std::memcpy(&value, &word, sizeof(value));
  return value;
}

std::uint32_t pack_word(const void *desc, std::uint32_t word) {
  return static_cast<std::uint32_t>(
      pack_track_reset_value_005beac0(desc, bits_to_float(word)));
}

__forceinline std::uint32_t truncate_angle_word(long double value) {
  return static_cast<std::uint32_t>(static_cast<std::int64_t>(value));
}
} // namespace

// NR2003.exe 005A2530, 489 bytes.
__declspec(noinline) std::uint32_t __cdecl
build_track_reset_extended_005a2530(void *packet, void *input_arg,
                                    void *model_arg) {
#endif
  auto *const output = static_cast<std::uint8_t *>(packet);
#if defined(NR2003_SERVER_TRACK_RESET)
  set_packet_count_005c3180(output, 0);
#else
  network::set_packet_count_005c3670(output, 0);
#endif
  auto *const input_ptr = input_arg;
  auto word = track_reset_field<std::uint16_t>(output, 0);
  const auto old_four = track_reset_field<std::uint32_t>(output, 4);
  std::uint32_t input = track_reset_field<std::uint16_t>(input_ptr, 2);
  auto bits = track_reset_field<std::uint32_t>(output, 8);
  track_reset_field<std::uint16_t>(output, 0) =
      static_cast<std::uint16_t>(((input * 2u ^ word) & 0x7FEu) ^ word);
  input = track_reset_field<std::uint32_t>(input_ptr, 0x3C);
  track_reset_field<std::uint32_t>(output, 8) =
      (((input >> 9) ^ bits) & 0xFFC00u) ^ bits;
  input = track_reset_field<std::uint16_t>(input_ptr, 2);
  auto next = ((input << 16) ^ old_four) & 0x7FFFFFFFu;
  input = track_reset_field<std::uint16_t>(input_ptr, 2);
  next ^= input << 16;
  track_reset_field<std::uint32_t>(output, 4) = next;
  input = track_reset_field<std::uint32_t>(input_ptr, 0x3C);
  next = (((input << 24) ^ next) & 0x7F000000u) ^ next;
  track_reset_field<std::uint32_t>(output, 4) = next;
  input = static_cast<std::uint16_t>(
      track_reset_field<std::uint16_t>(input_ptr, 2) * 2u);
  word = track_reset_field<std::uint16_t>(output, 0);
  track_reset_field<std::uint16_t>(output, 0) =
      static_cast<std::uint16_t>(((word ^ input) & 0x7FFu) ^ input);
  input = track_reset_field<std::uint32_t>(input_ptr, 0x3C) << 13;
  bits = track_reset_field<std::uint32_t>(output, 8);
  track_reset_field<std::uint32_t>(output, 8) =
      ((bits ^ input) & 0x3FFFFFFFu) ^ input;
  input = track_reset_field<std::uint32_t>(input_ptr, 0x3C);
  word = track_reset_field<std::uint16_t>(output, 2);
  input =
      static_cast<std::uint32_t>(static_cast<std::int32_t>(input << 18) >> 25)
      << 10;
  bits = track_reset_field<std::uint32_t>(output, 8);
  track_reset_field<std::uint16_t>(output, 2) =
      static_cast<std::uint16_t>(((word ^ input) & 0x3FFu) ^ input);
  input = static_cast<std::uint32_t>(
      track_reset_field<std::int32_t>(input_ptr, 0x3C) >> 11);
  next = ((input ^ bits) & 0x100000u) ^ bits;
  bits = track_reset_field<std::uint32_t>(output, 0x0C);
  track_reset_field<std::uint32_t>(output, 8) = next;
  input = track_reset_field<std::uint32_t>(input_ptr, 0x3C) << 15;
  track_reset_field<std::uint32_t>(output, 0x0C) =
      ((bits ^ input) & 0x1FFFFFFFu) ^ input;

  using GetFrame = void *(__thiscall *)(void *);
  const auto *const table = track_reset_field<const void *>(model_arg, 0);
  auto *const frame = static_cast<std::uint8_t *>(
      track_reset_field<GetFrame>(table, 0x1c)(model_arg));

  std::uint32_t first_angle = 0;
  std::uint32_t angles[2]{};
  extract_angles(&first_angle, &angles[0], &angles[1], frame + 0x58);
  const auto old_last = track_reset_field<std::uint32_t>(output, 0x0C);
#if defined(NR2003_SERVER_TRACK_RESET)
  const float first_angle_f = bits_to_float(first_angle);
  const auto speed = binding_load_float(first_angle_f);
  const auto scaled = binding_multiply_float(speed, speed_scale_006f5f1c);
  std::uint32_t packed = truncate_angle_word(scaled);
#else
  const float scale =
      *reinterpret_cast<const float *>(track_reset_literal_006f6f1c);
  std::uint32_t packed =
      truncate_angle_word(static_cast<long double>(bits_to_float(first_angle)) *
                          static_cast<long double>(scale));
#endif
  track_reset_field<std::uint32_t>(output, 0x0C) =
      ((packed ^ old_last) & 0xFFFu) ^ old_last;

#if defined(NR2003_SERVER_TRACK_RESET)
  packed = pack_word(descriptor<0x00e0a6cc>, angles[0]);
#else
  packed = pack_word(track_reset_descriptor_00e0b65c, angles[0]);
#endif
  word = track_reset_field<std::uint16_t>(output, 2);
  track_reset_field<std::uint16_t>(output, 2) =
      static_cast<std::uint16_t>(((word ^ packed) & 0x3FFu) ^ word);

#if defined(NR2003_SERVER_TRACK_RESET)
  packed = pack_word(descriptor<0x00e0a714>, angles[1]);
#else
  packed = pack_word(track_reset_descriptor_00e0b6a4, angles[1]);
#endif
  bits = track_reset_field<std::uint32_t>(output, 8);
  track_reset_field<std::uint32_t>(output, 8) =
      ((bits ^ packed) & 0x3FFu) ^ bits;

  input = track_reset_field<std::uint32_t>(frame, 0x3C);
#if defined(NR2003_SERVER_TRACK_RESET)
  packed = quantize_track_reset_position_0051690a(bits_to_float(input));
#else
  packed = quantize_track_reset_position_00516dfa(bits_to_float(input));
#endif
  bits = track_reset_field<std::uint32_t>(output, 4);
  track_reset_field<std::uint32_t>(output, 4) =
      ((bits ^ packed) & 0xFFFFFFu) ^ bits;

  input = track_reset_field<std::uint32_t>(frame, 0x40);
#if defined(NR2003_SERVER_TRACK_RESET)
  packed = pack_word(descriptor<0x00e0a6fc>, input);
#else
  packed = pack_word(track_reset_descriptor_00e0b68c, input);
#endif
  bits = track_reset_field<std::uint32_t>(output, 0x0C);
  track_reset_field<std::uint32_t>(output, 0x0C) =
      (((packed << 12) ^ bits) & 0x1FFFF000u) ^ bits;

  const float height_diff = static_cast<float>(
      static_cast<long double>(track_reset_field<float>(frame, 8)) -
      static_cast<long double>(track_reset_field<float>(frame, 0x20)));
#if defined(NR2003_SERVER_TRACK_RESET)
  packed = static_cast<std::uint32_t>(
      pack_track_reset_value_005be5d0(descriptor<0x00e0a6b0>, height_diff));
#else
  packed = static_cast<std::uint32_t>(pack_track_reset_value_005beac0(
      track_reset_descriptor_00e0b640, height_diff));
#endif
  bits = track_reset_field<std::uint32_t>(output, 8);
  const auto result = (((packed << 21) ^ bits) & 0x3FE00000u) ^ bits;
  track_reset_field<std::uint32_t>(output, 8) = result;
  return result;
}
} // namespace nr2003::{core,server}

#if defined(NR2003_SERVER_TRACK_RESET)
namespace nr2003::server {
extern std::uint8_t rule_model_records_00acbaa0[];
bool __cdecl in_server_005f83a0();
std::uint32_t __cdecl server_simulation_tick_00546350();
std::int32_t __cdecl background_count_005f77c0();
std::uint32_t __cdecl count10_005ce6c0(std::uint32_t);
float __cdecl car_packet_load_float_00554ab0();
float __cdecl car_packet_clamped_rate_00554a20();
std::uint32_t __cdecl car_packet_style_00554b70();
std::uint32_t __cdecl car_packet_motion_above_cutoff_00554bd0();
std::uint32_t __cdecl car_packet_motion_z_small_00554bb0();
std::uint32_t __cdecl car_packet_motion_x_small_00554b90();
std::uint32_t __cdecl
car_packet_control_mode_005a1d60(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl car_packet_flag_00554c30();
void *__cdecl reserve_controller_event_00501530(std::int32_t);

namespace {
constexpr auto *short_revision = descriptor<0x00c0720c>;
const std::uint32_t short_cutoff_006e967c = 0x3a83126fu;
} // namespace

#define SHORT_EDITION(main, server) server
#define SHORT_PACK_BITS(result, main, server, bits)                            \
  result = pack_word(descriptor<server>, bits)
#else
namespace nr2003::core {
namespace {
constexpr auto *short_revision = car_packet_flag_00c0819c;
}

#define SHORT_EDITION(main, server) main
#define SHORT_PACK_BITS(result, main, server, bits)                            \
  result = pack_word(main, bits)
#endif

namespace {
using Word = std::uint32_t;
using Half = std::uint16_t;

constexpr Word replace_short_bits(Word previous, Word shifted, Word mask) {
  return (previous & ~mask) | (shifted & mask);
}
} // namespace

// Main 005A2280..005A2526 / Server 005A1D90..005A2036.
__declspec(noinline) void __cdecl
SHORT_EDITION(build_live_short_model_packet_005a2280,
              build_live_short_model_packet_005a1d90)(void *packet_arg) {
  const auto index = SHORT_EDITION(selected_server_model_0055ab00,
                                   selected_model_index_0055a610)();
  const auto row = static_cast<Word>(index);
  auto *const packet = static_cast<std::uint8_t *>(packet_arg);
  SHORT_EDITION(network::set_packet_count_005c3670,
                set_packet_count_005c3180)(packet, 0);

  const bool foreground =
      SHORT_EDITION(in_server_005f8890, in_server_005f83a0)();
  const auto tick =
      foreground
          ? SHORT_EDITION(server_simulation_tick_00546840,
                          server_simulation_tick_00546350)()
          : static_cast<Word>(SHORT_EDITION(network::background_count_005f7cb0,
                                            background_count_005f77c0)());
  const auto count =
      SHORT_EDITION(network::count10_005cebb0, count10_005ce6c0)(tick);
  const auto old_count = track_reset_field<Half>(packet, 0);
  track_reset_field<Half>(packet, 0) =
      static_cast<Half>(replace_short_bits(old_count, count << 1, 0x7feu));

  constexpr auto background_model = SHORT_EDITION(
      server_model_interface_00562f70, model_render_record_00562a80);
#if defined(NR2003_SERVER_TRACK_RESET)
  // 004F5480 forms an unchecked, wrapping address in the rule model bank.
  const auto *const model =
      foreground ? reinterpret_cast<void *>(reinterpret_cast<std::uintptr_t>(
                                                rule_model_records_00acbaa0) +
                                            row * 0x2214u)
                 : background_model(row);
#else
  const auto *const model = foreground
                                ? nr::physics::get_model_record_004f5970(index)
                                : background_model(row);
#endif
  const auto old_row = track_reset_field<Word>(packet, 4);
  track_reset_field<Word>(packet, 4) =
      replace_short_bits(old_row, row << 24, 0x7f000000u);

  Word heading = 0;
  Word pitch = 0;
  Word roll = 0;
  auto *frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  extract_angles(&heading, &pitch, &roll, frame + 0x58);

  const Word old_heading = track_reset_field<Word>(packet, 0xc);
  const float heading_scale = track_reset_field<float>(
      SHORT_EDITION(track_reset_literal_006f6f1c, &speed_scale_006f5f1c), 0);
  Word packed = truncate_angle_word(
      static_cast<long double>(bits_to_float(heading)) * heading_scale);
  track_reset_field<Word>(packet, 0xc) =
      replace_short_bits(old_heading, packed, 0xfffu);

  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b65c, 0x00e0a6cc, pitch);
  const auto old_pitch = track_reset_field<Half>(packet, 2);
  track_reset_field<Half>(packet, 2) =
      static_cast<Half>(replace_short_bits(old_pitch, packed, 0x3ffu));
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b6a4, 0x00e0a714, roll);
  const auto old_roll = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_roll, packed, 0x3ffu);

  // Read the model's frame pointer afresh for every field group.
  frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  const auto along = track_reset_field<Word>(frame, 0x3c);
  packed = SHORT_EDITION(quantize_track_reset_position_00516dfa,
                         quantize_track_reset_position_0051690a)(
      bits_to_float(along));
  const auto old_along = track_reset_field<Word>(packet, 4);
  track_reset_field<Word>(packet, 4) =
      replace_short_bits(old_along, packed, 0xffffffu);

  frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  const auto lateral = track_reset_field<Word>(frame, 0x40);
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b68c, 0x00e0a6fc, lateral);
  const auto old_lateral = track_reset_field<Word>(packet, 0xc);
  track_reset_field<Word>(packet, 0xc) =
      replace_short_bits(old_lateral, packed << 12, 0x1ffff000u);

  frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  const float height_diff = static_cast<float>(
      static_cast<long double>(track_reset_field<float>(frame, 8)) -
      static_cast<long double>(track_reset_field<float>(frame, 0x20)));
  packed = static_cast<Word>(SHORT_EDITION(pack_track_reset_value_005beac0,
                                           pack_track_reset_value_005be5d0)(
      SHORT_EDITION(track_reset_descriptor_00e0b640, descriptor<0x00e0a6b0>),
      height_diff));
  const auto old_height = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_height, packed << 21, 0x3fe00000u);

  const float load_val = SHORT_EDITION(car_packet_x87_00554fa0,
                                       car_packet_load_float_00554ab0)();
  packed = static_cast<Word>(SHORT_EDITION(pack_track_reset_value_005beac0,
                                           pack_track_reset_value_005be5d0)(
      SHORT_EDITION(track_reset_descriptor_00e0b6dc, descriptor<0x00e0a74c>),
      load_val));
  const auto old_blend = track_reset_field<Half>(packet, 2);
  const auto old_revision = track_reset_field<Word>(packet, 8);
  track_reset_field<Half>(packet, 2) =
      static_cast<Half>((old_blend & 0x3ffu) | (packed << 10));
  const auto revision = track_reset_field<Word>(short_revision, 0);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_revision, revision << 20, 0x100000u);

  const float rate_val = SHORT_EDITION(car_packet_x87_00554f10,
                                       car_packet_clamped_rate_00554a20)();
  packed = static_cast<Word>(SHORT_EDITION(pack_track_reset_value_005beac0,
                                           pack_track_reset_value_005be5d0)(
      SHORT_EDITION(track_reset_descriptor_00e0b6c0, descriptor<0x00e0a730>),
      rate_val));
  const auto old_rate = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_rate, packed << 10, 0xffc00u);

  const auto *const background = background_model(row);
  const auto extension = track_reset_field<Word>(background, 0x1510);
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b704, 0x00e0a774,
                  extension);
  const float cutoff = track_reset_field<float>(
      SHORT_EDITION(&nr::physics::surface_milli_006ea67c, &short_cutoff_006e967c),
      0);
  const bool above_cutoff = bits_to_float(extension) > cutoff;
  const Half old_extension = track_reset_field<Half>(packet, 0);
  const auto extended =
      static_cast<Half>((old_extension & 0x7ffu) | (packed << 11));
  track_reset_field<Half>(packet, 0) = extended;
  if (above_cutoff && (extended & 0xf800u) == 0)
    track_reset_field<Half>(packet, 0) =
        static_cast<Half>((extended & 0x7ffu) | 0x800u);

  const auto style =
      SHORT_EDITION(car_packet_mode_00555060, car_packet_style_00554b70)();
  const auto old_style = track_reset_field<Word>(packet, 0xc);
  track_reset_field<Word>(packet, 0xc) =
      (old_style & 0x1fffffffu) | (style << 29);

  const auto above_cutoff_flag = SHORT_EDITION(
      car_packet_value_005550c0, car_packet_motion_above_cutoff_00554bd0)();
  const auto z_small = SHORT_EDITION(car_packet_convert_005550a0,
                                     car_packet_motion_z_small_00554bb0)();
  const auto x_small = SHORT_EDITION(car_packet_convert_00555080,
                                     car_packet_motion_x_small_00554b90)();
  const auto control = SHORT_EDITION(car_packet_convert_005a2250,
                                     car_packet_control_mode_005a1d60)(
      x_small, z_small, above_cutoff_flag);
  const auto old_control = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      (old_control & 0x3fffffffu) | (control << 30);

  const auto flag =
      SHORT_EDITION(car_packet_flag_00555120, car_packet_flag_00554c30)();
  const auto old_flag = track_reset_field<Word>(packet, 4);
  track_reset_field<Word>(packet, 4) = (old_flag & 0x7fffffffu) | (flag << 31);
}

// Main 005A2720..005A2970 / Server 005A2230..005A2480, inclusive.
__declspec(noinline) std::uint32_t __cdecl
SHORT_EDITION(build_recorded_model_packet_005a2720,
              build_recorded_model_packet_005a2230)(void *packet_arg,
                                                    void *model_arg) {
#if defined(NR2003_SERVER_TRACK_RESET)
  constexpr auto *aux_rows = descriptor<0x00c07818>;
#else
  constexpr auto *aux_rows = server_selected_auxiliary_00c087a8;
#endif
  auto *const packet = static_cast<std::uint8_t *>(packet_arg);
  const auto *const model = model_arg;
  const auto row = track_reset_field<Word>(model, 0x5b2);
  SHORT_EDITION(network::set_packet_count_005c3670,
                set_packet_count_005c3180)(packet, 0);
  const auto tick = static_cast<Word>(SHORT_EDITION(
      network::background_count_005f7cb0, background_count_005f77c0)());
  const auto count =
      SHORT_EDITION(network::count10_005cebb0, count10_005ce6c0)(tick);

  const auto old_count = track_reset_field<Half>(packet, 0);
  const auto old_style = track_reset_field<Word>(packet, 0xc);
  track_reset_field<Half>(packet, 0) =
      static_cast<Half>(replace_short_bits(old_count, count << 1, 0x7feu));
  const auto old_row = track_reset_field<Word>(packet, 4);
  track_reset_field<Word>(packet, 4) =
      replace_short_bits(old_row, row << 24, 0x7f000000u);
  const auto style_flags = track_reset_field<Word>(model, 0x14fc);
  track_reset_field<Word>(packet, 0xc) =
      (old_style & 0x1fffffffu) | (style_flags << 29);

  Word packed = 0;
  const auto extension = track_reset_field<Word>(model, 0x1510);
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b704, 0x00e0a774,
                  extension);
  const auto old_extension = track_reset_field<Half>(packet, 0);
  track_reset_field<Half>(packet, 0) =
      static_cast<Half>((old_extension & 0x7ffu) | (packed << 11));

  const auto rate = track_reset_field<Word>(model, 0x1508);
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b6c0, 0x00e0a730, rate);
  const auto old_rate = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_rate, packed << 10, 0xffc00u);

  const auto blend = track_reset_field<Word>(model, 0x1554);
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b6dc, 0x00e0a74c, blend);
  const auto old_blend = track_reset_field<Half>(packet, 2);
  const auto old_aux = track_reset_field<Word>(packet, 8);
  track_reset_field<Half>(packet, 2) =
      static_cast<Half>((old_blend & 0x3ffu) | (packed << 10));
  // The stock ECX leaf is a single DWORD load from the unchecked aux row.
  const auto *const aux = reinterpret_cast<const void *>(
      reinterpret_cast<std::uintptr_t>(aux_rows) + row * 0x32cu);
  const auto aux_flag = track_reset_field<Word>(aux, 0x328);
  const auto packed_aux =
      replace_short_bits(old_aux, aux_flag << 20, 0x100000u);
  track_reset_field<Word>(packet, 8) = packed_aux;

  const auto control_flags = track_reset_field<Word>(model, 0x14fc);
  const Word control_mode = SHORT_EDITION(car_packet_convert_005a2250,
                                          car_packet_control_mode_005a1d60)(
      (control_flags >> 5) & 1u, (control_flags >> 6) & 1u,
      (control_flags >> 7) & 1u);
  track_reset_field<Word>(packet, 8) =
      (packed_aux & 0x3fffffffu) | (control_mode << 30);

  const auto mode_flags = track_reset_field<Word>(model, 0x14fc);
  const auto old_mode = track_reset_field<Word>(packet, 4);
  track_reset_field<Word>(packet, 4) =
      replace_short_bits(old_mode, mode_flags << 28, 0x80000000u);

  Word heading = 0;
  Word pitch = 0;
  Word roll = 0;
  auto *frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  extract_angles(&heading, &pitch, &roll, frame + 0x58);
  const Word old_heading = track_reset_field<Word>(packet, 0xc);
  const float heading_scale = track_reset_field<float>(
      SHORT_EDITION(track_reset_literal_006f6f1c, &speed_scale_006f5f1c), 0);
  packed = truncate_angle_word(
      static_cast<long double>(bits_to_float(heading)) * heading_scale);
  track_reset_field<Word>(packet, 0xc) =
      replace_short_bits(old_heading, packed, 0xfffu);
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b65c, 0x00e0a6cc, pitch);
  const auto old_pitch = track_reset_field<Half>(packet, 2);
  track_reset_field<Half>(packet, 2) =
      static_cast<Half>(replace_short_bits(old_pitch, packed, 0x3ffu));
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b6a4, 0x00e0a714, roll);
  const auto old_roll = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_roll, packed, 0x3ffu);

  // Each position field group reloads the potentially replaced frame.
  frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  const auto along = track_reset_field<Word>(frame, 0x3c);
  packed = SHORT_EDITION(quantize_track_reset_position_00516dfa,
                         quantize_track_reset_position_0051690a)(
      bits_to_float(along));
  const auto old_along = track_reset_field<Word>(packet, 4);
  track_reset_field<Word>(packet, 4) =
      replace_short_bits(old_along, packed, 0xffffffu);

  frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  const auto lateral = track_reset_field<Word>(frame, 0x40);
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b68c, 0x00e0a6fc, lateral);
  const auto old_lateral = track_reset_field<Word>(packet, 0xc);
  track_reset_field<Word>(packet, 0xc) =
      replace_short_bits(old_lateral, packed << 12, 0x1ffff000u);

  frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  const float height_diff = static_cast<float>(
      static_cast<long double>(track_reset_field<float>(frame, 8)) -
      static_cast<long double>(track_reset_field<float>(frame, 0x20)));
  packed = static_cast<Word>(SHORT_EDITION(pack_track_reset_value_005beac0,
                                           pack_track_reset_value_005be5d0)(
      SHORT_EDITION(track_reset_descriptor_00e0b640, descriptor<0x00e0a6b0>),
      height_diff));
  const auto old_height = track_reset_field<Word>(packet, 8);
  const auto result = replace_short_bits(old_height, packed << 21, 0x3fe00000u);
  track_reset_field<Word>(packet, 8) = result;
  return result;
}

// Main 0055B410..0055B440 / Server 0055AF20..0055AF50, inclusive.
void __cdecl SHORT_EDITION(phase_four_provider_0055b410,
                           phase_four_provider_0055af20)(void *model_arg) {
  const auto index = SHORT_EDITION(selected_server_model_0055ab00,
                                   selected_model_index_0055a610)();
  const auto *const selected = SHORT_EDITION(
      server_model_interface_00562f70, model_render_record_00562a80)(index);
  if (model_arg == selected)
    return;
  if (auto *packet = SHORT_EDITION(network::reserve_controller_event_00501a20,
                                   reserve_controller_event_00501530)(0x10))
    SHORT_EDITION(build_recorded_model_packet_005a2720,
                  build_recorded_model_packet_005a2230)(packet, model_arg);
}

#if defined(NR2003_SERVER_TRACK_RESET)
std::int32_t __cdecl task_get_rate_005f7760();
void __cdecl begin_controller_event_00501380(std::uint16_t);
void __cdecl append_controller_event_005014f0(std::int32_t, const void *);
void __cdecl commit_controller_event_00501550();
#else
extern std::uint8_t main_zero_state_00761000[0x84f000];
using network::append_controller_event_005019e0;
using network::begin_controller_event_00501870;
using network::commit_controller_event_00501a40;
using network::model_frame_height_00551890;
using network::model_frame_lateral_00551920;
using network::model_frame_view_007636e4;
using network::reserve_controller_event_00501a20;
#endif

namespace {
// Named Main data views and the Server arena offsets refer to the quantizers
// initialized by each edition's recorded-handler startup.
constexpr auto *selected_lateral =
    SHORT_EDITION(network::recording_descriptor_00e7336c, descriptor<0x00e723dc>);
constexpr auto *selected_height =
    SHORT_EDITION(network::recording_descriptor_00e73240, descriptor<0x00e722b0>);
constexpr auto *selected_aux =
    SHORT_EDITION(network::recording_descriptor_00e733e8, descriptor<0x00e72458>);
constexpr auto *selected_pitch =
    SHORT_EDITION(network::recording_descriptor_00e7325c, descriptor<0x00e722cc>);
constexpr auto *selected_roll =
    SHORT_EDITION(network::recording_descriptor_00e733cc, descriptor<0x00e7243c>);
constexpr auto *selected_rate =
    SHORT_EDITION(network::recording_descriptor_00e73404, descriptor<0x00e72474>);
constexpr auto *selected_offset =
    SHORT_EDITION(network::recording_descriptor_00e73430, descriptor<0x00e724a0>);
constexpr auto *selected_angle =
    SHORT_EDITION(network::recording_descriptor_00e733b4, descriptor<0x00e72424>);
constexpr auto *selected_phase_history = SHORT_EDITION(
    main_zero_state_00761000 + (0x00e73420u - 0x00761000u), descriptor<0x00e72490>);

const Word record_position_scale = 0x44fa0000u;
const Word record_byte_scale = 0x437f0000u;
const Word record_wheel_scale = 0x4322f983u;
const Word record_one = 0x3f800000u;
const Word record_height_scale = 0x43ff8000u;
const Word record_clock_scale = 0x41912492u;
const Word record_low_cutoff = 0x3c23d70au;
const Word record_wear_scale = 0x427c0000u;
const Word record_input_scale = 0x3f58bf26u;

constexpr auto selected_model = SHORT_EDITION(selected_server_model_0055ab00,
                                                selected_model_index_0055a610);
constexpr auto model_record = SHORT_EDITION(server_model_interface_00562f70,
                                              model_render_record_00562a80);
constexpr auto double_controller = SHORT_EDITION(network::selected_double_controller_0051a000,
                                                 selected_double_controller_00519b10);

__forceinline void put_record_bits(volatile Word &dest, Word shifted, Word mask) {
  dest = replace_short_bits(dest, shifted, mask);
}

__forceinline Word pack_record_bits(const void *quantizer, Word bits) {
  return pack_word(quantizer, bits);
}

__forceinline Word pack_record_difference(const void *quantizer,
                                          const void *minuend,
                                          const void *subtrahend) {
  const float diff = static_cast<float>(
      static_cast<long double>(track_reset_field<float>(minuend, 0)) -
      static_cast<long double>(track_reset_field<float>(subtrahend, 0)));
  return static_cast<Word>(SHORT_EDITION(pack_track_reset_value_005beac0,
                                         pack_track_reset_value_005be5d0)(
      quantizer, diff));
}

template <bool Snapshot = false>
__forceinline Word scale_record_value(const volatile void *sample,
                                      const void *factor,
                                      const volatile Word *dest = nullptr,
                                      Word *previous = nullptr) {
  const long double value =
      static_cast<long double>(track_reset_field<float>(
          const_cast<const void *>(sample), 0)) *
      track_reset_field<float>(factor, 0);
  if constexpr (Snapshot)
    *previous = *dest;
  return truncate_angle_word(value);
}

template <bool Height>
__forceinline Word pack_record_wheel(Word wheel, const volatile Word &dest,
                                     Word &previous) {
  using WheelQueryFn = long double(__cdecl *)(Word);
  long double value;
  if constexpr (Height) {
    const auto fn = reinterpret_cast<WheelQueryFn>(reinterpret_cast<void *>(
        &SHORT_EDITION(model_frame_height_00551890, model_frame_height_005513a0)));
    value = fn(wheel) * bits_to_float(record_height_scale);
  } else {
    const auto fn = reinterpret_cast<WheelQueryFn>(reinterpret_cast<void *>(
        &SHORT_EDITION(model_frame_lateral_00551920, model_frame_lateral_00551430)));
    value = fn(wheel) * bits_to_float(record_wheel_scale);
  }
  const bool read_after = wheel == (Height ? 2u : 1u);
  if (!read_after)
    previous = dest;
  const auto packed = truncate_angle_word(value);
  if (read_after)
    previous = dest;
  return packed;
}

__forceinline Word pack_record_motion(Word wheel, float reciprocal) {
  using MotionQueryFn = long double(__cdecl *)(Word);
  const auto fn = reinterpret_cast<MotionQueryFn>(reinterpret_cast<void *>(
      &SHORT_EDITION(car_packet_motion_00551950, model_frame_motion_00551460)));
  const long double value =
      fn(wheel) * reciprocal * bits_to_float(record_wheel_scale);
  return truncate_angle_word(value);
}

// Main 005AB4F0 / Server 005AB000: event 1, the selected model's 36-byte frame.
#if defined(_MSC_VER) && !defined(__clang__)
__declspec(safebuffers) // The stock frame has no /GS cookie.
#endif
__declspec(noinline) void __cdecl encode_selected_frame(void *packet_arg) {
  const auto index = selected_model();
  auto *const model = static_cast<std::uint8_t *>(model_record(index));
  auto *const packet = packet_arg;
  auto word = [packet](Word off) -> volatile Word & {
    return track_reset_field<Word>(packet, off);
  };
  auto frame = [model] {
    return track_reset_field<const std::uint8_t *>(model, 0x5ae);
  };

  auto *source = frame();
  Word previous = word(0);
  const Word along = scale_record_value(source + 0x3c, &record_position_scale);
  word(0) = replace_short_bits(previous, along, 0x03ffffffu);
  const Word lateral = track_reset_field<Word>(frame(), 0x40);
  put_record_bits(word(4), pack_record_bits(selected_lateral, lateral), 0xfffffu);

  source = frame();
  const float height_diff = static_cast<float>(
      static_cast<long double>(track_reset_field<float>(source, 8)) -
      static_cast<long double>(track_reset_field<float>(source, 0x20)));
  const Word height_code = static_cast<Word>(SHORT_EDITION(
      pack_track_reset_value_005beac0, pack_track_reset_value_005be5d0)(
      selected_height, height_diff));
  put_record_bits(word(4), height_code << 20, 0xfff00000u);
  const Word aux_word = track_reset_field<Word>(double_controller(), 0x484);
  put_record_bits(word(8), pack_record_bits(selected_aux, aux_word), 0x3ffu);

  volatile Word angles[3]{};
  extract_angles(const_cast<Word *>(angles), const_cast<Word *>(angles + 1),
                 const_cast<Word *>(angles + 2), frame() + 0x58);
  const Word heading = scale_record_value<true>(
      angles, SHORT_EDITION(track_reset_literal_006f6f1c, &speed_scale_006f5f1c),
      &word(8), &previous);
  const Word pitch = angles[1];
  word(8) = replace_short_bits(previous, heading << 10, 0x003ffc00u);
  const Word pitch_code = pack_record_bits(selected_pitch, pitch);
  previous = word(8);
  const Word roll = angles[2];
  word(8) = replace_short_bits(previous, pitch_code << 22, 0xffc00000u);
  const Word roll_code = pack_record_bits(selected_roll, roll);
  previous = (word(0xc) & 0xfffe0000u) | (roll_code & 0x3ffu);
  word(0xc) = previous;
  const Word blend = scale_record_value(model + 0x1510, &record_byte_scale);
  word(0xc) = replace_short_bits(previous, blend << 17, 0x01fe0000u);

  const float rate_sample = SHORT_EDITION(car_packet_x87_00554fa0,
                                          car_packet_load_float_00554ab0)();
  const Word rate_code = static_cast<Word>(SHORT_EDITION(
      pack_track_reset_value_005beac0, pack_track_reset_value_005be5d0)(
      selected_rate, rate_sample));
  previous = word(0xc);
  const Word old_revision = word(0x20);
  word(0xc) = replace_short_bits(previous, rate_code << 25, 0xfe000000u);
  const Word revision = track_reset_field<Word>(short_revision, 0);
  word(0x20) = replace_short_bits(old_revision, revision, 1u);
  const Word flag = SHORT_EDITION(car_packet_flag_00555120, car_packet_flag_00554c30)();
  put_record_bits(word(0), flag << 26, 0x04000000u);
  const Word style = SHORT_EDITION(car_packet_mode_00555060, car_packet_style_00554b70)();
  put_record_bits(word(0), style << 27, 0x38000000u);

  constexpr Word wheel_offsets[] = {0x10, 0x10, 0x14, 0x18};
  constexpr Word wheel_shifts[] = {2, 22, 12, 2};
  for (Word i = 0; i != 4; ++i) {
    auto &dest = word(wheel_offsets[i]);
    const Word code = pack_record_wheel<false>(i, dest, previous);
    const auto shift = wheel_shifts[i];
    dest = replace_short_bits(previous, code << shift, 0x3ffu << shift);
  }
  auto &valid = track_reset_field<std::uint8_t>(selected_offset, 0x68);
  auto phase = [&](Word i) { return (word(wheel_offsets[i]) >> wheel_shifts[i]) & 0x3ffu; };
  auto history = [](Word i) -> volatile Word & {
    return track_reset_field<Word>(selected_phase_history, 4u * i);
  };
  if (valid == 0) {
    for (Word i = 0; i != 4; ++i)
      history(i) = phase(i);
  }

  const std::int32_t rate_ticks =
      SHORT_EDITION(network::task_rate_005f7c50, task_get_rate_005f7760)();
  const float reciprocal = static_cast<float>(
      static_cast<long double>(bits_to_float(record_one)) /
      static_cast<long double>(rate_ticks));
  auto motion_flags = [&](Word i) {
    const Word motion = pack_record_motion(i, reciprocal);
    const Word saved_phase = history(i);
    const Word live_phase = word(wheel_offsets[i]) >> wheel_shifts[i];
    const Word residue = (live_phase - saved_phase - motion) & 0x3ffu;
    const Word delta = motion + (residue > 0x200u ? residue - 0x400u : residue);
    const bool negative = static_cast<std::int32_t>(delta) < 0;
    const auto magnitude = static_cast<std::int32_t>(negative ? 0u - delta : delta);
    return (static_cast<Word>(magnitude >= 0x400) << 1) | static_cast<Word>(negative);
  };
  put_record_bits(word(0), motion_flags(0) << 30, 0xc0000000u);
  put_record_bits(word(0x10), motion_flags(1), 3u);
  put_record_bits(word(0x14), motion_flags(2), 3u);
  const Word flags = motion_flags(3);
  previous = word(0x18);
  const Word first_phase = phase(0);
  word(0x18) = replace_short_bits(previous, flags, 3u);
  history(0) = first_phase;
  history(1) = phase(1);
  history(2) = phase(2);
  const Word last_phase = phase(3);
  valid = 1;
  history(3) = last_phase;

  constexpr Word height_offsets[] = {0x10, 0x14, 0x14, 0x18};
  constexpr Word height_shifts[] = {12, 2, 22, 12};
  for (Word i = 0; i != 4; ++i) {
    auto &dest = word(height_offsets[i]);
    const Word code = pack_record_wheel<true>(i, dest, previous);
    const Word shift = height_shifts[i];
    dest = replace_short_bits(previous, code << shift, 0x3ffu << shift);
  }
  source = double_controller();
  previous = word(0x18);
  const Word clock = scale_record_value(source + 0x4d0, &record_clock_scale);
  word(0x18) = replace_short_bits(previous, clock << 22, 0x1fc00000u);

  const auto *const offset = static_cast<const std::uint8_t *>(
      SHORT_EDITION(network::model_render_offset_00562f50, model_render_offset_00562a60)(model));
  const Word x = pack_record_difference(selected_offset, model + 0x153c, offset);
  previous = word(0x18);
  const Word next = word(0x1c);
  word(0x18) = replace_short_bits(previous, x << 29, 0xe0000000u);
  word(0x1c) = replace_short_bits(next, x >> 3, 0xfu);
  put_record_bits(word(0x1c), pack_record_difference(selected_offset, model + 0x1540, offset + 4) << 4,
                  0x000007f0u);
  put_record_bits(word(0x1c), pack_record_difference(selected_offset, model + 0x1544, offset + 8) << 11,
                  0x0003f800u);
  put_record_bits(word(0x1c), pack_record_difference(selected_angle, model + 0x154c, model + 0x1534) << 18,
                  0x01fc0000u);
  const Word last_angle = pack_record_difference(selected_angle, model + 0x1550, model + 0x1538);
  const Word old_angles = word(0x1c);
  previous = word(0x20);
  word(0x1c) = replace_short_bits(old_angles, last_angle << 25, 0xfe000000u);

  previous = replace_short_bits(previous, scale_record_value(model + 0x1500, &record_byte_scale) << 1, 0x1feu);
  word(0x20) = previous;
  previous = replace_short_bits(previous, scale_record_value(model + 0x1504, &record_byte_scale) << 9, 0x1fe00u);
  word(0x20) = previous;
  const Word last_byte = scale_record_value(model + 0x15b4, &record_byte_scale);
  word(0x20) = (previous & 0x1ffffu) | ((last_byte & 0xffu) << 17);
}

#if defined(NR2003_SERVER_TRACK_RESET)
#define SELECTED_CONTROL_SAMPLE (server_zero_state_00760000 + 0x2754u)
#define SELECTED_FRAME_COUNTER (server_zero_state_00760000 + 0x4a7248u)
#else
#define SELECTED_CONTROL_SAMPLE (&model_frame_view_007636e4)
#define SELECTED_FRAME_COUNTER (main_zero_state_00761000 + 0x4a71d8u)
#endif

// Main 005ABBE0 / Server 005AB6F0: event 0x11.
std::uint8_t __cdecl encode_selected_control(void *packet) {
  const auto *sample =
      reinterpret_cast<const volatile float *>(SELECTED_CONTROL_SAMPLE);
  if (!(*sample > bits_to_float(record_low_cutoff)))
    return 0;
  const long double scaled =
      static_cast<long double>(*sample) * bits_to_float(record_wear_scale);
  track_reset_field<Word>(packet, 0) = truncate_angle_word(scaled) & 0x3fu;
  return 1;
}
#undef SELECTED_CONTROL_SAMPLE

__forceinline bool record_wear_threshold(const void *sample) {
  return track_reset_field<float>(sample, 0) > bits_to_float(record_low_cutoff);
}

// Main 005ABC20 / Server 005AB730: event 0x20. Preserve the ordered
// cutoff tests and reread the four primary samples when packing.
__declspec(noinline) std::uint8_t __cdecl encode_selected_wear(void *packet_arg) {
  const auto *const model = static_cast<const std::uint8_t *>(model_record(selected_model()));
  if (!record_wear_threshold(model + 0x11cb) &&
      !record_wear_threshold(model + 0x11cf) &&
      !record_wear_threshold(model + 0x11d3) &&
      !record_wear_threshold(model + 0x11d7))
    return 0;

  Word value = track_reset_field<Word>(model, 0x11fb);
  void *const packet = packet_arg;
  auto &dest0 = track_reset_field<Word>(packet, 0);
  auto &dest4 = track_reset_field<Word>(packet, 4);
  auto &dest8 = track_reset_field<Word>(packet, 8);
  auto &destc = track_reset_field<Word>(packet, 0xc);
  auto wear = [model](Word off) { return scale_record_value(model + off, &record_wear_scale); };
  Word packed = replace_short_bits(dest0, value, 7u);
  dest0 = packed;
  packed = replace_short_bits(packed, wear(0x11cb) << 3, 0x1f8u);
  dest0 = packed;
  packed = replace_short_bits(packed, wear(0x11db) << 9, 0x7e00u);
  dest0 = packed;
  packed = replace_short_bits(packed, wear(0x11eb) << 15, 0x1f8000u);
  dest0 = packed;
  value = track_reset_field<Word>(model, 0x11ff);
  packed = replace_short_bits(packed, value << 21, 0xe00000u);
  dest0 = packed;
  value = wear(0x11cf);
  const Word old4 = dest4;
  dest0 = replace_short_bits(packed, value << 24, 0x3f000000u);

  packed = replace_short_bits(old4, wear(0x11df), 0x3fu);
  dest4 = packed;
  packed = replace_short_bits(packed, wear(0x11ef) << 6, 0xfc0u);
  dest4 = packed;
  value = track_reset_field<Word>(model, 0x1203);
  packed = replace_short_bits(packed, value << 12, 0x7000u);
  dest4 = packed;
  packed = replace_short_bits(packed, wear(0x11d3) << 15, 0x1f8000u);
  dest4 = packed;
  value = wear(0x11e3);
  const Word old8 = dest8;
  dest4 = replace_short_bits(packed, value << 21, 0x7e00000u);

  packed = replace_short_bits(old8, wear(0x11f3), 0x3fu);
  dest8 = packed;
  value = track_reset_field<Word>(model, 0x1207);
  packed = replace_short_bits(packed, value << 6, 0x1c0u);
  dest8 = packed;
  packed = replace_short_bits(packed, wear(0x11d7) << 9, 0x7e00u);
  dest8 = packed;
  packed = replace_short_bits(packed, wear(0x11e7) << 15, 0x1f8000u);
  dest8 = packed;
  dest8 = replace_short_bits(packed, wear(0x11f7) << 21, 0x7e00000u);
  destc = destc & 0xfffff000u;
  return 1;
}

template <bool Second>
__forceinline void read_record_input(volatile Word &scratch) {
  auto *const cell = double_controller() + (Second ? 0x4d4 : 0x4a4);
  void *const lock = cell + 0xc;
  SHORT_EDITION(network::lock_protected_005f5890, lock_protected_005f53a0)(lock);
  const auto *const other = track_reset_field<const Word *>(cell, 8);
  const auto *const first = track_reset_field<const Word *>(cell, 0);
  Word lhs, rhs;
  if constexpr (Second) {
    lhs = track_reset_field<Word>(first, 0);
    rhs = track_reset_field<Word>(other, 0);
  } else {
    rhs = track_reset_field<Word>(other, 0);
    lhs = track_reset_field<Word>(first, 0);
  }
  scratch = lhs ^ rhs;
  SHORT_EDITION(network::unlock_protected_005f58a0, unlock_protected_005f53b0)(lock);
}

// Main 005ABE80 / Server 005AB990: event 2, the periodic protected sample.
__declspec(noinline) void __cdecl encode_selected_periodic(void *packet_arg) {
  volatile Word scratch = 0;
  read_record_input<false>(scratch);
  auto &dest = track_reset_field<Word>(packet_arg, 0);
  Word previous = dest;
  const Word first = truncate_angle_word(
      static_cast<long double>(bits_to_float(scratch)) *
      bits_to_float(record_input_scale));
  dest = replace_short_bits(previous, first, 0x7fu);

  read_record_input<true>(scratch);
  const Word second =
      scale_record_value<true>(&scratch, &record_input_scale, &dest, &previous);
  dest = replace_short_bits(previous, second << 7, 0x3f80u);

  const auto *const source = double_controller() + 0x500;
  previous = dest;
  const Word clock = truncate_angle_word(
      static_cast<long double>(track_reset_field<float>(source, 0)) *
      bits_to_float(record_clock_scale));
  dest = replace_short_bits(previous, clock << 14, 0x1fc000u);
  const auto *const model = model_record(selected_model());
  const Word auxiliary = track_reset_field<Word>(model, 0x1518);
  put_record_bits(dest, pack_record_bits(selected_aux, auxiliary) << 21, 0x7fe00000u);
}
} // namespace

// Main 0055B350 / Server 0055AE60.
void __cdecl SHORT_EDITION(phase_four_provider_0055b350,
                           phase_four_provider_0055ae60)() {
  SHORT_EDITION(begin_controller_event_00501870,
                begin_controller_event_00501380)(1);
  if (void *packet = SHORT_EDITION(reserve_controller_event_00501a20,
                                   reserve_controller_event_00501530)(0x24))
    encode_selected_frame(packet);
  SHORT_EDITION(commit_controller_event_00501a40,
                commit_controller_event_00501550)();

  Word control_word = 0;
  if (encode_selected_control(&control_word) != 0) {
    SHORT_EDITION(begin_controller_event_00501870,
                  begin_controller_event_00501380)(0x11);
    SHORT_EDITION(append_controller_event_005019e0,
                  append_controller_event_005014f0)(4, &control_word);
    SHORT_EDITION(commit_controller_event_00501a40,
                  commit_controller_event_00501550)();
  }

  Word wear_words[4]{};
  if (encode_selected_wear(wear_words) != 0) {
    SHORT_EDITION(begin_controller_event_00501870,
                  begin_controller_event_00501380)(0x20);
    SHORT_EDITION(append_controller_event_005019e0,
                  append_controller_event_005014f0)(0x10, wear_words);
    SHORT_EDITION(commit_controller_event_00501a40,
                  commit_controller_event_00501550)();
  }

  auto &counter = track_reset_field<Word>(SELECTED_FRAME_COUNTER, 0);
  const Word next_count = counter + 1u;
  counter = next_count;
  if ((next_count & 0x1fu) == 0) {
    SHORT_EDITION(begin_controller_event_00501870,
                  begin_controller_event_00501380)(2);
    if (void *packet = SHORT_EDITION(reserve_controller_event_00501a20,
                                     reserve_controller_event_00501530)(4))
      encode_selected_periodic(packet);
    SHORT_EDITION(commit_controller_event_00501a40,
                  commit_controller_event_00501550)();
  }
}
#undef SELECTED_FRAME_COUNTER
} // namespace nr2003::{core,server}

#undef SHORT_PACK_BITS
#undef SHORT_EDITION
