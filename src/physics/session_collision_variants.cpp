#include "../platform/ptr32.h"
#include "core/session_model_geometry.h"
#include "session_collision_helpers.h"
#include <intrin.h>

#pragma intrinsic(_AddressOfReturnAddress)
#pragma optimize("", off)

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
#else
namespace nr2003::physics {
#endif
using U = CollisionWord;

// Main 00575810 / Server 00575320. Keep the seventh word live across the base
// call.
__declspec(noinline) void *__fastcall
SESSION_MODEL_PROFILE(initialize_collision_variant_a_00575810,
                      initialize_collision_variant_a_00575320)(void *object,
                                                               void *, U, U, U,
                                                               U, U, U, U) {
  auto *home = reinterpret_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  void *const self = object;
  const U sixth = home[5];
  const U radius = home[3];
  const U fifth = home[4];
  const U z = home[2];
  const U y = home[1];
  const U x = home[0];
  SESSION_MODEL_PROFILE(initialize_collision_normal_00575780,
                        initialize_collision_normal_00575290)(
      self, nullptr, x, y, z, radius, 0, fifth, sixth);
  const U value = home[6];
  *reinterpret_cast<volatile U *>(self) =
      nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
          collision_variant_a_table_006f60b4,
          physics::server_collision_variant_a_table_006f50b4));
  *reinterpret_cast<volatile U *>(static_cast<std::uint8_t *>(self) + 0x41) =
      value;
  return self;
}

// Main 00575850 / Server 00575360.
__declspec(noinline) void *__fastcall
SESSION_MODEL_PROFILE(initialize_collision_variant_b_00575850,
                      initialize_collision_variant_b_00575360)(void *object,
                                                               void *, U, U, U,
                                                               U, U, U, U) {
  auto *home = reinterpret_cast<volatile U *>(_AddressOfReturnAddress()) + 1;
  void *const self = object;
  const U sixth = home[5];
  const U radius = home[3];
  const U fifth = home[4];
  const U z = home[2];
  const U y = home[1];
  const U x = home[0];
  SESSION_MODEL_PROFILE(initialize_collision_normal_00575780,
                        initialize_collision_normal_00575290)(
      self, nullptr, x, y, z, radius, 0, fifth, sixth);
  const U value = home[6];
  *reinterpret_cast<volatile U *>(self) =
      nr::platform::ptr_to_u32(SESSION_MODEL_PROFILE(
          collision_variant_b_table_006f60cc,
          physics::server_collision_variant_b_table_006f50cc));
  *reinterpret_cast<volatile U *>(static_cast<std::uint8_t *>(self) + 0x41) =
      value;
  return self;
}
}

#pragma optimize("", on)
