#include "main_model_render_particles.h"

#if defined(NR2003_SERVER_FOREGROUND)
#include "core/session_model_geometry.h"
#else
#include "core/game_server_track_providers.h"
#include "menus/audio_buffer_layout.h"
#include "network/recording_events.h"
#include "physics/track_coordinates.h"
#include "physics/track_initialization.h"
#endif

#include <cstdint>
#include <intrin.h>

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
void __cdecl begin_controller_event_00501380(std::uint16_t);
void __cdecl append_controller_event_005014f0(std::int32_t, const void *);
void __cdecl commit_controller_event_00501550();
#define PARTICLE_EVENT_BEGIN begin_controller_event_00501380
#define PARTICLE_EVENT_APPEND append_controller_event_005014f0
#define PARTICLE_EVENT_COMMIT commit_controller_event_00501550
#define PARTICLE_EVENT_SERIALIZE record_primary_particle_event_00583ce0
#define PARTICLE_EVENT_PACK_A pack_particle_record_00584150
#define PARTICLE_EVENT_PACK_B pack_particle_record_005841a0
#define PARTICLE_EVENT_PACK_C pack_particle_record_005841e0
namespace {
constexpr auto *event_pool_count =
    server_zero_state_00760000 + (0x00d6964c - 0x00760000);
constexpr auto *event_pool_head =
    server_zero_state_00760000 + (0x00d69650 - 0x00760000);
constexpr auto *event_scratch =
    server_zero_state_00760000 + (0x00d751b8 - 0x00760000);
constexpr std::uint32_t event_position_scale = 0x42c80000u; // 006EC00C
constexpr std::uint32_t event_amount_a_bias = 0x3f000000u;  // 006E944C
constexpr std::uint32_t event_amount_bc_bias = 0x3dcccccdu; // 006E94CC
constexpr auto &event_amount_a_scale = session_five_006e9514;
} // namespace
#else
namespace nr2003::core {
extern std::uint8_t main_zero_state_00761000[0x84f000];
}
namespace nr2003::network {
#define PARTICLE_EVENT_BEGIN begin_controller_event_00501870
#define PARTICLE_EVENT_APPEND append_controller_event_005019e0
#define PARTICLE_EVENT_COMMIT commit_controller_event_00501a40
#define PARTICLE_EVENT_SERIALIZE record_primary_particle_event_005841d0
#define PARTICLE_EVENT_PACK_A pack_particle_record_00584640
#define PARTICLE_EVENT_PACK_B pack_particle_record_00584690
#define PARTICLE_EVENT_PACK_C pack_particle_record_005846d0
namespace {
constexpr auto *event_pool_count = core::track_object_count_00d6a5dc;
constexpr auto *event_pool_head = core::track_object_head_00d6a5e0;
constexpr auto *event_scratch =
    core::main_zero_state_00761000 + (0x00d76148 - 0x00761000);
constexpr auto &event_position_scale = nr::physics::track_constant_006ed00c[0];
constexpr auto &event_amount_a_bias = nr::physics::track_half_006ea44c;
constexpr auto &event_amount_bc_bias = menus::audio_fade_step_006ea4cc;
constexpr auto &event_amount_a_scale = nr::physics::track_five_006ea514;
} // namespace
#endif

namespace particle_event_detail {
using Byte = std::uint8_t;
using Word = std::uint32_t;

namespace {
typedef Word UnalignedWord __attribute__((aligned(1), may_alias));
constexpr Word amount_a_threshold =
    0x424e0000u; // Main 006F6874 / Server 006F5874.
constexpr Word amount_bc_threshold =
    0x40526666u; // Main 006F6870 / Server 006F5870.
constexpr Word amount_bc_scale =
    0x42a00000u; // Main 006EFBD8 / Server 006EEBD8.

__forceinline volatile UnalignedWord &word(volatile Byte *at) {
  return *reinterpret_cast<volatile UnalignedWord *>(at);
}

__forceinline const volatile UnalignedWord &word(const volatile Byte *at) {
  return *reinterpret_cast<const volatile UnalignedWord *>(at);
}

__forceinline std::int32_t signed_bits(Word bits) {
  return __builtin_bit_cast(std::int32_t, bits);
}

__forceinline std::int32_t wrapped_magnitude(Word bits) {
  const Word sign = 0u - (bits >> 31);
  return signed_bits((bits ^ sign) - sign);
}

// __ftol is the i386 COFF name of the legacy _ftol import. It consumes ST0.
__forceinline Word ftol_low() {
  Word low;
  __asm__ volatile("call __ftol"
                   : "=a"(low)
                   :
                   : "ecx", "edx", "cc", "memory", "st");
  return low;
}

__forceinline Word position_delta(const volatile Byte *component,
                                  const volatile Word &baseline) {
  __asm__ volatile("flds %0; fsubs %1; fmuls %2"
                   :
                   : "m"(word(component)), "m"(baseline),
                     "m"(event_position_scale)
                   : "memory", "st");
  return ftol_low();
}

// Absolute kind 32 reads the old packed word between FMUL and FTOL for X.
__forceinline void load_scaled_velocity(const volatile Byte *component) {
  __asm__ volatile("flds %0; fmuls %1"
                   :
                   : "m"(word(component)), "m"(event_position_scale)
                   : "memory", "st");
}

// X is already in ST0. Y uses the first result, not a second read of the word.
__forceinline void write_velocity(volatile Byte *packed,
                                  const volatile Byte *node, Word old) {
  const Word x = (old & ~0x0fffu) | (ftol_low() & 0x0fffu);
  word(packed) = x;
  load_scaled_velocity(node + 0x3c);
  word(packed) = (x & ~0x00fff000u) | ((ftol_low() & 0x0fffu) << 12);
  load_scaled_velocity(node + 0x40);
  packed[3] = static_cast<Byte>(ftol_low());
}

__forceinline Word packed_xy(Word old, Word x, Word y) {
  return (old & 0xff000000u) | (x & 0x0fffu) | ((y & 0x0fffu) << 12);
}

template <class Threshold, class Bias, class Scale>
__forceinline Byte pack_amount(const volatile Byte *node,
                               const Threshold &threshold, const Bias &bias,
                               const Scale &scale) {
  const auto &amount = word(node + 0x14);
  std::uint16_t status;
  __asm__ volatile("flds %1; fcomps %2; fnstsw %%ax"
                   : "=a"(status)
                   : "m"(amount), "m"(threshold)
                   : "memory", "st");
  // C0 is also set for unordered operands. Reload the field on that path.
  if ((status & 0x0100u) == 0)
    return 0xff;
  __asm__ volatile("flds %0; fsubs %1; fmuls %2"
                   :
                   : "m"(amount), "m"(bias), "m"(scale)
                   : "memory", "st");
  return static_cast<Byte>(ftol_low());
}
} // namespace

// The record and node pointers occupy cdecl stack homes in all three packers.
__declspec(noinline) void __cdecl PARTICLE_EVENT_PACK_A(volatile Byte *,
                                                        const volatile Byte *) {
  const auto *homes =
      static_cast<const volatile std::uintptr_t *>(_AddressOfReturnAddress()) +
      1;
  const auto *node = reinterpret_cast<const volatile Byte *>(homes[1]);
  __asm__ volatile("flds %0" : : "m"(word(node + 0x10)) : "memory", "st");
  const auto first = static_cast<Byte>(ftol_low());
  auto *record = reinterpret_cast<volatile Byte *>(homes[0]);
  record[1] = first;
  record[2] = pack_amount(node, amount_a_threshold, event_amount_a_bias,
                          event_amount_a_scale);
}

__declspec(noinline) void __cdecl PARTICLE_EVENT_PACK_B(volatile Byte *,
                                                        const volatile Byte *) {
  const auto *homes =
      static_cast<const volatile std::uintptr_t *>(_AddressOfReturnAddress()) +
      1;
  const auto *node = reinterpret_cast<const volatile Byte *>(homes[1]);
  auto *record = reinterpret_cast<volatile Byte *>(homes[0]);
  record[1] = node[0x18];
  record[2] = pack_amount(node, amount_bc_threshold, event_amount_bc_bias,
                          amount_bc_scale);
}

__declspec(noinline) void __cdecl PARTICLE_EVENT_PACK_C(volatile Byte *,
                                                        const volatile Byte *) {
  const auto *homes =
      static_cast<const volatile std::uintptr_t *>(_AddressOfReturnAddress()) +
      1;
  const auto *node = reinterpret_cast<const volatile Byte *>(homes[1]);
  const Word bits = word(node + 0x18);
  auto *record = reinterpret_cast<volatile Byte *>(homes[0]);
  const Byte high = node[0x1a];
  record[1] = static_cast<Byte>(((bits >> 11) & 0x1cu) | ((bits >> 6) & 3u) |
                                (high & 0xe0u));
  record[2] = pack_amount(node, amount_bc_threshold, event_amount_bc_bias,
                          amount_bc_scale);
}

namespace {
template <auto Pack>
__forceinline void call_packer(volatile Byte *output,
                               const volatile Byte *particle) {
  // The packer reads the cdecl argument slots directly, including a late read.
  __asm__ volatile("pushl %0; pushl %1; calll %c2; addl $8, %%esp"
                   :
                   : "r"(particle), "r"(output), "i"(Pack)
                   : "eax", "ecx", "edx", "cc", "memory", "st", "xmm0", "xmm1",
                     "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7");
}

__forceinline void pack_general(Word kind, volatile Byte *output,
                                const volatile Byte *particle) {
  switch (kind) {
  case 1:
  case 2:
  case 16:
    call_packer<PARTICLE_EVENT_PACK_A>(output, particle);
    break;
  case 8:
    call_packer<PARTICLE_EVENT_PACK_B>(output, particle);
    break;
  case 64:
    call_packer<PARTICLE_EVENT_PACK_C>(output, particle);
    break;
  }
}

__forceinline void write_general_header(volatile Byte *record,
                                        const volatile Byte *node) {
  const Byte kind = node[0x28];
  record[0] = kind;
  if (signed_bits(word(node + 0x1c)) <= 1)
    record[0] = static_cast<Byte>(kind | 0x80u);
}
} // namespace
} // namespace particle_event_detail

// Main 005841D0..0058459B / Server 00583CE0..005840AB.
__declspec(noinline) void __cdecl PARTICLE_EVENT_SERIALIZE() {
  using namespace particle_event_detail;
  if (signed_bits(word(event_pool_count)) < 1)
    return;
  auto *node = reinterpret_cast<const volatile Byte *>(word(event_pool_head));
  Word event_size = 1;
  Byte records = 0;
  Byte run = 0;
  bool force_absolute = true;
  volatile Word last_x = 0, last_y = 0, last_z = 0;
  volatile Byte *run_home = nullptr;
  volatile Byte *output = event_scratch + 1;
  PARTICLE_EVENT_BEGIN(5);

  while (node != nullptr) {
    const Word dx = position_delta(node + 0x2c, last_x);
    const Word dy = position_delta(node + 0x30, last_y);
    const Word dz = position_delta(node + 0x34, last_z);
    auto *record = output;
    // Signed wrap leaves INT_MIN negative, so it passes the native thresholds.
    if (!force_absolute && wrapped_magnitude(dx) < 0x7ff &&
        wrapped_magnitude(dy) < 0x7ff && wrapped_magnitude(dz) < 0x7f) {
      ++run;
      const Word kind = word(node + 0x28);
      ++records;
      if (kind == 0x20) {
        record[0] = 0x20;
        const auto lifetime = signed_bits(word(node + 0x1c));
        output += 9;
        event_size += 9;
        if (lifetime <= 1)
          record[0] = 0xa0;
        const Word old_position = word(record + 1);
        const Word old_velocity = word(record + 5);
        word(record + 1) = packed_xy(old_position, dx, dy);
        record[4] = static_cast<Byte>(dz);
        load_scaled_velocity(node + 0x38);
        write_velocity(record + 5, node, old_velocity);
      } else {
        output += 7;
        event_size += 7;
        pack_general(kind, record, node);
        write_general_header(record, node);
        word(record + 3) = packed_xy(word(record + 3), dx, dy);
        record[6] = static_cast<Byte>(dz);
      }
    } else {
      const Word kind = word(node + 0x28);
      ++records;
      force_absolute = false;
      volatile Byte *next_run_home;
      if (kind == 0x20) {
        load_scaled_velocity(node + 0x38);
        output += 18;
        event_size += 18;
        const Word old_velocity = word(record + 14);
        write_velocity(record + 14, node, old_velocity);
        word(record + 2) = word(node + 0x2c);
        word(record + 6) = word(node + 0x30);
        const Word z = word(node + 0x34);
        record[0] = 0x20;
        word(record + 10) = z;
        if (signed_bits(word(node + 0x1c)) <= 1)
          record[0] = 0xa0;
        next_run_home = record + 1;
      } else {
        output += 16;
        event_size += 16;
        pack_general(kind, record, node);
        word(record + 3) = word(node + 0x2c);
        word(record + 7) = word(node + 0x30);
        word(record + 11) = word(node + 0x34);
        write_general_header(record, node);
        next_run_home = record + 15;
      }
      if (run_home != nullptr) {
        const Byte completed = run;
        run = 0;
        *run_home = completed;
      }
      run_home = next_run_home;
      const Word x = word(node + 0x2c);
      const Word y = word(node + 0x30);
      const Word z = word(node + 0x34);
      last_x = x;
      last_y = y;
      last_z = z;
    }
    node = reinterpret_cast<const volatile Byte *>(word(node + 0xa8));
  }

  if (run_home != nullptr)
    *run_home = run;
  auto *scratch = event_scratch;
  // Stage both append arguments before writing the event prefix.
  __asm {
        mov ecx, event_size
        mov edx, scratch
        mov al, records
        push edx
        push ecx
        mov byte ptr [edx], al
        call PARTICLE_EVENT_APPEND
        add esp, 8
  }
  [[clang::musttail]] return PARTICLE_EVENT_COMMIT();
}
}

#undef PARTICLE_EVENT_BEGIN
#undef PARTICLE_EVENT_APPEND
#undef PARTICLE_EVENT_COMMIT
#undef PARTICLE_EVENT_SERIALIZE
#undef PARTICLE_EVENT_PACK_A
#undef PARTICLE_EVENT_PACK_B
#undef PARTICLE_EVENT_PACK_C
