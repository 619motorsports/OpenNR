#include "main_model_render_preparation.h"
#include "core/game_server_session_engine.h"
#include "core/game_server_track_step.h"
#include "core/platform_input.h"
#include "main_model_render_selection.h"
#include "menus/audio_root.h"
#include "menus/audio_tick.h"
#include "network/discovery_configuration.h"
#include "physics/track_fields.h"
#include "physics/track_material_profile.h"
#include "physics/track_surface_population.h"
#include <cmath>
#include <cstddef>
#include <cstring>

#pragma runtime_checks("", off)
#pragma optimize("", off)
#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
void __cdecl
update_model_render_surface_coefficients_00556940(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
void __cdecl write_model_render_edge_0054cf10(void *, std::uint32_t, void *,
                                              void *, void *, void *,
                                              std::uint32_t);
void __cdecl update_model_render_edge_0054d090(void *, std::uint32_t, void *,
                                               void *, void *, void *,
                                               std::uint32_t, std::uint32_t);
std::uint32_t __cdecl emit_model_render_particles_005830c0(void *, void *,
                                                           std::uint32_t,
                                                           std::uint32_t,
                                                           std::uint32_t);

namespace {
// Keep the Main operand names in the shared body. These are Server image words.
const std::uint32_t track_one_006e97d8 = 0x3f800000;
const std::uint32_t track_zero_006ea454 = 0;
const std::uint32_t track_field_three_006ea62c = 0x40400000;
const std::uint32_t surface_three_quarters_006ed6c8 = 0x3f400000;
const std::uint32_t input_span_threshold_006e9824 = 0x3e4ccccd;
const std::uint32_t controller_step_constant_006ef640 = 0x3e99999a;
const std::uint32_t controller_step_constant_006f47a0 = 0x463b8000;
const std::uint32_t audio_percent_scale_006ea4a4 = 0x3c23d70a;
const std::uint32_t discovery_minimum_interval_006e9804 = 0x40800000;
const std::uint32_t preparation_literal_006ea510 = 0x3c656042;
const std::uint32_t preparation_literal_006efe80 = 0x3fe66666;
const std::uint32_t preparation_literal_006f0e78 = 0x447a0000;
const std::uint32_t preparation_literal_006f590c = 0x3f99999a;
const std::uint32_t preparation_literal_006f5d1c = 0x42b40000;
const std::uint32_t preparation_literal_006f5e40 = 0x46a41000;
const std::uint32_t preparation_literal_006f5e44 = 0x37810e36;
const std::uint32_t preparation_literal_006f5e48 = 0x37010e36;
const std::uint32_t preparation_literal_006f5e4c = 0x464b2000;
const std::uint32_t preparation_literal_006f5e50 = 0x3b49a634;
const std::uint32_t preparation_literal_006f5e54 = 0x401ead7d;
const std::uint32_t preparation_literal_006f5e58 = 0x40c90fdc;
const std::uint32_t preparation_literal_006f5e5c = 0x3dd0fac6;
const std::uint32_t preparation_literal_006f5e60 = 0x3f251eb8;
const std::uint32_t preparation_literal_006f5e64 = 0x3a83126f;
const std::uint32_t material_auxiliary_006f55c0[] = {
    0, 0x3f800000, 0x3f666666, 0x3f666666, 0x3f19999a, 0, 0,
    0, 0,          0,          0x3f333333, 0,          0, 0x3dcccccd,
    0, 0,          0,          0x3f000000, 0,          0};
} // namespace

// Server 0050FBF0: returns the Float32 material auxiliary value in ST(0).
// Aliased to the void-mangled C++ symbol expected by callers.
extern "C" float __cdecl nr2003_server_track_material_auxiliary_0050fbf0_impl(
    std::uint32_t surface) {
  const std::uint32_t bits =
      surface < 20 ? material_auxiliary_006f55c0[surface] : track_zero_006ea454;
  float result = 0.0f;
  std::memcpy(&result, &bits, sizeof(result));
  return result;
}
#if defined(_MSC_VER)
#pragma comment(linker, "/alternatename:?track_material_auxiliary_0050fbf0@server@nr2003@@YAXI@Z=_nr2003_server_track_material_auxiliary_0050fbf0_impl")
#endif
void __cdecl track_material_auxiliary_0050fbf0(std::uint32_t surface);

std::uint32_t __cdecl
emit_model_render_sparks_00583530(void *position, void *velocity, std::uint32_t,
                                  std::uint32_t strength) {
  return emit_model_render_particles_005830c0(position, velocity, 0x3e4ccccd,
                                              strength, 2);
}

std::uint32_t __cdecl emit_model_render_dust_005830a0(void *position,
                                                      void *velocity,
                                                      std::uint32_t,
                                                      std::uint32_t strength) {
  return emit_model_render_particles_005830c0(position, velocity, 0x3e4ccccd,
                                              strength, 1);
}

#define PREPARE_FRAME prepare_model_render_frame_00564900
#define PREPARE_WHEEL_POINT model_render_wheel_point_00562f70
#define PREPARE_MATERIAL_AUXILIARY track_material_auxiliary_0050fbf0
#define PREPARE_SURFACE_KIND surface_kind_006f5520
#define PREPARE_SURFACE_COEFFICIENTS                                           \
  update_model_render_surface_coefficients_00556940
#define PREPARE_WRITE_EDGE write_model_render_edge_0054cf10
#define PREPARE_UPDATE_EDGE update_model_render_edge_0054d090
#define PREPARE_SPARKS emit_model_render_sparks_00583530
#define PREPARE_DUST emit_model_render_dust_005830a0

#define model_render_constant_006f5d00 model_render_scale_006f4d00
#define preparation_literal_006ee584 model_render_extent_006ed584

// These paired operands use live Server cells, not the Main globals.
#define preparation_state_00c074c4 (server_zero_state_00760000 + 0x4a6534)
#define preparation_state_00c08728 (server_zero_state_00760000 + 0x4a7798)
#define preparation_state_00c08a20 (server_zero_state_00760000 + 0x4a7a90)
#define preparation_state_00c533f8 (server_zero_state_00760000 + 0x4f2468)
#define preparation_state_00c53418 (server_zero_state_00760000 + 0x4f2488)
#define preparation_state_00c53438 (server_zero_state_00760000 + 0x4f24a8)
#define preparation_state_00c53440 (server_zero_state_00760000 + 0x4f24b0)
#define model_render_minimum_00c533a8 (server_zero_state_00760000 + 0x4f2418)
#else
namespace nr2003::network {
using core::controller_step_constant_006ef640;
using core::controller_step_constant_006f47a0;
using core::input_span_threshold_006e9824;
using menus::audio_percent_scale_006ea4a4;
using nr::physics::surface_three_quarters_006ed6c8;
using nr::physics::track_field_three_006ea62c;
using nr::physics::track_one_006e97d8;
using nr::physics::track_zero_006ea454;
#define PREPARE_FRAME prepare_model_render_frame_00564df0
#define PREPARE_WHEEL_POINT model_render_wheel_point_00563460
#define PREPARE_MATERIAL_AUXILIARY                                             \
  nr::physics::track_material_auxiliary_005100e0
#define PREPARE_SURFACE_KIND surface_kind_006f6520
#define PREPARE_SURFACE_COEFFICIENTS                                           \
  update_model_render_surface_coefficients_00556e30
#define PREPARE_WRITE_EDGE write_model_render_edge_0054d400
#define PREPARE_UPDATE_EDGE update_model_render_edge_0054d580
#define PREPARE_SPARKS emit_model_render_sparks_00583a20
#define PREPARE_DUST emit_model_render_dust_00583590
#endif
namespace preparation_detail {
template <class T> volatile T &field(const void *p, std::uint32_t offset = 0) {
  return *reinterpret_cast<volatile T *>(reinterpret_cast<std::uintptr_t>(p) +
                                         offset);
}
inline float load_f32(const void *p) {
  float v = 0.0f;
  std::memcpy(&v, p, sizeof(v));
  return v;
}
inline std::uint32_t f32_bits(float v) {
  std::uint32_t b = 0;
  std::memcpy(&b, &v, sizeof(b));
  return b;
}
} // namespace preparation_detail
using preparation_detail::f32_bits;
using preparation_detail::field;
using preparation_detail::load_f32;

static void compute_wheel_world(float world[3], void *model,
                                const std::uint8_t *frame, std::uint32_t row) {
  float local[3];
  PREPARE_WHEEL_POINT(model, local, row);
  menus::transform_audio_voice_vector_005f6d20(
      world, reinterpret_cast<const float *>(frame + 0x58), local);
  world[0] = field<float>(frame, 0) + world[0];
  world[1] = field<float>(frame, 4) + world[1];
  world[2] = field<float>(frame, 8) + world[2];
}

// Main 00564DF0 / Server 00564900.
void __cdecl PREPARE_FRAME(void *model, std::uint32_t mode) {
  auto *frame = field<std::uint8_t *>(model, 0x5AE);
  const auto kind = field<std::uint32_t>(frame, 0x4C);
  const bool special = kind == 6 || kind == 7 || kind == 8;
  void *const velocity = frame + 0xC;

  float local_vel[3];
  menus::transform_listener_vector_005f6dc0(
      local_vel, reinterpret_cast<const float *>(frame + 0x58),
      reinterpret_cast<const float *>(velocity));

  const float abs_vx = std::fabs(local_vel[0]);
  const float slip_angle = static_cast<float>(
      std::atan2(static_cast<double>(local_vel[1]), static_cast<double>(abs_vx)));
  float clamped_slip = std::fabs(slip_angle);
  const float span_limit = load_f32(&input_span_threshold_006e9824);
  if (clamped_slip > span_limit) clamped_slip = 0.2f;

  const double one_val = static_cast<double>(load_f32(&track_one_006e97d8));
  const double zero_val = static_cast<double>(load_f32(&track_zero_006ea454));
  const double three_val = static_cast<double>(load_f32(&track_field_three_006ea62c));
  const double neg_vx = -static_cast<double>(local_vel[0]);
  if (neg_vx > three_val) {
    const double excess = neg_vx - three_val;
    const double backfire = excess * excess *
        static_cast<double>(load_f32(&preparation_literal_006f5e64));
    field<float>(model, 0x15AC) =
        backfire > one_val ? 1.0f : static_cast<float>(backfire);
  } else {
    field<std::uint32_t>(model, 0x15AC) = 0;
  }

  const double wheel_radius =
      static_cast<double>(load_f32(&model_render_constant_006f5d00)) *
      static_cast<double>(load_f32(&preparation_literal_006ee584));
  float wheel_speed = local_vel[0];
  float rear_omega = static_cast<float>(static_cast<double>(local_vel[0]) / wheel_radius);
  float front_omega = rear_omega;

  const auto *const gear_ratio_table = reinterpret_cast<const volatile float *>(preparation_state_00c53438);
  const auto *const gear_shift_down = reinterpret_cast<const volatile float *>(preparation_state_00c533f8);
  const auto *const gear_inv_table = reinterpret_cast<const volatile float *>(preparation_state_00c53418);
  const float shift_up_rpm = *reinterpret_cast<const volatile float *>(preparation_state_00c08728);

  if (field<std::uint8_t>(model, 0x14FB) == 0) {
    const auto old_flags = field<std::uint32_t>(model, 0x14FC);
    const auto limit = field<std::uint32_t>(model, 0x450) + 1u;
    auto gear = old_flags & 7u;
    if (static_cast<std::int32_t>(gear) < 2)
      gear = 2;
    else if (static_cast<std::int32_t>(gear) > static_cast<std::int32_t>(limit))
      gear = limit;

    double rpm = static_cast<double>(rear_omega) * static_cast<double>(gear_ratio_table[gear]);
    float rpm_f = static_cast<float>(rpm);
    if (rpm > static_cast<double>(shift_up_rpm)) {
      while (static_cast<std::int32_t>(gear) < static_cast<std::int32_t>(limit)) {
        rpm = static_cast<double>(rear_omega) * static_cast<double>(gear_ratio_table[gear + 1]);
        ++gear;
        if (!(rpm > static_cast<double>(shift_up_rpm))) break;
      }
      rpm_f = static_cast<float>(rpm);
    }
    if (rpm < static_cast<double>(gear_shift_down[gear])) {
      while (static_cast<std::int32_t>(gear) > 2) {
        rpm = static_cast<double>(rear_omega) * static_cast<double>(gear_ratio_table[gear - 1]);
        --gear;
        if (!(rpm < static_cast<double>(gear_shift_down[gear]))) break;
      }
      rpm_f = static_cast<float>(rpm);
    }
    const double min_rpm = static_cast<double>(load_f32(&preparation_literal_006f0e78));
    if (rpm < min_rpm) {
      rpm = min_rpm;
      rpm_f = static_cast<float>(rpm);
    }
    auto *table = field<void **>(model, 0);
    field<float>(model, 0x1508) = static_cast<float>(rpm);
    field<std::uint32_t>(model, 0x150C) = 0;
    field<std::uint32_t>(model, 0x14FC) = old_flags ^ ((old_flags ^ gear) & 7u);

    using Getter = std::uint8_t *(__thiscall *)(void *);
    auto *const raw_pos = reinterpret_cast<Getter>(table[7])(model);
    table = field<void **>(model, 0);
    auto *const vector = reinterpret_cast<Getter>(table[8])(model);
    auto *const chassis = field<std::uint8_t *>(model, 0x58A);
    const auto active_gear = field<std::uint32_t>(model, 0x14FC) & 7u;
    double accel_proj = 0.0;
    if (raw_pos != nullptr && vector != nullptr) {
      auto *const matrix = raw_pos + 0x58;
      accel_proj =
          static_cast<double>(field<float>(matrix, 0x18)) * static_cast<double>(field<float>(vector, 8)) +
          static_cast<double>(field<float>(vector, 4)) * static_cast<double>(field<float>(matrix, 0x0C)) +
          static_cast<double>(field<float>(vector, 0)) * static_cast<double>(field<float>(matrix, 0));
    }
    double drag = 0.0;
    if (chassis != nullptr) {
      drag =
          (static_cast<double>(field<float>(chassis, 0xA8)) *
           static_cast<double>(field<float>(chassis, 0xA0)) *
           static_cast<double>(local_vel[0]) * static_cast<double>(local_vel[0]) *
           static_cast<double>(load_f32(&preparation_literal_006f5e60))) /
          (static_cast<double>(load_f32(&preparation_literal_006f5d1c)) +
           static_cast<double>(field<float>(chassis, 8)));
    }
    const double step_const = static_cast<double>(load_f32(&controller_step_constant_006ef640));
    double throttle = ((accel_proj + drag) *
        static_cast<double>(gear_inv_table[active_gear]) *
        static_cast<double>(*reinterpret_cast<const volatile float *>(preparation_state_00c53440)) *
        static_cast<double>(load_f32(&preparation_literal_006f5e5c)) + step_const) *
        static_cast<double>(load_f32(&surface_three_quarters_006ed6c8));
    if (!(throttle > zero_val)) throttle = zero_val;
    field<float>(model, 0x1510) = static_cast<float>(throttle);
    throttle += (step_const / static_cast<double>(shift_up_rpm)) * static_cast<double>(rpm_f);
    field<float>(model, 0x1510) = static_cast<float>(throttle);
    if (throttle > one_val) {
      field<std::uint32_t>(model, 0x1510) = 0x3F800000;
    } else if (throttle < static_cast<double>(load_f32(&preparation_literal_006ea510))) {
      field<std::uint32_t>(model, 0x1510) = 0x3C656042;
    }
    field<std::uint32_t>(model, 0x1514) = 0;
  }

  const auto flags = field<std::uint32_t>(model, 0x14FC);
  if ((flags & 0x80u) != 0) {
    rear_omega = static_cast<float>(
        static_cast<double>(gear_inv_table[flags & 7u]) *
        static_cast<double>(field<float>(model, 0x1508)));
    wheel_speed = static_cast<float>(wheel_radius * static_cast<double>(rear_omega));
  }
  if ((flags & 0x40u) != 0) {
    rear_omega = 0.0f;
    wheel_speed = 0.0f;
  }
  if ((flags & 0x20u) != 0) {
    front_omega = 0.0f;
  }
  field<float>(model, 0x1578) = front_omega;
  field<float>(model, 0x157C) = front_omega;
  field<float>(model, 0x1580) = rear_omega;
  field<float>(model, 0x1584) = rear_omega;

  const double dt = static_cast<double>(*reinterpret_cast<const volatile float *>(preparation_state_00c074c4));
  field<float>(model, 0x1568) = static_cast<float>(dt * static_cast<double>(front_omega) + static_cast<double>(field<float>(model, 0x1568)));
  field<float>(model, 0x156C) = static_cast<float>(dt * static_cast<double>(front_omega) + static_cast<double>(field<float>(model, 0x156C)));
  field<float>(model, 0x1570) = static_cast<float>(dt * static_cast<double>(rear_omega) + static_cast<double>(field<float>(model, 0x1570)));
  field<float>(model, 0x1574) = static_cast<float>(dt * static_cast<double>(rear_omega) + static_cast<double>(field<float>(model, 0x1574)));

  const float wheel_loads[4] = { 10500.0f, 10500.0f, 14000.0f, 14000.0f };
  const auto *const render_min = reinterpret_cast<const volatile float *>(model_render_minimum_00c533a8);
  const double two_pi = static_cast<double>(load_f32(&preparation_literal_006f5e58));
  const bool live_mode = static_cast<std::uint8_t>(mode) == 0;
  auto *phase = reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(model) + 0x1568u);
  auto *edge = reinterpret_cast<std::uint8_t *>(
      reinterpret_cast<std::uintptr_t>(model) + 0x13B3u);

  for (std::uint32_t row = 0; row < 4; ++row, phase += 4, edge += 0x30u) {
    float p_val = field<float>(phase, 0);
    if (static_cast<double>(p_val) < zero_val) {
      field<float>(phase, 0) = static_cast<float>(static_cast<double>(p_val) + two_pi);
    } else if (static_cast<double>(p_val) > two_pi) {
      field<float>(phase, 0) = static_cast<float>(static_cast<double>(p_val) - two_pi);
    }

    const float slip_limit = load_f32(&preparation_literal_006f590c);
    bool active = field<float>(model, 0x5AA) > slip_limit;
    if (!active && row >= 2)
      active = (field<std::uint8_t>(model, 0x14FC) & 0x80u) != 0;

    float slip_energy = 0.0f;
    if (active) {
      const auto wheel_flags = field<std::uint8_t>(model, 0x14FC);
      float coeff = slip_limit;
      double rel_speed = 0.0;
      if (row >= 2 && (wheel_flags & 0xC0u) != 0) {
        const float diff = wheel_speed - local_vel[0];
        const float abs_diff = std::fabs(diff);
        rel_speed = static_cast<double>(abs_diff);
        if ((field<std::uint8_t>(model, 0x14FC) & 0x80u) != 0) {
          rel_speed *= static_cast<double>(load_f32(&preparation_literal_006efe80));
        }
      } else if (row < 2 && (wheel_flags & 0x20u) != 0) {
        rel_speed = static_cast<double>(std::fabs(local_vel[0]));
      } else {
        const double scaled_slip = static_cast<double>(clamped_slip) *
            static_cast<double>(load_f32(&preparation_literal_006f5e54));
        coeff = scaled_slip > static_cast<double>(slip_limit)
            ? slip_limit : static_cast<float>(scaled_slip);
        rel_speed = static_cast<double>(std::fabs(local_vel[1]));
      }

      const double compression =
          static_cast<double>(field<float>(phase - 0x10, 0)) - static_cast<double>(render_min[row]);
      const float normal_load = static_cast<float>(compression * static_cast<double>(wheel_loads[row]));
      const float raw_energy = static_cast<float>(static_cast<double>(normal_load) * static_cast<double>(coeff) * rel_speed);
      using AuxQuery = float (__cdecl *)(std::uint32_t);
      const float aux = reinterpret_cast<AuxQuery>(PREPARE_MATERIAL_AUXILIARY)(kind);
      slip_energy = static_cast<float>(static_cast<double>(aux) * static_cast<double>(raw_energy));
      float unweighted_energy = raw_energy;

      if (live_mode) {
        const auto obj_idx = field<std::uint32_t>(model, 0x5B2);
        const auto *damp_base = reinterpret_cast<const volatile std::uint8_t *>(preparation_state_00c08a20);
        double damp = static_cast<double>(*reinterpret_cast<const volatile float *>(damp_base + obj_idx * 0x32Cu)) *
            static_cast<double>(load_f32(&discovery_minimum_interval_006e9804));
        if (damp > one_val) damp = one_val;
        slip_energy = static_cast<float>(static_cast<double>(slip_energy) * damp);
        unweighted_energy = static_cast<float>(static_cast<double>(unweighted_energy) * damp);
      }

      const float wheel_power = static_cast<float>(
          static_cast<double>(normal_load) * static_cast<double>(wheel_speed) *
          static_cast<double>(load_f32(&preparation_literal_006f5e50)));
      const auto surface = field<std::uint32_t>(PREPARE_SURFACE_KIND, kind * 4u);
      PREPARE_SURFACE_COEFFICIENTS(model, row, surface, f32_bits(wheel_power),
                                   f32_bits(unweighted_energy), f32_bits(normal_load));

      if (special && live_mode) {
        const double spark_excess =
            static_cast<double>(wheel_power) * static_cast<double>(load_f32(&preparation_literal_006f0e78)) +
            static_cast<double>(slip_energy) -
            static_cast<double>(load_f32(&preparation_literal_006f5e4c));
        if (spark_excess > zero_val) {
          const double raw_str = spark_excess * static_cast<double>(load_f32(&preparation_literal_006f5e48));
          const float spark_str = raw_str > one_val ? 1.0f : static_cast<float>(raw_str);
          float world[3];
          compute_wheel_world(world, model, frame, row);
          const auto bank = field<std::uint32_t>(frame, 0x3C);
          PREPARE_SPARKS(world, velocity, bank, f32_bits(spark_str));
        }
      }
    }

    if (live_mode) {
      const double skid_thresh = static_cast<double>(load_f32(&controller_step_constant_006f47a0));
      if (static_cast<double>(slip_energy) > skid_thresh) {
        auto *table = field<void **>(model, 0);
        using Getter = std::uint8_t *(__thiscall *)(void *);
        auto *properties = reinterpret_cast<Getter>(table[1])(model);
        const auto mask = field<std::uint16_t>(properties, 2) & 0xFFFu;
        if (((mask >> ((row * 2u) & 31u)) & 3u) == 3u) {
          field<std::uint8_t>(model, 0x1483u + row) = 0;
        } else {
#if defined(NR2003_SERVER_FOREGROUND)
          const auto *geometry = field<std::uint8_t *>(model, 0x58A);
          const auto direction = field<std::int32_t>(server_zero_state_00760000, 0x47ce50);
          auto slot = row;
          if (direction < 0 && slot <= 3u)
            slot ^= 1u;
          else if (direction == 0 && (slot == 0 || slot == 2))
            ++slot;
          const auto bank_index = field<std::uint32_t>(geometry, 0x4Cu + slot * 4u);
          auto *banks = track_initial_banks_00733368.records;
#else
          auto *geometry = field<core::TrackInitialGeometry *>(model, 0x58A);
          const auto bank_index = geometry->bank_0056ed60(row);
          auto *banks = core::track_initial_banks_00734368.records;
#endif
          auto *bank = field<std::uint8_t *>(banks, bank_index * 4u);
          const float width = static_cast<float>(
              static_cast<double>(field<float>(bank, 0x0C)) -
              static_cast<double>(load_f32(&audio_percent_scale_006ea4a4)));
          const double raw_str = (static_cast<double>(slip_energy) - skid_thresh) *
              static_cast<double>(load_f32(&preparation_literal_006f5e44));
          const float skid_str = raw_str > one_val ? 1.0f : static_cast<float>(raw_str);
          float world[3];
          compute_wheel_world(world, model, frame, row);
          if (field<std::uint8_t>(model, 0x1483u + row) != 0) {
            const auto tag = row + field<std::uint32_t>(model, 0x5B2) * 4u;
            PREPARE_UPDATE_EDGE(frame, f32_bits(width), edge, phase - 0xF5,
                                world, velocity, f32_bits(skid_str), tag);
          } else {
            field<std::uint8_t>(model, 0x1483u + row) = 1;
            PREPARE_WRITE_EDGE(frame, f32_bits(width), edge, phase - 0xF5,
                               world, velocity, 0);
          }
          const double dust_thresh = static_cast<double>(load_f32(&preparation_literal_006f5e40));
          if (static_cast<double>(slip_energy) > dust_thresh) {
            const double raw_dust = (static_cast<double>(slip_energy) - dust_thresh) *
                static_cast<double>(load_f32(&preparation_literal_006f5e48));
            const float dust_str = raw_dust > one_val ? 1.0f : static_cast<float>(raw_dust);
            PREPARE_DUST(world, velocity, field<std::uint32_t>(frame, 0x3C), f32_bits(dust_str));
          }
        }
      } else if (field<std::uint8_t>(model, 0x1483u + row) != 0) {
        const std::int32_t rear_flag = row >= 2 ? 1 : 0;
        const float width = static_cast<float>(
            (static_cast<double>(rear_flag) + static_cast<double>(load_f32(&discovery_minimum_interval_006e9804))) *
            static_cast<double>(load_f32(&model_render_constant_006f5d00)) -
            static_cast<double>(load_f32(&audio_percent_scale_006ea4a4)));
        float world[3];
        compute_wheel_world(world, model, frame, row);
        const auto tag = row + field<std::uint32_t>(model, 0x5B2) * 4u;
        PREPARE_UPDATE_EDGE(frame, f32_bits(width), edge, phase - 0xF5,
                            world, velocity, 0, tag);
        field<std::uint8_t>(model, 0x1483u + row) = 0;
      }
    }
  }
}
}

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
const std::uint32_t model_render_scale_006f4d00 = 0x3cd013a9;
const std::uint32_t model_render_extent_006ed584 = 0x41580000;
} // namespace nr2003::server
#endif
#pragma optimize("", on)
