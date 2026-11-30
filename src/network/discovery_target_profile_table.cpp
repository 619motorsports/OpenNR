#include "discovery_target_profile.h"
#include "core/profile_cstring_exports.h"

namespace nr2003::network {

using core::SeriesProfileValue;

extern "C" {
DiscoveryTargetProfile* __fastcall discovery_target_delete(DiscoveryTargetProfile*, void*, std::uint8_t);
void __fastcall discovery_target_base_initialize(SeriesProfileValue*, void*, int, const char*, const char*, const char*, int, int);
void __fastcall discovery_target_base_uninitialize(SeriesProfileValue*, void*);
void __fastcall discovery_target_base_found_file(SeriesProfileValue*, void*, bool);
void __fastcall discovery_target_base_found_command(SeriesProfileValue*, void*, bool);
}
#pragma comment(linker, "/alternatename:@discovery_target_delete@12=?delete_00423020@DiscoveryTargetProfile@network@nr2003@@QAEPAU123@E@Z")
#pragma comment(linker, "/alternatename:@discovery_target_base_initialize@32=?initialize_005cfcc6@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z")
#pragma comment(linker, "/alternatename:@discovery_target_base_uninitialize@8=?uninitialize_005cfcc0@SeriesProfileValue@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@discovery_target_base_found_file@12=?set_found_in_file_00401170@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:@discovery_target_base_found_command@12=?set_found_on_command_line_00401180@SeriesProfileValue@core@nr2003@@QAEX_N@Z")

void* const discovery_target_profile_table_006ed758[13] = {
    reinterpret_cast<void*>(&discovery_target_delete),
    reinterpret_cast<void*>(&discovery_target_base_initialize),
    reinterpret_cast<void*>(&discovery_target_base_uninitialize),
    reinterpret_cast<void*>(&core::nr_cstring_main_set_128),
    reinterpret_cast<void*>(&core::nr_cstring_main_restore_128),
    reinterpret_cast<void*>(&core::nr_cstring_main_equals_128),
    reinterpret_cast<void*>(&core::nr_cstring_main_live_128),
    reinterpret_cast<void*>(&core::nr_cstring_main_saved_128),
    reinterpret_cast<void*>(&core::nr_cstring_main_parsed_128),
    reinterpret_cast<void*>(&discovery_target_base_found_file),
    reinterpret_cast<void*>(&discovery_target_base_found_command),
    reinterpret_cast<void*>(&core::nr_cstring_main_initialize_128),
    reinterpret_cast<void*>(&core::nr_cstring_main_reset_128)
};

}
