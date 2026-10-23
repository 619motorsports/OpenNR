#pragma once
#include "background_state_release.h"
#include <cstdint>

namespace nr2003::core {
extern volatile std::uint8_t background_tree_guard_00fa9bd5;
extern volatile std::uint8_t background_tree_guard_00fa9bd6;
// Native addresses only; the pool extents remain unresolved.
extern std::uint8_t background_tree_pool_00fa9ba0[];
extern std::uint8_t background_tree_pool_00fa9bc0[];
void* __cdecl background_tree_pool_0059d450();
void* __cdecl background_tree_pool_0059d480();
void __cdecl background_tree_exit_0059d4b0();
void __cdecl background_tree_exit_0059d4c0();
struct BackgroundTreeLifecycle {
    void __thiscall destroy_0059d4d0(void*);
    void __thiscall destroy_0059d560(void*);
};
}
