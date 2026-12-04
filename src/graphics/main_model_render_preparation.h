#pragma once
#include "core/game_server_track_initialize.h"
#include "main_model_render_particles.h"

namespace nr2003::server {
extern const std::uint32_t model_render_scale_006f4d00;
extern const std::uint32_t model_render_extent_006ed584;
void __cdecl model_render_wheel_point_00562f70(void *, void *, std::uint32_t);
} // namespace nr2003::server

namespace nr2003::network {
void __cdecl
update_model_render_surface_coefficients_00556e30(void *, std::uint32_t,
                                                  std::uint32_t, std::uint32_t,
                                                  std::uint32_t, std::uint32_t);
void __cdecl model_render_wheel_point_00563460(void *, void *, std::uint32_t);
std::uint32_t __cdecl
emit_model_render_sparks_00583a20(void *, void *, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl
emit_model_render_dust_00583590(void *, void *, std::uint32_t, std::uint32_t);
void __cdecl write_model_render_edge_0054d400(void *, std::uint32_t, void *,
                                              void *, void *, void *,
                                              std::uint32_t);
// The original caller observes preserved incoming EDX as well as the five
// public words.
void __cdecl build_model_render_edge_0054d430(void *, std::uint32_t, void *,
                                              void *, void *);
void __cdecl update_model_render_edge_0054d580(void *, std::uint32_t, void *,
                                               void *, void *, void *,
                                               std::uint32_t, std::uint32_t);
void __cdecl submit_model_render_quad_005b5800(void *, std::uint32_t, void *,
                                               std::uint32_t);
struct ModelRenderQuadQueue {
  bool __thiscall take_reset_005b5250();
  void __thiscall initialize_005b5260();
  void __thiscall clear_005b5270();
  void __thiscall append_005b5290(void *);
  void *__thiscall pop_005b5310();
  void *__thiscall first_005b5350(std::uint32_t *);
  void *__thiscall next_005b5390(std::uint32_t *);
};
// Genuine native views. Their enclosing storage extents remain unresolved.
extern const std::uint8_t preparation_literal_006ea510[];
extern const std::uint8_t preparation_literal_006ee4d0[];
extern const std::uint8_t preparation_literal_006ee584[];
extern const std::uint8_t preparation_literal_006efe80[];
extern const std::uint8_t preparation_literal_006f0e78[];
extern const std::uint8_t preparation_literal_006f590c[];
extern const std::uint8_t preparation_literal_006f5d1c[];
extern const std::uint8_t preparation_literal_006f5e40[];
extern const std::uint8_t preparation_literal_006f5e44[];
extern const std::uint8_t preparation_literal_006f5e48[];
extern const std::uint8_t preparation_literal_006f5e4c[];
extern const std::uint8_t preparation_literal_006f5e50[];
extern const std::uint8_t preparation_literal_006f5e54[];
extern const std::uint8_t preparation_literal_006f5e58[];
extern const std::uint8_t preparation_literal_006f5e5c[];
extern const std::uint8_t preparation_literal_006f5e60[];
extern const std::uint8_t preparation_literal_006f5e64[];
extern volatile std::uint32_t preparation_state_0074ca04;
extern std::uint8_t preparation_state_0074ca1c[];
extern std::uint8_t preparation_state_0074ca2c[];
extern std::uint8_t preparation_state_0074ca3c[];
extern std::uint8_t preparation_state_0074ca4c[];
extern std::uint8_t preparation_state_0074ca5c[];
extern std::uint8_t preparation_state_0074ca6c[];
extern std::uint8_t preparation_state_0074ca80[];
extern std::uint8_t preparation_state_0074ca84[];
extern std::uint8_t preparation_state_007522b8[];
extern std::uint8_t preparation_state_00c014e0[];
extern std::uint8_t preparation_state_00c014f0[];
extern std::uint8_t preparation_state_00c074c4[];
extern std::uint8_t preparation_state_00c08728[];
extern std::uint8_t preparation_state_00c08a20[];
extern std::uint8_t preparation_state_00c533f8[];
extern std::uint8_t preparation_state_00c53418[];
extern std::uint8_t preparation_state_00c53438[];
extern std::uint8_t preparation_state_00c53440[];
extern std::uint8_t preparation_state_00e85580[];
} // namespace nr2003::network
