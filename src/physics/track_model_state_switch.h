#pragma once
#include "track_model_descriptor_startup.h"
#include "runtime/rts.h"

namespace nr::physics {
extern void* const state_switch_table_006f866c[6];
extern char state_switch_class_name_00754f14[22];
extern char state_switch_registry_name_007546ac[22];
extern char state_switch_weather_00754e7c[8];
extern char state_switch_weekend_00754e84[8];
extern char state_switch_day_night_00754e8c[10];
extern ModelDescriptorRegistration state_switch_registration_00f6e338;
void* __cdecl create_model_state_switch_005d7f10();
void** __cdecl start_state_switch_registration_005d7f40();
void** __cdecl initialize_state_switch_registration_005d7f50();
void* __fastcall construct_model_state_switch_005d92b0(void*);
std::uint32_t __fastcall copy_model_state_switch_005d92e0(void*, void*, void*, void*);
std::uint32_t __fastcall allocate_state_switch_pairs_005d93e0(void*, void*, std::uint32_t);
void __fastcall dispose_model_state_switch_005d9470(void*);
void __fastcall describe_model_state_switch_005d94f0(void*, void*, void*);
std::uint32_t __fastcall query_model_state_switch_005d9530(void*, void*, void*);
void* __fastcall clone_model_state_switch_005d9570(void*, void*, void*);
std::uint32_t __fastcall archive_model_state_switch_005e0640(void*, void*, Archive*);
const char* __fastcall model_state_switch_class_005e3c30(void*);
void* __fastcall delete_model_state_switch_005e3c40(void*, void*, std::uint32_t);
}
