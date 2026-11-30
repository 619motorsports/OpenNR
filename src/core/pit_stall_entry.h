#pragma once

#include "x87_trig.h"
#include <cstdint>

namespace nr2003::core {
struct PitStallOutputs {
  volatile std::uint32_t position;
  volatile float lateral;
  volatile float heading;
};
static_assert(sizeof(PitStallOutputs) == 12);

namespace pit_stall_detail {
template <class T> struct [[gnu::packed, gnu::may_alias]] Cell {
  T value;
};

template <class T> volatile T &field(std::uint8_t *car, std::uint32_t offset) {
  return reinterpret_cast<volatile Cell<T> *>(car + offset)->value;
}

[[gnu::always_inline]] inline long double wrap_heading(long double heading) {
  constexpr double upper = __builtin_bit_cast(double, 0x400921fb54441c5full);
  constexpr double lower = -upper;
  constexpr float turn = __builtin_bit_cast(float, 0x40c90fdbu);
  __asm__ volatile(
      "fcoml %[upper]; fnstsw %%ax; testw $0x4100, %%ax; jnz 2f\n\t"
      "1: fsubs %[turn]; fcoml %[upper]; fnstsw %%ax; testw $0x4100, %%ax; jz "
      "1b; jmp 4f\n\t"
      "2: fcoml %[lower]; fnstsw %%ax; testb $5, %%ah; jp 4f\n\t"
      "3: fadds %[turn]; fcoml %[lower]; fnstsw %%ax; testb $5, %%ah; jnp "
      "3b\n\t"
      "4:"
      : "+t"(heading)
      : [upper] "m"(upper), [lower] "m"(lower), [turn] "m"(turn)
      : "ax", "cc");
  return heading;
}
} // namespace pit_stall_detail

// Main 00527D90 / Server 005278A0, after the slot 0x14 call.
template <class LaneFlag, class RandomDraw>
[[gnu::always_inline]] inline void
finish_pit_stall(std::uint8_t *car, const PitStallOutputs *outputs,
                 float *argument_home, std::uint8_t *const volatile *path_rows,
                 LaneFlag lane_flag, RandomDraw draw) {
  using pit_stall_detail::field;
  using Byte = std::uint8_t;
  using Word = std::uint32_t;
  constexpr float zero = 0.0f;
  constexpr float heading_scale = __builtin_bit_cast(float, 0x3e860a8bu);
  constexpr double lateral_center = 0.5;

  auto &heading_offset = *static_cast<volatile float *>(argument_home);
  const auto pending = field<Byte>(car, 0x1b60);
  heading_offset = zero;
  auto lateral = binding_load_float(zero);
  if (pending) {
    Byte *lane;
    __asm__ volatile("movl %1, %0; fstp %%st(0)"
                     : "=r"(lane)
                     : "m"(field<Byte *>(car, 0x21e8)), "t"(lateral)
                     : "st");
    const auto inside = lane_flag(lane);
    heading_offset = 0.25f;
    if (!inside)
      heading_offset = 0.75f;
    const auto first = binding_subtract_float(draw(0), heading_offset);
    binding_store_float(argument_home,
                        binding_multiply_float(first, heading_scale));
    lateral = draw(0);
    __asm__ volatile("fsubl %1" : "+t"(lateral) : "m"(lateral_center));
    field<Byte>(car, 0x1b60) = 0;
  }

  auto *const lane = field<Byte *>(car, 0x21e8);
  lateral = binding_add_float(lateral, outputs->lateral);
  const auto index = field<Word>(lane, 0);
  const auto position = outputs->position;
  auto *const path = path_rows[index];
  field<Word>(car, 0x1b54) = position;
  binding_store_float(car + 0x1b50, lateral);
  const auto direction_y = binding_load_float(field<float>(car, 0x1c2a));
  const auto direction_x = binding_load_float(field<float>(car, 0x1c26));
  auto heading = binding_atan(direction_y, direction_x);
  field<Byte *>(car, 0x13bb) = path;
  heading = binding_add_float(heading, heading_offset);
  heading = binding_add_float(heading, outputs->heading);
  binding_store_float(car + 0x1b58, pit_stall_detail::wrap_heading(heading));
}
} // namespace nr2003::core

// Keep the three virtual output slots and the reused car argument in their
// native stack positions.
#define NR2003_PIT_STALL_ENTRY(ENTRY, FINISH_ASM)                              \
  __declspec(naked) void __thiscall ENTRY(std::uint8_t *, std::uint8_t *) {    \
    __asm__ volatile("subl $12, %esp\n\t"                                      \
                     "leal 8(%esp), %edx\n\t"                                  \
                     "pushl %esi\n\t"                                          \
                     "movl 20(%esp), %esi\n\t"                                 \
                     "pushl %edx\n\t"                                          \
                     "leal 12(%esp), %edx\n\t"                                 \
                     "movl 0x13a3(%esi), %ecx\n\t"                             \
                     "pushl %edx\n\t"                                          \
                     "leal 12(%esp), %edx\n\t"                                 \
                     "movl (%ecx), %eax\n\t"                                   \
                     "pushl %edx\n\t"                                          \
                     "pushl %esi\n\t"                                          \
                     "calll *0x14(%eax)\n\t"                                   \
                     "leal 20(%esp), %eax\n\t"                                 \
                     "leal 4(%esp), %edx\n\t"                                  \
                     "pushl %eax\n\t"                                          \
                     "pushl %edx\n\t"                                          \
                     "pushl %esi\n\t"                                          \
                     "calll " FINISH_ASM "\n\t"                                \
                     "addl $12, %esp\n\t"                                      \
                     "popl %esi\n\t"                                           \
                     "addl $12, %esp\n\t"                                      \
                     "retl $4");                                               \
  }
