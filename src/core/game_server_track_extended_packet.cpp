#include "game_server_track_extended.h"

#if defined(NR2003_SERVER_TRACK_RESET)
#include "graphics/main_model_render_selection.h"
#else
#include "embedded_car_interface.h"
#include "game_server_session_step.h"
#include "physics/track_surface_population.h"
#include "task_scheduler.h"
#endif

#if defined(NR2003_SERVER_TRACK_RESET)
#include "network/server_context_protocol.h"
#include "x87_integer.h"
#include "x87_trig.h"

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::uint32_t __cdecl quantize_track_reset_position_0051690a(float);
std::int32_t __cdecl pack_track_reset_value_005be5d0(const void *, float);

namespace {
using core::binding_load_float;
using core::binding_multiply_float;
using core::binding_store_float;
using core::binding_subtract_float;
using core::binding_truncate_integer;
using core::track_reset_field;
constexpr auto extract_angles = extract_track_frame_angles_005f6fd0;
constexpr float speed_scale_006f5f1c = 0x1.45ca48p+9f;

template <std::uint32_t Address>
constexpr const auto *descriptor =
    server_zero_state_00760000 + (Address - 0x00760000);

std::uint32_t pack_word(const void *descriptor, std::uint32_t word) {
  return static_cast<std::uint32_t>(pack_track_reset_value_005be5d0(
      descriptor, __builtin_bit_cast(float, word)));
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
}

#define EXTENDED_PITCH_DESCRIPTOR offset track_reset_descriptor_00e0b65c
#define EXTENDED_ROLL_DESCRIPTOR offset track_reset_descriptor_00e0b6a4
#define EXTENDED_LATERAL_DESCRIPTOR offset track_reset_descriptor_00e0b68c
#define EXTENDED_HEIGHT_DESCRIPTOR offset track_reset_descriptor_00e0b640
#define EXTENDED_PACK_VALUE pack_track_reset_value_005beac0
#define EXTENDED_QUANTIZE_POSITION quantize_track_reset_position_00516dfa

// NR2003.exe 005A2530, 489 bytes. The first two incoming words also hold
// rounded outputs.
__declspec(noinline) std::uint32_t __cdecl
build_track_reset_extended_005a2530(void *packet, void *, void *) {
#endif
  struct Capture {
    void *output;
    void *input;
    void *frame;
    volatile std::uint32_t *incoming;
  } volatile saved;
#if defined(NR2003_SERVER_TRACK_RESET)
  // The incoming output and input pointer homes are also float scratch.
  __asm__ volatile("" : : "m"(packet), "m"(input_arg), "m"(model_arg));
  saved.output = packet;
  saved.incoming = reinterpret_cast<volatile std::uint32_t *>(
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
  set_packet_count_005c3180(static_cast<std::uint8_t *>(saved.output), 0);
#else
  __asm {
        mov eax, packet
        mov saved.output, eax
        lea eax, [ebp + 8]
        mov saved.incoming, eax
  }
  network::set_packet_count_005c3670(static_cast<std::uint8_t *>(saved.output),
                                     0);
#endif
  saved.input = reinterpret_cast<void *>(saved.incoming[1]);
  auto word = track_reset_field<std::uint16_t>(saved.output, 0);
  const auto old_four = track_reset_field<std::uint32_t>(saved.output, 4);
  std::uint32_t input = track_reset_field<std::uint16_t>(saved.input, 2);
  auto bits = track_reset_field<std::uint32_t>(saved.output, 8);
  track_reset_field<std::uint16_t>(saved.output, 0) =
      static_cast<std::uint16_t>(((input * 2u ^ word) & 0x7FEu) ^ word);
  input = track_reset_field<std::uint32_t>(saved.input, 0x3C);
  track_reset_field<std::uint32_t>(saved.output, 8) =
      (((input >> 9) ^ bits) & 0xFFC00u) ^ bits;
  input = track_reset_field<std::uint16_t>(saved.input, 2);
  auto next = ((input << 16) ^ old_four) & 0x7FFFFFFFu;
  input = track_reset_field<std::uint16_t>(saved.input, 2);
  next ^= input << 16;
  track_reset_field<std::uint32_t>(saved.output, 4) = next;
  input = track_reset_field<std::uint32_t>(saved.input, 0x3C);
  next = (((input << 24) ^ next) & 0x7F000000u) ^ next;
  track_reset_field<std::uint32_t>(saved.output, 4) = next;
  input = static_cast<std::uint16_t>(
      track_reset_field<std::uint16_t>(saved.input, 2) * 2u);
  word = track_reset_field<std::uint16_t>(saved.output, 0);
  track_reset_field<std::uint16_t>(saved.output, 0) =
      static_cast<std::uint16_t>(((word ^ input) & 0x7FFu) ^ input);
  input = track_reset_field<std::uint32_t>(saved.input, 0x3C) << 13;
  bits = track_reset_field<std::uint32_t>(saved.output, 8);
  track_reset_field<std::uint32_t>(saved.output, 8) =
      ((bits ^ input) & 0x3FFFFFFFu) ^ input;
  input = track_reset_field<std::uint32_t>(saved.input, 0x3C);
  word = track_reset_field<std::uint16_t>(saved.output, 2);
  input =
      static_cast<std::uint32_t>(static_cast<std::int32_t>(input << 18) >> 25)
      << 10;
  bits = track_reset_field<std::uint32_t>(saved.output, 8);
  track_reset_field<std::uint16_t>(saved.output, 2) =
      static_cast<std::uint16_t>(((word ^ input) & 0x3FFu) ^ input);
  input = static_cast<std::uint32_t>(
      track_reset_field<std::int32_t>(saved.input, 0x3C) >> 11);
  next = ((input ^ bits) & 0x100000u) ^ bits;
  bits = track_reset_field<std::uint32_t>(saved.output, 0x0C);
  track_reset_field<std::uint32_t>(saved.output, 8) = next;
  input = track_reset_field<std::uint32_t>(saved.input, 0x3C) << 15;
  track_reset_field<std::uint32_t>(saved.output, 0x0C) =
      ((bits ^ input) & 0x1FFFFFFFu) ^ input;
#if defined(NR2003_SERVER_TRACK_RESET)
  using GetFrame = void *(__thiscall *)(void *);
  auto *const model = reinterpret_cast<void *>(saved.incoming[2]);
  const auto *const table = track_reset_field<const void *>(model, 0);
  saved.frame = track_reset_field<GetFrame>(table, 0x1c)(model);
#else
  __asm {
        mov eax, saved.incoming
        mov ecx, [eax + 8]
        mov edx, [ecx]
        call dword ptr [edx + 01ch]
        mov saved.frame, eax
  }
#endif
  volatile std::uint32_t angles[2];
  extract_angles(const_cast<std::uint32_t *>(saved.incoming),
                 const_cast<std::uint32_t *>(angles),
                 const_cast<std::uint32_t *>(angles + 1),
                 static_cast<std::uint8_t *>(saved.frame) + 0x58);
  std::uint32_t packed, old_last;
#if defined(NR2003_SERVER_TRACK_RESET)
  const auto speed = binding_load_float(track_reset_field<float>(
      const_cast<const std::uint32_t *>(saved.incoming), 0));
  const auto scaled = binding_multiply_float(speed, speed_scale_006f5f1c);
  old_last = track_reset_field<std::uint32_t>(saved.output, 0x0C);
  // 006C4B28 consumes ST0, saves/restores the control word, and returns
  // EDX:EAX.
  packed = static_cast<std::uint32_t>(binding_truncate_integer(scaled));
#else
  __asm {
        mov eax, saved.incoming
        fld dword ptr [eax]
        fmul dword ptr [track_reset_literal_006f6f1c]
        mov eax, saved.output
        mov eax, [eax + 0ch]
        mov old_last, eax
        call _ftol
        mov packed, eax
  }
#endif
  const auto second_angle = angles[0];
  track_reset_field<std::uint32_t>(saved.output, 0x0C) =
      ((packed ^ old_last) & 0xFFFu) ^ old_last;
#if defined(NR2003_SERVER_TRACK_RESET)
  packed = pack_word(descriptor<0x00e0a6cc>, second_angle);
#else
  __asm {
        push second_angle
        push EXTENDED_PITCH_DESCRIPTOR
        call EXTENDED_PACK_VALUE
        add esp, 8
        mov packed, eax
  }
#endif
  word = track_reset_field<std::uint16_t>(saved.output, 2);
  const auto third_angle = angles[1];
  track_reset_field<std::uint16_t>(saved.output, 2) =
      static_cast<std::uint16_t>(((word ^ packed) & 0x3FFu) ^ word);
#if defined(NR2003_SERVER_TRACK_RESET)
  packed = pack_word(descriptor<0x00e0a714>, third_angle);
#else
  __asm {
        push third_angle
        push EXTENDED_ROLL_DESCRIPTOR
        call EXTENDED_PACK_VALUE
        add esp, 8
        mov packed, eax
  }
#endif
  bits = track_reset_field<std::uint32_t>(saved.output, 8);
  track_reset_field<std::uint32_t>(saved.output, 8) =
      ((bits ^ packed) & 0x3FFu) ^ bits;
  input = track_reset_field<std::uint32_t>(saved.frame, 0x3C);
#if defined(NR2003_SERVER_TRACK_RESET)
  packed =
      quantize_track_reset_position_0051690a(__builtin_bit_cast(float, input));
#else
  __asm {
        push input
        call EXTENDED_QUANTIZE_POSITION
        add esp, 4
        mov packed, eax
  }
#endif
  bits = track_reset_field<std::uint32_t>(saved.output, 4);
  track_reset_field<std::uint32_t>(saved.output, 4) =
      ((bits ^ packed) & 0xFFFFFFu) ^ bits;
  input = track_reset_field<std::uint32_t>(saved.frame, 0x40);
#if defined(NR2003_SERVER_TRACK_RESET)
  packed = pack_word(descriptor<0x00e0a6fc>, input);
#else
  __asm {
        push input
        push EXTENDED_LATERAL_DESCRIPTOR
        call EXTENDED_PACK_VALUE
        add esp, 8
        mov packed, eax
  }
#endif
  bits = track_reset_field<std::uint32_t>(saved.output, 0x0C);
  track_reset_field<std::uint32_t>(saved.output, 0x0C) =
      (((packed << 12) ^ bits) & 0x1FFFF000u) ^ bits;
#if defined(NR2003_SERVER_TRACK_RESET)
  const auto height =
      binding_load_float(track_reset_field<float>(saved.frame, 8));
  binding_store_float(const_cast<std::uint32_t *>(saved.incoming + 1),
                      binding_subtract_float(
                          height, track_reset_field<float>(saved.frame, 0x20)));
  packed = pack_word(descriptor<0x00e0a6b0>, saved.incoming[1]);
#else
  __asm {
        mov eax, saved.frame
        mov edx, saved.incoming
        fld dword ptr [eax + 8]
        fsub dword ptr [eax + 020h]
        fstp dword ptr [edx + 4]
        push dword ptr [edx + 4]
        push EXTENDED_HEIGHT_DESCRIPTOR
        call EXTENDED_PACK_VALUE
        add esp, 8
        mov packed, eax
  }
#endif
  bits = track_reset_field<std::uint32_t>(saved.output, 8);
  const auto result = (((packed << 21) ^ bits) & 0x3FE00000u) ^ bits;
  track_reset_field<std::uint32_t>(saved.output, 8) = result;
  return result;
}
}

#undef EXTENDED_PITCH_DESCRIPTOR
#undef EXTENDED_ROLL_DESCRIPTOR
#undef EXTENDED_LATERAL_DESCRIPTOR
#undef EXTENDED_HEIGHT_DESCRIPTOR
#undef EXTENDED_PACK_VALUE
#undef EXTENDED_QUANTIZE_POSITION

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
// Pass an untouched Float32 representation on the cdecl stack.
#define SHORT_PACK_BITS(result, main, server, bits)                            \
  __asm { push bits }                                                            \
  __asm { push offset main }                                                   \
  __asm { call pack_track_reset_value_005beac0 }                                 \
  __asm {add esp, 8} __asm { mov result, eax }
#endif

namespace {
using Word = std::uint32_t;
using Half = std::uint16_t;

constexpr Word replace_short_bits(Word previous, Word shifted, Word mask) {
  return (previous & ~mask) | (shifted & mask);
}

// Main 006C5018 / Server 006C4B28: consume ST0, restore the x87 control
// word, and return the signed QWORD in EDX:EAX.
__declspec(naked) void __cdecl truncate_short_model_angle() {
  __asm {
    push ebp
    mov ebp, esp
    sub esp, 0xc
    fwait
    fnstcw word ptr [ebp - 2]
    fwait
    mov ax, word ptr [ebp - 2]
    or ah, 0xc
    mov word ptr [ebp - 4], ax
    fldcw word ptr [ebp - 4]
    fistp qword ptr [ebp - 0xc]
    fldcw word ptr [ebp - 2]
    mov eax, dword ptr [ebp - 0xc]
    mov edx, dword ptr [ebp - 8]
    leave
    ret
  }
}
} // namespace

// Main 005A2280..005A2526 / Server 005A1D90..005A2036.
__declspec(noinline) void __cdecl
SHORT_EDITION(build_live_short_model_packet_005a2280,
              build_live_short_model_packet_005a1d90)(void *packet_arg) {
  const auto index = SHORT_EDITION(selected_server_model_0055ab00,
                                   selected_model_index_0055a610)();
  const auto row = static_cast<Word>(index);
  volatile Word *incoming;
#if defined(NR2003_SERVER_TRACK_RESET)
  __asm__ volatile("" : : "m"(packet_arg));
  incoming = reinterpret_cast<volatile Word *>(
      static_cast<std::uint8_t *>(__builtin_frame_address(0)) + 8);
#else
  __asm {
    lea eax, packet_arg
    mov incoming, eax
  }
#endif
  auto *const packet = reinterpret_cast<std::uint8_t *>(*incoming);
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

  Word heading;
  volatile Word pitch, roll;
  auto *frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  extract_angles(&heading, const_cast<Word *>(&pitch),
                 const_cast<Word *>(&roll), frame + 0x58);

  Word packed, old_heading;
  // The output DWORD is sampled between FMUL and the ST0 conversion.
  __asm {
    fld dword ptr [heading]
    fmul dword ptr [SHORT_EDITION(track_reset_literal_006f6f1c, speed_scale_006f5f1c)]
    mov eax, packet
    mov eax, dword ptr [eax + 0xc]
    mov old_heading, eax
    call truncate_short_model_angle
    mov packed, eax
  }
  track_reset_field<Word>(packet, 0xc) =
      replace_short_bits(old_heading, packed, 0xfffu);

  const Word pitch_bits = pitch;
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b65c, 0x00e0a6cc,
                  pitch_bits);
  const auto old_pitch = track_reset_field<Half>(packet, 2);
  const Word roll_bits = roll;
  track_reset_field<Half>(packet, 2) =
      static_cast<Half>(replace_short_bits(old_pitch, packed, 0x3ffu));
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b6a4, 0x00e0a714,
                  roll_bits);
  const auto old_roll = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_roll, packed, 0x3ffu);

  // Read the model's frame pointer afresh for every field group.
  frame = track_reset_field<const std::uint8_t *>(model, 0x5ae);
  const auto along = track_reset_field<Word>(frame, 0x3c);
