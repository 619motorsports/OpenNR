#include "../platform/ptr32.h"
#include "session_collision_link_lifetime.h"
#include "session_collision_primitive_delete.h"
#include "core/background_state_release.h"
#include "core/protected_integer_lifecycle_internal.h"
#include "graphics/renderer_clone_methods.h"

namespace nr2003::physics {
using U = std::uint32_t;
using core::memory_free_005cfccc;
using core::integer_lifecycle_detail::word;

static void *__fastcall delete_collision_part_base_00434840(void *self, void *,
                                                            U flags) {
  const std::uint8_t mode = reinterpret_cast<const volatile std::uint8_t &>(flags);
  word(self) = nr::platform::ptr_to_u32(collision_part_base_table_006ee620);
  if (mode & 1u)
    memory_free_005cfccc(self);
  return self;
}

const void* const collision_part_base_table_006ee620[4] = {
    reinterpret_cast<const void*>(delete_collision_part_base_00434840),
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
    reinterpret_cast<const void*>(menus::pure_call_006c4ac0),
};

static __forceinline void *delete_collision_primitive(void *self,
                                                      std::uint8_t mode) {
  // Both the mode read in the caller and this table store are volatile.
  word(self) = nr::platform::ptr_to_u32(collision_base_table_006ee630);
  if (mode & 1u)
    memory_free_005cfccc(self);
  return self;
}

void *__fastcall delete_collision_base_004348e0(void *self, void *, U flags) {
  return delete_collision_primitive(
      self, reinterpret_cast<const volatile std::uint8_t &>(flags));
}

// Main 005798A0, 005798C0, 005798E0 and 00579960 each read the low flag byte
// before republishing the base table. Each entry has a distinct address.
void *__fastcall delete_collision_normal_005798a0(void *self, void *, U flags) {
  return delete_collision_primitive(
      self, reinterpret_cast<const volatile std::uint8_t &>(flags));
}

void *__fastcall delete_collision_variant_a_005798c0(void *self, void *,
                                                     U flags) {
  return delete_collision_primitive(
      self, reinterpret_cast<const volatile std::uint8_t &>(flags));
}

void *__fastcall delete_collision_variant_b_005798e0(void *self, void *,
                                                     U flags) {
  return delete_collision_primitive(
      self, reinterpret_cast<const volatile std::uint8_t &>(flags));
}

void *__fastcall delete_collision_bounds_00579960(void *self, void *, U flags) {
  return delete_collision_primitive(
      self, reinterpret_cast<const volatile std::uint8_t &>(flags));
}
} // namespace nr2003::physics
