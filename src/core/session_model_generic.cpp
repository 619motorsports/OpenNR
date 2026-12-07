#include "../platform/ptr32.h"
#include "../platform/msvc_alias.h"
#include "embedded_car_interface.h"
#include "game_server_session_step.h"
#include "game_server_track_initialize.h"
#include "game_server_track_response.h"
#include "network/discovery_configuration.h"
#include "physics/session_collision_helpers.h"
#include "physics/track_coordinates.h"
#include "protected_integer_lifecycle_internal.h"
#include "session_model_geometry.h"
#include "session_model_lifetime.h"
#include <cstring>

namespace {
template <class To, class From>
inline To bit_cast_u32(From src) {
    NR_ASSERT_LAYOUT_32((sizeof(To) == sizeof(From)), "");
    To dst;
    std::memcpy(&dst, &src, sizeof(To));
    return dst;
}
}
#include <cmath>

#define MODEL_HALF                                                             \
  SESSION_MODEL_PROFILE(track_half_006ea44c, session_half_006e944c)
#define MODEL_ZERO                                                             \
  SESSION_MODEL_PROFILE(track_zero_006ea454, session_zero_006e9454)
#define MODEL_ONE                                                              \
  SESSION_MODEL_PROFILE(track_one_006e97d8, session_one_006e87d8)
#define MODEL_FOUR                                                             \
  SESSION_MODEL_PROFILE(discovery_minimum_interval_006e9804,                   \
                        session_four_006e8804)
#define MODEL_FIVE                                                             \
  SESSION_MODEL_PROFILE(track_five_006ea514, session_five_006e9514)
#define MASS_BIAS                                                              \
  SESSION_MODEL_PROFILE(session_mass_bias_006ee508, session_mass_bias_006ed508)
#define HEIGHT_DIVISOR                                                         \
  SESSION_MODEL_PROFILE(session_height_divisor_006ee4e4,                       \
                        session_height_divisor_006ed4e4)
#define RESPONSE_BASELINE                                                      \
  SESSION_MODEL_PROFILE(track_response_baseline_006ee5e0,                      \
                        session_response_baseline_006ed5e0)
#define CONTACT_ROWS                                                           \
  SESSION_MODEL_PROFILE(session_contact_rows_00725b30,                         \
                        session_contact_rows_00724b30)
#define PLANE_NORM                                                             \
  SESSION_MODEL_PROFILE(session_plane_norm_006ee600,                           \
                        session_plane_norm_006ed600)
#define MAKE_BOUNDS                                                            \
  SESSION_MODEL_PROFILE(initialize_collision_bounds_00577520,                  \
                        initialize_collision_bounds_00577030)
#define SET_MODEL_COLLISION_BOUNDS                                             \
  SESSION_MODEL_PROFILE(set_collision_bounds_00577580,                         \
                        set_collision_bounds_00577090)
#define MAKE_NORMAL                                                            \
  SESSION_MODEL_PROFILE(initialize_collision_normal_00575780,                  \
                        initialize_collision_normal_00575290)
#define MAKE_VARIANT                                                           \
  SESSION_MODEL_PROFILE(initialize_collision_variant_b_00575850,               \
                        initialize_collision_variant_b_00575360)
#define MAKE_LINK                                                              \
  SESSION_MODEL_PROFILE(initialize_collision_link_00577b80,                    \
                        initialize_collision_link_00577690)
#define TAKE_LINK                                                              \
  SESSION_MODEL_PROFILE(take_collision_link_00577c80,                          \
                        take_collision_link_00577790)

namespace SESSION_MODEL_NAMESPACE {
using U = std::uint32_t;
using core::expand_session_model_bounds_004339c0;
using core::initialize_session_model_bounds_00433ae0;
using core::integer_lifecycle_detail::word;
#if !defined(NR2003_SERVER_FOREGROUND)
using namespace nr2003::physics;
using nr::physics::track_half_006ea44c;
using nr::physics::track_zero_006ea454;
#endif

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto *model_normals =
    server_zero_state_00760000 + (0x00876158 - 0x00760000);
constexpr auto *model_variants =
    server_zero_state_00760000 + (0x0088f518 - 0x00760000);
constexpr auto *model_inner =
    server_zero_state_00760000 + (0x00882638 - 0x00760000);
constexpr auto *model_outer =
    server_zero_state_00760000 + (0x00892920 - 0x00760000);
constexpr auto *model_plane_holders =
    server_zero_state_00760000 + (0x00875d98 - 0x00760000);
constexpr auto *model_plane_last_word =
    server_zero_state_00760000 + (0x00883b1c - 0x00760000);
#endif

float height(void *geometry, U index) {
  void *record = session_model_bank_record(geometry, index);
  return word<float>(record, 0) - word<float>(geometry, 0x5c);
}

float weight(void *geometry, U index) {
  void *record = session_model_bank_record(geometry, index);
  return word<float>(record, 0x10);
}
} // namespace

