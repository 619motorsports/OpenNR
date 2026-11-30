#pragma once
#include "game_server_session_advance.h"

namespace nr2003::core {
struct ServerSessionConfiguration {
  void __thiscall apply_005a3c00(const void *);
};
// The native floating result stays in ST0.
double __fastcall load_session_float_0054fb50(void *);
extern const std::uint8_t session_configuration_level_scale_006f53b8[];
// The nearby indexed engine values view has no proven extent.
extern const std::uint8_t session_configuration_heading_scale_006f6f80[];
extern const std::uint8_t session_configuration_speed_scale_006ef7b0[];
} // namespace nr2003::core

namespace nr2003::server {
struct ServerSessionConfiguration {
  void __thiscall apply_005a3710(const void *);
};

double __fastcall load_session_float_0054f660(void *);
void __fastcall phase_four_provider_005a3c10(void *, void *, std::uint32_t,
                                             std::uint32_t, void *);
} // namespace nr2003::server