#if defined(NR2003_SERVER_TRACK_RESET)
  packed =
      quantize_track_reset_position_0051690a(__builtin_bit_cast(float, along));
#else
  __asm {
    push along
    call quantize_track_reset_position_00516dfa
    add esp, 4
    mov packed, eax
  }
#endif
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
  // The argument home is scratch, not the saved output pointer.
  __asm {
    mov eax, frame
    fld dword ptr [eax + 8]
    fsub dword ptr [eax + 0x20]
    mov edx, incoming
    fstp dword ptr [edx]
  }
  const Word height = *incoming;
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b640, 0x00e0a6b0, height);
  const auto old_height = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_height, packed << 21, 0x3fe00000u);

  // Round ST0 directly into the packer's outgoing Float32 argument.
#if defined(NR2003_SERVER_TRACK_RESET)
  packed = static_cast<Word>(pack_track_reset_value_005be5d0(
      descriptor<0x00e0a74c>, car_packet_load_float_00554ab0()));
#else
  __asm {
    sub esp, 4
    call car_packet_x87_00554fa0
    fstp dword ptr [esp]
    push offset track_reset_descriptor_00e0b6dc
    call pack_track_reset_value_005beac0
    add esp, 8
    mov packed, eax
  }
#endif
  const auto old_blend = track_reset_field<Half>(packet, 2);
  const auto old_revision = track_reset_field<Word>(packet, 8);
  track_reset_field<Half>(packet, 2) =
      static_cast<Half>((old_blend & 0x3ffu) | (packed << 10));
  const auto revision = track_reset_field<Word>(short_revision, 0);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_revision, revision << 20, 0x100000u);

