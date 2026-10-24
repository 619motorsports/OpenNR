#pragma once
#include <cstdint>

namespace nr2003::core {
void* __fastcall construct_tree_pool_00519c00(void*,void*,void*,std::uint32_t);
void* __fastcall copy_tree_payload_00519c80(void*,void*,const void*);
void* __cdecl acquire_tree_pool_storage_00519ca0();
void* __fastcall pop_tree_pool_cell_00519af0(void*,void*,std::uint32_t,std::uint32_t,std::uint32_t);
extern volatile std::uint8_t tree_pool_allocation_guard_00fa9d51;
}
