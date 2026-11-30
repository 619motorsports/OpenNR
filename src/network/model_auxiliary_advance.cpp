#include "communication.h"
#include "core/game_background.h"
#include "core/game_server_frame_decode.h"
#include "core/game_server_session_step.h"
#include "core/game_server_track_initialize.h"
#include "core/race_crash_providers.h"
#include "core/task_scheduler.h"
#include "model_auxiliary_math.h"

#if !defined(NR2003_EXTENDED_X87)
#error The auxiliary advance path requires the extended x87 rule.
#endif
#pragma STDC FENV_ACCESS ON
static_assert(__LDBL_MANT_DIG__ == 64);

#if defined(NR2003_SERVER_AUXILIARY)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
bool __cdecl in_server_005f83a0();
void *__fastcall reset_model_aux_0059f5a0(void *);
void __cdecl write_track_position_005f53e0(void *, const void *);
std::uint32_t __cdecl set_track_velocity_005f55d0(std::uint32_t, const void *,
                                                const void *);
} // namespace nr2003::server
#endif

namespace nr2003::network::auxiliary_detail {
namespace {
using Byte = std::uint8_t;
using Word = std::uint32_t;
using namespace auxiliary_fp;
using core::set_track_velocity_005f5ac0;
using core::write_track_quaternion_005f5a60;

Word address(const void *base) {
  return reinterpret_cast<std::uintptr_t>(base);
}
volatile Word &word(void *base, unsigned offset) {
  return field<Word>(base, offset)->value;
}
volatile Byte &byte(void *base, unsigned offset) {
  return field<Byte>(base, offset)->value;
}

#if defined(NR2003_SERVER_AUXILIARY)
constexpr Byte *server_cell(Word original) {
  return server::server_zero_state_00760000 + (original - 0x00760000);
}
Word selected_model() { return word(server_cell(0x00c05996), 0); } // 0055A610
bool in_physics_thread() { return server::in_server_005f83a0(); }
bool model_updated(Word index) {
  return byte(server_cell(0x00acbaa0 + index * 0x2214u), 0x59b) != 0;
} // 004F5480
void reset_auxiliary(Byte *frame) { server::reset_model_aux_0059f5a0(frame); }
void forward_position(Byte *frame, const float *vector) {
  server::write_track_position_005f53e0(frame, vector);
}
#else
Word selected_model() {
  return static_cast<Word>(core::selected_server_model_0055ab00());
}
bool in_physics_thread() { return core::in_server_005f8890(); }
bool model_updated(Word index) {
  return byte(nr::physics::get_model_record_004f5970(index), 0x59b) != 0;
}
void reset_auxiliary(Byte *frame) {
  nr::physics::initialize_model_aux_0059fa90(frame);
}
void forward_position(Byte *frame, const float *vector) {
  core::forward_track_position_005f5a30(frame, vector);
}
#endif

void copy_frame_words(void *destination, const void *source) {
  auto *output = static_cast<volatile std::uint32_t *>(destination);
  auto *input = static_cast<const volatile std::uint32_t *>(source);
  for (unsigned i = 0; i < 38; ++i)
    output[i] = input[i];
}

// Main 005A02B0..005A0382 / Server 0059FDC0..0059FE92.
// Call these entries from another TU without LTO so all four stack homes exist.
__forceinline Word capture_crash_frame(Byte *self, const volatile Word *homes) {
  const auto mode = homes[3];
  if (word(self, 0x328) != mode) {
    using Callback = void(__thiscall *)(void *, Word);
    const auto index = homes[0];
    const auto table = word(self, 0);
    const auto method = word(reinterpret_cast<void *>(table), 4);
    reinterpret_cast<Callback>(method)(self, index);
  }

  const auto *frame = reinterpret_cast<const Byte *>(homes[1]);
  word(self, 0xc4) = 0;
  word(self, 0xc8) = 0;
  word(self, 0xb4) = 0;
  word(self, 0xb8) = 0;
  word(self, 0xbc) = 0;
  word(self, 0x9c) = field<Word>(frame, 0x0c)->value;
  word(self, 0xa0) = field<Word>(frame, 0x10)->value;
  word(self, 0xa4) = field<Word>(frame, 0x14)->value;
  word(self, 0xa8) = field<Word>(frame, 0x8c)->value;
  word(self, 0xac) = field<Word>(frame, 0x90)->value;
  word(self, 0xb0) = field<Word>(frame, 0x94)->value;

  auto *output = self + 4;
  unsigned count = 38;
  const auto tick = homes[2];
  __asm__ volatile("rep movsl"
                   : "+D"(output), "+S"(frame), "+c"(count)
                   :
                   : "memory");

  // The x87 product stays extended across the tick write.
  __asm__ volatile("flds %3; fsubs %4; fmuls %5; movl %2, %0; fstps %1"
                   : "=m"(word(self, 0x314)),
                     "=m"(field<float>(self, 0xc0)->value)
                   : "r"(tick), "m"(field<float>(self, 0x0c)->value),
                     "m"(field<float>(self, 0x24)->value),
                     "m"(field<float>(self, 0x30)->value)
                   : "st", "memory");
  word(self, 0x318) = count10_005cebb0(tick - 36u);
  const auto flags = word(self, 0x324);
  word(self, 0x328) = mode;
  const auto updated = flags | 0x27u;
  word(self, 0x324) = updated;
  return updated;
}

void add_vector(float *output, const void *left, const void *right) {
  const auto x = add_float(read_float(left), right);
  const auto y = add_float(read_float(left, 4), right, 4);
  const auto z = add_float(read_float(left, 8), right, 8);
  store_float(output, 0, x);
  store_float(output, 4, y);
  store_float(output, 8, z);
}

void scale_vector(float *output, const void *vector,
                  const volatile Word &factor) {
  for (unsigned offset = 0; offset != 12; offset += 4) {
    store_float(output, offset,
                multiply_float(read_float(&factor), vector, offset));
  }
}

void orientation(Byte *output, Byte *quaternion, Byte *angular,
                 const volatile Word &elapsed, float *vector, float *derivative,
                 float *integrated) {
  const auto half_step = read_float(&elapsed) * 0.5L;
  for (unsigned offset = 0; offset != 12; offset += 4) {
    store_float(vector, offset, multiply_float(half_step, angular, offset));
  }
  auxiliary_quaternion_delta_005f7150(derivative, quaternion, vector);
  for (unsigned offset = 0; offset != 16; offset += 4) {
    store_float(integrated, offset,
                add_float(read_float(derivative, offset), quaternion, offset));
  }
  normalize_auxiliary_quaternion_005f6ff0(integrated);
  write_track_quaternion_005f5a60(output, integrated);
}

void correct_height(Byte *auxiliary, Byte *frame, float *first, float *second,
                    volatile Word &tick, volatile Word &step,
                    bool final_frame) {
  const auto height = subtract_float(read_float(frame, 8), frame, 0x20);
  if (final_frame) {
    step = address(second);
    tick = address(frame);
  } else {
    tick = address(second);
  }
  const auto excess =
      subtract_from_float(multiply_float(height, frame, 0x2c), auxiliary, 0xc0);
  for (unsigned offset = 0; offset != 12; offset += 4) {
    store_float(second, offset, multiply_float(excess, frame, 0x24 + offset));
  }
  add_vector(first, frame, second);
  forward_position(frame, first);
}

// Main 005A0B60 / Server 005A0670 reuse the tick and step slots for scratch.
void advance(Byte *auxiliary, volatile Word &tick, volatile Word &step) {
  float first[3], second[3], derivative[4], integrated[4];
  if ((byte(auxiliary, 0x324) & 1u) == 0) {
    word(auxiliary, 0x268) = 0;
    return;
  }
  const auto distance = difference10_005ceb90(tick, word(auxiliary, 0x314));
  const auto initial_flags = word(auxiliary, 0x324);
  if ((initial_flags & 0x20u) != 0) {
    const auto selected = selected_model();
    if (word(auxiliary, 0x270) == selected) {
      if ((byte(auxiliary, 0x324) & 0x10u) == 0) {
        copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 4);
        word(auxiliary, 0x324) = word(auxiliary, 0x324) | 0x10u;
      } else
        copy_frame_words(auxiliary + 0xcc, auxiliary + 0x164);
      if (distance == 0) {
        word(auxiliary, 0x278) = 0x3f800000u;
        copy_frame_words(auxiliary + 0x164, auxiliary + 4);
        word(auxiliary, 0x268) = 0;
        return;
      }
      if (distance >= -36 && distance <= 36) {
        const auto elapsed = multiply_float(distance, &step);
        step = address(first);
        store_float(&tick, 0, elapsed);
        scale_vector(first, auxiliary + 0x9c, tick);
        add_vector(first, auxiliary + 4, first);
        forward_position(auxiliary + 0x164, first);
        orientation(auxiliary + 0x164, auxiliary + 0x80, auxiliary + 0xa8, tick,
                    first, derivative, integrated);
        set_track_velocity_005f5ac0(
            reinterpret_cast<std::uintptr_t>(auxiliary + 0x164),
            auxiliary + 0x9c, auxiliary + 0xa8);
        word(auxiliary, 0x278) = 0x3f800000u;
        word(auxiliary, 0x268) = 0;
        return;
      }
    } else if (in_physics_thread() && model_updated(word(auxiliary, 0x270)) &&
               distance == 0) {
      const auto flags = word(auxiliary, 0x324);
      if ((flags & 8u) != 0) {
        if ((flags & 0x10u) == 0) {
          copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x164);
          word(auxiliary, 0x324) = word(auxiliary, 0x324) | 0x10u;
        } else if (word(auxiliary, 0x268) == 0)
          copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x164);
      }
      const auto copied_flags = word(auxiliary, 0x324);
      copy_frame_words(auxiliary + 0x164, auxiliary + 4);
      word(auxiliary, 0x324) = copied_flags | 8u;
      word(auxiliary, 0x278) = 0x3f800000u;
      word(auxiliary, 0x268) = 0;
      return;
    }
    reset_auxiliary(auxiliary);
    word(auxiliary, 0x278) = 0x3f800000u;
    word(auxiliary, 0x268) = 0;
    return;
  }
  if (distance < -36 || distance > 36) {
    reset_auxiliary(auxiliary);
    word(auxiliary, 0x268) = 0;
    return;
  }
  if ((initial_flags & 4u) != 0) {
    if ((initial_flags & 8u) != 0) {
      const auto separation =
          difference10_005ceb90(word(auxiliary, 0x314), word(auxiliary, 0x318));
      const auto limit = word(auxiliary, 0x320);
      if (separation > static_cast<std::int32_t>(limit))
        word(auxiliary, 0x31c) = 0;
      else
        word(auxiliary, 0x31c) = word(auxiliary, 0x31c) + 1u;
      if ((byte(auxiliary, 0x324) & 0x10u) == 0) {
        copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x27c);
        word(auxiliary, 0x324) = word(auxiliary, 0x324) | 0x10u;
      } else {
        const auto age = word(auxiliary, 0x31c);
        if (age == 0 || static_cast<std::int32_t>(age) >
                            static_cast<std::int32_t>(
                                limit + static_cast<std::uint32_t>(distance))) {
          copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x27c);
          using Callback = void(__thiscall *)(void *, std::uint32_t);
          const auto index = word(auxiliary, 0x270);
          const auto table = word(auxiliary, 0);
          const auto method = word(reinterpret_cast<void *>(table), 0);
          reinterpret_cast<Callback>(method)(auxiliary, index);
        } else if (word(auxiliary, 0x268) == 0)
          copy_auxiliary_frame_005f6070(auxiliary + 0xcc, auxiliary + 0x164);
      }
    }
    if (distance == 0)
      copy_frame_words(auxiliary + 0x27c, auxiliary + 4);
    else {
      const auto ticks = static_cast<long double>(distance);
      const auto acceleration =
          multiply_float(add_float(0.5L * ticks, auxiliary, 0xc4), &step);
      store_float(&tick, 0, multiply_float(ticks, &step));
      for (unsigned offset = 0; offset != 12; offset += 4) {
        store_float(second, offset,
                    multiply_float(acceleration, auxiliary, 0xb4 + offset));
      }
      add_vector(first, auxiliary + 0x9c, second);
      scale_vector(first, first, tick);
      add_vector(first, auxiliary + 4, first);
      forward_position(auxiliary + 0x27c, first);
      orientation(auxiliary + 0x27c, auxiliary + 0x80, auxiliary + 0xa8, tick,
                  first, derivative, integrated);
    }
    set_track_velocity_005f5ac0(
        reinterpret_cast<std::uintptr_t>(auxiliary + 0x27c), auxiliary + 0x9c,
        auxiliary + 0xa8);
    correct_height(auxiliary, auxiliary + 0x27c, first, second, tick, step,
                   false);
    const auto age = word(auxiliary, 0x31c);
    if (age == 0 ||
        static_cast<std::int32_t>(age) >
            static_cast<std::int32_t>(word(auxiliary, 0x320) +
                                      static_cast<std::uint32_t>(distance)))
      copy_frame_words(auxiliary + 0x164, auxiliary + 0x27c);
    else {
      scale_vector(first, auxiliary + 0xd8, step);
      add_vector(first, auxiliary + 0xcc, first);
      forward_position(auxiliary + 0x164, first);
      orientation(auxiliary + 0x164, auxiliary + 0x148, auxiliary + 0x158, step,
                  first, derivative, integrated);
      set_track_velocity_005f5ac0(
          reinterpret_cast<std::uintptr_t>(auxiliary + 0x164), auxiliary + 0xd8,
          auxiliary + 0x158);
      correct_height(auxiliary, auxiliary + 0x164, first, second, tick, step,
                     true);
    }
    word(auxiliary, 0x324) = word(auxiliary, 0x324) | 8u;
  }
  if (distance <= 1) {
    word(auxiliary, 0x268) = 0;
    word(auxiliary, 0x278) = 0x3f000000u;
    return;
  }
  word(auxiliary, 0x268) = 0;
  const volatile float scaled =
      static_cast<float>(static_cast<long double>(distance) * 4.0L);
  const auto bits = field<Word>(&scaled)->value;
  const auto half = static_cast<long double>(scaled) * 0.5L;
  const auto seed_bits = (0xbe7ffffdu - bits) >> 1;
  const auto seed =
      static_cast<long double>(__builtin_bit_cast(float, seed_bits));
  const auto first_pass = (1.5L - (seed * seed) * half) * seed;
  const auto second_pass =
      (1.5L - (first_pass * first_pass) * half) * first_pass;
  store_float(auxiliary, 0x278, second_pass);
}
} // namespace
} // namespace nr2003::network::auxiliary_detail

