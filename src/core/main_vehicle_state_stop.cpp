#include "../physics/pit_lane_query.h"
#include "game_server_track_initialize.h"
#include "game_server_track_reactions.h"
#include "pit_stall_entry.h"
#include "vehicle_state_startup.h"
#include "x87_trig.h"

#pragma STDC FENV_ACCESS ON

static_assert(__LDBL_MANT_DIG__ == 64 && __LDBL_MAX_EXP__ == 16384);

namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];

// The binding declares void, but 00516D3A returns an extended result in ST0.
long double __cdecl stop_pair_wrap(std::uint32_t, std::uint32_t) __asm__(
    "?track_pair_wrap_00516d3a@core@nr2003@@YAXII@Z");
long double __cdecl pit_stall_random(std::uint32_t) __asm__(
    "?random_uniform_005f56b0@core@nr2003@@YAXI@Z");

extern "C" __declspec(noinline) void __cdecl
nr2003_main_finish_pit_stall(std::uint8_t *car, const PitStallOutputs *outputs,
                             float *original_argument_home) {
  finish_pit_stall(
      car, outputs, original_argument_home,
      reinterpret_cast<std::uint8_t *const volatile *>(
          track_initial_rows_0074bb5c),
      [](std::uint8_t *lane) {
        return reinterpret_cast<TrackPitSelection *>(lane)->flag_004fffa0();
      },
      pit_stall_random);
}

namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
static_assert(sizeof(void *) == sizeof(Word));

template <class T> struct [[gnu::packed, gnu::may_alias]] Cell {
  T value;
};

template <class T> volatile T &field(Byte *base, Word offset = 0) {
  return reinterpret_cast<volatile Cell<T> *>(base + offset)->value;
}

template <Word Bits>
constexpr float stock_float = __builtin_bit_cast(float, Bits);
constexpr auto zero = stock_float<0x00000000>;
constexpr auto one = stock_float<0x3f800000>;
constexpr auto gap_weight = stock_float<0x40800000>;
constexpr auto correction_weight = stock_float<0x42900000>;
constexpr auto gap_maximum = stock_float<0x40a00000>;
constexpr auto correction_maximum = stock_float<0x40c00000>;
constexpr auto correction_scale = stock_float<0x3f8b61fe>;
constexpr auto gap_scale = stock_float<0x3d9adea8>;
constexpr auto adjustment_scale = stock_float<0x40400000>;
constexpr auto stop_limit = stock_float<0x412ccccd>;

Byte *__thiscall begin_stop_00527b20(Byte *, Byte *car) {
  const auto row = field<Word>(field<Byte *>(car, 0x21e8));
  auto *const path = field<Byte *>(track_initial_rows_0074bb5c, row * 4u);
  const auto position = field<Word>(car, 0x186a);
  field<Byte *>(car, 0x13bb) = path;
  const auto lateral = field<Word>(car, 0x1886);
  field<Word>(car, 0x1b54) = position;
  const auto heading = field<Word>(car, 0x18aa);
  field<Word>(car, 0x1b50) = lateral;
  field<Word>(car, 0x1b58) = heading;
  return car;
}

void __thiscall no_action_005296b0(Byte *, Word) {}
Word __thiscall zero_005296c0(Byte *) { return 0; }

// Resolve the path through overlay +0x4c, then call its corresponding slot.
// Leave both EAX and ST0 as provided by the second call, without assuming a
// source-level return type for the forwarding slots. The repeated push reads
// each preceding argument as ESP moves, from last to first.
#define STOP_FORWARD(NAME, PARAMS, SLOT, FIRST_ARG, REST, POP)                 \
  __declspec(naked) void __thiscall NAME PARAMS {                              \
    __asm__ volatile("movl (%ecx), %eax\n\t"                                   \
                     "pushl %esi\n\t"                                          \
                     "movl 8(%esp), %esi\n\t"                                  \
                     "pushl %esi\n\t"                                          \
                     "call *0x4c(%eax)\n\t"                                    \
                     "movl " FIRST_ARG "(%esp), %ecx\n\t"                      \
                     "movl (%eax), %edx\n\t"                                   \
                     "pushl %ecx\n\t" REST "pushl %esi\n\t"                    \
                     "movl %eax, %ecx\n\t"                                     \
                     "call *" SLOT "(%edx)\n\t"                                \
                     "popl %esi\n\t"                                           \
                     "retl $" POP);                                            \
  }
