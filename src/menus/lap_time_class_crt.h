#pragma once
#include <cstdint>
namespace nr2003::menus {
std::uint32_t __cdecl lap_crt_bytes_to_wide_locked_006c638e(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_bytes_to_wide_006c63eb(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_strftime_006c9d14(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_strftime_locale_006c9d2f(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_format_time_field_006c9e29(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_format_time_pattern_006ca2f7(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_initialize_timezone_006ce9ab();
std::uint32_t __cdecl lap_crt_refresh_timezone_006ce9ef();
std::uint32_t __cdecl lap_crt_parse_decimal_006c5e5d(std::uint32_t);
std::uint32_t __cdecl lap_crt_compare_environment_names_006d3990(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_find_environment_value_006d72fa(std::uint32_t);
std::uint32_t __cdecl lap_crt_compare_multibyte_prefix_006d8e87(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_compare_locale_strings_006d96a6(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_bounded_bytes_length_006d9923(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_initialize_environment_006d8ec6();
std::uint32_t __cdecl lap_crt_set_environment_entry_006d994e(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_find_environment_entry_006d9ad5(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_copy_environment_006d9b2d(std::uint32_t);
std::uint32_t __cdecl lap_crt_copy_environment_string_006d9ce5(std::uint32_t);
std::uint32_t __cdecl lap_crt_find_multibyte_character_006d9c4e(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_append_time_text_006ca218(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_append_time_number_006ca23f(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_append_time_digits_006ca2ae(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_wide_to_bytes_locked_006cf839(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_wide_to_bytes_006cf896(std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_wide_length_006c5c1a(std::uint32_t);
std::uint32_t __cdecl lap_crt_bounded_wide_length_006cfa45(std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_is_daylight_time_locked_006cec76(std::uint32_t);
std::uint32_t __cdecl lap_crt_is_daylight_time_006cec97(std::uint32_t);
std::uint32_t __cdecl lap_crt_set_daylight_transition_006cee43(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
std::uint32_t __cdecl lap_crt_utc_calendar_006cae46(std::uint32_t);
std::uint32_t __cdecl lap_crt_calendar_to_epoch_006cef83(std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t);
extern "C" std::uint8_t lap_crt_data_00faec90[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00faec90=?locale_readers_00faec90@core@nr2003@@3JC")
extern "C" std::uint8_t lap_crt_data_006e91f0[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e91f0=__imp__InterlockedIncrement@4")
extern "C" std::uint8_t lap_crt_data_006e91f4[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e91f4=__imp__InterlockedDecrement@4")
extern "C" std::uint8_t lap_crt_data_00faec8c[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00faec8c=?locale_writers_00faec8c@core@nr2003@@3JC")
extern "C" std::uint8_t lap_crt_data_00f9f3a8[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00f9f3a8=?locale_identifier_00f9f3a8@core@nr2003@@3IA")
extern "C" std::uint8_t lap_crt_data_006e9200[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e9200=__imp__MultiByteToWideChar@24")
extern "C" std::uint8_t lap_crt_data_00f9f3b8[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00f9f3b8=?locale_codepage_00f9f3b8@core@nr2003@@3IA")
extern "C" std::uint8_t lap_crt_data_006e9278[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e9278=__imp__GetLastError@0")
extern "C" std::uint8_t lap_crt_data_0075d250[];
#pragma comment(linker, "/alternatename:_lap_crt_data_0075d250=?ctype_table_0075d250@core@nr2003@@3PAGA")
extern "C" std::uint8_t lap_crt_data_0075d0f8[];
extern "C" std::uint8_t lap_crt_data_00faec84[];
extern "C" std::uint8_t lap_crt_data_00faec88[];
extern "C" std::uint8_t lap_crt_data_0075d238[];
extern "C" std::uint8_t lap_crt_data_006ffd44[];
extern "C" std::uint8_t lap_crt_data_006ffd40[];
extern "C" std::uint8_t lap_crt_data_00f9f338[];
extern "C" std::uint8_t lap_crt_data_0075d740[];
extern "C" std::uint8_t lap_crt_data_0075d730[];
extern "C" std::uint8_t lap_crt_data_00f9f280[];
extern "C" std::uint8_t lap_crt_data_006fff70[];
extern "C" std::uint8_t lap_crt_data_00f9f288[];
extern "C" std::uint8_t lap_crt_data_006e9138[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e9138=__imp__GetTimeZoneInformation@4")
extern "C" std::uint8_t lap_crt_data_00f9f2dc[];
extern "C" std::uint8_t lap_crt_data_00f9f2ce[];
extern "C" std::uint8_t lap_crt_data_0075d1ac[];
extern "C" std::uint8_t lap_crt_data_00f9f322[];
extern "C" std::uint8_t lap_crt_data_00f9f330[];
extern "C" std::uint8_t lap_crt_data_0075d1b0[];
extern "C" std::uint8_t lap_crt_data_0075d1b4[];
extern "C" std::uint8_t lap_crt_data_006e91dc[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e91dc=__imp__WideCharToMultiByte@32")
extern "C" std::uint8_t lap_crt_data_00f9f28c[];
extern "C" std::uint8_t lap_crt_data_0075d23c[];
extern "C" std::uint8_t lap_crt_data_00f9f2e0[];
extern "C" std::uint8_t lap_crt_data_00f9f334[];
extern "C" std::uint8_t lap_crt_data_0075d45c[];
#pragma comment(linker, "/alternatename:_lap_crt_data_0075d45c=?multibyte_width_0075d45c@core@nr2003@@3HA")
extern "C" std::uint8_t lap_crt_data_00fafca4[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00fafca4=?crt_environment_ready_00fafca4@core@nr2003@@3HA")
extern "C" std::uint8_t lap_crt_data_00f9f21c[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00f9f21c=?crt_environment_vector_00f9f21c@core@nr2003@@3PAPADA")
extern "C" std::uint8_t lap_crt_data_00f9f224[];
extern "C" std::uint8_t lap_crt_data_00fae910[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00fae910=?crt_multibyte_codepage_00fae910@core@nr2003@@3IA")
extern "C" std::uint8_t lap_crt_data_00faeb44[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00faeb44=?crt_multibyte_lcid_00faeb44@core@nr2003@@3IA")
extern "C" std::uint8_t lap_crt_data_00700ae0[];
extern "C" std::uint8_t lap_crt_data_006ca5d0[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006ca5d0=?crt_seh_handler_006ca5d0@core@nr2003@@YAHPAU_EXCEPTION_RECORD@@PAXPAU_CONTEXT@@1@Z")
extern "C" std::uint8_t lap_crt_data_00f9f598[];
extern "C" std::uint8_t lap_crt_data_006fffd4[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006fffd4=?locale_empty_wide_006fffd4@core@nr2003@@3QB_WB")
extern "C" std::uint8_t lap_crt_data_006e9198[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e9198=__imp__CompareStringW@24")
extern "C" std::uint8_t lap_crt_data_006fffd0[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006fffd0=?locale_empty_006fffd0@core@nr2003@@3QBDB")
extern "C" std::uint8_t lap_crt_data_006e9194[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e9194=__imp__CompareStringA@24")
extern "C" std::uint8_t lap_crt_data_006e9088[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e9088=__imp__GetCPInfo@8")
extern "C" std::uint8_t lap_crt_data_00f9f220[];
extern "C" std::uint8_t lap_crt_data_006e919c[];
#pragma comment(linker, "/alternatename:_lap_crt_data_006e919c=__imp__SetEnvironmentVariableA@8")
extern "C" std::uint8_t lap_crt_data_00fae92c[];
#pragma comment(linker, "/alternatename:_lap_crt_data_00fae92c=?crt_multibyte_active_00fae92c@core@nr2003@@3IA")
extern "C" std::uint8_t lap_crt_data_00faea41[];
extern "C" std::uint8_t lap_crt_data_00f9f32e[];
extern "C" std::uint8_t lap_crt_data_00f9f320[];
extern "C" std::uint8_t lap_crt_data_00f9f32c[];
extern "C" std::uint8_t lap_crt_data_00f9f32a[];
extern "C" std::uint8_t lap_crt_data_00f9f328[];
extern "C" std::uint8_t lap_crt_data_00f9f324[];
extern "C" std::uint8_t lap_crt_data_00f9f326[];
extern "C" std::uint8_t lap_crt_data_00f9f2da[];
extern "C" std::uint8_t lap_crt_data_00f9f2cc[];
extern "C" std::uint8_t lap_crt_data_00f9f2d8[];
extern "C" std::uint8_t lap_crt_data_00f9f2d6[];
extern "C" std::uint8_t lap_crt_data_00f9f2d4[];
extern "C" std::uint8_t lap_crt_data_00f9f2d0[];
extern "C" std::uint8_t lap_crt_data_00f9f2d2[];
extern "C" std::uint8_t lap_crt_data_0075d734[];
extern "C" std::uint8_t lap_crt_data_0075d744[];
extern "C" std::uint8_t lap_crt_data_0075d738[];
extern "C" std::uint8_t lap_crt_data_0075d748[];
extern "C" std::uint8_t lap_crt_data_007603d4[];
extern "C" std::uint8_t lap_crt_data_00760408[];
extern "C" std::uint8_t lap_crt_data_007603d8[];
extern "C" std::uint8_t lap_crt_data_0076040c[];
extern "C" std::uint8_t lap_crt_data_00f9f250[];
extern "C" void lap_crt_provider_006d0236();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006d0236=?crt_lock_006d0236@core@nr2003@@YAXH@Z")
extern "C" void lap_crt_provider_006d0297();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006d0297=?crt_unlock_006d0297@core@nr2003@@YAXH@Z")
extern "C" void lap_crt_provider_006d0586();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006d0586=?thread_errno_006d0586@core@nr2003@@YAPAHXZ")
extern "C" void lap_crt_provider_006cbb00();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006cbb00=?crt_strlen_006cbb00@core@nr2003@@YAIPBD@Z")
extern "C" void lap_crt_provider_006c6530();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006c6530=?compare_strings_006c6530@core@nr2003@@YAHPBD0@Z")
extern "C" void lap_crt_provider_006c6751();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006c6751=?crt_free_006c6751@core@nr2003@@YAXPAX@Z")
extern "C" void lap_crt_provider_006c683a();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006c683a=?crt_allocate_006c683a@core@nr2003@@YAPAXI@Z")
extern "C" void lap_crt_provider_006d3a20();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006d3a20=_crt_strcpy_006d3a20")
extern "C" void lap_crt_provider_006c4b00();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006c4b00=?copy_n_006c4b00@core@nr2003@@YAPADPADPBDI@Z")
extern "C" void lap_crt_provider_006cbb7b();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006cbb7b=?classify_character_006cbb7b@core@nr2003@@YAIHI@Z")
extern "C" void lap_crt_provider_006c5af0();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006c5af0=?crt_stack_probe_006c5af0@core@nr2003@@YAXXZ")
extern "C" void lap_crt_provider_006cc08f();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006cc08f=?crt_reallocate_006cc08f@core@nr2003@@YAPAXPAXI@Z")
extern "C" void lap_crt_provider_006c6708();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006c6708=?crt_message_exit_006c6708@core@nr2003@@YAXH@Z")
extern "C" void lap_crt_provider_006c6190();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006c6190=?find_character_006c6190@core@nr2003@@YAPBDPBDH@Z")
extern "C" void lap_crt_provider_006cfaf9();
#pragma comment(linker, "/alternatename:_lap_crt_provider_006cfaf9=?get_thread_data_006cfaf9@core@nr2003@@YAPAUCrtThreadData@12@XZ")
}