namespace nr2003::network {
namespace {
const float snapshot_orientation_cutoff = 1.0f; // Main 006E97D8 / Server 006E87D8.
}

#if defined(NR2003_SERVER_AUXILIARY)
#define SNAPSHOT_ORIENTATION interpolate_auxiliary_orientation_005f6e00
#define SNAPSHOT_TRANSFORM transform_auxiliary_snapshot_005f5720
// 005F5540 is an unconditional tail jump to the Server position writer.
#define SNAPSHOT_POSITION nr2003::server::write_track_position_005f53e0
#define SNAPSHOT_VELOCITY nr2003::server::set_track_velocity_005f55d0
#else
#define SNAPSHOT_ORIENTATION interpolate_auxiliary_orientation_005f72f0
#define SNAPSHOT_TRANSFORM transform_auxiliary_snapshot_005f5c10
#define SNAPSHOT_POSITION nr2003::core::forward_track_position_005f5a30
#define SNAPSHOT_VELOCITY nr2003::core::set_track_velocity_005f5ac0
#endif

// Main 005F72F0..005F7493 / Server 005F6E00..005F6FA3.
// Keep the scalar difference and the selected products on the x87 stack;
// spilling them along with the neighboring vector components changes results.
__declspec(naked) void *__cdecl
SNAPSHOT_ORIENTATION(void *, float, const void *, const void *) {
  __asm {
    sub esp, 38h
    mov edx, dword ptr [esp + 48h]
    push esi
    mov esi, dword ptr [esp + 48h]
    fld dword ptr [edx]
    fsub dword ptr [esi]
    fstp dword ptr [esp + 8]
    fld dword ptr [edx + 4]
    fsub dword ptr [esi + 4]
    fstp dword ptr [esp + 0ch]
    fld dword ptr [edx + 8]
    fsub dword ptr [esi + 8]
    fstp dword ptr [esp + 10h]
    fld dword ptr [edx + 0ch]
    fsub dword ptr [esi + 0ch]
    fld dword ptr [esp + 10h]
    fmul dword ptr [esp + 10h]
    fld dword ptr [esp + 0ch]
    fmul dword ptr [esp + 0ch]
    faddp st(1), st(0)
    fld dword ptr [esp + 8]
    fmul dword ptr [esp + 8]
    faddp st(1), st(0)
    fld st(1)
    fmul st(0), st(2)
    faddp st(1), st(0)
    fcomp dword ptr [snapshot_orientation_cutoff]
    fnstsw ax
    // C0 is set for both less-than and unordered.
    and eax, 100h
    jne orientation_difference

    lea eax, [esp + 8]
    push ebx
    fstp st(0)
    mov dword ptr [esp + 8], eax
    mov eax, dword ptr [esp + 8]
    mov ebx, dword ptr [esp + 50h]
    mov ecx, dword ptr [esp + 4ch]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 4]
    fadd dword ptr [ecx + 4]
    fld dword ptr [ebx + 8]
    fadd dword ptr [ecx + 8]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]
    fld dword ptr [edx + 0ch]
    fadd dword ptr [esi + 0ch]
    pop ebx

