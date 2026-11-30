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
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma optimize("", off)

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

U height(void *geometry, U index) {
  void *record = session_model_bank_record(geometry, index);
  U result;
  __asm {mov eax,record
        mov ecx,geometry
        fld dword ptr [eax]
        fsub dword ptr [ecx+5ch]
        fstp result
  }
  return result;
}
U weight(void *geometry, U index) {
  void *record = session_model_bank_record(geometry, index);
  U result;
  __asm {mov eax,record
        fld dword ptr [eax+10h]
        fstp result}
  return result;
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
__declspec(noinline) void *__cdecl
create_session_model_00433d80(U, U, U, void *, void *) {
  auto *homes = reinterpret_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  const U second = homes[1], third = homes[2];
  auto *geometry = word<std::uint8_t *>(
      SESSION_MODEL_PROFILE(car_configuration_map_00725ab8,
                            car_configuration_map_00724ab8),
      (third + second * 6u) * 4u);
  auto *const rows = reinterpret_cast<std::uint8_t *>(CONTACT_ROWS);
  U front_long, front_half, rear_long, rear_half, height0, height1, height2,
      height3, weight0, weight1, weight2;
  U front_half_squared, height0_squared, height1_squared, height2_squared, mass,
      inertia_x, inertia_y, inertia_z;
  void *auxiliary;
  __asm {mov esi,geometry
        fld dword ptr [esi+48h]
        fmul dword ptr [esi+38h]
        fstp front_long
        fld dword ptr [esi+3ch]
        fmul dword ptr MODEL_HALF
        fstp front_half}
  height0 = height(geometry, 0);
  height1 = height(geometry, 1);
  __asm {mov esi,geometry
        fld dword ptr [esi+38h]
        fsub front_long
        fstp rear_long
        fld dword ptr [esi+40h]
        fmul dword ptr MODEL_HALF
        fstp rear_half}
  height2 = height(geometry, 2);
  height3 = height(geometry, 3);
  weight0 = weight(geometry, 0);
  weight2 = weight(geometry, 2);
  weight1 = weight(geometry, 1);
  void *last_bank = session_model_bank_record(geometry, 3);
  // Main 00433EA0..00433FC0. Keep the generic builder's distinct stack
  // arithmetic.
  __asm {mov esi,geometry
        mov edx,last_bank
        fld dword ptr [edx + 010h]
        fld rear_half
        fmul rear_half
        fld rear_long
        fmul rear_long
        fld front_half
        fmul front_half
        fstp front_half_squared
        fld front_long
        fmul front_long
        fld dword ptr [esi + 024h]
        fmul dword ptr MODEL_HALF
        fadd dword ptr [esi + 08h]
        fadd dword ptr MASS_BIAS
        fstp mass
        fld height3
        fmul height3
        fstp height3
        fld height2
        fmul height2
        fstp height2_squared
        fld height1
        fmul height1
        fstp height1_squared
        fld height0
        fmul height0
        fstp height0_squared
        fld front_half_squared
        fadd st, st(1)
        fld weight1
        fadd weight0
        fmulp st(1), st
        fld st(2)
        fadd st, st(4)
        fld st(5)
        fadd weight2
        fmulp st(1), st
        faddp st(1), st
        fld mass
        fmul dword ptr [esi + 018h]
        faddp st(1), st
        fstp inertia_z
        fld height0_squared
        fadd st, st(1)
        fmul weight0
        fld height1_squared
        fadd st, st(2)
        fmul weight1
        faddp st(1), st
        fld height2_squared
        fadd st, st(3)
        fmul weight2
        faddp st(1), st
        fld height3
        fadd st, st(3)
        fmul st, st(5)
        faddp st(1), st
        fld mass
        fmul dword ptr [esi + 014h]
        faddp st(1), st
        fstp inertia_y
        mov eax,homes
        mov eax,[eax+0ch]
        mov auxiliary,eax
        fstp st(0)
        fstp st(0)
        fld height0_squared
        fadd front_half_squared
        fmul weight0
        fld height1_squared
        fadd front_half_squared
        fmul weight1
        faddp st(1), st
        fld height2_squared
        fadd st, st(2)
        fmul weight2
        faddp st(1), st
        fld height3
        fadd st, st(2)
        fmul st, st(3)
        faddp st(1), st
        fld mass
        fmul dword ptr [esi + 010h]
        faddp st(1), st
        fstp inertia_x
        fstp st(0)
        fstp st(0)
  }
  SESSION_MODEL_PROFILE(initialize_model_reciprocals_005f5fa0,
                        initialize_model_reciprocals_005f5ab0)(
      auxiliary, mass, inertia_x, inertia_y, inertia_z);
  U lower_x, upper_x, lower_y, upper_y, lower_z, upper_z, z_offset;
  __asm {mov esi,geometry
        fld dword ptr RESPONSE_BASELINE
        fdiv dword ptr HEIGHT_DIVISOR
        fsub dword ptr [esi+5ch]
        fstp z_offset}
  initialize_session_model_bounds_00433ae0(
      &lower_x, &upper_x, &lower_y, &upper_y, &lower_z, &upper_z, rows, 16);
  __asm {fld lower_z
        fadd z_offset}
  const U model = homes[0];
  __asm {fstp lower_z
        fld upper_z
        fadd z_offset
        fstp upper_z}
  void *inner = reinterpret_cast<void *>(
      reinterpret_cast<U>(SESSION_MODEL_PROFILE(
          session_model_inner_bounds_008835c8, model_inner)) +
      model * 0x44u);
  if (inner)
    inner = MAKE_BOUNDS(inner, nullptr, upper_x, lower_x, upper_y, lower_y,
                        upper_z, lower_z, reinterpret_cast<U>(auxiliary));
  U parts[9] = {};
  U tail = word<U>(inner, 12);
  for (U index = 0; index < 16; ++index) {
    auto *row = rows + index * 20u;
    U z, status;
    __asm {mov eax,row
            fld z_offset
            fadd dword ptr [eax+8]
            fstp z}
    void *normal = reinterpret_cast<void *>(
        reinterpret_cast<U>(SESSION_MODEL_PROFILE(
            session_model_normals_008770e8, model_normals)) +
        model * 0x410u + index * 0x41u);
    if (normal)
      normal = MAKE_NORMAL(normal, nullptr, word<U>(row), word<U>(row, 4), z,
                           word<U>(row, 12), word<U>(row, 16), homes[3], 0x11);
    __asm {mov eax,row
            fld dword ptr [eax+10h]
            fcomp dword ptr MODEL_ZERO}
    word(normal, 8) = tail;
    tail = reinterpret_cast<U>(normal);
    __asm {fnstsw ax
            movzx eax,ax
            mov status,eax}
    if (!(status & 0x4100u)) {
      const auto selected =
          SESSION_MODEL_PROFILE(session_contact_parts_006ee520,
                                session_contact_parts_006ed520)[index];
      if (selected != -1)
        parts[selected] = reinterpret_cast<U>(normal);
    }
  }
  word(inner, 12) = tail;
  write_session_model_geometry_rows_00433b40(rows, homes[1], homes[2]);
  const U original_lower_z = lower_z;
  expand_session_model_bounds_004339c0(&lower_x, &upper_x, &lower_y, &upper_y,
                                       &lower_z, &upper_z, rows + 0x140, 4);
  const U captured_upper_y = upper_y, captured_upper_z = upper_z;
  void *outer = reinterpret_cast<void *>(
      reinterpret_cast<U>(SESSION_MODEL_PROFILE(
          session_model_outer_bounds_008938b0, model_outer)) +
      model * 0x44u);
  if (outer)
    outer = MAKE_BOUNDS(outer, nullptr, upper_x, lower_x, upper_y, lower_y,
                        upper_z, lower_z, homes[3]);
  SET_MODEL_COLLISION_BOUNDS(outer, nullptr, upper_x, lower_x, captured_upper_y,
                             lower_y, captured_upper_z, original_lower_z);
  void *const output = reinterpret_cast<void *>(homes[4]);
  const U old_tail = word<U>(outer, 12);
  word(output) = reinterpret_cast<U>(outer);
  void *holder = reinterpret_cast<void *>(
      reinterpret_cast<U>(SESSION_MODEL_PROFILE(
          session_model_plane_holders_00876d28, model_plane_holders)) +
      model * 20u);
  word(inner, 8) = old_tail;
  word(outer, 12) = reinterpret_cast<U>(inner);
  if (holder) {
    word(holder, 8) = 0;
    word(holder, 4) = homes[3];
    word(holder, 12) = 0;
    word(holder, 16) = 0;
    word(holder) = reinterpret_cast<U>(
        SESSION_MODEL_PROFILE(session_plane_holder_table_006ee608,
                              session_plane_holder_table_006ed608));
  }
  U plane_words[48];
  U front_inverse, front_normal_x, rear_normal_x, side_inverse, side_normal_x,
      diagonal_x, diagonal_y;
  // Main 0043422E..004345BB. Non-pop stores preserve the remaining extended
  // values.
  __asm {
        fld dword ptr CONTACT_ROWS[08h]
        fadd dword ptr CONTACT_ROWS[0ch]
        mov edx, dword ptr lower_x
        mov dword ptr plane_words[00h], 03f800000h
        mov dword ptr plane_words[04h], 00h
        mov dword ptr plane_words[08h], 00h
        fadd dword ptr z_offset
        mov dword ptr plane_words[010h], 0bf800000h
        mov dword ptr plane_words[014h], 00h
        mov dword ptr plane_words[018h], 00h
        fsubr dword ptr upper_z
        fld dword ptr CONTACT_ROWS[0134h]
        fadd dword ptr CONTACT_ROWS[0138h]
        fadd dword ptr z_offset
        fsubr dword ptr upper_z
        fld st(1)
        fmul st, st(2)
        fld dword ptr upper_x
        fmul dword ptr upper_x
        faddp st(1), st
        fsqrt
        fdivr dword ptr MODEL_ONE
        fst dword ptr front_inverse
        fmul dword ptr upper_x
        fstp dword ptr front_normal_x
        fld dword ptr lower_x
        fsub dword ptr CONTACT_ROWS[0f0h]
        fld st(0)
        fmul st, st(1)
        fld st(2)
        fmul st, st(3)
        faddp st(1), st
        fsqrt
        fdivr dword ptr MODEL_ONE
        fld st(0)
        fmul st, st(3)
        fchs
        fstp dword ptr rear_normal_x
        fmul st, st(1)
        fchs
        fstp st(2)
        fstp st(0)
        fld qword ptr PLANE_NORM
        fsqrt
        fdivr dword ptr MODEL_ONE
        fld dword ptr MODEL_FIVE
        fmul st, st(1)
        fstp dword ptr diagonal_x
        fmul dword ptr MODEL_FOUR
        fstp dword ptr diagonal_y
        fld dword ptr CONTACT_ROWS[08ch]
        fsub dword ptr CONTACT_ROWS[0118h]
        fld dword ptr CONTACT_ROWS[090h]
        fadd dword ptr CONTACT_ROWS[098h]
        fld dword ptr CONTACT_ROWS[011ch]
        fadd dword ptr CONTACT_ROWS[0124h]
        fsubp st(1), st
        fld st(0)
        fmul st, st(1)
        fld st(2)
        fmul st, st(3)
        faddp st(1), st
        fsqrt
        fdivr dword ptr MODEL_ONE
        fst dword ptr side_inverse
        fmul st, st(1)
        fchs
        fstp dword ptr side_normal_x
        fstp st(0)
        fld dword ptr side_inverse
        fmul st, st(1)
        fstp dword ptr side_inverse
        fstp st(0)
        fld dword ptr upper_x
        fchs
        fstp dword ptr plane_words[0ch]
        fld dword ptr upper_y
        fchs
        fstp dword ptr plane_words[02ch]
        fld dword ptr front_inverse
        fmul st, st(2)
        mov eax, dword ptr lower_y
        mov ecx, dword ptr front_normal_x
        mov dword ptr plane_words[01ch], edx
        mov edx, dword ptr rear_normal_x
        fstp dword ptr plane_words[040h]
        fld dword ptr front_normal_x
        fmul dword ptr upper_z
        mov dword ptr plane_words[03ch], eax
        mov eax, dword ptr lower_z
        mov dword ptr plane_words[048h], ecx
        mov ecx, dword ptr diagonal_x
        fchs
        fstp dword ptr plane_words[04ch]
        fld dword ptr upper_z
        fchs
        fstp dword ptr plane_words[05ch]
        mov dword ptr plane_words[060h], edx
        mov edx, dword ptr diagonal_y
        fst dword ptr plane_words[068h]
        fld dword ptr rear_normal_x
        fmul dword ptr CONTACT_ROWS[0f0h]
        fxch st(1)
        fmul dword ptr upper_z
        mov dword ptr plane_words[07ch], eax
        mov eax, ecx
        mov dword ptr plane_words[020h], 00h
        mov dword ptr plane_words[024h], 03f800000h
        faddp st(1), st
        mov dword ptr plane_words[028h], 00h
        mov dword ptr plane_words[030h], 00h
        mov dword ptr plane_words[034h], 0bf800000h
        mov dword ptr plane_words[038h], 00h
        fchs
        fstp dword ptr plane_words[06ch]
        mov dword ptr plane_words[044h], 00h
        mov dword ptr plane_words[050h], 00h
        fstp st(0)
        fld dword ptr CONTACT_ROWS[018h]
        fmul dword ptr diagonal_y
        fld dword ptr CONTACT_ROWS[014h]
        fmul dword ptr diagonal_x
        mov dword ptr plane_words[054h], 00h
        mov dword ptr plane_words[058h], 03f800000h
        mov dword ptr plane_words[064h], 00h
        mov dword ptr plane_words[070h], 00h
        faddp st(1), st
        mov dword ptr plane_words[074h], 00h
        mov dword ptr plane_words[078h], 0bf800000h
        mov dword ptr plane_words[080h], ecx
        mov dword ptr plane_words[084h], edx
        fadd dword ptr CONTACT_ROWS[020h]
        mov dword ptr plane_words[088h], 00h
        mov dword ptr plane_words[090h], eax
        mov dword ptr plane_words[098h], 00h
        fchs
        fstp dword ptr plane_words[08ch]
        fld dword ptr diagonal_y
        fchs
        fstp dword ptr plane_words[094h]
        fld dword ptr CONTACT_ROWS[028h]
        fmul dword ptr diagonal_x
        fld dword ptr CONTACT_ROWS[02ch]
        fmul dword ptr diagonal_y
        fsubp st(1), st
        fadd dword ptr CONTACT_ROWS[034h]
        fchs
        fstp dword ptr plane_words[09ch]
        fld dword ptr CONTACT_ROWS[011ch]
        fmul dword ptr side_inverse
        fld dword ptr CONTACT_ROWS[0118h]
        fmul dword ptr side_normal_x
        mov ecx, dword ptr side_normal_x
        mov edx, dword ptr side_inverse
        mov eax, ecx
        mov dword ptr plane_words[0a0h], ecx
        faddp st(1), st
        mov dword ptr plane_words[0b0h], eax
        fadd dword ptr CONTACT_ROWS[0124h]
        mov dword ptr plane_words[0a4h], edx
        fchs
        fstp dword ptr plane_words[0ach]
        fld dword ptr side_inverse
        fchs
        fstp dword ptr plane_words[0b4h]
        fld dword ptr CONTACT_ROWS[012ch]
        fmul dword ptr side_normal_x
        fld dword ptr CONTACT_ROWS[0130h]
        fmul dword ptr side_inverse
        mov dword ptr plane_words[0a8h], 00h
        mov dword ptr plane_words[0b8h], 00h
        fsubp st(1), st
        fadd dword ptr CONTACT_ROWS[0138h]
        fchs
        fstp dword ptr plane_words[0bch]
  }
  for (U index = 0; index < 12; ++index) {
    void *end = reinterpret_cast<void *>(
        reinterpret_cast<U>(SESSION_MODEL_PROFILE(
            session_model_plane_last_word_00884aac, model_plane_last_word)) +
        model * 0x3f0u - index * 0x54u);
    void *node = reinterpret_cast<void *>(reinterpret_cast<U>(end) - 0x50u);
    if (node) {
      word(end) = 0;
      word(node, 4) = 0x80000011u;
      word(node) = reinterpret_cast<U>(SESSION_MODEL_PROFILE(
          session_plane_table_006ee5ec, session_plane_table_006ed5ec));
      const U *coefficients = plane_words + (11u - index) * 4u;
      for (U component = 0; component < 4; ++component)
        word(node, 0x40 + component * 4u) = coefficients[component];
    }
    const U previous = word<U>(holder, 16);
    word(holder, 16) = reinterpret_cast<U>(node);
    word(node, 24) = previous;
  }
  tail = reinterpret_cast<U>(inner);
  for (U index = 0; index < 4; ++index) {
    auto *row = rows + 0x140 + index * 20u;
    void *variant = reinterpret_cast<void *>(
        reinterpret_cast<U>(SESSION_MODEL_PROFILE(
            session_model_variants_008904a8, model_variants)) +
        model * 0x114u + index * 0x45u);
    if (variant)
      variant = MAKE_VARIANT(variant, nullptr, word<U>(row), word<U>(row, 4),
                             word<U>(row, 8), word<U>(row, 12), homes[3], 0x12,
                             index);
    parts[5 + index] = reinterpret_cast<U>(variant);
    word(variant, 8) = tail;
    tail = reinterpret_cast<U>(variant);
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
#pragma optimize("", on)
