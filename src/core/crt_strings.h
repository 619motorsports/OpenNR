#pragma once

#include "series_selection.h"
#include "task_scheduler.h"
#include "crt_startup.h"

namespace nr2003::core {

extern std::uint32_t locale_identifier_00f9f3a8;
extern volatile LONG locale_writers_00faec8c;
extern volatile LONG locale_readers_00faec90;
std::int32_t __cdecl locale_lower_006c62c3(std::int32_t);
const char* __cdecl find_character_006c6190(const char*, std::int32_t);
const char* __cdecl find_last_character_006c5b20(const char*, std::int32_t);
void* __cdecl find_byte_006c7500(const void*, std::int32_t, std::uint32_t);
std::int32_t __cdecl compare_n_006c4fe0(const char*, const char*, std::size_t);
void check_crt_string_search();

}
