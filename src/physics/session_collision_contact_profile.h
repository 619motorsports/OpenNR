#pragma once

#include "session_collision_contacts.h"

#if defined(NR2003_MAIN_COLLISION_CONTACTS)
#include "core/game_server_session_transition.h"
#include "model_damage_totals.h"
#include "network/record_controller_finish.h"
#define COLLISION_CONTACT_PROFILE(main, server) main

namespace nr2003::core {
bool __cdecl in_background_005f8870();
bool __cdecl in_server_005f8890();
} // namespace nr2003::core
#else
#include "graphics/main_model_render_selection.h"
#define COLLISION_CONTACT_PROFILE(main, server) server

namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
bool __cdecl in_background_005f8380();
bool __cdecl in_server_005f83a0();
void __cdecl notify_render_damage_005928d0(void *, std::uint32_t);
} // namespace nr2003::server
#endif

namespace nr2003::physics::contact_profile {

#if defined(NR2003_MAIN_COLLISION_CONTACTS)
static inline std::uint8_t *model_record(std::uint32_t slot) {
  return nr::physics::get_model_record_004f5970(static_cast<int>(slot));
}
#else
static inline std::uint8_t *cell(std::uint32_t va) {
  return server::server_zero_state_00760000 + (va - 0x00760000);
}

static inline std::uint8_t *model_record(std::uint32_t slot) {
  return cell(0x00acbaa0 + slot * 0x2214u); // 004F5480
}
#endif
} // namespace nr2003::physics::contact_profile
