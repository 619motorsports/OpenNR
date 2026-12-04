#include "rts_profile.h"

extern "C" {
void rts_profile_delete_value_10002f50_entry();
void rts_profile_initialize_value_100127b0_entry();
void rts_profile_uninitialize_value_10012800_entry();
void rts_profile_set_file_flag_10002ea0_entry();
void rts_profile_set_command_flag_10002eb0_entry();
void rts_profile_delete_file_10011ef0_entry();
}

// Bind the table slots to the actual x86 member entries, not to wrapper calls.
#pragma comment(linker, "/alternatename:_rts_profile_delete_value_10002f50_entry=?delete_rts_10002f50@SeriesProfileValue@core@nr2003@@QAEPAU123@E@Z")
#pragma comment(linker, "/alternatename:_rts_profile_initialize_value_100127b0_entry=?initialize_rts_100127b0@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z")
#pragma comment(linker, "/alternatename:_rts_profile_uninitialize_value_10012800_entry=?uninitialize_rts_10012800@SeriesProfileValue@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:_rts_profile_set_file_flag_10002ea0_entry=?set_found_in_file_rts_10002ea0@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:_rts_profile_set_command_flag_10002eb0_entry=?set_found_on_command_line_rts_10002eb0@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:_rts_profile_delete_file_10011ef0_entry=?delete_file_10011ef0@RtsProfileOpaque@physics@nr@@QAEPAU123@E@Z")

extern "C" const std::uint32_t rts_profile_value_table_100251e8[11]{
    reinterpret_cast<std::uintptr_t>(&rts_profile_delete_value_10002f50_entry),
    reinterpret_cast<std::uintptr_t>(&rts_profile_initialize_value_100127b0_entry),
    reinterpret_cast<std::uintptr_t>(&rts_profile_uninitialize_value_10012800_entry),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_purecall_10016732),
    reinterpret_cast<std::uintptr_t>(&rts_profile_set_file_flag_10002ea0_entry),
    reinterpret_cast<std::uintptr_t>(&rts_profile_set_command_flag_10002eb0_entry),
};

extern "C" const std::uint32_t rts_profile_file_table_10025420[1]{
    reinterpret_cast<std::uintptr_t>(&rts_profile_delete_file_10011ef0_entry),
};
