#include "track_model_name_profile.h"
#include "track_model_group_profile.h"

using nr2003::core::SeriesProfileValue;
extern "C" {
void __fastcall track_profile_base_initialize(SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall track_profile_base_uninitialize(SeriesProfileValue*, void*);
void __fastcall track_profile_base_found_file(SeriesProfileValue*, void*, bool);
void __fastcall track_profile_base_found_command(SeriesProfileValue*, void*, bool);
}
#pragma comment(linker, "/alternatename:@track_profile_base_initialize@32=?initialize_005cfcc6@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z")
#pragma comment(linker, "/alternatename:@track_profile_base_uninitialize@8=?uninitialize_005cfcc0@SeriesProfileValue@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@track_profile_base_found_file@12=?set_found_in_file_00401170@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:@track_profile_base_found_command@12=?set_found_on_command_line_00401180@SeriesProfileValue@core@nr2003@@QAEX_N@Z")

namespace nr::physics {
void* const track_model_profile_table_006efa4c[13] = {
    reinterpret_cast<void*>(delete_track_model_name_profile_00451800),
    reinterpret_cast<void*>(track_profile_base_initialize),
    reinterpret_cast<void*>(track_profile_base_uninitialize),
    reinterpret_cast<void*>(set_track_model_name_0040e880),
    reinterpret_cast<void*>(restore_track_model_name_default_0040e910),
    reinterpret_cast<void*>(track_model_name_equals_default_0040e930),
    reinterpret_cast<void*>(track_model_name_value_0040e950),
    reinterpret_cast<void*>(track_model_name_default_0040e960),
    reinterpret_cast<void*>(track_model_name_parsed_0040e970),
    reinterpret_cast<void*>(track_profile_base_found_file),
    reinterpret_cast<void*>(track_profile_base_found_command),
    reinterpret_cast<void*>(initialize_track_model_name_profile_0040e810),
    reinterpret_cast<void*>(reset_track_model_name_default_0040e860)
};
}
