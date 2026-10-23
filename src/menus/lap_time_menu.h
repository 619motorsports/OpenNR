#pragma once
#include <cstdint>
namespace nr2003::menus {
std::uint32_t __fastcall initialize_lap_time_menu_0048c850(void*, void*, void*);
std::uint32_t __fastcall update_lap_time_menu_0048cb90(void*, void*, void*);
std::uint32_t __fastcall set_lap_time_number_0048cd80(void*, void*, std::int32_t, std::uint32_t);
std::uint32_t __fastcall set_lap_time_text_0048cdc0(void*, void*, std::int32_t, const std::uint16_t*);
std::uint32_t __fastcall reset_lap_time_menu_004e2fd0(void*, void*);
std::uint8_t __fastcall find_lap_time_group_005fbce0(void*, void*, void**, const char*);
std::uint8_t __fastcall find_lap_time_columns_005fbd30(void*, void*, void**, const char*);
std::uint32_t __cdecl lap_time_display_mode_00443140();
std::uint32_t __cdecl lap_time_units_004430c0();
std::uint32_t __fastcall set_lap_time_title_0060bfa0(void*, void*, std::uint32_t);
std::uint32_t __cdecl format_lap_duration_00434cf0(std::uint16_t*, std::int32_t, double, std::int32_t);
std::uint32_t __cdecl format_lap_speed_00435150(std::uint16_t*, std::int32_t, double, std::int32_t, std::int32_t, std::uint8_t);
std::uint32_t __cdecl format_lap_localized_005f9900(void*, std::uint32_t, std::uint16_t*, std::uint32_t, ...);
std::uint32_t __fastcall load_lap_localized_bytes_005f9820(void*, void*, std::uint32_t, char*, std::int32_t);
std::uint32_t __cdecl widen_lap_bytes_005faa20(std::uint16_t*, const std::uint8_t*, std::int32_t);
std::uint32_t __fastcall hide_lap_time_menu_004e2f40(void*, void*);
extern std::int32_t lap_time_units_state_00895c74;
extern std::int32_t lap_time_display_state_00895c84;
// Unbounded native data views; this file defines no storage.
extern const std::uint8_t lap_time_view_006ea4b8[];
extern const std::uint8_t lap_time_view_006ed6d8[];
extern const std::uint8_t lap_time_view_006ee690[];
extern const std::uint8_t lap_time_view_006ee6a0[];
extern const std::uint8_t lap_time_view_006ee6a8[];
extern const std::uint8_t lap_time_view_006ee6b0[];
extern const std::uint8_t lap_time_view_006ee6c0[];
extern const std::uint8_t lap_time_view_006f0ee8[];
extern const std::uint8_t lap_time_view_00725d54[];
extern const std::uint8_t lap_time_view_00725d74[];
extern const std::uint8_t lap_time_view_00725d88[];
extern const std::uint8_t lap_time_view_00725d9c[];
extern const std::uint8_t lap_time_view_00725da8[];
extern const std::uint8_t lap_time_view_00725db4[];
extern const std::uint8_t lap_time_view_00725db8[];
extern const std::uint8_t lap_time_view_00725dd0[];
extern const std::uint8_t lap_time_view_00725ddc[];
extern const std::uint8_t lap_time_view_00725de8[];
extern const std::uint8_t lap_time_view_00725e64[];
extern const std::uint8_t lap_time_view_00725e6c[];
extern const std::uint8_t lap_time_view_00725e74[];
extern const std::uint8_t lap_time_view_00725e7c[];
extern const std::uint8_t lap_time_view_00725e84[];
extern const std::uint8_t lap_time_view_00725e8c[];
extern const std::uint8_t lap_time_view_0073c0c8[];
extern const std::uint8_t lap_time_view_0073c0dc[];
extern const std::uint8_t lap_time_view_0073c0e8[];
extern const std::uint8_t lap_time_view_0073c0f4[];
extern const std::uint8_t lap_time_view_0073c104[];
extern const std::uint8_t lap_time_view_0073c114[];
extern const std::uint8_t lap_time_view_0073c11c[];
extern const std::uint8_t lap_time_view_008947c6[];
extern const std::uint8_t lap_time_view_008c5f36[];
extern std::uint8_t lap_time_view_00bddf2c[];
}
