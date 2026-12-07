#pragma once
#include "../platform/msvc_alias.h"
#include "physical_model_startup.h"

namespace nr2003::core {
struct PhysicalModelTreePool {
    std::uint32_t head,base,bytes,stride;
};
NR_ASSERT_LAYOUT_32((sizeof(PhysicalModelTreePool)==16), "");
void* __fastcall initialize_physical_model_tree_pool_00519c50(void*);
void __cdecl finish_physical_model_tree_pool_00519d10();

extern volatile std::uint8_t physical_model_tree_guard_00fa9d1a;
alignas(32) extern std::uint8_t physical_model_tree_cells_00fa9d60[0x4800];
extern PhysicalModelTreePool physical_model_tree_pool_00fae560;
}