  orientation_difference:
    fld dword ptr [edx + 0ch]
    fld dword ptr [esp + 8]
    fmul st(0), st(1)
    lea ecx, [esp + 20h]
    push ecx
    push esi
    fstp dword ptr [esp + 1ch]
    fld dword ptr [esp + 14h]
    fmul st(0), st(1)
    fstp dword ptr [esp + 20h]
    fld dword ptr [esp + 18h]
    fmul st(0), st(1)
    fstp dword ptr [esp + 24h]
    fstp st(0)
    fld st(0)
    fmul dword ptr [edx]
    fstp dword ptr [esp + 28h]
    fld st(0)
    fmul dword ptr [edx + 4]
    fstp dword ptr [esp + 2ch]
    fmul dword ptr [edx + 8]
    fld dword ptr [esp + 1ch]
    fsub dword ptr [esp + 28h]
    fld dword ptr [esp + 20h]
    fsub dword ptr [esp + 2ch]
    fstp dword ptr [esp + 20h]
    fld dword ptr [esp + 24h]
    fsub st(0), st(2)
    fstp dword ptr [esp + 24h]
    fld dword ptr [esp + 14h]
    fmul dword ptr [edx]
    fld dword ptr [esp + 10h]
    fmul dword ptr [edx + 4]
    fsubp st(1), st(0)
    fstp dword ptr [esp + 30h]
    fld dword ptr [esp + 18h]
    fmul dword ptr [edx + 4]
    fld dword ptr [esp + 14h]
    fmul dword ptr [edx + 8]
    fsubp st(1), st(0)
    fld dword ptr [esp + 10h]
    fmul dword ptr [edx + 8]
    fld dword ptr [esp + 18h]
    fmul dword ptr [edx]
    lea edx, [esp + 34h]
    push edx
    fsubp st(1), st(0)
    fstp dword ptr [esp + 30h]
    fxch st(1)
    fsub st(0), st(1)
    fstp st(2)
    fstp st(0)
    fld dword ptr [esp + 24h]
    fsub dword ptr [esp + 30h]
    fld dword ptr [esp + 28h]
    fsub dword ptr [esp + 34h]
    fstp dword ptr [esp + 28h]
    fxch st(1)
    fmul dword ptr [esp + 50h]
    fstp dword ptr [esp + 2ch]
    fmul dword ptr [esp + 50h]
    fstp dword ptr [esp + 30h]
    fld dword ptr [esp + 28h]
    fmul dword ptr [esp + 50h]
    fstp dword ptr [esp + 34h]
    call auxiliary_quaternion_delta_005f7150

