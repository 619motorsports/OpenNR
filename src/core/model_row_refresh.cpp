#include "../platform/msvc_alias.h"
#include "game_main.h"
#include "game_server_session_configure.h"
#include "game_server_session_transition.h"
#include "graphics/main_model_render_preparation.h"
#include "graphics/main_model_render_selection.h"
#include "model_frame_lookups.h"
#include "model_row_condition.h"
#include "network/context_protected_values.h"
#include "network/context_protocol.h"
#include "network/socket_service.h"
#include "physics/track_material_profile.h"
#include "server_material_state.h"
#include <cmath>
#include <cstring>

#if defined(NR2003_SERVER_FOREGROUND)
#include "recorded_model_activation.h"
#endif

#pragma runtime_checks("", off)
// Inline assembly refers to C++ locals while native calls have pushed
// arguments.
#pragma optimize("y", off)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
std::int32_t __cdecl task_get_rate_005f7760();
void __cdecl track_material_auxiliary_0050fbf0(std::uint32_t); // ST0
void __cdecl write_model_render_edge_0054cf10(void *, std::uint32_t, void *,
                                              void *, void *, void *,
                                              std::uint32_t);
void __cdecl update_model_render_edge_0054d090(void *, std::uint32_t, void *,
                                               void *, void *, void *,
                                               std::uint32_t, std::uint32_t);
