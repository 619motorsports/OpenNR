#include "resource_manager.h"
#include "view_manager_pump.h"
#include "core/crt_startup.h"

namespace nr2003::menus {
using pump_detail::field;
void __cdecl mem_free_005cfccc(void*);

// Main 00613370..0061340E captures the right child before clearing the left.
void __thiscall ResourceTree::clear_pointer_nodes_00613370(ResourceNodeBase* node) {
    if (node == nullptr) return;
    auto* left = field<ResourceNodeBase*>(node, 8);
    if (left != nullptr) clear_pointer_nodes_00613370(left);
    auto* right = field<ResourceNodeBase*>(node, 0x0C);
    field<ResourceNodeBase*>(node, 8) = nullptr;
    if (right != nullptr) clear_pointer_nodes_00613370(right);
    auto guard = static_cast<volatile std::uint8_t&>(pointer_node_allocator_guard_00fae779);
    field<ResourceNodeBase*>(node, 0x0C) = nullptr;
    if ((guard & 1u) == 0) {
        static_cast<volatile std::uint8_t&>(pointer_node_allocator_guard_00fae779) = guard | 1u;
        core::register_exit_006c4f40(cleanup_pointer_allocator_00613360);
    }
    auto* name = field<void*>(node, 0x10);
    if (name != nullptr) mem_free_005cfccc(name);
    guard = static_cast<volatile std::uint8_t&>(pointer_node_allocator_guard_00fae779);
    if ((guard & 1u) == 0) {
        static_cast<volatile std::uint8_t&>(pointer_node_allocator_guard_00fae779) = guard | 1u;
        core::register_exit_006c4f40(cleanup_pointer_allocator_00613360);
    }
    mem_free_005cfccc(node);
    field<std::uint32_t>(this, 0) = field<std::uint32_t>(this, 0) - 1u;
}

// Main 00613410..006134AE uses the separate name-allocator guard.
void __thiscall ResourceTree::clear_name_nodes_00613410(ResourceNodeBase* node) {
    if (node == nullptr) return;
    auto* left = field<ResourceNodeBase*>(node, 8);
    if (left != nullptr) clear_name_nodes_00613410(left);
    auto* right = field<ResourceNodeBase*>(node, 0x0C);
    field<ResourceNodeBase*>(node, 8) = nullptr;
    if (right != nullptr) clear_name_nodes_00613410(right);
    auto guard = static_cast<volatile std::uint8_t&>(name_node_allocator_guard_00fae739);
    field<ResourceNodeBase*>(node, 0x0C) = nullptr;
    if ((guard & 1u) == 0) {
        static_cast<volatile std::uint8_t&>(name_node_allocator_guard_00fae739) = guard | 1u;
        core::register_exit_006c4f40(cleanup_name_allocator_00613350);
    }
    auto* name = field<void*>(node, 0x10);
    if (name != nullptr) mem_free_005cfccc(name);
    guard = static_cast<volatile std::uint8_t&>(name_node_allocator_guard_00fae739);
    if ((guard & 1u) == 0) {
        static_cast<volatile std::uint8_t&>(name_node_allocator_guard_00fae739) = guard | 1u;
        core::register_exit_006c4f40(cleanup_name_allocator_00613350);
    }
    mem_free_005cfccc(node);
    field<std::uint32_t>(this, 0) = field<std::uint32_t>(this, 0) - 1u;
}
}
