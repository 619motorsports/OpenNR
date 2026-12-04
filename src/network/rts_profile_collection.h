#pragma once
#include "../physics/rts_profile.h"
#include "rts_message_format.h"

namespace nr::physics {
extern std::uint8_t rts_collection_pool_10048b70[4016];
extern std::uint8_t rts_collection_global_1004b5e8[];
extern char rts_collection_names_1004b630[];
extern char rts_collection_separator_1002ba06[];
extern char rts_collection_separator_1002ba08[];
extern char rts_collection_number_format_1002ba0c[];
void __cdecl rts_initializer_1000e270();
std::uint8_t* __cdecl rts_collection_pool_initialize_1000e280();
std::int32_t __cdecl rts_collection_pool_register_1000e2d0();
void __cdecl rts_collection_pool_exit_1000e2e0();
std::uint8_t* __cdecl rts_collection_pool_pop_1000e2f0();
std::uint8_t* __cdecl rts_collection_pool_push_1000e310(std::uint8_t*, std::uint32_t);
std::uint8_t* __fastcall rts_collection_construct_1000e330(std::uint8_t*, void*);
void __fastcall rts_collection_destroy_1000e340(std::uint8_t*, void*);
std::uint32_t __fastcall rts_collection_insert_1000e390(std::uint8_t*, void*, std::uint8_t*);
std::uint8_t* __fastcall rts_collection_find_1000e480(std::uint8_t*, void*, const char*, const char*);
void __cdecl rts_initializer_1000e4e0();
void __cdecl rts_collection_global_construct_1000e4f0();
std::int32_t __cdecl rts_collection_global_register_1000e500();
void __cdecl rts_collection_global_destroy_1000e510();
}
