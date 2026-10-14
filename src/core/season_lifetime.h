#pragma once

#include "season_startup.h"
#include "crt_startup.h"
#include "crt_strings.h"
#include "car_resources.h"

namespace nr2003::core {

extern void* season_name_profile_table_006ec8a4[13];
extern void* season_event_profile_table_006f6804[13];
extern ExitFunction season_startup_entries_0071dbbc[15];

void __cdecl season_startup_00580ac0();
void __cdecl season_initialize_00580ad0();
void __cdecl season_register_00580b00();
void __cdecl season_destroy_00580b10();
void __cdecl season_startup_00580b20();
void __cdecl season_initialize_00580b30();
void __cdecl season_register_00580b60();
void __cdecl season_destroy_00580b70();
void __cdecl season_startup_00580b80();
void __cdecl season_initialize_00580b90();
void __cdecl season_register_00580bc0();
void __cdecl season_destroy_00580bd0();
void __cdecl season_startup_00580be0();
void __cdecl season_initialize_00580bf0();
void __cdecl season_register_00580c20();
void __cdecl season_destroy_00580c30();
void __cdecl season_startup_00580c50();
void __cdecl season_initialize_00580c60();
void __cdecl season_register_00580c90();
void __cdecl season_destroy_00580ca0();
void __cdecl season_startup_00580cc0();
void __cdecl season_initialize_00580cd0();
void __cdecl season_register_00580d00();
void __cdecl season_destroy_00580d10();
void __cdecl season_startup_00580d30();
void __cdecl season_initialize_00580d40();
void __cdecl season_register_00580d70();
void __cdecl season_destroy_00580d80();
void __cdecl season_startup_00580da0();
void __cdecl season_initialize_00580db0();
void __cdecl season_register_00580de0();
void __cdecl season_destroy_00580df0();
void __cdecl season_startup_00580e10();
void __cdecl season_initialize_00580e20();
void __cdecl season_register_00580e50();
void __cdecl season_destroy_00580e60();
void __cdecl season_startup_00580e80();
void __cdecl season_initialize_00580e90();
void __cdecl season_register_00580ec0();
void __cdecl season_destroy_00580ed0();
void __cdecl season_startup_00580ef0();
void __cdecl season_initialize_00580f00();
void __cdecl season_register_00580f30();
void __cdecl season_destroy_00580f40();
void __cdecl season_startup_00580f60();
void __cdecl season_initialize_00580f70();
void __cdecl season_register_00580fa0();
void __cdecl season_destroy_00580fb0();
void __cdecl season_startup_00580fd0();
void __cdecl season_initialize_00580fe0();
void __cdecl season_register_00581010();
void __cdecl season_destroy_00581020();
void __cdecl season_startup_00581040();
void __cdecl season_initialize_00581050();
void __cdecl season_register_00581080();
void __cdecl season_destroy_00581090();
void __cdecl season_startup_005810b0();
void __cdecl season_initialize_005810c0();
void __cdecl season_register_005810f0();
void __cdecl season_destroy_00581100();
SeasonNameProfile* __fastcall season_delete_00412e70(SeasonNameProfile*, void*, std::uint8_t);
void __fastcall season_set_value_00412d60(SeasonNameProfile*, void*, char*, bool);
void __fastcall season_restore_default_00412e00(SeasonNameProfile*, void*);
bool __fastcall season_equals_default_00412e20(SeasonNameProfile*, void*);
const char* __fastcall season_value_string_00412e40(SeasonNameProfile*, void*, char*, std::uint32_t);
const char* __fastcall season_default_string_00412e50(SeasonNameProfile*, void*, char*, std::uint32_t);
const char* __fastcall season_parsed_string_00412e60(SeasonNameProfile*, void*, char*, std::uint32_t);
void __fastcall season_initialize_00412ce0(SeasonNameProfile*, void*, std::int32_t, const char*, const char*, const char*, char*, std::int32_t, std::int32_t);
void __fastcall season_reset_default_00412d40(SeasonNameProfile*, void*);
SeasonEventNameProfile* __fastcall season_delete_00582020(SeasonEventNameProfile*, void*, std::uint8_t);
void __fastcall season_set_value_00581f20(SeasonEventNameProfile*, void*, char*, bool);
void __fastcall season_restore_default_00581fb0(SeasonEventNameProfile*, void*);
bool __fastcall season_equals_default_00581fd0(SeasonEventNameProfile*, void*);
const char* __fastcall season_value_string_00581ff0(SeasonEventNameProfile*, void*, char*, std::uint32_t);
const char* __fastcall season_default_string_00582000(SeasonEventNameProfile*, void*, char*, std::uint32_t);
const char* __fastcall season_parsed_string_00582010(SeasonEventNameProfile*, void*, char*, std::uint32_t);
void __fastcall season_initialize_00581eb0(SeasonEventNameProfile*, void*, std::int32_t, const char*, const char*, const char*, char*, std::int32_t, std::int32_t);
void __fastcall season_reset_default_00581f00(SeasonEventNameProfile*, void*);

}
