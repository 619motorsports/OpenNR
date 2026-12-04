#include "season_lifetime.h"
#include "core/profile_cstring_exports.h"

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
    reinterpret_cast<void*>(&nr_cstring_main_set_256),
    reinterpret_cast<void*>(&nr_cstring_main_restore_256),
    reinterpret_cast<void*>(&nr_cstring_main_equals_256),
    reinterpret_cast<void*>(&nr_cstring_main_live_256),
    reinterpret_cast<void*>(&nr_cstring_main_saved_256),
    reinterpret_cast<void*>(&nr_cstring_main_parsed_256),
    reinterpret_cast<void*>(&season_base_found_file),
    reinterpret_cast<void*>(&season_base_found_command),
    reinterpret_cast<void*>(&nr_cstring_main_initialize_256),
    reinterpret_cast<void*>(&nr_cstring_main_reset_256)
};

__declspec(allocate(".rdata")) void* season_event_profile_table_006f6804[13] = {
    reinterpret_cast<void*>(&season_delete_00582020),
    reinterpret_cast<void*>(&season_base_initialize),
    reinterpret_cast<void*>(&season_base_uninitialize),
    reinterpret_cast<void*>(&nr_cstring_main_set_48),
    reinterpret_cast<void*>(&nr_cstring_main_restore_48),
    reinterpret_cast<void*>(&nr_cstring_main_equals_48),
    reinterpret_cast<void*>(&nr_cstring_main_live_48),
    reinterpret_cast<void*>(&nr_cstring_main_saved_48),
    reinterpret_cast<void*>(&nr_cstring_main_parsed_48),
    reinterpret_cast<void*>(&season_base_found_file),
    reinterpret_cast<void*>(&season_base_found_command),
    reinterpret_cast<void*>(&nr_cstring_main_initialize_48),
    reinterpret_cast<void*>(&nr_cstring_main_reset_48)
};

#pragma const_seg()
}
