#pragma once

#include "rts_directory_find.h"

namespace nr::physics {

void* __cdecl rts_notrack_allocate_10001850(std::uint32_t);
void __cdecl rts_notrack_delete_10001830(void*);
void __cdecl rts_initializer_10005200();
RtsFileFinder* __cdecl rts_construct_directory_finder_10005210();
std::int32_t __cdecl rts_register_directory_finder_10005220();
void __cdecl rts_destroy_directory_finder_10005230();

}
