#pragma once
#include <cstdint>

namespace nr2003::core {
void __fastcall initialize_recorded_model_geometry_00562e80(void *);
void __cdecl configure_selected_recorded_banks_00550bc0(void *, const void *);
void __fastcall configure_recorded_bank_0054c1c0(void *, void *, std::uint32_t,
                                                 std::uint32_t);
std::int32_t __cdecl initialize_recorded_banks_0054bdd0();
void __cdecl construct_recorded_banks_0054bde0();
std::int32_t __cdecl register_recorded_banks_exit_0054bfe0();
void __cdecl destroy_recorded_banks_0054bff0();

// Borrowed native view; no storage owner or extent is added.
extern std::uint8_t recorded_banks_00bf3a20[];
} // namespace nr2003::core

namespace nr2003::server {
void __cdecl configure_selected_recorded_banks_005506d0(void *, const void *);
void __fastcall configure_recorded_bank_0054bcd0(void *, void *, std::uint32_t,
                                                 std::uint32_t);
std::uint16_t __cdecl selected_double_mode_0055a1a0();

extern std::uint32_t recorded_bank_step_0074eddc;
extern const std::uint32_t threshold_bias_006ed350;
extern const std::uint32_t response_base_006f48e4;
extern const std::uint32_t wear_interval_006e8824;
extern const double track_constant_006e8808;

namespace model_bank_property_detail {
extern const float bank_negative_one_006e94a8;
extern const double bank_delta_tolerance_006e9668;
} // namespace model_bank_property_detail
} // namespace nr2003::server
