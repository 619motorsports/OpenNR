#pragma runtime_checks("", off)
#include <cstdint>

#if defined(NR2003_SERVER_FOREGROUND)
#include "network/context_protected.h"
#include "network/context_protected_values.h"
#include "network/record_controller_phase.h"
#include "game_server_track_initialize.h"
#include "recorded_model_activation.h"
#include "session_model_geometry.h"

#include <cmath>
#include <cstddef>
#include <cstring>

namespace nr2003::server {

std::uint64_t __cdecl rdtsc_005cf80c();
void *__fastcall xor_bytes_00425e80(void *, void *, void *, const void *,
                                    const void *, std::uint32_t);

// Server x87 curve constants (006E968C..006F48E8).
extern const std::uint32_t recorded_bank_constant_006ed580 = 0x41b00000;
extern const std::uint32_t recorded_bank_constant_006e968c = 0x41300000;
extern const std::uint32_t recorded_bank_constant_006f48e8 = 0x41fb3333;
extern const std::uint32_t recorded_bank_constant_006f3614 = 0x3e000000;
extern const std::uint32_t recorded_bank_constant_006f48a0 = 0x42652ee1;
extern const std::uint64_t recorded_bank_constant_006ebfe8 = 0x3fe8000000000000;
extern const std::uint64_t recorded_bank_constant_006ee6d0 = 0x3fd0000000000000;
extern const std::uint32_t recorded_bank_constant_006efe78 = 0x447a0000;
extern const std::uint32_t recorded_bank_constant_006f48e0 = 0x3983126f;

namespace {

using Word = std::uint32_t;

#pragma pack(push, 1)
template <class T> struct PackedField {
  T value;
};
#pragma pack(pop)

template <class T = Word>
volatile T &field(void *object, std::size_t offset = 0) {
  auto *bytes = static_cast<std::uint8_t *>(object);
  return reinterpret_cast<volatile PackedField<T> *>(bytes + offset)->value;
}

std::uint8_t *server_cell(Word address) {
  return server_zero_state_00760000 + (address - 0x00760000u);
}

float as_float(std::uint32_t bits) {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

double as_double(std::uint64_t bits) {
  double value = 0.0;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

void write_server_bank_field(void *target, const void *input,
                             bool inline_check, bool inline_refill) {
  auto *const lock = static_cast<std::uint8_t *>(target) + 0x0c;
  lock_protected_005f53a0(lock);

  auto *const mask_word = protected_values::mask();
  Word decoded = 0;
  if (inline_check) {
    auto *const checked = field<Word *>(target, 4);
    decoded = field<Word>(checked) ^ *static_cast<volatile Word *>(mask_word);
  } else {
    xor_bytes_00425e80(target, nullptr, &decoded, field<Word *>(target, 4),
                       mask_word, 4u);
  }

  if (decoded != field<Word>(field<Word *>(target, 0))) {
    Word sample = 0;
    do {
      sample = static_cast<Word>(rdtsc_005cf80c());
      *protected_values::fault() = sample;
    } while (sample == 0);
  }

  if ((static_cast<Word>(rdtsc_005cf80c()) & 0x3fu) == 0) {
    auto *const key = field<Word *>(target, 8);
    if (inline_refill)
      field<Word>(key) = static_cast<Word>(rdtsc_005cf80c());
    else
      refill_key_004f63d0(target, nullptr, key, 4u);
  }

  auto *const key = field<Word *>(target, 8);
  auto *encoded = field<Word *>(target, 0);
  xor_bytes_00425e80(target, nullptr, encoded, input, key, 4u);
  encoded = field<Word *>(target, 0);
  auto *const checked = field<Word *>(target, 4);
  xor_bytes_00425e80(target, nullptr, checked, mask_word, encoded, 4u);

  const std::size_t offsets[3] = {8u, 0u, 4u};
  const Word masks[3] = {0x3ffu, 0x1ffu, 0x7ffu};
  for (unsigned i = 0; i < 3u; ++i) {
    if ((static_cast<Word>(rdtsc_005cf80c()) & masks[i]) == 0) {
      auto *const previous = field<void *>(target, offsets[i]);
      field<void *>(target, offsets[i]) =
          relocate_protected_0051c0e0(target, nullptr, previous);
    }
  }

  unlock_protected_005f53b0(lock);
}

} // namespace

// Server 0055A1A0: read active session double-mode word.
std::uint16_t __cdecl selected_double_mode_0055a1a0() {
  const auto index = field<std::int32_t>(server_cell(0x00c05848));
  return field<std::uint16_t>(server_cell(0x00c05a05) + index * 8);
}

// Server 0055A240: read current record controller stage.
std::int32_t __cdecl record_controller_stage_0055a240() {
  return field<std::int32_t>(server_cell(0x00c05850));
}

// Server 0054BCD0..0054C5B9: initialize a recorded tire/bank record and its lookup tables.
void __fastcall configure_recorded_bank_0054bcd0(void *object, void *,
                                                 std::uint32_t bank_slot,
                                                 std::uint32_t bank_index) {
  auto *const record = static_cast<std::uint8_t *>(object);
  field<Word>(record, 0x6c) = bank_slot;

  auto *const source_bank = track_initial_banks_00733368.records[bank_index];
  field<void *>(record, 0x70) = source_bank;
  std::memcpy(record, source_bank + 0x24, 27u * sizeof(Word));

  const float weather = field<float>(server_cell(0x00e0a8a4));
  const float mode_bias =
      (selected_double_mode_0055a1a0() == 7u &&
       record_controller_stage_0055a240() < 4)
          ? as_float(recorded_bank_constant_006ed580)
          : as_float(recorded_bank_constant_006e968c);
  const float initial_temp =
      weather + mode_bias + as_float(threshold_bias_006ed350);

  const Word zero = 0u;
  write_server_bank_field(record + 0x74, &zero, true, true);
  write_server_bank_field(record + 0xa0, &zero, true, false);
  field<Word>(record, 0xcc) = 0x3f800000u;
  field<Word>(record, 0xd0) = 0x3f800000u;

  write_server_bank_field(record + 0x160, &initial_temp, true, false);
  write_server_bank_field(record + 0x18c, &initial_temp, false, true);
  write_server_bank_field(record + 0x1b8, &initial_temp, false, false);
  write_server_bank_field(record + 0x1e4, &initial_temp, false, false);

  store_protected_float_0051bf00(record + 0x210, nullptr, &initial_temp);
  store_protected_float_0051bf00(record + 0x23c, nullptr, &initial_temp);
  field<std::uint8_t>(record, 0xa38) = 0u;
  const float initial_26c = as_float(0x43938000u);
  store_protected_float_0051bf00(record + 0x26c, nullptr, &initial_26c);

  const double one = static_cast<double>(as_float(session_one_006e87d8));
  const double four = static_cast<double>(as_float(session_four_006e8804));
  const double half = model_bank_property_detail::bank_delta_tolerance_006e9668;

  // Wear curve table (0x13b entries at +0x300).
  field<Word>(record, 0x2f4) = 0xc1fb3333u;
  field<Word>(record, 0x2f8) = 0x40a00000u;
  field<Word>(record, 0x2fc) = 0x139u;
  const double wear_interval =
      static_cast<double>(as_float(wear_interval_006e8824));
  const double wear_offset =
      static_cast<double>(as_float(recorded_bank_constant_006f48e8));
  const double wear_exponent = static_cast<double>(field<float>(record, 0x20));
  for (int i = 0; i < 0x13b; ++i) {
    const double base =
        std::fabs(static_cast<double>(i) * wear_interval - wear_offset) * half;
    field<float>(record, 0x300 + static_cast<std::size_t>(i) * 4u) =
        static_cast<float>(one / (std::pow(base, wear_exponent) + one));
  }
  field<Word>(record, 0x300) = field<Word>(record, 0x304);
  field<Word>(record, 0x7e4) = field<Word>(record, 0x7e8);

  // Logarithmic curve table (0x1d entries at +0x7f8).
  field<Word>(record, 0x7ec) = 0u;
  field<Word>(record, 0x7f0) = 0x3e800000u;
  field<Word>(record, 0x7f4) = 0x1bu;
  const double log_scale = static_cast<double>(field<float>(record, 0x28));
  for (int i = 0; i < 0x1d; ++i) {
    const double x = static_cast<double>(i) * four + one;
    field<float>(record, 0x7f8 + static_cast<std::size_t>(i) * 4u) =
        static_cast<float>(std::log10(x) * log_scale + one);
  }
  field<Word>(record, 0x864) = field<Word>(record, 0x868);

  // Exponential decay table (0x1d entries at +0x878).
  field<Word>(record, 0x86c) = 0u;
  field<Word>(record, 0x870) = 0x3e800000u;
  field<Word>(record, 0x874) = 0x1bu;
  const double decay_rate =
      static_cast<double>(model_bank_property_detail::bank_negative_one_006e94a8) /
      static_cast<double>(field<float>(record, 0x24));
  for (int i = 0; i < 0x1d; ++i) {
    field<float>(record, 0x878 + static_cast<std::size_t>(i) * 4u) =
        static_cast<float>(std::exp(static_cast<double>(i) * four * decay_rate));
  }
  field<Word>(record, 0x8e4) = field<Word>(record, 0x8e8);

  // Response exponential table (0x1d entries at +0x8f8).
  field<Word>(record, 0x8ec) = 0u;
  field<Word>(record, 0x8f0) = 0x41000000u;
  field<Word>(record, 0x8f4) = 0x1bu;
  const double eighth =
      static_cast<double>(as_float(recorded_bank_constant_006f3614));
  const double response_scale =
      static_cast<double>(as_float(recorded_bank_constant_006f48a0)) *
      static_cast<double>(field<float>(record, 0x38)) *
      static_cast<double>(as_float(response_base_006f48e4));
  for (int i = 0; i < 0x1d; ++i) {
    field<float>(record, 0x8f8 + static_cast<std::size_t>(i) * 4u) =
        static_cast<float>(std::exp(one - static_cast<double>(i) * eighth) *
                           response_scale);
  }
  field<Word>(record, 0x964) = field<Word>(record, 0x968);

  // Power-law table (0x1d entries at +0x978, linearized for indices 0..2).
  field<Word>(record, 0x96c) = 0u;
  field<Word>(record, 0x970) = 0x3a83126fu;
  field<Word>(record, 0x974) = 0x1bu;
  const double power_base = as_double(recorded_bank_constant_006ebfe8);
  const double power_exp = static_cast<double>(field<float>(record, 0x30));
  const double base = std::pow(power_base, power_exp);
  const double slope =
      std::pow(power_base, power_exp - track_constant_006e8808) * power_exp;
  field<float>(record, 0x978) = static_cast<float>(base - power_base * slope);
  field<float>(record, 0x97c) = static_cast<float>(base - half * slope);
  field<float>(record, 0x980) = static_cast<float>(
      base - as_double(recorded_bank_constant_006ee6d0) * slope);
  const double step_1000 =
      static_cast<double>(as_float(recorded_bank_constant_006efe78));
  const double step_scale =
      static_cast<double>(as_float(recorded_bank_constant_006f48e0));
  for (int i = 3; i < 0x1d; ++i) {
    const double x = static_cast<double>(i) * step_1000 * step_scale;
    field<float>(record, 0x978 + static_cast<std::size_t>(i) * 4u) =
        static_cast<float>(std::pow(x, power_exp));
  }
  field<Word>(record, 0x9e4) = field<Word>(record, 0x9e8);

  const float step_rate =
      as_float(recorded_bank_step_0074eddc) / field<float>(record, 0x2c);
  store_protected_float_0051bf00(record + 0xdc, nullptr, &step_rate);
  const float inv_3c =
      as_float(session_one_006e87d8) / field<float>(record, 0x3c);
  store_protected_float_0051bf00(record + 0x108, nullptr, &inv_3c);
}

} // namespace nr2003::server
#else
#pragma optimize("", off)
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
#include <cmath>
#include <cstring>

namespace nr2003::core {
using core::integer_lifecycle_detail::word;
using U = std::uint32_t;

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

#define BANK_ONE track_one_006e97d8
#define BANK_FOUR discovery_minimum_interval_006e9804
#define BANK_HALF track_edge_constant_006ea668
#define BANK_POWER_BASE controller_step_constant_006ecfe8
#define BANK_POWER crt_x87_pow_006c5c40
#define BANK_WEATHER model_row_view_00e0b830 + 4

namespace {
float load_f32(const void *ptr) {
  float value = 0.0f;
  std::memcpy(&value, ptr, sizeof(value));
  return value;
}

double load_f64(const void *ptr) {
  double value = 0.0;
  std::memcpy(&value, ptr, sizeof(value));
  return value;
}

U store_f32(float value) {
  U bits = 0;
  std::memcpy(&bits, &value, sizeof(bits));
  return bits;
}

// Image-specific x87 operands that do not have another source owner.
const std::uint32_t recorded_bank_constant_006ee580 = 0x41b00000;
const std::uint64_t recorded_bank_constant_006ef6d0 = 0x3fd0000000000000;
const std::uint32_t recorded_bank_constant_006f58a0 = 0x42652ee1;
const std::uint32_t recorded_bank_constant_006f58e0 = 0x3983126f;
const std::uint32_t recorded_bank_constant_006f58e8 = 0x41fb3333;
void write_bank_field(void *field, volatile U *scratch, const volatile U *input,
                      bool inline_check, bool inline_refill) {
  auto *const lock = reinterpret_cast<std::uint8_t *>(field) + 12;
  network::lock_protected_005f5890(lock);
  auto *const mask_word = &network::protected_mask_00f72118;
  if (inline_check) {
    auto *checked = word<U *>(field, 4);
    const U mask = *static_cast<volatile U *>(mask_word);
    *scratch = word<U>(checked) ^ mask;
  } else {
    network::xor_bytes_00425e80(field, nullptr, const_cast<U *>(scratch),
                                word<U *>(field, 4), mask_word, 4);
  }
  const U decoded = *scratch;
  if (decoded != word<U>(word<U *>(field))) {
    U sample;
    do {
      sample = static_cast<U>(rdtsc_005cfcfc());
      network::protected_fault_00f7212c = sample;
    } while (sample == 0);
  }
  if ((static_cast<U>(rdtsc_005cfcfc()) & 0x3fu) == 0) {
    auto *key = word<U *>(field, 8);
    if (inline_refill)
      word(key) = static_cast<U>(rdtsc_005cfcfc());
    else
      network::refill_key_004f68c0(field, nullptr, key, 4);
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
    if ((static_cast<U>(rdtsc_005cfcfc()) & masks[index]) == 0) {
      auto *previous = word<void *>(field, offsets[index]);
      auto *next =
          network::relocate_protected_0051c5d0(field, nullptr, previous);
      word<void *>(field, offsets[index]) = next;
    }
  network::unlock_protected_005f58a0(lock);
}
} // namespace

// Main 0054C1C0: ECX is the record; the two stack words are reused as scratch.
void __fastcall configure_recorded_bank_0054c1c0(void *object, void *, U arg0,
                                                 U arg1) {
  volatile U homes[2] = {arg0, arg1};
  auto *record = static_cast<std::uint8_t *>(object);
  word(record, 0x6c) = homes[0];
  const U bank = homes[1];
  auto &directory = track_initial_banks_00734368;
  auto *table = directory.records;
  word<void *>(record, 0x70) = table[bank];
  table = directory.records;
  auto *source = table[bank] + 0x24;
  for (U index = 0; index < 27; ++index)
    word(record, index * 4) = word<U>(source, index * 4);
  homes[1] = 0;
  const double weather = static_cast<double>(load_f32(model_row_view_00e0b830 + 4));
  const double weather_offset =
      (static_cast<std::uint16_t>(network::selected_double_mode_0055a690()) == 7 &&
       network::record_controller_stage_0055a730() < 4)
          ? static_cast<double>(load_f32(&recorded_bank_constant_006ee580))
          : static_cast<double>(load_f32(&track_initial_power_scale_006ea68c));
  const float initial_temp = static_cast<float>(
      weather + weather_offset +
      static_cast<double>(load_f32(&session_engine_response_bias_006ee350)));
  homes[1] = store_f32(initial_temp);

  const U zero = 0;
  write_bank_field(record + 0x74, homes, &zero, true, true);
  write_bank_field(record + 0xa0, homes, &zero, true, false);
  word(record, 0xcc) = 0x3f800000;
  word(record, 0xd0) = 0x3f800000;
  write_bank_field(record + 0x160, homes, homes + 1, true, false);
  write_bank_field(record + 0x18c, homes, homes + 1, false, true);
  write_bank_field(record + 0x1b8, homes, homes + 1, false, false);
  write_bank_field(record + 0x1e4, homes, homes + 1, false, false);
  network::store_protected_float_0051c3f0(
      record + 0x210, nullptr,
      reinterpret_cast<const float *>(const_cast<U *>(homes + 1)));
  network::store_protected_float_0051c3f0(
      record + 0x23c, nullptr,
      reinterpret_cast<const float *>(const_cast<U *>(homes + 1)));
  word<std::uint8_t>(record, 0xa38) = 0;
  homes[0] = 0x43938000;
  network::store_protected_float_0051c3f0(
      record + 0x26c, nullptr,
      reinterpret_cast<const float *>(const_cast<U *>(homes)));
  word(record, 0x2f4) = 0xc1fb3333;
  word(record, 0x2f8) = 0x40a00000;
  word(record, 0x2fc) = 0x139;

  const double one_d = static_cast<double>(load_f32(&BANK_ONE));
  const double four_d = static_cast<double>(load_f32(&BANK_FOUR));
  const double half_d = load_f64(&BANK_HALF);
  const double power_base = load_f64(BANK_POWER_BASE);

  for (U index = 0; index < 0x13b; ++index) {
    const double base_val =
        std::fabs(static_cast<double>(static_cast<std::int32_t>(index)) *
                      static_cast<double>(load_f32(&input_span_threshold_006e9824)) -
                  static_cast<double>(load_f32(&recorded_bank_constant_006f58e8))) *
        half_d;
    const double exponent = static_cast<double>(load_f32(record + 0x20));
    const float value =
        static_cast<float>(one_d / (std::pow(base_val, exponent) + one_d));
    word(record, 0x300 + index * 4) = store_f32(value);
  }
  word(record, 0x300) = word<U>(record, 0x304);
  word(record, 0x7e4) = word<U>(record, 0x7e8);
  word(record, 0x7ec) = 0;
  word(record, 0x7f0) = 0x3e800000;
  word(record, 0x7f4) = 0x1b;

  for (U index = 0; index < 0x1d; ++index) {
    const double x =
        static_cast<double>(static_cast<std::int32_t>(index)) * four_d + one_d;
    const float value = static_cast<float>(
        std::log10(x) * static_cast<double>(load_f32(record + 0x28)) + one_d);
    word(record, 0x7f8 + index * 4) = store_f32(value);
  }
  word(record, 0x864) = word<U>(record, 0x868);
  word(record, 0x86c) = 0;
  word(record, 0x870) = 0x3e800000;
  word(record, 0x874) = 0x1b;

  for (U index = 0; index < 0x1d; ++index) {
    const double exponent =
        static_cast<double>(static_cast<std::int32_t>(index)) * four_d *
        (static_cast<double>(load_f32(&exponential_curve_negative_one_006ea4a8)) /
         static_cast<double>(load_f32(record + 0x24)));
    word(record, 0x878 + index * 4) = store_f32(static_cast<float>(std::exp(exponent)));
  }
  word(record, 0x8e4) = word<U>(record, 0x8e8);
  word(record, 0x8ec) = 0;
  word(record, 0x8f0) = 0x41000000;
  word(record, 0x8f4) = 0x1b;

  for (U index = 0; index < 0x1d; ++index) {
    const double exponent =
        one_d - static_cast<double>(static_cast<std::int32_t>(index)) *
                    static_cast<double>(load_f32(&surface_eighth_006f4614));
    const double scale =
        static_cast<double>(load_f32(&recorded_bank_constant_006f58a0)) *
        static_cast<double>(load_f32(record + 0x38)) *
        static_cast<double>(load_f32(model_row_view_006f58e4));
    word(record, 0x8f8 + index * 4) =
        store_f32(static_cast<float>(std::exp(exponent) * scale));
  }
  word(record, 0x964) = word<U>(record, 0x968);
  word(record, 0x96c) = 0;
  word(record, 0x970) = 0x3a83126f;
  word(record, 0x974) = 0x1b;

  const double curve_exp = static_cast<double>(load_f32(record + 0x30));
  const double base = std::pow(power_base, curve_exp);
  const double slope =
      std::pow(power_base, curve_exp - load_f64(&track_constant_006e9808)) *
      curve_exp;
  word(record, 0x978) = store_f32(static_cast<float>(base - power_base * slope));
  word(record, 0x97c) = store_f32(static_cast<float>(base - half_d * slope));
  word(record, 0x980) = store_f32(static_cast<float>(
      base - load_f64(&recorded_bank_constant_006ef6d0) * slope));

  for (U index = 3; index < 0x1d; ++index) {
    const double x =
        static_cast<double>(static_cast<std::int32_t>(index)) *
        static_cast<double>(load_f32(&preparation_literal_006f0e78)) *
        static_cast<double>(load_f32(&recorded_bank_constant_006f58e0));
    word(record, 0x978 + index * 4) =
        store_f32(static_cast<float>(std::pow(x, static_cast<double>(load_f32(record + 0x30)))));
  }
  word(record, 0x9e4) = word<U>(record, 0x9e8);

  const float step_rate = static_cast<float>(
      static_cast<double>(load_f32(&recorded_bank_step_0074fd74)) /
      static_cast<double>(load_f32(record + 0x2c)));
  network::store_protected_float_0051c3f0(record + 0xdc, nullptr, &step_rate);
  const float inv_3c = static_cast<float>(
      one_d / static_cast<double>(load_f32(record + 0x3c)));
  network::store_protected_float_0051c3f0(record + 0x108, nullptr, &inv_3c);
}
} // namespace nr2003::core

#undef BANK_WEATHER
#undef BANK_POWER
#undef BANK_POWER_BASE
#undef BANK_HALF
#undef BANK_FOUR
#undef BANK_ONE
#endif