    fld dword ptr [esp + 38h]
    fadd dword ptr [esi]
    mov eax, dword ptr [esp + 4ch]
    fstp dword ptr [eax]
    fld dword ptr [esp + 3ch]
    fadd dword ptr [esi + 4]
    fstp dword ptr [eax + 4]
    fld dword ptr [esp + 40h]
    fadd dword ptr [esi + 8]
    fstp dword ptr [eax + 8]
    fld dword ptr [esp + 44h]
    fadd dword ptr [esi + 0ch]
    fstp dword ptr [eax + 0ch]
    // The native normalizer leaves its input pointer in EAX; the recovered
    // void provider need not preserve that register.
    mov esi, eax
    push eax
    call normalize_auxiliary_quaternion_005f6ff0
    mov eax, esi
    add esp, 10h
    pop esi
    add esp, 38h
    ret
  }
}

// Main 005F5C10..005F5CD1 / Server 005F5720..005F57E1.
// Retain the physical fourth argument home and the final velocity writer's EAX.
__declspec(naked) std::uint32_t __cdecl
SNAPSHOT_TRANSFORM(void *, float, const void *, const void *) {
  __asm {
    sub esp, 20h
    push ebx
    push esi
    mov esi, dword ptr [esp + 38h]
    push edi
    mov edi, dword ptr [esp + 38h]
    lea eax, [esp + 10h]
    fld dword ptr [esi]
    fsub dword ptr [edi]
    fld dword ptr [esi + 4]
    fsub dword ptr [edi + 4]
    fld dword ptr [esi + 8]
    fsub dword ptr [edi + 8]
    lea ecx, [esp + 10h]
    mov dword ptr [esp + 3ch], eax
    mov dword ptr [esp + 0ch], ecx
    fstp dword ptr [esp + 18h]
    fxch st(1)
    fmul dword ptr [esp + 34h]
    fstp dword ptr [esp + 10h]
    fmul dword ptr [esp + 34h]
    fstp dword ptr [esp + 14h]
    fld dword ptr [esp + 18h]
    fmul dword ptr [esp + 34h]
    fstp dword ptr [esp + 18h]
    mov eax, dword ptr [esp + 0ch]
    mov ebx, dword ptr [esp + 38h]
    mov ecx, dword ptr [esp + 3ch]
    fld dword ptr [ebx]
    fadd dword ptr [ecx]
    fld dword ptr [ebx + 4]
    fadd dword ptr [ecx + 4]
    fld dword ptr [ebx + 8]
    fadd dword ptr [ecx + 8]
    fxch st(2)
    fstp dword ptr [eax]
    fstp dword ptr [eax + 4]
    fstp dword ptr [eax + 8]

    mov ebx, dword ptr [esp + 30h]
    lea edx, [esp + 10h]
    push edx
    push ebx
    call SNAPSHOT_POSITION
    mov ecx, dword ptr [esp + 3ch]
    lea eax, [esi + 7ch]
    add edi, 7ch
    push eax
    push edi
    lea edx, [esp + 2ch]
    push ecx
    push edx
    call SNAPSHOT_ORIENTATION
    lea eax, [esp + 34h]
    push eax
    push ebx
    call nr2003::core::write_track_quaternion_005f5a60
    lea ecx, [esi + 8ch]
    add esi, 0ch
    push ecx
    push esi
    push ebx
    call SNAPSHOT_VELOCITY
    add esp, 2ch
    pop edi
    pop esi
    pop ebx
    add esp, 20h
    ret
  }
}

