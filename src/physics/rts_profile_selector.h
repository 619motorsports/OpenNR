#pragma once

#include "rts_profile_heap_startup.h"
#include "rts_profile_locale.h"

namespace nr::physics {

extern std::uint32_t rts_profile_tls_index_1002ce88;
std::int32_t __cdecl rts_strtoxl(const char*, char**, std::int32_t, std::uint32_t);
std::int32_t __cdecl rts_toupper(std::int32_t);
std::int32_t __cdecl rts_toupper_lk(std::int32_t);
std::int32_t* __cdecl rts_errno();
void* __cdecl rts_getptd();
void* __cdecl rts_profile_calloc_1001f6de(std::uint32_t, std::uint32_t);
void __cdecl rts_profile_initialize_thread_data_1001c05f(void*);
std::int32_t __cdecl rts_profile_string_type_1001ea46(std::uint32_t, const char*, std::int32_t,
                                                 std::uint16_t*, std::uint32_t, std::uint32_t, std::int32_t);

}
