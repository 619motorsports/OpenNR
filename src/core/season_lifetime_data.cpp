#include "season_lifetime.h"

#pragma const_seg(".rdata")

// Fastcall aliases retain ECX and the original thiscall stack arguments.
extern "C" {
void __fastcall season_base_initialize(nr2003::core::SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall season_base_uninitialize(nr2003::core::SeriesProfileValue*, void*);
void __fastcall season_base_found_file(nr2003::core::SeriesProfileValue*, void*, bool);
void __fastcall season_base_found_command(nr2003::core::SeriesProfileValue*, void*, bool);
}
#pragma comment(linker, "/alternatename:@season_base_initialize@32=?initialize_005cfcc6@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z")
#pragma comment(linker, "/alternatename:@season_base_uninitialize@8=?uninitialize_005cfcc0@SeriesProfileValue@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@season_base_found_file@12=?set_found_in_file_00401170@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:@season_base_found_command@12=?set_found_on_command_line_00401180@SeriesProfileValue@core@nr2003@@QAEX_N@Z")

namespace nr2003::core {

__declspec(allocate(".rdata")) void* season_name_profile_table_006ec8a4[13] = {
    reinterpret_cast<void*>(&season_delete_00412e70),
    reinterpret_cast<void*>(&season_base_initialize),
    reinterpret_cast<void*>(&season_base_uninitialize),
    reinterpret_cast<void*>(&season_set_value_00412d60),
    reinterpret_cast<void*>(&season_restore_default_00412e00),
    reinterpret_cast<void*>(&season_equals_default_00412e20),
    reinterpret_cast<void*>(&season_value_string_00412e40),
    reinterpret_cast<void*>(&season_default_string_00412e50),
    reinterpret_cast<void*>(&season_parsed_string_00412e60),
    reinterpret_cast<void*>(&season_base_found_file),
    reinterpret_cast<void*>(&season_base_found_command),
    reinterpret_cast<void*>(&season_initialize_00412ce0),
    reinterpret_cast<void*>(&season_reset_default_00412d40)
};

__declspec(allocate(".rdata")) void* season_event_profile_table_006f6804[13] = {
    reinterpret_cast<void*>(&season_delete_00582020),
    reinterpret_cast<void*>(&season_base_initialize),
    reinterpret_cast<void*>(&season_base_uninitialize),
    reinterpret_cast<void*>(&season_set_value_00581f20),
    reinterpret_cast<void*>(&season_restore_default_00581fb0),
    reinterpret_cast<void*>(&season_equals_default_00581fd0),
    reinterpret_cast<void*>(&season_value_string_00581ff0),
    reinterpret_cast<void*>(&season_default_string_00582000),
    reinterpret_cast<void*>(&season_parsed_string_00582010),
    reinterpret_cast<void*>(&season_base_found_file),
    reinterpret_cast<void*>(&season_base_found_command),
    reinterpret_cast<void*>(&season_initialize_00581eb0),
    reinterpret_cast<void*>(&season_reset_default_00581f00)
};

#pragma const_seg()
ExitFunction season_startup_entries_0071dbbc[15] = {
    season_startup_00580ac0,
    season_startup_00580b20,
    season_startup_00580b80,
    season_startup_00580be0,
    season_startup_00580c50,
    season_startup_00580cc0,
    season_startup_00580d30,
    season_startup_00580da0,
    season_startup_00580e10,
    season_startup_00580e80,
    season_startup_00580ef0,
    season_startup_00580f60,
    season_startup_00580fd0,
    season_startup_00581040,
    season_startup_005810b0
};

}
