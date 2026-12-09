#pragma once

#include "rts_profile.h"
#include <windows.h>

namespace nr::physics {

extern std::uint32_t rts_profile_locale_ids_10058c1c[6];
extern std::int32_t rts_profile_locale_writers_10059250;
extern std::int32_t rts_profile_locale_readers_10059254;
extern CRITICAL_SECTION rts_profile_static_lock_10058ba8;
extern CRITICAL_SECTION rts_profile_static_lock_10058bc0;
extern CRITICAL_SECTION rts_profile_static_lock_10058bd8;
extern CRITICAL_SECTION rts_profile_static_lock_10058bf0;
extern CRITICAL_SECTION* rts_profile_lock_table_1002cae0[48];

void __cdecl rts_profile_lock_1001a7ec(std::int32_t);
void __cdecl rts_profile_unlock_1001a84d(std::int32_t);
std::int32_t __cdecl rts_profile_tolower_100179d7(std::int32_t);
void* __cdecl rts_profile_crt_malloc_100191be(std::uint32_t);
void __cdecl rts_profile_crt_free_1001a9b6(void*);
std::int32_t __cdecl rts_profile_crt_fatal_10017da5(std::int32_t);

extern std::uint16_t rts_profile_character_table_1002c638[257];
extern std::uint16_t* rts_profile_character_pointer_1002c630;
extern std::int32_t rts_profile_multibyte_width_1002c83c;
extern std::int32_t rts_profile_new_handler_mode_10058d54;
void __cdecl rts_profile_initialize_locks_1001a757();
void __cdecl rts_profile_destroy_locks_1001a780();
void* __cdecl rts_profile_allocate_retry_100191d0(std::uint32_t, std::int32_t);
void* __cdecl rts_profile_allocate_heap_100191fc(std::uint32_t);
std::int32_t __cdecl rts_callnewh(std::uint32_t);
std::int32_t __cdecl rts_isctype(std::int32_t, std::int32_t);
std::int32_t __cdecl rts_crtLCMapStringA(std::uint32_t, std::uint32_t, const char*,
                                               std::int32_t, char*, std::int32_t, std::uint32_t, std::int32_t);

std::int32_t __cdecl rts_initialize_locale_all_1001bc57();
std::int32_t __cdecl rts_initialize_locale_collation_10020b3c();
std::int32_t __cdecl rts_initialize_locale_time_1001ff0a();
std::int32_t __cdecl rts_initialize_locale_numeric_10020479();
std::int32_t __cdecl rts_initialize_locale_monetary_10020685();
std::int32_t __cdecl rts_initialize_locale_characters_100208f7();
}

