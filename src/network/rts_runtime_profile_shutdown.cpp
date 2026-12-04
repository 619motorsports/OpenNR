#include "rts_runtime_startup.h"
#include "../physics/rts_profile_construction.h"
#include <windows.h>
#include "rts_message_format.h"
#include "../physics/rts_startup_providers.h"
#include <cstdarg>
#include "../physics/rts_native_scan.h"
#include "../physics/rts_profile_command_line.h"
#include <intrin.h>
#include "../physics/rts_custom_memory.h"
#include "rts_runtime_file_lifecycle.h"
#include "../physics/rts_tree_lifecycle.h"

namespace {
template<class T>
T volatile& field(void* object, std::uint32_t offset) {
    return *reinterpret_cast<T volatile*>(reinterpret_cast<std::uintptr_t>(object) + offset);
}
}

namespace nr::physics {

// rts.dll 100125F0, 139 bytes. Read the guard again after the first exit-registration call.
void __thiscall RtsProfileOpaque::erase_profile_nodes_100125f0(void* input_node) {
    struct Receivers { RtsProfileOpaque* tree; void* node; };
    volatile Receivers captured = {this, input_node};
    if (captured.node == nullptr) return;
    auto* left = field<void*>(captured.node, 8);
    if (left != nullptr) captured.tree->erase_profile_nodes_100125f0(left);
    auto* right = field<void*>(captured.node, 12);
    field<void*>(captured.node, 8) = nullptr;
    if (right != nullptr) captured.tree->erase_profile_nodes_100125f0(right);
    auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_node_pool_guard_10058f37);
    const auto flags = guard;
    field<void*>(captured.node, 12) = nullptr;
    if ((flags & 1) == 0) {
        guard = flags | 1;
        rts_register_exit_100167b9(rts_profile_node_pool_exit_10012730);
        const auto next_flags = guard;
        if ((next_flags & 1) == 0) {
            guard = next_flags | 1;
            rts_register_exit_100167b9(rts_profile_node_pool_exit_10012730);
        }
    }
    rts_memory_free_1000c5b0(captured.node);
    const auto count = field<std::uint32_t>(captured.tree, 0);
    field<std::uint32_t>(captured.tree, 0) = count - 1;
}

}

namespace nr2003::network {

// rts.dll 100103F0, 265 bytes. Virtual deletion precedes the separate node-storage pass.
void __cdecl rts_runtime_profile_end_100103f0() {
    using namespace nr::physics;
    *reinterpret_cast<volatile std::uint8_t*>(&rts_profiles_initialized_1004ce74) = 0;
    auto* tree = rts_profile_file_tree_10010350();
    auto* node = field<void*>(tree, 12);
    if (node != nullptr) {
        auto* left = field<void*>(node, 8);
        while (left != nullptr) {
            node = left;
            left = field<void*>(node, 8);
        }
    } else node = reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(tree) + 4);
    auto* end_tree = rts_profile_file_tree_10010350();
    while (node != reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(end_tree) + 4)) {
        auto* value = field<void*>(node, 16);
        if (value != nullptr) {
            using Delete = void (__thiscall*)(void*, std::uint32_t);
            auto* table = field<void*>(value, 0);
            field<Delete>(table, 0)(value, 1);
        }
        auto* right = field<void*>(node, 12);
        if (right != nullptr) {
            auto* left = field<void*>(right, 8);
            while (left != nullptr) {
                right = left;
                left = field<void*>(right, 8);
            }
            node = right;
        } else {
            auto* parent = field<void*>(node, 4);
            while (node == field<void*>(parent, 12)) {
                node = parent;
                parent = field<void*>(parent, 4);
            }
            node = parent;
        }
        end_tree = rts_profile_file_tree_10010350();
    }
    tree = rts_profile_file_tree_10010350();
    node = field<void*>(tree, 12);
    if (node != nullptr) {
        auto* left = field<void*>(node, 8);
        if (left != nullptr) static_cast<RtsProfileOpaque*>(tree)->erase_profile_nodes_100125f0(left);
        auto* right = field<void*>(node, 12);
        field<void*>(node, 8) = nullptr;
        if (right != nullptr) static_cast<RtsProfileOpaque*>(tree)->erase_profile_nodes_100125f0(right);
        auto& guard = *reinterpret_cast<volatile std::uint8_t*>(&rts_profile_node_pool_guard_10058f37);
        const auto flags = guard;
        field<void*>(node, 12) = nullptr;
        if ((flags & 1) == 0) {
            guard = flags | 1;
            rts_register_exit_100167b9(rts_profile_node_pool_exit_10012730);
            const auto next_flags = guard;
            if ((next_flags & 1) == 0) {
                guard = next_flags | 1;
                rts_register_exit_100167b9(rts_profile_node_pool_exit_10012730);
            }
        }
        rts_memory_free_1000c5b0(node);
        const auto count = field<std::uint32_t>(tree, 0);
        field<std::uint32_t>(tree, 0) = count - 1;
    }
    field<void*>(tree, 12) = nullptr;
}

}
