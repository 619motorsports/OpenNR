#include "series_profiles.h"

using namespace nr2003::core;

// Static aliases retain the actual member targets without a runtime table initializer.
extern "C" {
void __fastcall profile_base_initialize(SeriesProfileValue*, void*, std::int32_t, const char*, const char*, const char*, std::int32_t, std::int32_t);
void __fastcall profile_base_uninitialize(SeriesProfileValue*, void*);
void __fastcall profile_base_found_file(SeriesProfileValue*, void*, bool);
void __fastcall profile_base_found_command(SeriesProfileValue*, void*, bool);
SeriesNameProfile* __fastcall profile_name_delete(SeriesNameProfile*, void*, std::uint8_t);
void __fastcall profile_name_set_value(SeriesNameProfile*, void*, char*, bool);
void __fastcall profile_name_restore(SeriesNameProfile*, void*);
bool __fastcall profile_name_equals(SeriesNameProfile*, void*);
const char* __fastcall profile_name_value(SeriesNameProfile*, void*, char*, std::uint32_t);
const char* __fastcall profile_name_default(SeriesNameProfile*, void*, char*, std::uint32_t);
const char* __fastcall profile_name_parsed(SeriesNameProfile*, void*, char*, std::uint32_t);
void __fastcall profile_name_initialize(SeriesNameProfile*, void*, std::int32_t, const char*, const char*, const char*, char*, std::int32_t, std::int32_t);
void __fastcall profile_name_reset(SeriesNameProfile*, void*);
SeriesIntegerProfile* __fastcall profile_integer_delete(SeriesIntegerProfile*, void*, std::uint8_t);
void __fastcall profile_integer_set_value(SeriesIntegerProfile*, void*, char*, bool);
void __fastcall profile_integer_restore(SeriesIntegerProfile*, void*);
bool __fastcall profile_integer_equals(SeriesIntegerProfile*, void*);
const char* __fastcall profile_integer_value(SeriesIntegerProfile*, void*, char*, std::uint32_t);
const char* __fastcall profile_integer_default(SeriesIntegerProfile*, void*, char*, std::uint32_t);
const char* __fastcall profile_integer_parsed(SeriesIntegerProfile*, void*, char*, std::uint32_t);
void __fastcall profile_integer_initialize(SeriesIntegerProfile*, void*, std::int32_t, const char*, const char*, const char*, std::uint32_t*, std::int32_t, std::int32_t);
void __fastcall profile_integer_reset(SeriesIntegerProfile*, void*);
}
#pragma comment(linker, "/alternatename:@profile_base_initialize@32=?initialize_005cfcc6@SeriesProfileValue@core@nr2003@@QAEXHPBD00HH@Z")
#pragma comment(linker, "/alternatename:@profile_base_uninitialize@8=?uninitialize_005cfcc0@SeriesProfileValue@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@profile_base_found_file@12=?set_found_in_file_00401170@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:@profile_base_found_command@12=?set_found_on_command_line_00401180@SeriesProfileValue@core@nr2003@@QAEX_N@Z")
#pragma comment(linker, "/alternatename:@profile_name_delete@12=?delete_00446110@SeriesNameProfile@core@nr2003@@QAEPAU123@E@Z")
#pragma comment(linker, "/alternatename:@profile_name_set_value@16=?set_value_004025c0@SeriesNameProfile@core@nr2003@@QAEXPAD_N@Z")
#pragma comment(linker, "/alternatename:@profile_name_restore@8=?restore_default_00402650@SeriesNameProfile@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@profile_name_equals@8=?equals_default_00402670@SeriesNameProfile@core@nr2003@@QAE_NXZ")
#pragma comment(linker, "/alternatename:@profile_name_value@16=?value_string_00402690@SeriesNameProfile@core@nr2003@@QAEPBDPADI@Z")
#pragma comment(linker, "/alternatename:@profile_name_default@16=?default_string_004026a0@SeriesNameProfile@core@nr2003@@QAEPBDPADI@Z")
#pragma comment(linker, "/alternatename:@profile_name_parsed@16=?parsed_string_004026b0@SeriesNameProfile@core@nr2003@@QAEPBDPADI@Z")
#pragma comment(linker, "/alternatename:@profile_name_initialize@36=?initialize_00402550@SeriesNameProfile@core@nr2003@@QAEXHPBD00PADHH@Z")
#pragma comment(linker, "/alternatename:@profile_name_reset@8=?reset_default_004025a0@SeriesNameProfile@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@profile_integer_delete@12=?delete_00411220@SeriesIntegerProfile@core@nr2003@@QAEPAU123@E@Z")
#pragma comment(linker, "/alternatename:@profile_integer_set_value@16=?set_value_00402710@SeriesIntegerProfile@core@nr2003@@QAEXPAD_N@Z")
#pragma comment(linker, "/alternatename:@profile_integer_restore@8=?restore_default_00402750@SeriesIntegerProfile@core@nr2003@@QAEXXZ")
#pragma comment(linker, "/alternatename:@profile_integer_equals@8=?equals_default_00402760@SeriesIntegerProfile@core@nr2003@@QAE_NXZ")
#pragma comment(linker, "/alternatename:@profile_integer_value@16=?value_string_00402780@SeriesIntegerProfile@core@nr2003@@QAEPBDPADI@Z")
#pragma comment(linker, "/alternatename:@profile_integer_default@16=?default_string_004027b0@SeriesIntegerProfile@core@nr2003@@QAEPBDPADI@Z")
#pragma comment(linker, "/alternatename:@profile_integer_parsed@16=?parsed_string_004027e0@SeriesIntegerProfile@core@nr2003@@QAEPBDPADI@Z")
#pragma comment(linker, "/alternatename:@profile_integer_initialize@36=?initialize_004026c0@SeriesIntegerProfile@core@nr2003@@QAEXHPBD00PAIHH@Z")
#pragma comment(linker, "/alternatename:@profile_integer_reset@8=?reset_default_00402700@SeriesIntegerProfile@core@nr2003@@QAEXXZ")

