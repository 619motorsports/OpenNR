#pragma once

#include "ogl_heap_selector.h"

namespace nr::graphics {

extern unsigned short ogl_character_table_100729a8[257];
int __cdecl upper_ogl_character_10063fde(int);
int __cdecl upper_ogl_character_private_1006404d(int);
std::int32_t* __cdecl ogl_error_pointer_100626b5();
// The actual module TLS producer supplies this storage, not host errno.
void* __cdecl get_ogl_thread_state_1005ed6f();

}