#if defined(NR2003_SERVER_TRACK_RESET)
  packed = static_cast<Word>(pack_track_reset_value_005be5d0(
      descriptor<0x00e0a730>, car_packet_clamped_rate_00554a20()));
#else
  __asm {
    sub esp, 4
    call car_packet_x87_00554f10
    fstp dword ptr [esp]
    push offset track_reset_descriptor_00e0b6c0
    call pack_track_reset_value_005beac0
    add esp, 8
    mov packed, eax
  }
#endif
  const auto old_rate = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      replace_short_bits(old_rate, packed << 10, 0xffc00u);

  // Always use the background record for the protected extension. Keep its
  // exact source representation in the incoming home through packing.
  const auto *const background = background_model(row);
  const auto extension = track_reset_field<Word>(background, 0x1510);
  *incoming = extension;
  SHORT_PACK_BITS(packed, track_reset_descriptor_00e0b704, 0x00e0a774,
                  extension);
  Half old_extension, status;
  __asm {
    mov eax, incoming
    fld dword ptr [eax]
    fcomp dword ptr [SHORT_EDITION(nr::physics::surface_milli_006ea67c, short_cutoff_006e967c)]
    mov eax, packet
    mov cx, word ptr [eax]
    fnstsw ax
    mov old_extension, cx
    mov status, ax
  }
  const auto extended =
      static_cast<Half>((old_extension & 0x7ffu) | (packed << 11));
  track_reset_field<Half>(packet, 0) = extended;
  if ((status & 0x4100u) == 0 && (extended & 0xf800u) == 0)
    track_reset_field<Half>(packet, 0) =
        static_cast<Half>((extended & 0x7ffu) | 0x800u);

  const auto style =
      SHORT_EDITION(car_packet_mode_00555060, car_packet_style_00554b70)();
  const auto old_style = track_reset_field<Word>(packet, 0xc);
  track_reset_field<Word>(packet, 0xc) =
      (old_style & 0x1fffffffu) | (style << 29);

  const auto above_cutoff = SHORT_EDITION(
      car_packet_value_005550c0, car_packet_motion_above_cutoff_00554bd0)();
  const auto z_small = SHORT_EDITION(car_packet_convert_005550a0,
                                     car_packet_motion_z_small_00554bb0)();
  const auto x_small = SHORT_EDITION(car_packet_convert_00555080,
                                     car_packet_motion_x_small_00554b90)();
  const auto control = SHORT_EDITION(car_packet_convert_005a2250,
                                     car_packet_control_mode_005a1d60)(
      x_small, z_small, above_cutoff);
  const auto old_control = track_reset_field<Word>(packet, 8);
  track_reset_field<Word>(packet, 8) =
      (old_control & 0x3fffffffu) | (control << 30);

  const auto flag =
      SHORT_EDITION(car_packet_flag_00555120, car_packet_flag_00554c30)();
  const auto old_flag = track_reset_field<Word>(packet, 4);
  track_reset_field<Word>(packet, 4) = (old_flag & 0x7fffffffu) | (flag << 31);
}
} // namespace nr2003::{core,server}

#undef SHORT_PACK_BITS
#undef SHORT_EDITION
