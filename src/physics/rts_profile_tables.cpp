#include "rts_profile.h"
#ifndef _WIN32
#include "rts_ptr32_compat.h"
#include <cstring>
#endif

#ifdef _WIN32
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
#else
namespace {
template <typename Mfn>
inline std::uint32_t rts_mfn_u32(Mfn fn) {
    struct MfnRepr { std::uintptr_t ptr; std::ptrdiff_t adj; };
    static_assert(sizeof(Mfn) == sizeof(MfnRepr));
    MfnRepr repr{};
    std::memcpy(&repr, &fn, sizeof(repr));
    return nr::physics::rts_ptr_to_u32(reinterpret_cast<const void*>(repr.ptr));
}
} // namespace

extern "C" const std::uint32_t rts_profile_value_table_100251e8[11]{
    rts_mfn_u32(&nr2003::core::SeriesProfileValue::delete_rts_10002f50),
    rts_mfn_u32(&nr2003::core::SeriesProfileValue::initialize_rts_100127b0),
    rts_mfn_u32(&nr2003::core::SeriesProfileValue::uninitialize_rts_10012800),
    nr::physics::rts_ptr_to_u32(reinterpret_cast<const void*>(&rts_profile_purecall_10016732)),
    nr::physics::rts_ptr_to_u32(reinterpret_cast<const void*>(&rts_profile_purecall_10016732)),
    nr::physics::rts_ptr_to_u32(reinterpret_cast<const void*>(&rts_profile_purecall_10016732)),
    nr::physics::rts_ptr_to_u32(reinterpret_cast<const void*>(&rts_profile_purecall_10016732)),
    nr::physics::rts_ptr_to_u32(reinterpret_cast<const void*>(&rts_profile_purecall_10016732)),
    nr::physics::rts_ptr_to_u32(reinterpret_cast<const void*>(&rts_profile_purecall_10016732)),
    rts_mfn_u32(&nr2003::core::SeriesProfileValue::set_found_in_file_rts_10002ea0),
    rts_mfn_u32(&nr2003::core::SeriesProfileValue::set_found_on_command_line_rts_10002eb0),
};

extern "C" const std::uint32_t rts_profile_file_table_10025420[1]{
    rts_mfn_u32(&nr::physics::RtsProfileOpaque::delete_file_10011ef0),
};
#endif