std::uint32_t __cdecl
emit_model_render_sparks_00583530(void *, void *, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl
emit_model_render_dust_005830a0(void *, void *, std::uint32_t, std::uint32_t);
#define ROW_REFRESH_ENTRY refresh_0054d120
#define ROW_REFRESH_STORE store_protected_float_0051bf00
#define ROW_REFRESH_SESSION load_session_float_0054f660
#define ROW_REFRESH_SCALE model_frame_scale_00579a00
#define ROW_REFRESH_OFFSET model_frame_offset_005799f0
#define ROW_REFRESH_CHANNEL model_frame_channel_00579990
#define ROW_REFRESH_THRESHOLD model_row_threshold_0074b9bc
#define ROW_REFRESH_AUX track_material_auxiliary_0050fbf0
#define ROW_REFRESH_HEAT track_tire_heat_value_0050fba0
#define ROW_REFRESH_WEIGHT surface_weight_006f54b8
#define ROW_REFRESH_GRIP track_material_grip_0050fbd0
#define ROW_REFRESH_FORCE update_force_0054ed70
#define ROW_REFRESH_WEAR update_damage_0054e500
#else
namespace nr2003::network {
using core::load_session_float_0054fb50;
using core::model_frame_channel_00579e80;
using core::model_frame_offset_00579ee0;
using core::model_frame_scale_00579ef0;
using core::model_row_heat_00510090;
using core::model_row_view_0074c954;
using core::ModelRowCondition;
using nr::physics::track_material_auxiliary_005100e0;
using nr::physics::track_material_grip_005100c0;
#define ROW_REFRESH_ENTRY refresh_0054d610
#define ROW_REFRESH_STORE store_protected_float_0051c3f0
#define ROW_REFRESH_SESSION load_session_float_0054fb50
#define ROW_REFRESH_SCALE model_frame_scale_00579ef0
#define ROW_REFRESH_OFFSET model_frame_offset_00579ee0
#define ROW_REFRESH_CHANNEL model_frame_channel_00579e80
#define ROW_REFRESH_THRESHOLD model_row_view_0074c954
#define ROW_REFRESH_AUX track_material_auxiliary_005100e0
#define ROW_REFRESH_HEAT model_row_heat_00510090
#define ROW_REFRESH_WEIGHT surface_weight_006f64b8
#define ROW_REFRESH_GRIP track_material_grip_005100c0
#define ROW_REFRESH_FORCE update_force_0054f260
#define ROW_REFRESH_WEAR update_damage_0054e9f0
#endif

#if !defined(NR2003_SERVER_FOREGROUND)
namespace {
#endif
// Share the native Float32 words with Server's recorded bank configuration.
const std::uint32_t threshold_bias_006ed350 = 0x43889333;
const std::uint32_t response_base_006f48e4 = 0x3f9ae148;
const std::uint32_t wear_interval_006e8824 = 0x3e4ccccd;
#if !defined(NR2003_SERVER_FOREGROUND)
} // namespace
#endif

namespace {
using Word = std::uint32_t;
using Byte = std::uint8_t;
using network::xor_bytes_00425e80;

#pragma pack(push, 1)
template <class T> struct Unaligned {
  T value;
};
struct ProtectedFloat {
  Word *volatile data;
  Word *volatile check;
  Word *volatile key;
};
#pragma pack(pop)
NR_ASSERT_LAYOUT_32((sizeof(ProtectedFloat) == 0x0c), "");

template <class T = Word> volatile T &field(const void *base, Word offset = 0) {
  return reinterpret_cast<volatile Unaligned<T> *>(
             reinterpret_cast<std::uintptr_t>(base) + offset)
      ->value;
}

float bits_to_float(Word bits) {
  float value;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

Word float_to_bits(float value) {
  Word bits;
  std::memcpy(&bits, &value, sizeof(bits));
  return bits;
}

float read_row_float(const void *base, Word offset = 0) {
  return bits_to_float(field(base, offset));
}

void write_row_float(void *base, Word offset, float value) {
  field(base, offset) = float_to_bits(value);
}

#if defined(NR2003_SERVER_FOREGROUND)
float read_threshold() { return model_row_threshold_0074b9bc; }
void write_threshold(float value) { model_row_threshold_0074b9bc = value; }
#else
float read_threshold() { return read_row_float(model_row_view_0074c954); }
void write_threshold(float value) {
  field(model_row_view_0074c954) = float_to_bits(value);
}
#endif

double query_auxiliary(Word surface) {
  return reinterpret_cast<double(__cdecl *)(Word)>(&ROW_REFRESH_AUX)(surface);
}

double query_grip(Word surface) {
  return reinterpret_cast<double(__cdecl *)(Word)>(&ROW_REFRESH_GRIP)(surface);
}

#if defined(NR2003_SERVER_FOREGROUND)
constexpr Byte *cell(Word address) {
  return server_zero_state_00760000 + (address - 0x760000u);
}
Byte *ambient_value() { return cell(0xe0a8a0); }
Byte *wind_value() { return cell(0xbf2a70); }
Byte *wear_load() { return cell(0xc0771c); }
auto *value_mask() { return protected_values::mask(); }
auto &value_fault() { return *protected_values::fault(); }
constexpr auto enter_lock = lock_protected_005f53a0;
constexpr auto leave_lock = unlock_protected_005f53b0;
constexpr auto read_timestamp = rdtsc_005cf80c;
constexpr auto refill = refill_key_004f63d0;
constexpr auto relocate = relocate_protected_0051c0e0;
constexpr auto selected_model = selected_model_index_0055a610;
constexpr auto model_at = model_render_record_00562a80;
constexpr auto task_rate = task_get_rate_005f7760;
constexpr auto emit_sparks = emit_model_render_sparks_00583530;
constexpr auto emit_dust = emit_model_render_dust_005830a0;
constexpr auto create_edge = write_model_render_edge_0054cf10;
constexpr auto update_edge = update_model_render_edge_0054d090;
#else
Byte *ambient_value() { return core::model_row_view_00e0b830; }
Byte *wind_value() { return model_frame_view_00bf3a00; }
Byte *wear_load() { return core::model_row_view_00c086ac; }
auto *value_mask() { return &protected_mask_00f72118; }
volatile auto &value_fault() { return protected_fault_00f7212c; }
constexpr auto enter_lock = lock_protected_005f5890;
constexpr auto leave_lock = unlock_protected_005f58a0;
constexpr auto read_timestamp = core::rdtsc_005cfcfc;
constexpr auto refill = refill_key_004f68c0;
constexpr auto relocate = relocate_protected_0051c5d0;
constexpr auto selected_model = core::selected_server_model_0055ab00;
constexpr auto model_at = core::server_model_interface_00562f70;
constexpr auto task_rate = task_rate_005f7c50;
constexpr auto emit_sparks = emit_model_render_sparks_00583a20;
constexpr auto emit_dust = emit_model_render_dust_00583590;
constexpr auto create_edge = write_model_render_edge_0054d400;
constexpr auto update_edge = update_model_render_edge_0054d580;
#endif

ProtectedFloat *record(Byte *row, Word offset) {
  return reinterpret_cast<ProtectedFloat *>(row + offset);
}

Byte *record_lock(ProtectedFloat *value) {
  return reinterpret_cast<Byte *>(value) + sizeof(ProtectedFloat);
}

Word read_packet(ProtectedFloat *value) {
  Word result;
  auto *lock = record_lock(value);
  enter_lock(lock);
  const auto *key = value->key;
  const auto *data = value->data;
  xor_bytes_00425e80(value, nullptr, &result, data, key, sizeof(result));
  leave_lock(lock);
  return result;
}

// The row uses these direct reads as well as the XOR-packet path above.
enum class ReadOrder { key_pointer_first, data_pointer_first, key_word_first };

template <ReadOrder order = ReadOrder::key_pointer_first>
Word read_word(ProtectedFloat *value) {
  auto *lock = record_lock(value);
  enter_lock(lock);
  const auto *first =
      order == ReadOrder::data_pointer_first ? value->data : value->key;
  const auto *second =
      order == ReadOrder::data_pointer_first ? value->key : value->data;
  Word bits;
  if constexpr (order == ReadOrder::key_pointer_first) {
    const Word data_bits = field(second);
    bits = data_bits ^ field(first);
  } else {
    const Word first_bits = field(first);
    bits = first_bits ^ field(second);
  }
  leave_lock(lock);
  return bits;
}

void store_float(ProtectedFloat *value, const float *input) {
  // The row discards the protected store's x87 return without rounding.
  (void)ROW_REFRESH_STORE(value, nullptr, input);
}

Word timestamp() { return static_cast<Word>(read_timestamp()); }

// DBC0..DC93, DD34..DDFE and E3E5..E4BE. The clear path rekeys with
// one timestamp instead of the byte refill and writes the data word directly.
enum class WriteKind { first_limit, second_limit, clear_clock };

template <WriteKind kind>
void overwrite(ProtectedFloat *value, const volatile Word &input) {
  auto *lock = record_lock(value);
  enter_lock(lock);
  const auto *check = value->check;
  const volatile Word &live_mask = *value_mask();
  Word mask;
  Word check_bits;
  if constexpr (kind == WriteKind::first_limit) {
    check_bits = field(check);
    mask = live_mask;
  } else {
    mask = live_mask;
    check_bits = field(check);
  }
  const Word expected = check_bits ^ mask;
  if (expected != field(value->data)) {
    Word stamp;
    do {
      stamp = timestamp();
      value_fault() = stamp;
    } while (stamp == 0);
  }
  if ((timestamp() & 0x3f) == 0) {
    auto *key = value->key;
    if constexpr (kind == WriteKind::clear_clock)
      field(key) = timestamp();
    else
      refill(value, nullptr, key, 4);
  }
  const auto *key = value->key;
  auto *data = value->data;
  if constexpr (kind == WriteKind::clear_clock)
    field(data) = field(key) ^ input;
  else
    xor_bytes_00425e80(value, nullptr, data, const_cast<const Word *>(&input),
                       key, 4);
  data = value->data;
  auto *new_check = value->check;
  xor_bytes_00425e80(value, nullptr, new_check, value_mask(), data, 4);

  if ((timestamp() & 0x3ff) == 0)
    value->key = static_cast<Word *>(relocate(value, nullptr, value->key));
  if ((timestamp() & 0x1ff) == 0)
    value->data = static_cast<Word *>(relocate(value, nullptr, value->data));
  if ((timestamp() & 0x7ff) == 0)
    value->check = static_cast<Word *>(relocate(value, nullptr, value->check));
  leave_lock(lock);
}

bool greater(Word left, const volatile Word &right) {
  return bits_to_float(left) > bits_to_float(right);
}

bool less(Word left, Word right) {
  return bits_to_float(left) < bits_to_float(right);
}

// Use the caller's x87 precision and rounding mode. The inputs here are all
// native Float32 words; these names retain the Server addresses for audit.
const Word zero = 0;
const Word one = 0x3f800000;
const Word half = 0x3f000000;
const Word speed_floor_006e94cc = 0x3dcccccd;
const Word speed_blend_006e9470 = 0x3ecccccd;
const Word thermal_average_006f4938 = 0x3eaaaa3b;
const Word speed_ceiling_006e9630 = 0x41400000;
const Word speed_base_006f4894 = 0x3e6631f9;
const Word speed_scale_006f488c = 0x3cd013a9;
const Word low_speed_divisor_006f43c0 = 0x3daaaaab;
const Word response_floor_006ec020 = 0x3f666666;
const Word response_decay_006f4934 = 0x3974aa50;
const Word slip_floor_006e962c = 0x40400000;
const Word slip_ceiling_006e9478 = 0x41200000;
const Word slip_ramp_006f4930 = 0x3e124925;
const Word spark_slip_006f2e2c = 0x40c00000;
const Word spark_floor_006f492c = 0x462be000;
const Word spark_scale_006e9480 = 0x3727c5ac;
const Word minimum_motion_squared_006f4928 = 0x3c23d70b;
const Word bias_high_006f4924 = 0x3e5f66f9;
const Word bias_low_006f491c = 0xbe5f66f9;
const Word light_weight_006e9504 = 0x3f19999a;
const Word heavy_weight_006f4920 = 0x3fb33333;
const Word bias_scale_006f4918 = 0x4092ad59;
const Word four_006e8804 = 0x40800000;
const Word temperature_limit_006f4914 = 0x428c0000;
const Word thermal_exponent_006f4910 = 0x3b83126f;
const Word cooling_scale_006f490c = 0x3f99999a;
const Word grip_exponent_006f4908 = 0xbc800000;
const Word heat_boost_floor_006e9620 = 0x41100000;
const Word heat_boost_scale_006f3a50 = 0x3de38e39;
const Word two = 0x40000000;
const Word link_scale_006ed5e0 = 0x41900000;
const Word lateral_transfer_006e948c = 0x3ca3d70a;
const Word three_halves_006e9494 = 0x3fc00000;
const Word edge_speed_bias_006f48dc = 0x41c80000;
const Word edge_floor_006f48d4 = 0x3eae147b;
const Word edge_ceiling_006f48d8 = 0x40000000;
const Word dust_rate_scale_006f48d0 = 0x43aa0000;
const Word dust_floor_006f48c8 = 0x42b40000;
const Word dust_ceiling_006f48cc = 0x43520000;
const Word effect_floor_006e94a4 = 0x3c23d70a;
const Word quarter_006e950c = 0x3e800000;
const volatile Byte edge_surface_006f5508[]{0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0,
                                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

// 0054D120..0054D36D. Each explicit store is a Float32 rounding boundary.
void publish_initial_response(Byte *row) {
  const auto *ambient = ambient_value();
  write_threshold(static_cast<float>(
      static_cast<double>(read_row_float(ambient)) +
      static_cast<double>(bits_to_float(threshold_bias_006ed350))));
  const auto count = field<std::int32_t>(row, 0x2b8);
  if (count > 0) {
    const double inv_count = 1.0 / static_cast<double>(count);
    write_row_float(row, 0x2ac,
                    static_cast<float>(inv_count * read_row_float(row, 0x2ac)));
    write_row_float(row, 0x2b0,
                    static_cast<float>(inv_count * read_row_float(row, 0x2b0)));
    write_row_float(row, 0x2b4,
                    static_cast<float>(inv_count * read_row_float(row, 0x2b4)));
  }
  const Word surface_kind = field(row, 0x2c0);
  const float load = read_row_float(row, 0x2cc);
  const float squareTerm = static_cast<float>(
      static_cast<double>(ROW_REFRESH_SCALE(surface_kind)) *
      static_cast<double>(load) * static_cast<double>(load));
  const double total_response =
      static_cast<double>(ROW_REFRESH_OFFSET(surface_kind)) +
      static_cast<double>(squareTerm);
  write_row_float(row, 0x2c4, static_cast<float>(total_response));
  if (total_response > 1.0)
    field(row, 0x2c4) = one;

  auto *center = record(row, 0x1e4);
  auto *inner = record(row, 0x210);
  auto *outer = record(row, 0x23c);
  if (less(field(row), speed_floor_006e94cc)) {
    field(row, 0x2a0) = zero;
  } else {
    const float centerValue = bits_to_float(read_packet(center));
    const float outerValue = static_cast<float>(ROW_REFRESH_SESSION(outer));
    const double innerValue = ROW_REFRESH_SESSION(inner);
    const double threshold = static_cast<double>(read_threshold());
    const double blended =
        (((innerValue + static_cast<double>(outerValue) +
           static_cast<double>(centerValue)) *
              static_cast<double>(bits_to_float(thermal_average_006f4938)) -
          threshold) *
             static_cast<double>(bits_to_float(speed_blend_006e9470)) +
         threshold) /
        threshold * static_cast<double>(read_row_float(row));
    write_row_float(row, 0x2a0, static_cast<float>(blended));
  }

  const float response_pressure = read_row_float(row, 0x2a0);
  const double speed_num =
      static_cast<double>(bits_to_float(speed_base_006f4894)) *
      static_cast<double>(bits_to_float(speed_scale_006f488c)) *
      static_cast<double>(bits_to_float(speed_scale_006f488c));
  const double initial_speed =
      response_pressure > bits_to_float(speed_ceiling_006e9630)
          ? speed_num / static_cast<double>(response_pressure)
          : speed_num *
                static_cast<double>(bits_to_float(low_speed_divisor_006f43c0));
  write_row_float(row, 0x2a4, static_cast<float>(initial_speed));
  write_row_float(
      row, 0x298,
      static_cast<float>(
          (static_cast<double>(response_pressure) /
           static_cast<double>(read_row_float(row, 4))) *
              static_cast<double>(bits_to_float(response_floor_006ec020)) +
          static_cast<double>(bits_to_float(speed_floor_006e94cc))));

  const float centerValue = bits_to_float(read_packet(center));
  const float divisor = static_cast<float>(
      (static_cast<double>(read_row_float(row, 0x2a0)) /
       static_cast<double>(read_row_float(row, 8))) *
          static_cast<double>(bits_to_float(response_floor_006ec020)) +
      static_cast<double>(bits_to_float(speed_floor_006e94cc)));
  const float innerValue = static_cast<float>(ROW_REFRESH_SESSION(inner));
  const double outerValue = ROW_REFRESH_SESSION(outer);
  const Word surface_for_channel = field(row, 0x2c0);
  const float response_ratio = read_row_float(row, 0x298);
  const double decayed =
      static_cast<double>(bits_to_float(response_base_006f48e4)) -
      (outerValue + static_cast<double>(innerValue) +
       static_cast<double>(centerValue)) *
          static_cast<double>(bits_to_float(response_decay_006f4934));
  const double denom =
      2.0 * (static_cast<double>(divisor) *
             static_cast<double>(read_row_float(row, 0x34)));
  write_row_float(row, 0x29c, static_cast<float>(decayed / denom));
  write_row_float(
      row, 0x2a8,
      static_cast<float>(
          static_cast<double>(ROW_REFRESH_CHANNEL(19u, surface_for_channel)) *
          static_cast<double>(response_ratio)));
  write_row_float(
      row, 0x2c4,
      static_cast<float>(static_cast<double>(read_row_float(row, 0x2c4)) /
                         static_cast<double>(read_row_float(row, 0x298))));
}

// 0054D36E..0054D512. The x87 slip sum stays unrounded through the gates.
void publish_slip_and_sparks(Byte *row) {
  write_row_float(
      row, 0x2d4,
      static_cast<float>(static_cast<double>(read_row_float(row, 0x2c8)) *
                         static_cast<double>(read_row_float(row, 0x2cc))));
  const double slip_x = static_cast<double>(read_row_float(row, 0x2dc)) *
                        static_cast<double>(read_row_float(row, 0x2e8)) *
                        static_cast<double>(read_row_float(row, 0x2e4));
  const double slip_y = static_cast<double>(read_row_float(row, 0x2d8)) *
                        static_cast<double>(read_row_float(row, 0x2ec)) *
                        static_cast<double>(read_row_float(row, 0x2e4));
  write_row_float(row, 0x2d0,
                  static_cast<float>(std::sqrt(slip_y * slip_y + slip_x * slip_x)));

  const float absA = bits_to_float(field(row, 0x2e8) & 0x7fffffffu);
  const float absB = bits_to_float(field(row, 0x2ec) & 0x7fffffffu);
  const double slip_sum = static_cast<double>(absB) + static_cast<double>(absA) +
                          static_cast<double>(read_row_float(row, 0x2cc));
  const double slip_floor = static_cast<double>(bits_to_float(slip_floor_006e962c));
  if (slip_sum < slip_floor) {
    field(row, 0x2d0) = 0;
    field(row, 0x2d4) = 0;
  } else if (slip_sum <
             static_cast<double>(bits_to_float(slip_ceiling_006e9478))) {
    const double ramp =
        (slip_sum - slip_floor) *
        static_cast<double>(bits_to_float(slip_ramp_006f4930));
    write_row_float(row, 0x2d0,
                    static_cast<float>(ramp * read_row_float(row, 0x2d0)));
    write_row_float(row, 0x2d4,
                    static_cast<float>(ramp * read_row_float(row, 0x2d4)));
  }

  bool emit = false;
  Word strength = 0;
  const Word kind = field(row, 0x2c0);
  if (kind - 6u <= 2u &&
      slip_sum > static_cast<double>(bits_to_float(spark_slip_006f2e2c))) {
    const double energy =
        static_cast<double>(bits_to_float(ROW_REFRESH_WEIGHT[kind])) *
            static_cast<double>(read_row_float(row, 0x2d4)) +
        (static_cast<double>(read_row_float(row, 0x2d0)) -
         static_cast<double>(bits_to_float(spark_floor_006f492c)));
    if (energy > 0.0) {
      const double scaled =
          energy * static_cast<double>(bits_to_float(spark_scale_006e9480));
      strength = scaled > 1.0 ? one : float_to_bits(static_cast<float>(scaled));
      emit = true;
    }
  }
  if (emit) {
    const auto *model = model_at(selected_model());
    const auto *target = field<void *>(model, 0x5ae);
    if (target)
      emit_sparks(row + 0x9ec, row + 0x9f8, field(target, 0x3c), strength);
  }
}

struct ThermalFrame {
  Word rate;
  Word time;
  Word weights[3];
  Word coupling;
  Word heat;
  Word heatTransfer;
  Word slipTransfer;
  Word grip;
  Word heatRatio;
  Word inverseMass;
  Word inverseCapacity;
  Word slipMagnitude;
  Word ambientFirst;
  Word ambientSecond;
  void *target;
};

// 0054D513..0054D93C. Read both material packets before choosing the target.
void prepare_thermal_frame(Byte *row, ThermalFrame &frame) {
  const auto rate = task_rate();
  float effectScale = read_row_float(row, 0x0c);
  Word surface = field(row, 0x2c0);
  const float floatRate = static_cast<float>(rate);
  const float seconds = static_cast<float>(1.0 / static_cast<double>(floatRate));
  float auxiliary = static_cast<float>(query_auxiliary(surface));
  const double heat_value = static_cast<double>(ROW_REFRESH_HEAT()) *
                            static_cast<double>(auxiliary);
  surface = field(row, 0x2c0);
  const float nextEffectScale = read_row_float(row, 0x0c);
  Word heat = float_to_bits(static_cast<float>(
      heat_value * static_cast<double>(effectScale) *
      static_cast<double>(read_row_float(row, 0x2d0)) * 0.5));
  effectScale = nextEffectScale;
  auxiliary = static_cast<float>(query_auxiliary(surface));
  Word slip = float_to_bits(static_cast<float>(
      static_cast<double>(ROW_REFRESH_HEAT()) * static_cast<double>(auxiliary) *
      static_cast<double>(effectScale) *
      static_cast<double>(read_row_float(row, 0x2d4))));

  frame.rate = float_to_bits(floatRate);
  frame.time = float_to_bits(seconds);
  const auto *model = model_at(selected_model());
  void *target = field<void *>(model, 0x5ae);
  frame.target = target;
  if (target) {
    const double vx = static_cast<double>(read_row_float(target, 0x0c));
    const double vy = static_cast<double>(read_row_float(target, 0x10));
    const double vz = static_cast<double>(read_row_float(target, 0x14));
    const double motion_sq = vx * vx + vy * vy + vz * vz;
    if (motion_sq <
        static_cast<double>(bits_to_float(minimum_motion_squared_006f4928))) {
      heat = slip = 0;
    }
  }
  const std::int32_t side = (field(row, 0x6c) & 1) ? 1 : -1;
  const float bias = static_cast<float>(
      static_cast<double>(side) * static_cast<double>(read_row_float(row, 0x2bc)));
  double left_weight;
  double right_weight;
  if (bias > bits_to_float(bias_high_006f4924)) {
    left_weight = static_cast<double>(bits_to_float(light_weight_006e9504));
    right_weight = static_cast<double>(bits_to_float(heavy_weight_006f4920));
  } else if (bias < bits_to_float(bias_low_006f491c)) {
    left_weight = static_cast<double>(bits_to_float(heavy_weight_006f4920));
    right_weight = static_cast<double>(bits_to_float(light_weight_006e9504));
  } else {
    const float blended_bias = static_cast<float>(
        static_cast<double>(bias) *
        static_cast<double>(bits_to_float(bias_scale_006f4918)) *
        static_cast<double>(bits_to_float(speed_blend_006e9470)));
    left_weight = 1.0 - static_cast<double>(blended_bias);
    right_weight = static_cast<double>(blended_bias) + 1.0;
  }
  const double height_root = std::sqrt(
      (static_cast<double>(read_row_float(row, 0x2a0)) *
       static_cast<double>(bits_to_float(response_floor_006ec020))) /
          (static_cast<double>(read_row_float(row, 8)) - 4.0) +
      static_cast<double>(bits_to_float(speed_floor_006e94cc)));
  const double inv_height = 1.0 / height_root;
  const float inv_height_f = static_cast<float>(inv_height);
  frame.weights[0] = float_to_bits(static_cast<float>(inv_height * left_weight));
  frame.weights[1] = float_to_bits(static_cast<float>(height_root));
  frame.weights[2] =
      float_to_bits(static_cast<float>(static_cast<double>(inv_height_f) * right_weight));

  Word hottest = read_packet(record(row, 0x160));
  for (Word offset = 0x18c; offset <= 0x1b8; offset += 0x2c) {
    auto *value = record(row, offset);
    if (ROW_REFRESH_SESSION(value) > static_cast<double>(bits_to_float(hottest))) {
      hottest = float_to_bits(static_cast<float>(ROW_REFRESH_SESSION(value)));
    }
  }
  auto *inner = record(row, 0x210);
  auto *outer = record(row, 0x23c);
  const float centerValue = bits_to_float(read_packet(record(row, 0x1e4)));
  const float thermalBaseline = read_row_float(row, 0x54);
  const float innerValue = static_cast<float>(ROW_REFRESH_SESSION(inner));
  const double outerValue = ROW_REFRESH_SESSION(outer);
  const double delta_exact =
      ((outerValue + static_cast<double>(innerValue) +
        static_cast<double>(centerValue)) *
           static_cast<double>(bits_to_float(thermal_average_006f4938)) +
       static_cast<double>(bits_to_float(hottest))) *
          0.5 -
      static_cast<double>(thermalBaseline);
  const float thermalDelta = static_cast<float>(delta_exact);
  const float tempLimit = bits_to_float(temperature_limit_006f4914);
  double clamped_delta;
  float cooling_factor;
  if (!(delta_exact < static_cast<double>(tempLimit))) {
    clamped_delta = static_cast<double>(tempLimit);
    cooling_factor = bits_to_float(four_006e8804);
  } else if (thermalDelta < 0.0f) {
    clamped_delta = static_cast<double>(thermalDelta);
    cooling_factor = bits_to_float(cooling_scale_006f490c);
  } else {
    clamped_delta = static_cast<double>(thermalDelta);
    cooling_factor = bits_to_float(four_006e8804);
  }
  const double exp_minus_one =
      std::exp(clamped_delta *
               static_cast<double>(bits_to_float(thermal_exponent_006f4910))) -
      1.0;
  frame.coupling = float_to_bits(static_cast<float>(
      1.0 - exp_minus_one * exp_minus_one * static_cast<double>(cooling_factor)));
  frame.heat = heat;
  const Word slipMagnitude = field(row, 0x2f0) & 0x7fffffffu;
  frame.slipMagnitude = slipMagnitude;

  const double pressure_diff =
      static_cast<double>(read_row_float(row, 0x2a0)) -
      (static_cast<double>(read_row_float(row, 8)) - 4.0);
  const double grip_val =
      std::exp(pressure_diff * pressure_diff *
               static_cast<double>(bits_to_float(grip_exponent_006f4908))) *
          static_cast<double>(bits_to_float(speed_floor_006e94cc)) +
      static_cast<double>(bits_to_float(response_floor_006ec020));
  const float inverseMass =
      static_cast<float>(1.0 / static_cast<double>(read_row_float(row, 0x10)));
  const float inverseCapacity =
      static_cast<float>(1.0 / static_cast<double>(read_row_float(row, 0x14)));
  const float heatRatio = static_cast<float>(
      static_cast<double>(inverseMass) * static_cast<double>(bits_to_float(heat)));
  frame.grip = float_to_bits(static_cast<float>(grip_val));
  frame.inverseMass = float_to_bits(inverseMass);
  frame.inverseCapacity = float_to_bits(inverseCapacity);
  frame.heatRatio = float_to_bits(heatRatio);

  Word heatTransfer = heat;
  if (less(slipMagnitude, heat_boost_floor_006e9620)) {
    const double slip_mag = static_cast<double>(bits_to_float(slipMagnitude));
    const double boost =
        static_cast<double>(bits_to_float(heat_boost_scale_006f3a50));
    heatTransfer = float_to_bits(
        static_cast<float>(slip_mag * static_cast<double>(bits_to_float(heat)) * boost));
    slip = float_to_bits(
        static_cast<float>(slip_mag * static_cast<double>(bits_to_float(slip)) * boost));
  }
  frame.heatTransfer = heatTransfer;
  frame.slipTransfer = slip;

  const auto *wind = wind_value();
  const auto *link = field<void *>(row, 0x70);
  const double ambient_scale =
      std::sqrt(static_cast<double>(read_row_float(wind)) + 2.0) *
      static_cast<double>(seconds) *
      static_cast<double>(bits_to_float(link_scale_006ed5e0));
  frame.ambientFirst = float_to_bits(
      static_cast<float>(static_cast<double>(read_row_float(link, 0x14)) * ambient_scale));
  frame.ambientSecond = float_to_bits(
      static_cast<float>(static_cast<double>(read_row_float(link, 0x18)) * ambient_scale));
}

// 0054D93D..0054DE0F. Each transfer and each publication rounds separately.
Word transfer_lanes(Byte *row, const ThermalFrame &frame) {
  const double heat = static_cast<double>(bits_to_float(frame.heatTransfer));
  const double slip = static_cast<double>(bits_to_float(frame.slipTransfer));
  const double inverseMass =
      static_cast<double>(bits_to_float(frame.inverseMass));
  const double inverseCapacity =
      static_cast<double>(bits_to_float(frame.inverseCapacity));
  const double time = static_cast<double>(bits_to_float(frame.time));
  const double ambientFirst =
      static_cast<double>(bits_to_float(frame.ambientFirst));
  const double ambientSecond =
      static_cast<double>(bits_to_float(frame.ambientSecond));
  Word peak = 0;
  for (Word lane = 0; lane != 3; ++lane) {
    auto *first = record(row, 0x160 + lane * 0x2c);
    auto *second = record(row, 0x1e4 + lane * 0x2c);
    const double beforeFirst =
        static_cast<double>(bits_to_float(read_word(first)));
    const double beforeSecond =
        static_cast<double>(bits_to_float(read_word(second)));
    const float transfer = static_cast<float>(
        (beforeFirst - beforeSecond) *
        static_cast<double>(read_row_float(row, 0x50)));
    const double firstPacket =
        static_cast<double>(bits_to_float(read_packet(first)));
    const double weight =
        static_cast<double>(bits_to_float(frame.weights[lane]));
    float next = static_cast<float>(
        (heat * weight - static_cast<double>(transfer)) * inverseMass * time +
        firstPacket);
    store_float(first, &next);

    const double secondPacket =
        static_cast<double>(bits_to_float(read_packet(second)));
    next = static_cast<float>(
        (static_cast<double>(transfer) + slip) * inverseCapacity * time +
        secondPacket);
    store_float(second, &next);

    // The ambient pass samples each committed value, then decodes it
    // again under a separate lock before subtracting the rounded loss.
    const double firstSample =
        static_cast<double>(bits_to_float(read_word(first)));
    float loss = static_cast<float>(
        (firstSample - static_cast<double>(read_threshold())) * ambientFirst *
        inverseMass);
    const double firstCurrent =
        static_cast<double>(bits_to_float(read_packet(first)));
    next = static_cast<float>(firstCurrent - static_cast<double>(loss));
    store_float(first, &next);

    const double secondSample = static_cast<double>(
        bits_to_float(read_word<ReadOrder::key_word_first>(second)));
    loss = static_cast<float>(
        (secondSample - static_cast<double>(read_threshold())) * ambientSecond *
        inverseCapacity);
    const double secondCurrent =
        static_cast<double>(bits_to_float(read_packet(second)));
    next = static_cast<float>(secondCurrent - static_cast<double>(loss));
    store_float(second, &next);

    const auto &ceiling = field(row, 0x58);
    const Word secondLimit = read_word<ReadOrder::data_pointer_first>(second);
    if (greater(secondLimit, ceiling))
      overwrite<WriteKind::second_limit>(second, ceiling);
    if (greater(read_word(first), peak))
      peak = read_word<ReadOrder::data_pointer_first>(first);
    const Word firstLimit = read_word(first);
    if (greater(firstLimit, ceiling))
      overwrite<WriteKind::first_limit>(first, ceiling);
  }
  return peak;
}

// 0054DE10..0054E009. The two passes differ in how they sample the source pair.
void transfer_lateral(Byte *row, const ThermalFrame &frame) {
  auto *middle = record(row, 0x210);
  const double inverseCapacity =
      static_cast<double>(bits_to_float(frame.inverseCapacity));
  const double time = static_cast<double>(bits_to_float(frame.time));
  for (Word offset = 0x1e4; offset <= 0x23c; offset += 0x58) {
    auto *peer = record(row, offset);
    const Word middleSample = offset == 0x1e4
                                  ? read_word<ReadOrder::key_word_first>(middle)
                                  : read_packet(middle);
    const Word peerSample =
        offset == 0x1e4 ? read_word(peer) : read_packet(peer);
    const float transfer = static_cast<float>(
        (static_cast<double>(bits_to_float(middleSample)) -
         static_cast<double>(bits_to_float(peerSample))) *
        static_cast<double>(read_row_float(row, 0x50)) * inverseCapacity *
        time * static_cast<double>(bits_to_float(lateral_transfer_006e948c)));
    const double middleCurrent =
        static_cast<double>(bits_to_float(read_packet(middle)));
    float next = static_cast<float>(middleCurrent - static_cast<double>(transfer));
    store_float(middle, &next);
    const double peerCurrent =
        static_cast<double>(bits_to_float(read_packet(peer)));
    next = static_cast<float>(peerCurrent + static_cast<double>(transfer));
    store_float(peer, &next);
  }
}

Word edge_height(Byte *row) {
  const auto *link = field<void *>(row, 0x70);
  return float_to_bits(static_cast<float>(
      static_cast<double>(read_row_float(link, 0x0c)) -
      static_cast<double>(bits_to_float(effect_floor_006e94a4))));
}

void refresh_existing_edge(Byte *row, void *target, Word strength) {
  const Word wheel = field(row, 0x6c);
  const Word slot = wheel + selected_model() * 4u;
  update_edge(target, edge_height(row), row + 0xa04, row + 0xa34, row + 0x9ec,
              row + 0x9f8, strength, slot);
}

// 0054E00A..0054E29E. The bit estimate uses the rounded magnitude,
// but its two refinements use the unrounded magnitude.
void publish_edge_and_dust(Byte *row, const ThermalFrame &frame, Word peak) {
  auto *target = frame.target;
  if (!target)
    return;
  const Word heatRatio = frame.heatRatio;
  const double vx = static_cast<double>(read_row_float(row, 0x2f0));
  const double vy = static_cast<double>(read_row_float(row, 0x2e8));
  const double mag_sq = vx * vx + vy * vy;
  const Word magnitudeBits = float_to_bits(static_cast<float>(mag_sq));
  const double half_mag = 0.5 * mag_sq;
  const double estimate =
      static_cast<double>(bits_to_float((0xbe7ffffdu - magnitudeBits) >> 1));
  const double three_halves =
      static_cast<double>(bits_to_float(three_halves_006e9494));
  const double refined1 =
      estimate * (three_halves - estimate * estimate * half_mag);
  const double refined2 =
      refined1 * (three_halves - refined1 * refined1 * half_mag);
  const double edge_metric =
      static_cast<double>(bits_to_float(heatRatio)) /
      (mag_sq * refined2 +
       static_cast<double>(bits_to_float(edge_speed_bias_006f48dc)));
  const double edge_floor =
      static_cast<double>(bits_to_float(edge_floor_006f48d4));
  Word edge = 0;
  if (edge_metric > edge_floor) {
    edge = float_to_bits(static_cast<float>(
        (edge_metric - edge_floor) /
        (static_cast<double>(bits_to_float(edge_ceiling_006f48d8)) -
         edge_floor)));
  }

  Word dust = 0;
  const Word rate = frame.rate;
  if (greater(peak, field(row, 0x58))) {
    dust = float_to_bits(static_cast<float>(
        (static_cast<double>(bits_to_float(peak)) -
         static_cast<double>(read_row_float(row, 0x58))) *
        (static_cast<double>(bits_to_float(rate)) /
         static_cast<double>(bits_to_float(dust_rate_scale_006f48d0)))));
  }
  if (greater(heatRatio, dust_floor_006f48c8)) {
    const double dust_floor =
        static_cast<double>(bits_to_float(dust_floor_006f48c8));
    dust = float_to_bits(static_cast<float>(
        (static_cast<double>(bits_to_float(heatRatio)) - dust_floor) /
            (static_cast<double>(bits_to_float(dust_ceiling_006f48cc)) -
             dust_floor) +
        static_cast<double>(bits_to_float(dust))));
  }

  const Word surface = field(row, 0x2c0);
  auto &active = field<Byte>(row, 0xa38);
  if (!edge_surface_006f5508[surface])
    active = 0;
  if (greater(edge, effect_floor_006e94a4)) {
    if (greater(edge, one))
      edge = one;
    if (active) {
      refresh_existing_edge(row, target, edge);
    } else if (edge_surface_006f5508[surface]) {
      active = 1;
      create_edge(target, edge_height(row), row + 0xa04, row + 0xa34,
                  row + 0x9ec, row + 0x9f8, 0);
    }
  } else if (active) {
    if (edge_surface_006f5508[surface])
      refresh_existing_edge(row, target, 0);
    active = 0;
  }
  if (greater(dust, effect_floor_006e94a4)) {
    if (greater(dust, one))
      dust = one;
    emit_dust(row + 0x9ec, row + 0x9f8, field(target, 0x3c), dust);
  }
}

// 0054E29F..0054E4F1. Advance condition, accumulate wear time, then publish
// grip.
void publish_condition_and_grip(Byte *row, const ThermalFrame &frame) {
  auto *condition = reinterpret_cast<ModelRowCondition *>(row);
  const Word magnitude = float_to_bits(static_cast<float>(
                             static_cast<double>(read_row_float(row, 0x268)) *
                             static_cast<double>(read_row_float(row, 0x2cc)))) &
                         0x7fffffffu;
  const Word time = frame.time;
  condition->ROW_REFRESH_FORCE(time, magnitude);
  auto *wearClock = record(row, 0x134);
  const Word elapsed = read_packet(wearClock);
  float next = static_cast<float>(static_cast<double>(bits_to_float(elapsed)) +
                                  static_cast<double>(bits_to_float(time)));
  store_float(wearClock, &next);
  if (greater(read_word<ReadOrder::key_word_first>(wearClock),
              wear_interval_006e8824)) {
    Word weight = frame.weights[0];
    if (less(weight, frame.weights[1]))
      weight = frame.weights[1];
    if (less(weight, frame.weights[2]))
      weight = frame.weights[2];
    const Word load = field(wear_load()) & 0x7fffffffu;
    const float base_damage = static_cast<float>(
        static_cast<double>(bits_to_float(load)) *
            static_cast<double>(bits_to_float(frame.slipMagnitude)) *
            static_cast<double>(bits_to_float(quarter_006e950c)) +
        static_cast<double>(bits_to_float(frame.heat)));
    const Word damageTime = read_word(wearClock);
    const Word damage = float_to_bits(static_cast<float>(
        static_cast<double>(base_damage) *
        static_cast<double>(bits_to_float(weight))));
    condition->ROW_REFRESH_WEAR(damageTime, damage);
    overwrite<WriteKind::clear_clock>(wearClock, zero);
  }
  const Word surface = field(row, 0x2c0);
  write_row_float(
      row, 0xd0,
      static_cast<float>(query_grip(surface) *
                         static_cast<double>(read_row_float(row, 0xcc)) *
                         static_cast<double>(bits_to_float(frame.grip)) *
                         static_cast<double>(bits_to_float(frame.coupling))));
}
} // namespace

// Main 0054D610 and Server 0054D120. ECX is the sole argument.
void __thiscall ModelFrameCarRow::ROW_REFRESH_ENTRY() {
  auto *row = reinterpret_cast<Byte *>(this);
  publish_initial_response(row);
  publish_slip_and_sparks(row);
  ThermalFrame frame;
  prepare_thermal_frame(row, frame);
  const Word peak = transfer_lanes(row, frame);
  transfer_lateral(row, frame);
  publish_edge_and_dust(row, frame, peak);
  publish_condition_and_grip(row, frame);
}
} // namespace nr2003::{network, server}

#undef ROW_REFRESH_ENTRY
#undef ROW_REFRESH_STORE
#undef ROW_REFRESH_SESSION
#undef ROW_REFRESH_SCALE
#undef ROW_REFRESH_OFFSET
#undef ROW_REFRESH_CHANNEL
#undef ROW_REFRESH_THRESHOLD
#undef ROW_REFRESH_AUX
#undef ROW_REFRESH_HEAT
#undef ROW_REFRESH_WEIGHT
#undef ROW_REFRESH_GRIP
#undef ROW_REFRESH_FORCE
#undef ROW_REFRESH_WEAR

#pragma optimize("", on)
#pragma runtime_checks("", restore)
