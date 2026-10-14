#include "startup_graphics_options.h"

#pragma const_seg(".rdata")

// Existing ABI aliases resolve to the four canonical ProfileValue methods.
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

namespace nr2003::graphics {

__declspec(allocate(".rdata")) void* bool_profile_table_006ed680[13] = {
    reinterpret_cast<void*>(&bool_profile_delete_00422fc0),
    reinterpret_cast<void*>(&season_base_initialize),
    reinterpret_cast<void*>(&season_base_uninitialize),
    reinterpret_cast<void*>(&bool_profile_SetValue_00401250),
    reinterpret_cast<void*>(&bool_profile_RestoreDefault_00402040),
    reinterpret_cast<void*>(&bool_profile_ValueEqualsDefault_00402050),
    reinterpret_cast<void*>(&bool_profile_ValueStringRep_00402070),
    reinterpret_cast<void*>(&bool_profile_DefaultStringRep_004020a0),
    reinterpret_cast<void*>(&bool_profile_ParsedStringRep_004020d0),
    reinterpret_cast<void*>(&season_base_found_file),
    reinterpret_cast<void*>(&season_base_found_command),
    reinterpret_cast<void*>(&bool_profile_Initialize_00401ff0),
    reinterpret_cast<void*>(&bool_profile_ResetDefaultValue_00402030)
};

#pragma const_seg()
core::ExitFunction renderer_startup_entry_0071b950 = renderer_profile_startup_0043fa90;
core::ExitFunction sequences_startup_entries_0071ba74[2] = {
    sequences_profile_startup_00442d30, menu_animations_profile_startup_00442db0
};

}
