#pragma once
#include <cstdint>

namespace nr2003::core {
void __fastcall initialize_recorded_model_geometry_00562e80(void*);
void __cdecl configure_selected_recorded_banks_00550bc0(void*,const void*);
void __fastcall configure_recorded_bank_0054c1c0(void*,void*,std::uint32_t,std::uint32_t);
std::int32_t __cdecl initialize_recorded_banks_0054bdd0();
void __cdecl construct_recorded_banks_0054bde0();
std::int32_t __cdecl register_recorded_banks_exit_0054bfe0();
void __cdecl destroy_recorded_banks_0054bff0();

// Borrowed native view; no storage owner or extent is added.
extern std::uint8_t recorded_banks_00bf3a20[];
}