#pragma const_seg(".rdata")
namespace nr2003::core {

__declspec(allocate(".rdata")) void* name_profile_table_006ef59c[13] = {
    reinterpret_cast<void*>(&profile_name_delete),
    reinterpret_cast<void*>(&profile_base_initialize),
    reinterpret_cast<void*>(&profile_base_uninitialize),
    reinterpret_cast<void*>(&profile_name_set_value),
    reinterpret_cast<void*>(&profile_name_restore),
    reinterpret_cast<void*>(&profile_name_equals),
    reinterpret_cast<void*>(&profile_name_value),
    reinterpret_cast<void*>(&profile_name_default),
    reinterpret_cast<void*>(&profile_name_parsed),
    reinterpret_cast<void*>(&profile_base_found_file),
    reinterpret_cast<void*>(&profile_base_found_command),
    reinterpret_cast<void*>(&profile_name_initialize),
    reinterpret_cast<void*>(&profile_name_reset)
};

__declspec(allocate(".rdata")) void* integer_profile_table_006ec710[13] = {
    reinterpret_cast<void*>(&profile_integer_delete),
    reinterpret_cast<void*>(&profile_base_initialize),
    reinterpret_cast<void*>(&profile_base_uninitialize),
    reinterpret_cast<void*>(&profile_integer_set_value),
    reinterpret_cast<void*>(&profile_integer_restore),
    reinterpret_cast<void*>(&profile_integer_equals),
    reinterpret_cast<void*>(&profile_integer_value),
    reinterpret_cast<void*>(&profile_integer_default),
    reinterpret_cast<void*>(&profile_integer_parsed),
    reinterpret_cast<void*>(&profile_base_found_file),
    reinterpret_cast<void*>(&profile_base_found_command),
    reinterpret_cast<void*>(&profile_integer_initialize),
    reinterpret_cast<void*>(&profile_integer_reset)
};
}
#pragma const_seg()