#if !defined(NR2003_SERVER_FOREGROUND)
using network::discovery_minimum_interval_006e9804;
using nr::physics::track_five_006ea514;
using nr::physics::track_one_006e97d8;
extern std::uint8_t session_model_normals_008770e8[];
extern std::uint8_t session_model_variants_008904a8[];
extern std::uint8_t session_model_inner_bounds_008835c8[];
extern std::uint8_t session_model_outer_bounds_008938b0[];
extern std::uint8_t session_model_plane_holders_00876d28[];
extern std::uint8_t session_model_plane_last_word_00884aac[];
#endif

// Main and Server 00433D80. Use the profile-local bounds and link objects.
void *__cdecl create_session_model_00433d80(
    U model, U context, U kind, void *auxiliary, void *output) {
  auto *geometry = word<std::uint8_t *>(
      SESSION_MODEL_PROFILE(car_configuration_map_00725ab8,
                            car_configuration_map_00724ab8),
      (kind + context * 6u) * 4u);
  auto *const rows = reinterpret_cast<std::uint8_t *>(CONTACT_ROWS);
  const float half = *reinterpret_cast<const float *>(&MODEL_HALF);
  const float zero = *reinterpret_cast<const float *>(&MODEL_ZERO);
  const float one = *reinterpret_cast<const float *>(&MODEL_ONE);
  const float four = *reinterpret_cast<const float *>(&MODEL_FOUR);
  const float five = *reinterpret_cast<const float *>(&MODEL_FIVE);
  const float mass_bias = *reinterpret_cast<const float *>(&MASS_BIAS);
  const float height_divisor = *reinterpret_cast<const float *>(&HEIGHT_DIVISOR);
  const float response_baseline = *reinterpret_cast<const float *>(&RESPONSE_BASELINE);

  const float front_long = word<float>(geometry, 0x48) * word<float>(geometry, 0x38);
  const float front_half = word<float>(geometry, 0x3c) * half;
  const float h0 = height(geometry, 0);
  const float h1 = height(geometry, 1);
  const float rear_long = word<float>(geometry, 0x38) - front_long;
  const float rear_half = word<float>(geometry, 0x40) * half;
  const float h2 = height(geometry, 2);
  const float h3 = height(geometry, 3);
  const float w0 = weight(geometry, 0);
  const float w2 = weight(geometry, 2);
  const float w1 = weight(geometry, 1);
  void *last_bank = session_model_bank_record(geometry, 3);
  const float w3 = word<float>(last_bank, 0x10);

  const float rh2 = rear_half * rear_half;
  const float rl2 = rear_long * rear_long;
  const float fh2 = front_half * front_half;
  const float fl2 = front_long * front_long;
  const float mass = word<float>(geometry, 0x24) * half + word<float>(geometry, 0x08) + mass_bias;
  const float h0_2 = h0 * h0;
  const float h1_2 = h1 * h1;
  const float h2_2 = h2 * h2;
  const float h3_2 = h3 * h3;

  const float inertia_z =
      (fh2 + fl2) * (w1 + w0) + (rl2 + rh2) * (w3 + w2) + mass * word<float>(geometry, 0x18);
  const float inertia_y =
      (h0_2 + fl2) * w0 + (h1_2 + fl2) * w1 + (h2_2 + rl2) * w2 + (h3_2 + rl2) * w3 +
      mass * word<float>(geometry, 0x14);
  const float inertia_x =
      (h0_2 + fh2) * w0 + (h1_2 + fh2) * w1 + (h2_2 + rh2) * w2 + (h3_2 + rh2) * w3 +
      mass * word<float>(geometry, 0x10);

  SESSION_MODEL_PROFILE(initialize_model_reciprocals_005f5fa0,
                        initialize_model_reciprocals_005f5ab0)(
      auxiliary, bit_cast_u32<U>(mass), bit_cast_u32<U>(inertia_x),
      bit_cast_u32<U>(inertia_y), bit_cast_u32<U>(inertia_z));

  const float z_offset = response_baseline / height_divisor - word<float>(geometry, 0x5c);
  U lower_x, upper_x, lower_y, upper_y, lower_z, upper_z;
  initialize_session_model_bounds_00433ae0(
      &lower_x, &upper_x, &lower_y, &upper_y, &lower_z, &upper_z, rows, 16);
  lower_z = bit_cast_u32<U>(bit_cast_u32<float>(lower_z) + z_offset);
  upper_z = bit_cast_u32<U>(bit_cast_u32<float>(upper_z) + z_offset);

  void *inner = reinterpret_cast<void *>(
      nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
          session_model_inner_bounds_008835c8, model_inner)) +
      model * 0x44u);
  if (inner)
    inner = MAKE_BOUNDS(inner, nullptr, upper_x, lower_x, upper_y, lower_y,
                        upper_z, lower_z, nr::platform::ptr_to_u32(auxiliary));

  U parts[9] = {};
  U tail = word<U>(inner, 12);
  for (U index = 0; index < 16; ++index) {
    auto *row = rows + index * 20u;
    const U z = bit_cast_u32<U>(z_offset + word<float>(row, 8));
    void *normal = reinterpret_cast<void *>(
        nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
            session_model_normals_008770e8, model_normals)) +
        model * 0x410u + index * 0x41u);
    if (normal)
      normal = MAKE_NORMAL(normal, nullptr, word<U>(row), word<U>(row, 4), z,
                           word<U>(row, 12), word<U>(row, 16),
                           nr::platform::ptr_to_u32(auxiliary), 0x11);
    const float row_flag = word<float>(row, 0x10);
    word(normal, 8) = tail;
    tail = nr::platform::ptr_to_u32(normal);
    if (row_flag > zero) {
      const auto selected =
          SESSION_MODEL_PROFILE(session_contact_parts_006ee520,
                                session_contact_parts_006ed520)[index];
      if (selected != -1)
        parts[selected] = nr::platform::ptr_to_u32(normal);
    }
  }
  word(inner, 12) = tail;
  write_session_model_geometry_rows_00433b40(rows, context, kind);

  const U original_lower_z = lower_z;
  expand_session_model_bounds_004339c0(&lower_x, &upper_x, &lower_y, &upper_y,
                                       &lower_z, &upper_z, rows + 0x140, 4);
  const U captured_upper_y = upper_y;
  const U captured_upper_z = upper_z;
  void *outer = reinterpret_cast<void *>(
      nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
          session_model_outer_bounds_008938b0, model_outer)) +
      model * 0x44u);
  if (outer)
    outer = MAKE_BOUNDS(outer, nullptr, upper_x, lower_x, upper_y, lower_y,
                        upper_z, lower_z, nr::platform::ptr_to_u32(auxiliary));
  SET_MODEL_COLLISION_BOUNDS(outer, nullptr, upper_x, lower_x, captured_upper_y,
                             lower_y, captured_upper_z, original_lower_z);

  const U old_tail = word<U>(outer, 12);
  word(output) = nr::platform::ptr_to_u32(outer);
  void *holder = reinterpret_cast<void *>(
      nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
          session_model_plane_holders_00876d28, model_plane_holders)) +
      model * 20u);
  word(inner, 8) = old_tail;
  word(outer, 12) = nr::platform::ptr_to_u32(inner);
  if (holder) {
    word(holder, 8) = 0;
    word(holder, 4) = nr::platform::ptr_to_u32(auxiliary);
    word(holder, 12) = 0;
    word(holder, 16) = 0;
    word(holder) = nr::platform::ptr_to_u32(
        SESSION_MODEL_PROFILE(session_plane_holder_table_006ee608,
                              session_plane_holder_table_006ed608));
  }

  auto cr = [&](std::size_t byte_offset) -> float {
    return *reinterpret_cast<const float *>(rows + byte_offset);
  };
  const float f_lower_x = bit_cast_u32<float>(lower_x);
  const float f_upper_x = bit_cast_u32<float>(upper_x);
  const float f_lower_y = bit_cast_u32<float>(lower_y);
  const float f_upper_y = bit_cast_u32<float>(upper_y);
  const float f_lower_z = bit_cast_u32<float>(lower_z);
  const float f_upper_z = bit_cast_u32<float>(upper_z);

  const float dz_front = f_upper_z - (cr(0x08) + cr(0x0c) + z_offset);
  const float dz_rear = f_upper_z - (cr(0x134) + cr(0x138) + z_offset);
  const float front_inv = one / std::sqrt(dz_front * dz_front + f_upper_x * f_upper_x);
  const float front_nx = front_inv * f_upper_x;

  const float dx_rear = f_lower_x - cr(0xf0);
  const float rear_inv = one / std::sqrt(dx_rear * dx_rear + dz_rear * dz_rear);
  const float rear_nx = -(rear_inv * dz_rear);
  const float rear_nz = -(rear_inv * dx_rear);

  const float inv_plane_norm = one / static_cast<float>(std::sqrt(PLANE_NORM));
  const float diagonal_x = five * inv_plane_norm;
  const float diagonal_y = four * inv_plane_norm;

  const float side_dx = cr(0x8c) - cr(0x118);
  const float side_dy = (cr(0x90) + cr(0x98)) - (cr(0x11c) + cr(0x124));
  const float side_inv = one / std::sqrt(side_dy * side_dy + side_dx * side_dx);
  const float side_nx = -(side_inv * side_dy);
  const float side_ny = side_inv * side_dx;

  const float planes[48] = {
      1.0f, 0.0f, 0.0f, -f_upper_x,
      -1.0f, 0.0f, 0.0f, f_lower_x,
      0.0f, 1.0f, 0.0f, -f_upper_y,
      0.0f, -1.0f, 0.0f, f_lower_y,
      front_inv * dz_front, 0.0f, front_nx, -(front_nx * f_upper_z),
      0.0f, 0.0f, 1.0f, -f_upper_z,
      rear_nx, 0.0f, rear_nz, -(rear_nx * cr(0xf0) + rear_nz * f_upper_z),
      0.0f, 0.0f, -1.0f, f_lower_z,
      diagonal_x, diagonal_y, 0.0f, -(cr(0x18) * diagonal_y + cr(0x14) * diagonal_x + cr(0x20)),
      diagonal_x, -diagonal_y, 0.0f, -(cr(0x28) * diagonal_x - cr(0x2c) * diagonal_y + cr(0x34)),
      side_nx, side_ny, 0.0f, -(cr(0x11c) * side_ny + cr(0x118) * side_nx + cr(0x124)),
      side_nx, -side_ny, 0.0f, -(cr(0x12c) * side_nx - cr(0x130) * side_ny + cr(0x138)),
  };
  const auto *plane_words = reinterpret_cast<const U *>(planes);

  for (U index = 0; index < 12; ++index) {
    void *end = reinterpret_cast<void *>(
        nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
            session_model_plane_last_word_00884aac, model_plane_last_word)) +
        model * 0x3f0u - index * 0x54u);
    void *node = reinterpret_cast<void *>(nr::platform::ptr_to_u32(end) - 0x50u);
    if (node) {
      word(end) = 0;
      word(node, 4) = 0x80000011u;
      word(node) = nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
          session_plane_table_006ee5ec, session_plane_table_006ed5ec));
      const U *coefficients = plane_words + (11u - index) * 4u;
      for (U component = 0; component < 4; ++component)
        word(node, 0x40 + component * 4u) = coefficients[component];
    }
    const U previous = word<U>(holder, 16);
    word(holder, 16) = nr::platform::ptr_to_u32(node);
    word(node, 24) = previous;
  }

  tail = nr::platform::ptr_to_u32(inner);
  for (U index = 0; index < 4; ++index) {
    auto *row = rows + 0x140 + index * 20u;
    void *variant = reinterpret_cast<void *>(
        nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
            session_model_variants_008904a8, model_variants)) +
        model * 0x114u + index * 0x45u);
    if (variant)
      variant = MAKE_VARIANT(variant, nullptr, word<U>(row), word<U>(row, 4),
                             word<U>(row, 8), word<U>(row, 12),
                             nr::platform::ptr_to_u32(auxiliary), 0x12, index);
    parts[5 + index] = nr::platform::ptr_to_u32(variant);
    word(variant, 8) = tail;
    tail = nr::platform::ptr_to_u32(variant);
  }
  word(outer, 12) = tail;
  void *selected = TAKE_LINK(0x5b);
  if (!selected)
    return nullptr;
  selected = MAKE_LINK(selected, nullptr, outer, holder, nullptr, 0);
  if (selected) {
    for (U index = 0; index < 4; ++index)
      word(selected, 0x18 + index * 4u) = parts[5 + index];
    for (U index = 0; index < 5; ++index)
      word(selected, 0x28 + index * 4u) = parts[index];
  }
  return selected;
}
} // namespace SESSION_MODEL_NAMESPACE