#define STOP_PUSH(OFFSET) "pushl " OFFSET "(%esp)\n\t"
#define STOP_PUSH_THREE(OFFSET)                                                \
  STOP_PUSH(OFFSET) STOP_PUSH(OFFSET) STOP_PUSH(OFFSET)
STOP_FORWARD(forward_00526740, (Byte *, Byte *, Word, Word, Word, Word), "0x0c",
             "0x18", STOP_PUSH_THREE("0x18"), "20")
STOP_FORWARD(forward_00526770, (Byte *, Byte *, Word, Word, Word, Word), "0x10",
             "0x18", STOP_PUSH_THREE("0x18"), "20")
STOP_FORWARD(forward_00526800, (Byte *, Byte *, Word, Word, Word, Word), "0x14",
             "0x18", STOP_PUSH_THREE("0x18"), "20")
STOP_FORWARD(forward_005268c0, (Byte *, Byte *, Word, Word), "0x38", "0x10",
             STOP_PUSH("0x10"), "12")
STOP_FORWARD(forward_005268f0, (Byte *, Byte *, Word), "0x3c", "0x0c", "", "8")
STOP_FORWARD(forward_00526910, (Byte *, Byte *, Word), "0x40", "0x0c", "", "8")
STOP_FORWARD(forward_00526930, (Byte *, Byte *, Word, Word, Word), "0x48",
             "0x14", STOP_PUSH("0x14") STOP_PUSH("0x14"), "16")
#undef STOP_PUSH_THREE
#undef STOP_PUSH
#undef STOP_FORWARD

long double __thiscall stop_lateral_00527b60(Byte *, Byte *car, Word, Word,
                                             Word) {
  return binding_load_float(field<float>(car, 0x1b50));
}

long double __thiscall zero_00527b70(Byte *, Word, Word) {
  return binding_load_float(zero);
}
long double __thiscall zero_00527b80(Byte *, Word, Word) {
  return binding_load_float(zero);
}
void __thiscall no_action_00527b90(Byte *, Word) {}

void __thiscall stop_lateral_limits_00527ba0(Byte *, Byte *car, Byte *lateral,
                                             Byte *first, Byte *second) {
  field<Word>(lateral) = field<Word>(car, 0x1b50);
  field<Word>(first) = 0;
  field<Word>(second) = 0;
}

// Keep the live correction in ST0 while making its binary32 copy. Double it
// only when speed and gap have opposite strict signs, in the stock test order.
[[gnu::always_inline]] inline long double
initial_stop_correction(const volatile float &speed, const float &gap,
                        float &rounded) {
  long double correction;
  __asm__ volatile("flds %[speed]\n\t"
                   "fchs\n\t"
                   "fsts %[rounded]\n\t"
                   "flds %[speed]\n\t"
                   "fcomps %[zero]\n\t"
                   "fnstsw %%ax\n\t"
                   "testw $0x4100, %%ax\n\t"
                   "jnz 1f\n\t"
                   "flds %[gap]\n\t"
                   "fcomps %[zero]\n\t"
                   "fnstsw %%ax\n\t"
                   "testb $5, %%ah\n\t"
                   "jnp 2f\n"
                   "1:\n\t"
                   "flds %[speed]\n\t"
                   "fcomps %[zero]\n\t"
                   "fnstsw %%ax\n\t"
                   "testb $5, %%ah\n\t"
                   "jp 3f\n\t"
                   "flds %[gap]\n\t"
                   "fcomps %[zero]\n\t"
                   "fnstsw %%ax\n\t"
                   "testw $0x4100, %%ax\n\t"
                   "jnz 3f\n"
                   "2:\n\t"
                   "fld %%st(0)\n\t"
                   "faddp\n\t"
                   "fsts %[rounded]\n"
                   "3:"
                   : "=t"(correction), [rounded] "=m"(rounded)
                   : [speed] "m"(speed), [gap] "m"(gap), [zero] "m"(zero)
                   : "eax", "cc", "st(1)");
  return correction;
}

float magnitude_bits(float value) {
  return __builtin_bit_cast(float,
                            __builtin_bit_cast(Word, value) & 0x7fffffffu);
}

