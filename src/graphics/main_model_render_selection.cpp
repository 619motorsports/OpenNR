#include "main_model_render_selection.h"
#include "../physics/track_coordinates.h"
#include <cmath>

#if defined(NR2003_SERVER_FOREGROUND)
#define MODEL_SURFACE_WEIGHT surface_weight_006f54b8
#define MODEL_SURFACE_KIND surface_kind_006f5520
namespace nr2003::server {
#else
#define MODEL_SURFACE_WEIGHT surface_weight_006f64b8
#define MODEL_SURFACE_KIND surface_kind_006f6520
namespace nr2003::network {
#endif

// Both stock images use the same 20 words in each table.
const std::uint32_t MODEL_SURFACE_WEIGHT[20]{
    0,          0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x41a00000, 0x41a00000, 0x40000000, 0x40000000, 0,
    0,          0,          0x40000000, 0,          0x40000000,
    0x40000000, 0x40000000, 0,          0,          0};
const std::uint32_t MODEL_SURFACE_KIND[20]{0, 1, 1, 4, 1, 2, 2, 2, 3, 0,
                                           0, 0, 0, 0, 2, 2, 0, 0, 0, 0};
}

#undef MODEL_SURFACE_WEIGHT
#undef MODEL_SURFACE_KIND

#if defined(NR2003_SERVER_FOREGROUND)
#include "network/context_protected.h"
#include "network/context_protocol.h"

#include <cmath>
#include <cstring>
#include <intrin.h>

#pragma runtime_checks("", off)
#pragma optimize("", off)

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl update_model_render_offsets_00565740(void *);
void __cdecl
update_model_render_surface_coefficients_00556940(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);

// Stock Server .data bytes, not the Main style globals.
volatile std::uint32_t model_frame_styles_0074b9e0[2]{4, 1};

namespace {
using Word = std::uint32_t;

#pragma pack(push, 1)
template <class T> struct Unaligned {
  T value;
};
#pragma pack(pop)

template <class T = Word> volatile T &field(const void *base, Word offset = 0) {
  return reinterpret_cast<volatile Unaligned<T> *>(
             reinterpret_cast<std::uintptr_t>(base) + offset)
      ->value;
}

constexpr auto *cell(Word address) {
  return server_zero_state_00760000 + (address - 0x760000u);
}

const Word half_006e944c = 0x3f000000;
const Word zero_006e9454 = 0;
const Word minimum_006f42cc = 0xbe75c28f;

// 00560060..005600BA. The final two cases add the common frame and apply a
// bias. Guard against null chassis entry pointers before JIT/setup binding.
__declspec(noinline) float __cdecl model_frame_suspension_00560060(Word wheel) {
  float value = 0.0f;
  switch (wheel) {
  case 0: {
    const auto *frame = field<const std::uint8_t *>(cell(0xc07530));
    if (frame != nullptr)
      value = field<float>(frame, 0x4c);
    break;
  }
  case 1: {
    const auto *frame = field<const std::uint8_t *>(cell(0xc07380));
    if (frame != nullptr)
      value = field<float>(frame, 0x4c);
    break;
  }
  case 2: {
    const auto *a = field<const std::uint8_t *>(cell(0xc07524));
    const auto *b = field<const std::uint8_t *>(cell(0xc072c4));
    if (a != nullptr && b != nullptr)
      value = field<float>(a, 0x4c) + field<float>(b, 0x4c) + field<float>(cell(0xc0770c));
    break;
  }
  case 3: {
    const auto *a = field<const std::uint8_t *>(cell(0xc07528));
    const auto *b = field<const std::uint8_t *>(cell(0xc072c4));
    if (a != nullptr && b != nullptr)
      value = field<float>(a, 0x4c) + field<float>(b, 0x4c) - field<float>(cell(0xc0770c));
    break;
  }
  default:
    break;
  }
  return value;
}

// 00565680..00565734. Computes steering column render position and side offsets.
__declspec(noinline) void __cdecl
update_model_render_steering_00565680(void *model) {
  auto *base = static_cast<std::uint8_t *>(model);
  const auto *config = static_cast<const std::uint8_t *>(
      model_render_configuration_004284f0(base + 0x58e));

  const float yaw = field<float>(base, 0x1588);
  const float pitch = field<float>(base, 0x158c);
  const float radius = field<float>(config, 0x1bc);
  const double neg_sin_pitch_r = -std::sin(static_cast<double>(pitch)) * radius;

  field<float>(base, 0x1594) = static_cast<float>(
      field<float>(config, 0x1b0) -
      std::sin(static_cast<double>(yaw)) * neg_sin_pitch_r);
  field<float>(base, 0x1598) = static_cast<float>(
      field<float>(config, 0x1b4) +
      std::cos(static_cast<double>(yaw)) * neg_sin_pitch_r);
  field<float>(base, 0x159c) = static_cast<float>(
      field<float>(config, 0x1b8) +
      std::cos(static_cast<double>(pitch)) * radius);

  const bool negative = field<float>(config, 0x1b4) < 0.0f;
  field<float>(base, 0x15a4) = 0.0f;
  field<float>(base, 0x15a0) = negative ? -0.15f : 0.15f;
  field<float>(base, 0x15a8) = negative ? -0.7f : 0.7f;
}

} // namespace

// 00562A60..00562A74. The original sends the model in ECX.
__declspec(noinline) void *__fastcall
model_render_offset_00562a60(void *model) {
  return static_cast<std::uint8_t *>(model_render_configuration_004284f0(
             static_cast<std::uint8_t *>(model) + 0x58e)) +
         0x1c0;
}

// 00554C30..00554C4C. Read the selector again after the steering or offset
// update.
__declspec(noinline) Word __cdecl car_packet_flag_00554c30() {
  const auto mode = field(cell(0xbf5f10));
  return mode == 5 || mode == 6 || mode == 7;
}

// 00551390..00551395. Only AL carries the result.
__declspec(noinline) std::uint8_t __cdecl model_frame_enabled_00551390() {
  return field<std::uint8_t>(cell(0xbf5e74));
}

namespace {

std::uint32_t server_float_to_bits(float value) {
  std::uint32_t bits = 0;
  std::memcpy(&bits, &value, sizeof(bits));
  return bits;
}

float server_bits_to_float(std::uint32_t bits) {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

void publish_blend(void *model, bool complement, Word numerator,
                   const void *denominator) {
  const auto total = field<std::int32_t>(denominator);
  const auto current = field<std::int32_t>(cell(numerator));
  const auto value =
      complement ? static_cast<std::int32_t>(
                       static_cast<std::uint32_t>(total) -
                       static_cast<std::uint32_t>(current))
                 : current;
  field<float>(model, 0x1590) = static_cast<float>(
      static_cast<double>(value) / static_cast<double>(total));
}

// 00551770..005517E3. The enabled tail selects its own model, not the entry
// argument.
void refresh_selected_model() {
  auto *model = model_render_record_00562a80(selected_model_index_0055a610());
  field(cell(0xbf2a70)) = field(model, 0x5aa);
  auto *sample = cell(0xbf2d70);
  for (Word wheel = 0; wheel != 4; ++wheel, sample += 0xa39) {
    const auto surface = field(sample - 0x20);
    reinterpret_cast<ModelFrameCarRow *>(sample - 0x2e0)->refresh_0054d120();
    const auto auxiliary = field(sample);
    const auto material =
        static_cast<const volatile Word *>(surface_kind_006f5520)[surface];
    const float unweighted = field<float>(sample - 0x10);
    const float weighted =
        field<float>(sample - 0x0c) *
        server_bits_to_float(surface_weight_006f54b8[surface]);
    update_model_render_surface_coefficients_00556940(
        model, wheel, material, server_float_to_bits(weighted),
        server_float_to_bits(unweighted), auxiliary);
  }
}
} // namespace

// 005513A0..00551426: void-mangled export returning clamped height in ST(0).
extern "C" __declspec(noinline) float __cdecl
nr2003_server_model_frame_height_005513a0_impl(Word wheel) {
  float base = 0.0f;
  if (wheel < 2) {
    base = field<float>(cell(wheel == 0 ? 0xbf5de4 : 0xbf5dfc));
  } else {
    const double sway = std::sin(static_cast<double>(field<float>(cell(0xbf5e1c)))) *
                        static_cast<double>(field<float>(cell(0xc0740c)));
    const double origin = static_cast<double>(field<float>(cell(0xbf5e14)));
    base = static_cast<float>(wheel == 2 ? (origin + sway) : (origin - sway));
  }
  double height = static_cast<double>(model_frame_suspension_00560060(wheel)) +
                  static_cast<double>(base);
  const double zero_val = static_cast<double>(server_bits_to_float(zero_006e9454));
  const double min_val = static_cast<double>(server_bits_to_float(minimum_006f42cc));
  if (height > zero_val) {
    height = zero_val;
  } else if (height < min_val) {
    height = min_val;
  }
  return static_cast<float>(height);
}
#if defined(_MSC_VER)
#pragma comment(linker, "/alternatename:?model_frame_height_005513a0@server@nr2003@@YAXI@Z=_nr2003_server_model_frame_height_005513a0_impl")
#endif

// 00551430..0055145A. Select the fourth operand for every index above two.
extern "C" __declspec(noinline) float __cdecl
nr2003_server_model_frame_lateral_00551430_impl(Word wheel) {
  return field<float>(cell(wheel == 0   ? 0xbf5df4
                           : wheel == 1 ? 0xbf5e0c
                           : wheel == 2 ? 0xbf5e24
                                        : 0xbf5e2c));
}
#if defined(_MSC_VER)
#pragma comment(linker, "/alternatename:?model_frame_lateral_00551430@server@nr2003@@YAXI@Z=_nr2003_server_model_frame_lateral_00551430_impl")
#endif

// 00551460..0055148A. Return the selected memory load in ST(0).
extern "C" __declspec(noinline) float __cdecl
nr2003_server_model_frame_motion_00551460_impl(Word wheel) {
  return field<float>(cell(wheel == 0   ? 0xbf5df8
                           : wheel == 1 ? 0xbf5e10
                           : wheel == 2 ? 0xbf5e28
                                        : 0xbf5e30));
}
#if defined(_MSC_VER)
#pragma comment(linker, "/alternatename:?model_frame_motion_00551460@server@nr2003@@YAXI@Z=_nr2003_server_model_frame_motion_00551460_impl")
#endif

// Server 005514A0..005517E3 pairs with Main 00551990..00551CD3.
__declspec(noinline) void __cdecl
select_model_render_frame_005514a0(void *model_argument) {
  auto *model = static_cast<std::uint8_t *>(model_argument);
  for (Word wheel = 0; wheel != 4; ++wheel) {
    const auto offset = wheel * sizeof(float);
    field<float>(model, 0x1558 + offset) =
        nr2003_server_model_frame_height_005513a0_impl(wheel);
    field<float>(model, 0x1568 + offset) =
        nr2003_server_model_frame_lateral_00551430_impl(wheel);
    field<float>(model, 0x1578 + offset) =
        nr2003_server_model_frame_motion_00551460_impl(wheel);
  }
  field<float>(model, 0x1554) =
      (field<float>(cell(0xbf5dec)) + field<float>(cell(0xbf5e04))) * 0.5f;

  const auto *render_offset =
      static_cast<const float *>(model_render_offset_00562a60(model));
  field<float>(model, 0x153c) =
      field<float>(cell(0xbf5e4c)) + render_offset[0];
  field<float>(model, 0x1540) =
      field<float>(cell(0xbf5e54)) * 0.5f + render_offset[1];
  field<float>(model, 0x1544) =
      field<float>(cell(0xbf5e5c)) + render_offset[2];
  field(model, 0x154c) = field(cell(0xbf5f18));
  field(model, 0x1550) = field(cell(0xbf53f4));
  field<float>(model, 0x1508) = field<float>(model, 0x490);
  field<float>(model, 0x151c) = field<float>(model, 0x4dc);
  field(model, 0x1548) = field(cell(0xbf5408));

  auto *first_lock = model + 0x4bc;
  lock_protected_005f53a0(first_lock);
  Word first_decoded = 0;
  const auto *first_key = field<void *>(model, 0x4b8);
  const auto *first_encoded = field<void *>(model, 0x4b0);
  network::xor_bytes_00425e80(model + 0x4b0, nullptr, &first_decoded,
                              first_encoded, first_key, 4);
  unlock_protected_005f53b0(first_lock);
  field(model, 0x1520) = first_decoded;

  auto *second_lock = model + 0x4ec;
  lock_protected_005f53a0(second_lock);
  const auto *second_key = field<void *>(model, 0x4e8);
  const auto *second_encoded = field<void *>(model, 0x4e0);
  const Word second_decoded = field(second_key) ^ field(second_encoded);
  unlock_protected_005f53b0(second_lock);
  field<float>(model, 0x1528) = field<float>(model, 0x50c);
  field(model, 0x1524) = second_decoded;
  field<float>(model, 0x152c) = field<float>(model, 0x510);

  const Word flags = field(model, 0x14fc);
  field(model, 0x14fc) = (flags & ~7u) | (model_frame_styles_0074b9e0[1] & 7u);
  field(model, 0x1500) = field(cell(0xbf5ed0));
  field(model, 0x1504) = field(cell(0xbf5ed4));
  field<std::uint8_t>(model, 0x14fb) = 1;
  field(model, 0x15ac) = field(cell(0x762754));
  model_render_configuration_004284f0(model + 0x58e);
  model_render_style_pair_00565350(model + 0x1588, model + 0x158c,
                                   model_frame_styles_0074b9e0[1],
                                   model_frame_styles_0074b9e0[0]);

  switch (field(cell(0xbf5f10))) {
  case 0:
    field(model, 0x1590) = 0;
    break;
  case 1:
    update_model_render_steering_00565680(model);
    publish_blend(model, true, 0xbf5f08, cell(0xbf5e64));
    break;
  case 2:
  case 3:
    update_model_render_steering_00565680(model);
    field(model, 0x1590) = 0x3f800000;
    break;
  case 4:
    update_model_render_steering_00565680(model);
    publish_blend(model, false, 0xbf5f08, cell(0xbf5e64));
    break;
  case 5:
    update_model_render_offsets_00565740(model);
    publish_blend(model, true, 0xbf5e7c, cell(0xbf5e80));
    break;
  case 6:
    update_model_render_offsets_00565740(model);
    field(model, 0x1590) = 0x3f800000;
    break;
  case 7:
    update_model_render_offsets_00565740(model);
    publish_blend(model, false, 0xbf5e7c, cell(0xbf5e80));
    break;
  }
  const auto flag = car_packet_flag_00554c30();
  field(model, 0x14fc) =
      (field(model, 0x14fc) & ~0x18u) | ((flag << 3) & 0x18u);
  if (model_frame_enabled_00551390())
    refresh_selected_model();
}
} // namespace nr2003::server

#else

#include "../core/car_packet_queries.h"
#include "../core/embedded_car_interface.h"
#include "../core/game_server_session_transition.h"
#include "../network/context_protocol.h"
#include "main_model_render_preparation.h"

#include <cmath>
#include <cstring>
#include <intrin.h>

namespace nr2003::core {
extern std::uint8_t server_background_pending_00bf6e04[];
extern const std::uint8_t track_response_positive_scale_006f52cc[];
} // namespace nr2003::core

namespace nr2003::network {

namespace {
#pragma pack(push, 1)
template <class T> struct Unaligned {
  T value;
};
#pragma pack(pop)

template <class T>
volatile T &field(const void *base, std::uintptr_t offset = 0) {
  return reinterpret_cast<volatile Unaligned<T> *>(
             reinterpret_cast<std::uintptr_t>(base) + offset)
      ->value;
}

std::uint32_t float_to_bits(float value) {
  std::uint32_t bits = 0;
  std::memcpy(&bits, &value, sizeof(bits));
  return bits;
}

float bits_to_float(std::uint32_t bits) {
  float value = 0.0f;
  std::memcpy(&value, &bits, sizeof(value));
  return value;
}

float call_x87_wheel_query(void(__cdecl *fn)(std::uint32_t),
                           std::uint32_t wheel) {
  return reinterpret_cast<float(__cdecl *)(std::uint32_t)>(fn)(wheel);
}

float blend_ratio(const std::uint8_t *numerator_view,
                  const std::uint8_t *denominator_view, bool complement) {
  const auto total = field<std::int32_t>(denominator_view);
  if (total == 0)
    return 0.0f;
  const auto current = field<std::int32_t>(numerator_view);
  const auto numerator =
      complement ? static_cast<std::int32_t>(
                       static_cast<std::uint32_t>(total) -
                       static_cast<std::uint32_t>(current))
                 : current;
  return static_cast<float>(static_cast<double>(numerator) /
                            static_cast<double>(total));
}

// Main 00551C60..00551CD3. Refreshes surface coefficients for the selected car.
void refresh_selected_model_00551c60() {
  auto *model = core::server_model_interface_00562f70(
      static_cast<std::uint32_t>(core::selected_server_model_0055ab00()));
  if (model == nullptr)
    return;
  field<std::uint32_t>(model_frame_view_00bf3a00) =
      field<std::uint32_t>(model, 0x5aa);

  auto *sample = model_frame_view_00bf3d00;
  for (std::uint32_t wheel = 0; wheel < 4; ++wheel, sample += 0xa39) {
    auto surface = field<std::uint32_t>(sample - 0x20);
    if (surface >= 26u)
      surface = 0u;
    reinterpret_cast<ModelFrameCarRow *>(sample - 0x2e0)->refresh_0054d610();
    const auto auxiliary = field<std::uint32_t>(sample);
    const auto material = surface_kind_006f6520[surface];
    const float unweighted = field<float>(sample - 0x10);
    const float weighted =
        field<float>(sample - 0x0c) *
        bits_to_float(surface_weight_006f64b8[surface]);
    update_model_render_surface_coefficients_00556e30(
        model, wheel, material, float_to_bits(weighted),
        float_to_bits(unweighted), auxiliary);
  }
}
} // namespace

// The native caller reads the result from x87 ST(0).
// Guard against null chassis entry pointers (00C084C0/00C08310/00C084B4/00C084B8/00C08254)
// before JIT/setup binding populates them.
extern "C" float __cdecl
nr2003_network_model_frame_suspension_00560550_impl(std::uint32_t wheel) {
  float value = 0.0f;
  switch (wheel) {
  case 0: {
    const auto *frame = field<const std::uint8_t *>(model_frame_view_00c084c0);
    if (frame != nullptr)
      value = field<float>(frame, 0x4c);
    break;
  }
  case 1: {
    const auto *frame = field<const std::uint8_t *>(model_frame_view_00c08310);
    if (frame != nullptr)
      value = field<float>(frame, 0x4c);
    break;
  }
  case 2: {
    const auto *a = field<const std::uint8_t *>(model_frame_view_00c084b4);
    const auto *b = field<const std::uint8_t *>(model_frame_view_00c08254);
    if (a != nullptr && b != nullptr)
      value = field<float>(a, 0x4c) + field<float>(b, 0x4c) +
              field<float>(model_frame_view_00c0869c);
    break;
  }
  case 3: {
    const auto *a = field<const std::uint8_t *>(model_frame_view_00c084b8);
    const auto *b = field<const std::uint8_t *>(model_frame_view_00c08254);
    if (a != nullptr && b != nullptr)
      value = field<float>(a, 0x4c) + field<float>(b, 0x4c) -
              field<float>(model_frame_view_00c0869c);
    break;
  }
  default:
    break;
  }
  return value;
}
#if defined(_MSC_VER)
#pragma comment(linker, "/alternatename:?model_frame_suspension_00560550@network@nr2003@@YAXI@Z=_nr2003_network_model_frame_suspension_00560550_impl")
#endif

// Main 00551880..00551885, 6 bytes. Return the unmodified flag byte.
std::uint8_t __cdecl model_frame_enabled_00551880() {
  return *static_cast<volatile std::uint8_t *>(
      core::server_background_pending_00bf6e04);
}

// Main 00551890: void-mangled export returning clamped height in ST(0).
extern "C" float __cdecl
nr2003_network_model_frame_height_00551890_impl(std::uint32_t wheel) {
  float base = 0.0f;
  if (wheel == 0) {
    base = field<float>(model_frame_view_00bf6d74);
  } else if (wheel == 1) {
    base = field<float>(model_frame_view_00bf6d8c);
  } else {
    const double sway = std::sin(static_cast<double>(field<float>(model_frame_view_00bf6dac))) *
                        static_cast<double>(field<float>(model_frame_view_00c0839c));
    const double origin = static_cast<double>(field<float>(model_frame_view_00bf6da4));
    base = static_cast<float>(wheel == 2 ? (origin + sway) : (origin - sway));
  }
  double height = static_cast<double>(nr2003_network_model_frame_suspension_00560550_impl(wheel)) +
                  static_cast<double>(base);
  const double zero_val = static_cast<double>(nr::physics::track_zero_006ea454);
  const double min_val = static_cast<double>(field<float>(core::track_response_positive_scale_006f52cc));
  if (height > zero_val) {
    height = zero_val;
  } else if (height < min_val) {
    height = min_val;
  }
  return static_cast<float>(height);
}
#if defined(_MSC_VER)
#pragma comment(linker, "/alternatename:?model_frame_height_00551890@network@nr2003@@YAXI@Z=_nr2003_network_model_frame_height_00551890_impl")
#endif

// Main 004284F0, 25 bytes. Keep unsigned wrap and the single index read.
void *__cdecl model_render_configuration_004284f0(void *state) {
  const auto index = *reinterpret_cast<volatile std::uint32_t *>(
      reinterpret_cast<std::uintptr_t>(state) + 8u);
  return reinterpret_cast<void *>(
      reinterpret_cast<std::uintptr_t>(
          model_render_configuration_bank_008726f8) +
      index * 0xe00u);
}

// Main 00565B70..00565C24. Computes steering column render position and side offsets.
void __cdecl update_model_render_steering_00565b70(void *model) {
  auto *base = static_cast<std::uint8_t *>(model);
  const auto *config = static_cast<const std::uint8_t *>(
      model_render_configuration_004284f0(base + 0x58e));

  const float yaw = field<float>(base, 0x1588);
  const float pitch = field<float>(base, 0x158c);
  const float radius = field<float>(config, 0x1bc);
  const double neg_sin_pitch_r = -std::sin(static_cast<double>(pitch)) * radius;

  field<float>(base, 0x1594) = static_cast<float>(
      field<float>(config, 0x1b0) -
      std::sin(static_cast<double>(yaw)) * neg_sin_pitch_r);
  field<float>(base, 0x1598) = static_cast<float>(
      field<float>(config, 0x1b4) +
      std::cos(static_cast<double>(yaw)) * neg_sin_pitch_r);
  field<float>(base, 0x159c) = static_cast<float>(
      field<float>(config, 0x1b8) +
      std::cos(static_cast<double>(pitch)) * radius);

  const bool negative =
      field<float>(config, 0x1b4) < nr::physics::track_zero_006ea454;
  field<float>(base, 0x15a4) = 0.0f;
  field<float>(base, 0x15a0) = negative ? -0.15f : 0.15f;
  field<float>(base, 0x15a8) = negative ? -0.7f : 0.7f;
}

// Main 00551990..00551CD3. Populates the selected car render frame from live telemetry.
void __cdecl select_model_render_frame_00551990(void *model) {
  auto *base = static_cast<std::uint8_t *>(model);

  for (std::uint32_t wheel = 0; wheel < 4; ++wheel) {
    const auto offset = wheel * sizeof(float);
    field<float>(base, 0x1558 + offset) =
        nr2003_network_model_frame_height_00551890_impl(wheel);
    field<float>(base, 0x1568 + offset) =
        call_x87_wheel_query(model_frame_lateral_00551920, wheel);
    field<float>(base, 0x1578 + offset) =
        core::car_packet_motion_00551950(wheel);
  }

  field<float>(base, 0x1554) =
      (field<float>(model_frame_view_00bf6d7c) +
       field<float>(model_frame_view_00bf6d94)) *
      nr::physics::track_half_006ea44c;

  const auto *render_offset =
      static_cast<const float *>(model_render_offset_00562f50(base));
  field<float>(base, 0x153c) =
      field<float>(model_frame_view_00bf6ddc) + render_offset[0];
  field<float>(base, 0x1540) =
      field<float>(model_frame_view_00bf6de4) *
          nr::physics::track_half_006ea44c +
      render_offset[1];
  field<float>(base, 0x1544) =
      field<float>(model_frame_view_00bf6dec) + render_offset[2];

  field<std::uint32_t>(base, 0x154c) =
      field<std::uint32_t>(model_frame_view_00bf6ea8);
  field<std::uint32_t>(base, 0x1550) =
      field<std::uint32_t>(model_frame_view_00bf6384);
  field<float>(base, 0x1508) = field<float>(base, 0x490);
  field<float>(base, 0x151c) = field<float>(base, 0x4dc);
  field<std::uint32_t>(base, 0x1548) =
      field<std::uint32_t>(model_frame_view_00bf6398);

  auto *first_lock = base + 0x4bc;
  lock_protected_005f5890(first_lock);
  std::uint32_t first_decoded = 0;
  const auto *first_a = field<const void *>(base, 0x4b0);
  const auto *first_b = field<const void *>(base, 0x4b8);
  if (first_a != nullptr && first_b != nullptr) {
    xor_bytes_00425e80(base + 0x4b0, nullptr, &first_decoded,
                       first_a, first_b, 4);
  }
  unlock_protected_005f58a0(first_lock);
  field<std::uint32_t>(base, 0x1520) = first_decoded;

  auto *second_lock = base + 0x4ec;
  lock_protected_005f5890(second_lock);
  const auto *second_a = field<const std::uint32_t *>(base, 0x4e8);
  const auto *second_b = field<const std::uint32_t *>(base, 0x4e0);
  const auto second_decoded =
      (second_a != nullptr && second_b != nullptr) ? (*second_a ^ *second_b) : 0u;
  unlock_protected_005f58a0(second_lock);
  field<float>(base, 0x1528) = field<float>(base, 0x50c);
  field<std::uint32_t>(base, 0x1524) = second_decoded;
  field<float>(base, 0x152c) = field<float>(base, 0x510);

  const auto style_mode = field<std::uint32_t>(core::car_query_mode_0074c97c);
  field<std::uint32_t>(base, 0x14fc) =
      (field<std::uint32_t>(base, 0x14fc) & ~7u) | (style_mode & 7u);
  field<std::uint32_t>(base, 0x1500) =
      field<std::uint32_t>(model_frame_view_00bf6e60);
  field<std::uint32_t>(base, 0x1504) =
      field<std::uint32_t>(model_frame_view_00bf6e64);
  field<std::uint8_t>(base, 0x14fb) = 1;
  field<std::uint32_t>(base, 0x15ac) =
      field<std::uint32_t>(model_frame_view_007636e4);

  model_render_configuration_004284f0(base + 0x58e);
  model_render_style_pair_00565840(
      base + 0x1588, base + 0x158c,
      field<std::uint32_t>(core::car_query_mode_0074c97c),
      field<std::uint32_t>(model_frame_view_0074c978));

  switch (field<std::uint32_t>(core::car_query_flag_mode_00bf6ea0)) {
  case 0:
    field<float>(base, 0x1590) = 0.0f;
    break;
  case 1:
    update_model_render_steering_00565b70(base);
    field<float>(base, 0x1590) =
        blend_ratio(model_frame_view_00bf6e98, model_frame_view_00bf6df4, true);
    break;
  case 2:
  case 3:
    update_model_render_steering_00565b70(base);
    field<float>(base, 0x1590) = 1.0f;
    break;
  case 4:
    update_model_render_steering_00565b70(base);
    field<float>(base, 0x1590) = blend_ratio(model_frame_view_00bf6e98,
                                             model_frame_view_00bf6df4, false);
    break;
  case 5:
    update_model_render_offsets_00565c30(base);
    field<float>(base, 0x1590) =
        blend_ratio(model_frame_view_00bf6e0c, model_frame_view_00bf6e10, true);
    break;
  case 6:
    update_model_render_offsets_00565c30(base);
    field<float>(base, 0x1590) = 1.0f;
    break;
  case 7:
    update_model_render_offsets_00565c30(base);
    field<float>(base, 0x1590) = blend_ratio(model_frame_view_00bf6e0c,
                                             model_frame_view_00bf6e10, false);
    break;
  }

  const auto flag = core::car_packet_flag_00555120();
  field<std::uint32_t>(base, 0x14fc) =
      (field<std::uint32_t>(base, 0x14fc) & ~0x18u) | ((flag << 3) & 0x18u);

  if (model_frame_enabled_00551880() != 0)
    refresh_selected_model_00551c60();
}
} // namespace nr2003::network
#endif
