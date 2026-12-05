#pragma once

#include "application_view_session.h"
#include "view_tables.h"

namespace nr2003::menus {
// Unsized storage views have no proven extent.
extern void *const application_profile_table_006f8db8[];
extern void *const cached_view_table_006f8e40[19];
extern void *const session_view_table_006fa8b0[24];
extern void *const nine_image_view_table_006fa440[32];
extern const char profile_directory_00755e60[];
extern const char profile_image_name_00755e68[];
extern const char image_suffix_format_007565fc[];
extern const std::uint32_t bitmap_extension_word_007565ac[];
extern const std::uint8_t bitmap_extension_tail_007565b0[];
extern const char bitmap_directory_007565b4[];
extern std::uint8_t bitmap_name_initial_00f72935[];
extern std::uint8_t profile_input_ring_00f5d194[];
extern std::uint8_t profile_input_flag_00f5d1a8[];
extern std::uint32_t profile_input_buttons_00f5d1ac[];
extern std::uint32_t profile_input_keys_00f5cd90[];

void __fastcall dispose_application_profile_005fae60(void *, void *);
void __fastcall unload_application_profile_005fae70(void *, void *);
std::uint8_t __fastcall load_application_profile_005fae90(void *, void *);
std::uint32_t __fastcall prepare_application_profile_005faec0(void *, void *);
std::uint32_t __fastcall finish_application_profile_005faf20(void *, void *);
std::uint32_t __fastcall run_application_profile_005faf50(void *, void *);
void __fastcall application_profile_bounds_0045b040(
    void *, void *, std::uint32_t *, std::uint32_t *, std::uint32_t *,
    std::uint32_t *, std::int32_t *);
void __fastcall driving_profile_bounds_0047c650(
    void *, void *, std::uint32_t *, std::uint32_t *, std::uint32_t *,
    std::uint32_t *, std::int32_t *);
void *__fastcall initialize_application_profile_005fb380(void *, void *,
                                                         std::uint32_t);
void *__fastcall destroy_application_profile_005fb750(void *, void *,
                                                      std::uint32_t);
void *__fastcall initialize_cached_view_005fb780(void *, void *, void *);
std::uint8_t __cdecl load_profile_cache_005fc5a0(void *);
void __cdecl unload_profile_cache_005fc720(void *);
void *__cdecl create_profile_session_00619cf0(void *);
void __cdecl run_profile_session_00619d50(void *);
void *__fastcall initialize_profile_session_00619d80(void *, void *, void *);
std::uint8_t __cdecl register_profile_session_0060eb00(void *);
void __cdecl enter_profile_session_0060e8b0();
void __cdecl leave_profile_session_0060e8d0();
void __cdecl clear_profile_input_state_005cfff0();
void __cdecl drain_profile_input_005d0030();
void __cdecl clear_profile_input_005d0050();
void *__fastcall load_bitmap_name_00611f50(ResourceManager *, void *,
                                           const char *);
std::uint8_t __fastcall load_profile_image_006146a0(void *, void *, void **,
                                                    void **, const char *,
                                                    std::uint32_t);
void *__fastcall initialize_nine_image_view_00614750(void *, void *,
                                                     const char *,
                                                     std::uint32_t);
void __fastcall dispose_nine_image_view_00614a30(void *, void *);
void *__fastcall destroy_nine_image_view_00614f90(void *, void *,
                                                  std::uint32_t);
std::uint32_t __cdecl bitmap_width_0061a8c0(void *);
std::uint32_t __cdecl bitmap_height_0061a8d0(void *);
std::uint32_t __cdecl
store_profile_bitmap_0061aa20(void **, void *, std::uint32_t, std::uint32_t,
                              std::uint32_t, std::uint32_t);
void __cdecl release_profile_bitmap_0061aa50(void *);
} // namespace nr2003::menus
