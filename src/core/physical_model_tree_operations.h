#pragma once
#include <cstdint>

namespace nr2003::core {
void* __fastcall copy_physical_tree_value_005196b0(void*,void*,const void*);
void* __fastcall copy_physical_tree_key_005196d0(void*,void*,const void*);
void* __fastcall physical_tree_end_005197f0(void*,void*,void*);
void* __fastcall physical_tree_end_00519800(void*,void*,void*);
void* __fastcall find_physical_tree_node_00519810(void*,void*,void*,const void*);
void* __fastcall insert_physical_tree_node_00519880(void*,void*,void**,const void*);
std::uint32_t __fastcall compare_physical_tree_payload_00519ac0(const void*,void*,const void*);
void* __fastcall erase_physical_tree_node_00519b10(void*,void*,void**,void*);
}
