#pragma once
#include <cstdint>
namespace nr2003::network {
void* __fastcall rts_file_pool_construct_10007920(void*);
void __fastcall rts_file_pool_destroy_10007930(void*);
void* __cdecl rts_construct_file_pool_10005260();
std::int32_t __cdecl rts_register_file_pool_exit_10005270();
void __cdecl rts_destroy_file_pool_10005280();
}
namespace nr::physics {
void __cdecl rts_initializer_10005250();
}