// Both gain bounds use ordered FCOMP tests. After the upper comparison, the
// lower-bound path loads the rounded gain before testing 1.0 against it.
#define STOP_CLAMP_GAIN(MAXIMUM)                                               \
  "flds " MAXIMUM "\n\t"                                                       \
  "fcomps %[gain]\n\t"                                                         \
  "fnstsw %%ax\n\t"                                                            \
  "testb $5, %%ah\n\t"                                                         \
  "jp 1f\n\t"                                                                  \
  "flds " MAXIMUM "\n\t"                                                       \
  "jmp 2f\n"                                                                   \
  "1:\n\t"                                                                     \
  "flds %[gain]\n\t"                                                           \
  "flds %[one]\n\t"                                                            \
  "fcomps %[gain]\n\t"                                                         \
  "fnstsw %%ax\n\t"                                                            \
  "testw $0x4100, %%ax\n\t"                                                    \
  "jnz 2f\n\t"                                                                 \
  "fstp %%st(0)\n\t"                                                           \
  "flds %[one]\n"                                                              \
  "2:\n\t"

[[gnu::always_inline]] inline long double
apply_stop_gains(long double correction, const float &rounded, float &gap) {
  const auto abs_correction = magnitude_bits(rounded);
  const auto abs_gap = magnitude_bits(gap);
  float gain;
  // Discard the live correction for nonselected models. Use its rounded
  // copy, and round the adjusted gap before the final speed calculation.
  __asm__ volatile(
      "fstp %%st(0)\n\t"
      "flds %[abs_correction]\n\t"
      "fmuls %[correction_weight]\n\t"
      "flds %[abs_gap]\n\t"
      "fmuls %[gap_weight]\n\t"
      "faddp\n\t"
      "fstps %[gain]\n\t" STOP_CLAMP_GAIN(
          "%[gap_maximum]") "fmuls %[gap]\n\t"
                            "fstps %[gap]\n\t"
                            "flds %[abs_correction]\n\t"
                            "fmuls %[correction_weight]\n\t"
                            "fstps %[gain]\n\t" STOP_CLAMP_GAIN(
                                "%[correction_maximum]") "fmuls %[rounded]"
      : "+t"(correction), [gap] "+m"(gap), [gain] "=m"(gain)
      : [rounded] "m"(rounded), [abs_correction] "m"(abs_correction),
        [abs_gap] "m"(abs_gap), [one] "m"(one), [gap_maximum] "m"(gap_maximum),
        [gap_weight] "m"(gap_weight),
        [correction_maximum] "m"(correction_maximum),
        [correction_weight] "m"(correction_weight)
      : "eax", "cc", "st(1)");
  return correction;
}
#undef STOP_CLAMP_GAIN

void __thiscall stop_speed_00527bd0(Byte *, Byte *car, Byte *out) {
  const auto reference = field<Word>(car, 0x1b54);
  const auto position = field<Word>(car, 0x186a);
  float gap, rounded;
  binding_store_float(&gap, stop_pair_wrap(position, reference));

  const auto &speed = field<float>(car, 0x1872);
  auto correction = initial_stop_correction(speed, gap, rounded);
  if (car != static_cast<void *const volatile &>(
                 nr::physics::selected_model_00760b38)) {
    correction = apply_stop_gains(correction, rounded, gap);
  }

  // The last speed read must precede the output store, even when they alias.
  // FSTP writes one binary32 and consumes the result; nothing is returned in
  // ST0.
  __asm__ volatile(
      "fmuls %[correction_scale]\n\t"
      "flds %[gap]\n\t"
      "fmuls %[gap_scale]\n\t"
      "faddp\n\t"
      "fmuls %[adjustment_scale]\n\t"
      "fadds %[speed]\n\t"
      "fstps %[out]"
      : [out] "=m"(*reinterpret_cast<X87FloatBytes *>(out))
      : "t"(correction), [gap] "m"(gap), [speed] "m"(speed),
        [correction_scale] "m"(correction_scale), [gap_scale] "m"(gap_scale),
        [adjustment_scale] "m"(adjustment_scale)
      : "st", "st(1)");
}

