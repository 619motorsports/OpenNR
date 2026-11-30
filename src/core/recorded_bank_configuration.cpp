#pragma runtime_checks("", off)
#if !defined(NR2003_SERVER_FOREGROUND)
#pragma optimize("", off)
#endif
#include "crt_curve_math.h"
#include "game_main.h"
#include "game_server_session_advance.h"
#include "game_server_track_controller.h"
#include "game_server_track_initialize.h"
#include "menus/sound_curves.h"
#include "model_row_condition.h"
#include "network/context_protocol.h"
#include "network/discovery_configuration.h"
#include "network/record_controller_phase.h"
#include "network/session_protected_double.h"
#include "physics/track_coordinates.h"
#include "physics/track_edges.h"
#include "physics/track_initialization.h"
#include "physics/track_surface_population.h"
#include "platform_input.h"
#include "protected_integer_lifecycle_internal.h"
#include "recorded_model_activation.h"
#include "session_model_geometry.h"
#include <initializer_list>
#if defined(NR2003_SERVER_FOREGROUND)
#include "crt_pow.h"
#include "network/context_protected_values.h"
#endif

namespace SESSION_MODEL_NAMESPACE {
using core::integer_lifecycle_detail::word;
using U = std::uint32_t;

#if defined(NR2003_SERVER_FOREGROUND)
using model_bank_property_detail::bank_delta_tolerance_006e9668;
using model_bank_property_detail::bank_negative_one_006e94a8;
#else
// Main 0074FD74 is a file-backed writable cell.
std::uint32_t recorded_bank_step_0074fd74 = 0x3b638e39;

// Use the existing views for operands shared with other functions.
extern const std::uint8_t controller_step_constant_006ecfe8[];
using network::preparation_literal_006f0e78;

using menus::exponential_curve_negative_one_006ea4a8;
using network::discovery_minimum_interval_006e9804;
using nr::physics::surface_eighth_006f4614;
using nr::physics::track_constant_006e9808;
using nr::physics::track_edge_constant_006ea668;
using nr::physics::track_one_006e97d8;
#endif

#define BANK_ONE SESSION_MODEL_PROFILE(track_one_006e97d8, session_one_006e87d8)
#define BANK_FOUR                                                              \
  SESSION_MODEL_PROFILE(discovery_minimum_interval_006e9804,                   \
                        session_four_006e8804)
#define BANK_HALF                                                              \
  SESSION_MODEL_PROFILE(track_edge_constant_006ea668,                          \
                        bank_delta_tolerance_006e9668)
#define BANK_POWER_BASE                                                        \
  SESSION_MODEL_PROFILE(controller_step_constant_006ecfe8,                     \
                        recorded_bank_constant_006ebfe8)
#define BANK_POWER                                                             \
  SESSION_MODEL_PROFILE(crt_x87_pow_006c5c40, crt_x87_pow_006c5750)
#define BANK_TIMESTAMP SESSION_MODEL_PROFILE(rdtsc_005cfcfc, rdtsc_005cf80c)
#define BANK_STORE                                                             \
  SESSION_MODEL_PROFILE(network::store_protected_float_0051c3f0,               \
                        store_protected_float_0051bf00)

// Server's weather word is +4 in the live environment words at 00E0A8A0.
#define BANK_WEATHER                                                           \
  SESSION_MODEL_PROFILE(model_row_view_00e0b830 + 4,                           \
                        server_zero_state_00760000 + 6aa8a4h)

namespace {
// Image-specific x87 operands that do not have another source owner.
#if defined(NR2003_SERVER_FOREGROUND)
const std::uint32_t recorded_bank_constant_006ed580 = 0x41b00000;
const std::uint32_t recorded_bank_constant_006e968c = 0x41300000;
const std::uint32_t recorded_bank_constant_006f48e8 = 0x41fb3333;
const std::uint32_t recorded_bank_constant_006f3614 = 0x3e000000;
const std::uint32_t recorded_bank_constant_006f48a0 = 0x42652ee1;
const std::uint64_t recorded_bank_constant_006ebfe8 = 0x3fe8000000000000;
const std::uint64_t recorded_bank_constant_006ee6d0 = 0x3fd0000000000000;
const std::uint32_t recorded_bank_constant_006efe78 = 0x447a0000;
const std::uint32_t recorded_bank_constant_006f48e0 = 0x3983126f;
#else
const std::uint32_t recorded_bank_constant_006ee580 = 0x41b00000;
const std::uint64_t recorded_bank_constant_006ef6d0 = 0x3fd0000000000000;
const std::uint32_t recorded_bank_constant_006f58a0 = 0x42652ee1;
const std::uint32_t recorded_bank_constant_006f58e0 = 0x3983126f;
const std::uint32_t recorded_bank_constant_006f58e8 = 0x41fb3333;
#endif

#if defined(NR2003_SERVER_FOREGROUND)
template <bool EncodedBeforeCheckedWord = false>
#endif
void write_bank_field(void *field, volatile U *scratch, const volatile U *input,
                      bool inline_check, bool inline_refill) {
  auto *const lock = reinterpret_cast<std::uint8_t *>(field) + 12;
  SESSION_MODEL_PROFILE(network::lock_protected_005f5890,
                        lock_protected_005f53a0)(lock);
  auto *const mask_word = SESSION_MODEL_PROFILE(
      &network::protected_mask_00f72118, protected_values::mask());
#if defined(NR2003_SERVER_FOREGROUND)
  U *encoded_for_check;
#endif
  if (inline_check) {
    auto *checked = word<U *>(field, 4);
    const U mask = *static_cast<volatile U *>(mask_word);
#if defined(NR2003_SERVER_FOREGROUND)
    if constexpr (EncodedBeforeCheckedWord)
      encoded_for_check = word<U *>(field);
    const U checked_word = word<U>(checked);
    if constexpr (!EncodedBeforeCheckedWord)
      encoded_for_check = word<U *>(field);
    *scratch = checked_word ^ mask;
#else
    *scratch = word<U>(checked) ^ mask;
#endif
  } else {
    network::xor_bytes_00425e80(field, nullptr, const_cast<U *>(scratch),
                                word<U *>(field, 4), mask_word, 4);
#if defined(NR2003_SERVER_FOREGROUND)
    encoded_for_check = word<U *>(field);
#endif
  }
  const U decoded = *scratch;
  if (decoded !=
      word<U>(SESSION_MODEL_PROFILE(word<U *>(field), encoded_for_check))) {
    U sample;
    do {
      sample = static_cast<U>(BANK_TIMESTAMP());
      SESSION_MODEL_PROFILE(network::protected_fault_00f7212c,
                            *protected_values::fault()) = sample;
    } while (sample == 0);
  }
  if ((static_cast<U>(BANK_TIMESTAMP()) & 0x3fu) == 0) {
    auto *key = word<U *>(field, 8);
    if (inline_refill)
      word(key) = static_cast<U>(BANK_TIMESTAMP());
    else
      SESSION_MODEL_PROFILE(network::refill_key_004f68c0,
                            refill_key_004f63d0)(field, nullptr, key, 4);
  }
  auto *key = word<U *>(field, 8);
  auto *encoded = word<U *>(field);
  network::xor_bytes_00425e80(field, nullptr, encoded,
                              const_cast<const U *>(input), key, 4);
  encoded = word<U *>(field);
  auto *checked = word<U *>(field, 4);
  network::xor_bytes_00425e80(field, nullptr, checked, mask_word, encoded, 4);
  const U offsets[] = {8, 0, 4}, masks[] = {0x3ff, 0x1ff, 0x7ff};
  for (U index = 0; index < 3; ++index)
    if ((static_cast<U>(BANK_TIMESTAMP()) & masks[index]) == 0) {
      auto *previous = word<void *>(field, offsets[index]);
      auto *next = SESSION_MODEL_PROFILE(network::relocate_protected_0051c5d0,
                                         relocate_protected_0051c0e0)(
          field, nullptr, previous);
      word<void *>(field, offsets[index]) = next;
    }
  SESSION_MODEL_PROFILE(network::unlock_protected_005f58a0,
                        unlock_protected_005f53b0)(lock);
}
} // namespace

// Main 0054C1C0 / Server 0054BCD0: ECX is the record; the two stack words
// are callee-clean and are reused as scratch throughout the 2,281-byte body.
void __fastcall
SESSION_MODEL_PROFILE(configure_recorded_bank_0054c1c0,
                      configure_recorded_bank_0054bcd0)(void *object, void *, U,
                                                        U) {
  volatile U *homes;
  __asm {
        lea eax,[ebp+8]
        mov homes,eax
  }
  auto *record = static_cast<std::uint8_t *>(object);
  word(record, 0x6c) = homes[0];
  const U bank = homes[1];
  auto &directory = SESSION_MODEL_PROFILE(track_initial_banks_00734368,
                                          track_initial_banks_00733368);
  auto *table = directory.records;
  word<void *>(record, 0x70) = table[bank];
  table = directory.records;
  auto *source = table[bank] + 0x24;
  for (U index = 0; index < 27; ++index)
    word(record, index * 4) = word<U>(source, index * 4);
#if defined(NR2003_SERVER_FOREGROUND)
  // Entry ESP-8: both protected writes clear the low word of the
  // same local that later holds the binary64 power result.
  U base[2];
#endif
  homes[1] = 0;
  if (static_cast<std::uint16_t>(
          SESSION_MODEL_PROFILE(network::selected_double_mode_0055a690,
                                selected_double_mode_0055a1a0)()) == 7 &&
      SESSION_MODEL_PROFILE(network::record_controller_stage_0055a730,
                            record_controller_stage_0055a240)() < 4) {
    __asm {
            fld dword ptr [BANK_WEATHER]
            fadd dword ptr [SESSION_MODEL_PROFILE(recorded_bank_constant_006ee580, recorded_bank_constant_006ed580)]
    }
  } else {
    __asm {
            fld dword ptr [BANK_WEATHER]
            fadd dword ptr [SESSION_MODEL_PROFILE(track_initial_power_scale_006ea68c, recorded_bank_constant_006e968c)]
    }
  }
  __asm {
        fadd dword ptr [SESSION_MODEL_PROFILE(session_engine_response_bias_006ee350, threshold_bias_006ed350)]
#if defined(NR2003_SERVER_FOREGROUND)
        mov dword ptr [base],0
#endif
        mov eax,homes
        fstp dword ptr [eax+4]
  }
#if !defined(NR2003_SERVER_FOREGROUND)
  const U zero = 0;
#endif
  write_bank_field(record + 0x74, homes, SESSION_MODEL_PROFILE(&zero, base),
                   true, true);
#if defined(NR2003_SERVER_FOREGROUND)
  __asm {
        mov dword ptr [base],0
  }
#endif
  write_bank_field(record + 0xa0, homes, SESSION_MODEL_PROFILE(&zero, base),
                   true, false);
  word(record, 0xcc) = 0x3f800000;
  word(record, 0xd0) = 0x3f800000;
  // Server 0054BF39 snapshots the encoded pointer before reading the check
  // word.
  SESSION_MODEL_PROFILE(write_bank_field, write_bank_field<true>)(
      record + 0x160, homes, homes + 1, true, false);
  write_bank_field(record + 0x18c, homes, homes + 1, false, true);
  write_bank_field(record + 0x1b8, homes, homes + 1, false, false);
  write_bank_field(record + 0x1e4, homes, homes + 1, false, false);
#if defined(NR2003_SERVER_FOREGROUND)
  // Discard each ST0 return before the next write to the record.
  __asm {
        mov eax,homes
        add eax,4
        mov ecx,record
        add ecx,210h
        push eax
        call BANK_STORE
        mov eax,homes
        add eax,4
        mov ecx,record
        add ecx,23ch
        push eax
        fstp st(0)
        call BANK_STORE
        mov eax,homes
        mov ecx,record
        fstp st(0)
        push eax
        mov byte ptr [ecx+0a38h],0
        mov dword ptr [eax],43938000h
        add ecx,26ch
        call BANK_STORE
        fstp st(0)
  }
#else
  BANK_STORE(record + 0x210, nullptr,
             reinterpret_cast<const float *>(const_cast<U *>(homes + 1)));
  BANK_STORE(record + 0x23c, nullptr,
             reinterpret_cast<const float *>(const_cast<U *>(homes + 1)));
  word<std::uint8_t>(record, 0xa38) = 0;
  homes[0] = 0x43938000;
  BANK_STORE(record + 0x26c, nullptr,
             reinterpret_cast<const float *>(const_cast<U *>(homes)));
#endif
  word(record, 0x2f4) = 0xc1fb3333;
  word(record, 0x2f8) = 0x40a00000;
  word(record, 0x2fc) = 0x139;
  homes[0] = 0;
  for (U index = 0; index < 0x13b; ++index) {
    auto *output = record + 0x300 + index * 4;
#if defined(NR2003_SERVER_FOREGROUND)
    const U next = index + 1;
#endif
    __asm {
            mov edx,homes
            fild dword ptr [edx]
            fmul dword ptr [SESSION_MODEL_PROFILE(input_span_threshold_006e9824, wear_interval_006e8824)]
            fsub dword ptr [SESSION_MODEL_PROFILE(recorded_bank_constant_006f58e8, recorded_bank_constant_006f48e8)]
            fabs
            fmul qword ptr [BANK_HALF]
            mov eax,record
            fld dword ptr [eax+20h]
            call BANK_POWER
            fadd dword ptr [BANK_ONE]
            mov edx,homes
#if defined(NR2003_SERVER_FOREGROUND)
            mov ecx,next
            mov dword ptr [edx],ecx
#else
            inc dword ptr [edx]
#endif
            fdivr dword ptr [BANK_ONE]
            mov ecx,output
            fstp dword ptr [ecx]
    }
  }
#if defined(NR2003_SERVER_FOREGROUND)
  const U first_sample = word<U>(record, 0x304);
  const U last_sample = word<U>(record, 0x7e8);
  word(record, 0x300) = first_sample;
  word(record, 0x7e4) = last_sample;
#else
  word(record, 0x300) = word<U>(record, 0x304);
  word(record, 0x7e4) = word<U>(record, 0x7e8);
#endif
  word(record, 0x7ec) = 0;
  word(record, 0x7f0) = 0x3e800000;
  word(record, 0x7f4) = 0x1b;
  homes[0] = 0;
  for (U index = 0; index < 0x1d; ++index) {
    auto *output = record + 0x7f8 + index * 4;
#if defined(NR2003_SERVER_FOREGROUND)
    const U next = index + 1;
#endif
    __asm {
            mov edx,homes
            fild dword ptr [edx]
#if defined(NR2003_SERVER_FOREGROUND)
            mov ecx,next
            mov dword ptr [edx],ecx
#else
            inc dword ptr [edx]
#endif
            fmul dword ptr [BANK_FOUR]
            fadd dword ptr [BANK_ONE]
            fldlg2
            fxch st(1)
            fyl2x
            mov eax,record
            fmul dword ptr [eax+28h]
            fadd dword ptr [BANK_ONE]
            mov ecx,output
            fstp dword ptr [ecx]
    }
  }
#if defined(NR2003_SERVER_FOREGROUND)
  const U next_curve_start = word<U>(record, 0x868);
  word(record, 0x86c) = 0;
  word(record, 0x864) = next_curve_start;
#else
  word(record, 0x864) = word<U>(record, 0x868);
  word(record, 0x86c) = 0;
#endif
  word(record, 0x870) = 0x3e800000;
  word(record, 0x874) = 0x1b;
  homes[0] = 0;
  for (U index = 0; index < 0x1d; ++index) {
    auto *output = record + 0x878 + index * 4;
#if defined(NR2003_SERVER_FOREGROUND)
    const U next = index + 1;
#endif
    __asm {
            mov edx,homes
            fild dword ptr [edx]
#if defined(NR2003_SERVER_FOREGROUND)
            mov ecx,next
            mov dword ptr [edx],ecx
#else
            inc dword ptr [edx]
#endif
            fmul dword ptr [BANK_FOUR]
            fld dword ptr [SESSION_MODEL_PROFILE(exponential_curve_negative_one_006ea4a8, bank_negative_one_006e94a8)]
            mov eax,record
            fdiv dword ptr [eax+24h]
            fmulp st(1),st(0)
            fldl2e
            fmulp st(1),st(0)
            fld st(0)
            frndint
            fxch st(1)
            fsub st(0),st(1)
            f2xm1
            fld1
            faddp st(1),st(0)
            fscale
            fstp st(1)
            mov ecx,output
            fstp dword ptr [ecx]
    }
  }
  word(record, 0x8e4) = word<U>(record, 0x8e8);
  word(record, 0x8ec) = 0;
  word(record, 0x8f0) = 0x41000000;
  word(record, 0x8f4) = 0x1b;
  homes[0] = 0;
  for (U index = 0; index < 0x1d; ++index) {
    auto *output = record + 0x8f8 + index * 4;
#if defined(NR2003_SERVER_FOREGROUND)
    const U next = index + 1;
#endif
    __asm {
            mov edx,homes
            fild dword ptr [edx]
#if defined(NR2003_SERVER_FOREGROUND)
            mov ecx,next
            mov dword ptr [edx],ecx
#else
            inc dword ptr [edx]
#endif
            fmul dword ptr [SESSION_MODEL_PROFILE(surface_eighth_006f4614, recorded_bank_constant_006f3614)]
            fsubr dword ptr [BANK_ONE]
            fldl2e
            fmulp st(1),st(0)
            fld st(0)
            frndint
            fxch st(1)
            fsub st(0),st(1)
            f2xm1
            fld1
            faddp st(1),st(0)
            fscale
            fstp st(1)
            fld dword ptr [SESSION_MODEL_PROFILE(recorded_bank_constant_006f58a0, recorded_bank_constant_006f48a0)]
            mov eax,record
            fmul dword ptr [eax+38h]
            fmul dword ptr [SESSION_MODEL_PROFILE(model_row_view_006f58e4, response_base_006f48e4)]
            fmulp st(1),st(0)
            mov ecx,output
            fstp dword ptr [ecx]
    }
  }
#if !defined(NR2003_SERVER_FOREGROUND)
  word(record, 0x964) = word<U>(record, 0x968);
  word(record, 0x96c) = 0;
  word(record, 0x970) = 0x3a83126f;
  word(record, 0x974) = 0x1b;
  double base;
#endif
  __asm {
        fld qword ptr [BANK_POWER_BASE]
        mov eax,record
#if defined(NR2003_SERVER_FOREGROUND)
        mov ecx,dword ptr [eax+968h]
        mov dword ptr [eax+96ch],0
#endif
        fld dword ptr [eax+30h]
#if defined(NR2003_SERVER_FOREGROUND)
        mov dword ptr [eax+964h],ecx
        mov dword ptr [eax+970h],3a83126fh
        mov dword ptr [eax+974h],1bh
#endif
        call BANK_POWER
        fstp qword ptr base
        fld qword ptr [BANK_POWER_BASE]
        mov eax,record
        fld dword ptr [eax+30h]
        fsub qword ptr [SESSION_MODEL_PROFILE(track_constant_006e9808, track_constant_006e8808)]
        call BANK_POWER
        mov eax,record
        fmul dword ptr [eax+30h]
        fld qword ptr [BANK_POWER_BASE]
        fmul st(0),st(1)
        mov edx,homes
        mov dword ptr [edx],3
        fsubr qword ptr base
        fstp dword ptr [eax+978h]
        fld qword ptr [BANK_HALF]
        fmul st(0),st(1)
        fsubr qword ptr base
        fstp dword ptr [eax+97ch]
        fmul qword ptr [SESSION_MODEL_PROFILE(recorded_bank_constant_006ef6d0, recorded_bank_constant_006ee6d0)]
        fsubr qword ptr base
        fstp dword ptr [eax+980h]
  }
  for (U index = 3; index < 0x1d; ++index) {
    auto *output = record + 0x978 + index * 4;
#if defined(NR2003_SERVER_FOREGROUND)
    const U next = index + 1;
#endif
    __asm {
            mov edx,homes
            fild dword ptr [edx]
            fmul dword ptr [SESSION_MODEL_PROFILE(preparation_literal_006f0e78, recorded_bank_constant_006efe78)]
            fmul dword ptr [SESSION_MODEL_PROFILE(recorded_bank_constant_006f58e0, recorded_bank_constant_006f48e0)]
            mov eax,record
            fld dword ptr [eax+30h]
            call BANK_POWER
            mov ecx,output
            fstp dword ptr [ecx]
            mov edx,homes
#if defined(NR2003_SERVER_FOREGROUND)
            mov ecx,next
            mov dword ptr [edx],ecx
#else
            inc dword ptr [edx]
#endif
    }
  }
  word(record, 0x9e4) = word<U>(record, 0x9e8);
  __asm {
        fld dword ptr [SESSION_MODEL_PROFILE(recorded_bank_step_0074fd74, recorded_bank_step_0074eddc)]
        mov eax,record
        fdiv dword ptr [eax+2ch]
        mov edx,homes
        fstp dword ptr [edx]
  }
  BANK_STORE(record + 0xdc, nullptr,
             reinterpret_cast<const float *>(const_cast<U *>(homes)));
  __asm {
        fld dword ptr [BANK_ONE]
        mov eax,record
        fdiv dword ptr [eax+3ch]
        mov edx,homes
        fstp dword ptr [edx]
  }
  BANK_STORE(record + 0x108, nullptr,
             reinterpret_cast<const float *>(const_cast<U *>(homes)));
}
} // namespace SESSION_MODEL_NAMESPACE

#undef BANK_WEATHER
#undef BANK_STORE
#undef BANK_TIMESTAMP
#undef BANK_POWER
#undef BANK_POWER_BASE
#undef BANK_HALF
#undef BANK_FOUR
#undef BANK_ONE