#undef SNAPSHOT_VELOCITY
#undef SNAPSHOT_POSITION
#undef SNAPSHOT_TRANSFORM
#undef SNAPSHOT_ORIENTATION
} // namespace nr2003::network

#if defined(NR2003_SERVER_AUXILIARY)
namespace nr2003::server {

__declspec(noinline)
std::uint32_t __thiscall CrashFrameAuxiliary::capture_0059fdc0(std::uint32_t,
                                                               const void *,
                                                               std::uint32_t,
                                                               std::uint32_t) {
  const auto *homes = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 8);
  return network::auxiliary_detail::capture_crash_frame(
      reinterpret_cast<std::uint8_t *>(this), homes);
}

__declspec(noinline) void __fastcall
advance_replay_auxiliary_005a0670(void *object, void *, std::uint32_t tick,
                                  std::uint32_t step) {
  network::auxiliary_detail::advance(static_cast<std::uint8_t *>(object), tick,
                                     step);
}
} // namespace nr2003::server
#else
namespace nr2003::core {

__declspec(noinline)
std::uint32_t __thiscall CrashFrameAuxiliary::capture_005a02b0(std::uint32_t,
                                                               const void *,
                                                               std::uint32_t,
                                                               std::uint32_t) {
  const auto *homes = reinterpret_cast<const volatile std::uint32_t *>(
      static_cast<const std::uint8_t *>(__builtin_frame_address(0)) + 8);
  return network::auxiliary_detail::capture_crash_frame(
      reinterpret_cast<std::uint8_t *>(this), homes);
}

__declspec(noinline) void __thiscall ServerStepAuxiliary::advance_005a0b60(
    std::uint32_t tick, std::uint32_t step) {
  network::auxiliary_detail::advance(reinterpret_cast<std::uint8_t *>(this),
                                     tick, step);
}
} // namespace nr2003::core
#endif
