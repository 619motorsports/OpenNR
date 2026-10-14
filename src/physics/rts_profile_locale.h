#pragma once

#include "rts_profile.h"
#include <Windows.h>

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
void __cdecl rts_profile_crt_fatal_10017da5(std::int32_t);

}