__declspec(naked) Byte __thiscall false_00529730(Byte *) {
  __asm__ volatile("xorb %al, %al; retl");
}
long double __thiscall zero_00529740(Byte *, Word) {
  return binding_load_float(zero);
}
long double __thiscall stop_limit_00529750(Byte *, Word) {
  return binding_load_float(stop_limit);
}
Byte *__thiscall stop_path_00527d70(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}
Byte *__thiscall stop_path_00527d80(Byte *, Byte *car) {
  return field<Byte *>(car, 0x13bb);
}
Word __thiscall stop_kind_005296d0(Byte *, Word) { return 3; }
__declspec(naked) Byte __thiscall false_005296e0(Byte *, Word) {
  __asm__ volatile("xorb %al, %al; retl $4");
}
Word __thiscall identity_005296f0(Byte *, Word value) { return value; }
Word __thiscall identity_00529700(Byte *, Word value) { return value; }
Word __thiscall identity_00529710(Byte *, Word value) { return value; }
Word __thiscall identity_00529720(Byte *, Word value) { return value; }

NR2003_PIT_STALL_ENTRY(begin_pit_stall_00527d90,
                       "_nr2003_main_finish_pit_stall")

#define STOP_METHODS_AFTER_ENTRY                                               \
  reinterpret_cast<Word>(&no_action_005296b0),                                 \
      reinterpret_cast<Word>(&zero_005296c0),                                  \
      reinterpret_cast<Word>(&forward_00526740),                               \
      reinterpret_cast<Word>(&forward_00526770),                               \
      reinterpret_cast<Word>(&forward_00526800),                               \
      reinterpret_cast<Word>(&stop_lateral_00527b60),                          \
      reinterpret_cast<Word>(&zero_00527b70),                                  \
      reinterpret_cast<Word>(&zero_00527b80),                                  \
      reinterpret_cast<Word>(&no_action_00527b90),                             \
      reinterpret_cast<Word>(&stop_lateral_limits_00527ba0),                   \
      reinterpret_cast<Word>(&stop_speed_00527bd0),                            \
      reinterpret_cast<Word>(&false_00529730),                                 \
      reinterpret_cast<Word>(&zero_00529740),                                  \
      reinterpret_cast<Word>(&forward_005268c0),                               \
      reinterpret_cast<Word>(&forward_005268f0),                               \
      reinterpret_cast<Word>(&forward_00526910),                               \
      reinterpret_cast<Word>(&stop_limit_00529750),                            \
      reinterpret_cast<Word>(&forward_00526930),                               \
      reinterpret_cast<Word>(&stop_path_00527d70),                             \
      reinterpret_cast<Word>(&stop_path_00527d80),                             \
      reinterpret_cast<Word>(&stop_kind_005296d0),                             \
      reinterpret_cast<Word>(&false_005296e0),                                 \
      reinterpret_cast<Word>(&identity_005296f0),                              \
      reinterpret_cast<Word>(&identity_00529700),                              \
      reinterpret_cast<Word>(&identity_00529710),                              \
      reinterpret_cast<Word>(&identity_00529720), 0,

const Word vehicle_control_stop_methods_006f4ab0[28] = {
    reinterpret_cast<Word>(&begin_stop_00527b20), STOP_METHODS_AFTER_ENTRY};
const Word vehicle_control_pit_stall_methods_006f4b20[28] = {
    reinterpret_cast<Word>(&begin_pit_stall_00527d90),
    STOP_METHODS_AFTER_ENTRY};
#undef STOP_METHODS_AFTER_ENTRY

char vehicle_control_stop_name_0074bb64[] = "Stop";
char vehicle_control_pit_stall_name_0074bb6c[] = "PitStall";
} // namespace

// Main CRT slot 2253: 005260E0 tail-jumps to the publication at 005260F0.
void __cdecl cpp_initializer_005260e0() {
  auto *const stop = vehicle_control_stop_00bd78f8;
  field<char *>(stop, 4) = vehicle_control_stop_name_0074bb64;
  field<Word>(stop, 8) = 0;
  field<const Word *>(stop) = vehicle_control_stop_methods_006f4ab0;
}

// Main CRT slot 2254: 00526110 tail-jumps to the publication at 00526120.
void __cdecl cpp_initializer_00526110() {
  auto *const pit_stall = main_zero_state_00761000 + (0x00bd7924 - 0x00761000);
  field<char *>(pit_stall, 4) = vehicle_control_pit_stall_name_0074bb6c;
  field<Word>(pit_stall, 8) = 1;
  field<const Word *>(pit_stall) = vehicle_control_pit_stall_methods_006f4b20;
}
} // namespace nr2003::core
