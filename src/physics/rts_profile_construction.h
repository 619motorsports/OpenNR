#pragma once

#include "rts_profile.h"

#ifndef _WIN32
#include <cstring>
#endif

namespace nr::physics {

#ifndef _WIN32
template<class Mfn>
inline void* rts_mfn_to_void_ptr(Mfn fn) {
    struct MfnRepr { std::uintptr_t ptr; std::ptrdiff_t adj; };
    static_assert(sizeof(Mfn) == sizeof(MfnRepr));
    MfnRepr repr{};
    std::memcpy(&repr, &fn, sizeof(repr));
    return reinterpret_cast<void*>(repr.ptr);
}
#endif

template<class Profile, class Word>
struct RtsScalarProfileTable {
    using Base = nr2003::core::SeriesProfileValue;
    using Format = const char* (__fastcall*)(Profile*, void*, char*, std::uint32_t);

    Profile* (__fastcall* destroy)(Profile*, void*, std::uint8_t);
#ifndef _WIN32
    void* initialize_base;
    void* uninitialize;
#else
    decltype(&Base::initialize_rts_100127b0) initialize_base;
    decltype(&Base::uninitialize_rts_10012800) uninitialize;
#endif
    void (__fastcall* set)(Profile*, void*, char*, bool);
    void* (__fastcall* restore)(Profile*, void*);
    std::uint32_t (__fastcall* equals_default)(Profile*, void*);
    Format value_string, default_string, parsed_string;
#ifndef _WIN32
    void* found_in_file;
    void* found_on_command_line;
#else
    decltype(&Base::set_found_in_file_rts_10002ea0) found_in_file;
    decltype(&Base::set_found_on_command_line_rts_10002eb0) found_on_command_line;
#endif
    void (__fastcall* initialize)(Profile*, void*, std::int32_t, const char*, const char*,
                                 const char*, Word*, std::int32_t, std::int32_t);
    void* (__fastcall* reset_default)(Profile*, void*);
};

template<class Table>
__forceinline void** rts_profile_table_address(const Table& table) {
    return reinterpret_cast<void**>(const_cast<Table*>(&table));
}

// ECX carries the canonical object. The unused EDX argument retains the native member ABI.
nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_construct(
    nr2003::core::SeriesProfileValue*, void*, std::int32_t, const char*, const char*,
    const char*, std::int32_t, std::int32_t);
nr2003::core::SeriesProfileValue* __fastcall rts_ProfileValue_default_construct(
    nr2003::core::SeriesProfileValue*, void*);
void __cdecl rts_ProfileManager_Begin();
void check_rts_profile_default_constructor();

}
