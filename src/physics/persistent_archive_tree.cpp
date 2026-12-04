#include "persistent_archive.h"
#include "runtime/rts.h"
#include "core/crt_startup.h"

#if defined(NR2003_SERVER_FOREGROUND)
namespace nr2003::server {
extern std::uint8_t server_zero_state_00760000[0x84f000];
std::int32_t __cdecl register_exit_006c4a50(void (__cdecl*)());
#else
namespace nr::physics {
#endif

// 00402C60 / 00402C50 are distinct one-byte exit callbacks in both images.
__declspec(noinline) void __cdecl persistent_tree_exit_00402c60() {}
__declspec(noinline) void __cdecl persistent_tree_exit_00402c50() {}

namespace {
#if defined(NR2003_SERVER_FOREGROUND)
constexpr auto register_exit = register_exit_006c4a50;
#else
constexpr auto register_exit = nr2003::core::register_exit_006c4f40;
#endif

template<bool First>
volatile std::uint8_t& exit_guard() {
#if defined(NR2003_SERVER_FOREGROUND)
    return server_zero_state_00760000[(First ? 0x00fa19b6 : 0x00fa19b5) - 0x00760000];
#else
    if constexpr (First) return persistent_tree_guard_00fa2956;
    else return persistent_tree_guard_00fa2955;
#endif
}

template<bool First>
void register_pool_once(volatile std::uint8_t& cell, std::uint8_t guard) {
    if (guard & 1) return;
    constexpr auto callback = First ? persistent_tree_exit_00402c60 : persistent_tree_exit_00402c50;
    cell = guard | 1;
    register_exit(callback);
}

template<bool First>
void register_pool_once() {
    auto& cell = exit_guard<First>();
    register_pool_once<First>(cell, cell);
}

// 00402AD0 / 00402B60 read the right link after releasing the left child.
template<bool First>
void release_tree_node(PersistentArchiveNodeView* tree, PersistentArchiveNodeView* node) {
    if (!node) return;
    if (auto* const left = node->left) release_tree_node<First>(tree, left);
    auto* const right = node->right;
    node->left = nullptr;
    if (right) release_tree_node<First>(tree, right);
    auto& guard_cell = exit_guard<First>();
    const auto guard = guard_cell;
    node->right = nullptr;
    if (!(guard & 1)) {
        register_pool_once<First>(guard_cell, guard);
        register_pool_once<First>();
    }
    ::_memFree(node);
    tree->field_00 = tree->field_00 - 1u;
}
}

// Archive's inline root cleanup probes each pool twice, using the same guards as recursion.
void __cdecl register_persistent_archive_pool(bool first) {
    if (first) register_pool_once<true>();
    else register_pool_once<false>();
}

void __fastcall free_persistent_first_tree_00402ad0(
    PersistentArchiveNodeView* tree, void*, PersistentArchiveNodeView* node) {
    release_tree_node<true>(tree, node);
}

void __fastcall free_persistent_second_tree_00402b60(
    PersistentArchiveNodeView* tree, void*, PersistentArchiveNodeView* node) {
    release_tree_node<false>(tree, node);
}
}
