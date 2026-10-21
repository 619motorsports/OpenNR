#include "resource_manager.h"
#include "window_services.h"
#include "view_manager_pump.h"
#include "bff_tree.h"
#include "core/crt_startup.h"

namespace nr2003::menus {
using pump_detail::field;
void __cdecl mem_free_005cfccc(void*);

// Main 00612AD0..00612AD4 forwards to the singleton cleanup.
void __cdecl end_resource_manager_00612ad0() {
    cleanup_resource_manager_00611df0();
}

// Main 00611DF0..00611E16 retains the captured manager across callbacks.
void __cdecl cleanup_resource_manager_00611df0() {
    auto* manager = static_cast<ResourceManager* volatile&>(resource_manager_state_00f72930);
    if (manager != nullptr) {
        manager->dispose_00611e50();
        mem_free_005cfccc(manager);
        static_cast<ResourceManager* volatile&>(resource_manager_state_00f72930) = nullptr;
    }
}

// Main 00611E50..00611F4B.
void __thiscall ResourceManager::dispose_00611e50() {
    auto count = field<std::uint32_t>(this, 0);
    while (static_cast<std::int32_t>(count) > 0) {
        auto* node = field<ResourceNodeBase*>(this, 0x0C);
        if (node != nullptr) {
            for (auto* left = field<ResourceNodeBase*>(node, 8); left != nullptr;
                    left = field<ResourceNodeBase*>(node, 8)) node = left;
        } else {
            node = &by_pointer.sentinel;
        }
        auto* resource = field<Resource*>(node, 0x14);
        if (count != 0) {
            bff_successor_0045b280(node);
            field<std::uint32_t>(this, 0) = field<std::uint32_t>(this, 0) - 1u;
            by_pointer.sentinel.remove_005cfe04(node);
            auto guard = static_cast<volatile std::uint8_t&>(pointer_node_allocator_guard_00fae779);
            field<ResourceNodeBase*>(node, 8) = nullptr;
            field<ResourceNodeBase*>(node, 0x0C) = nullptr;
            field<ResourceNodeBase*>(node, 4) = nullptr;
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
        }
        if (resource != nullptr) {
            auto* table = field<const volatile std::uintptr_t*>(resource, 0);
            reinterpret_cast<void(__thiscall*)(Resource*, std::uint32_t)>(table[2])(resource, 1);
        }
        count = field<std::uint32_t>(this, 0);
    }
    auto* node = field<ResourceNodeBase*>(this, 0x20);
    if (node != nullptr) {
        by_name.clear_name_nodes_00613410(node);
        field<ResourceNodeBase*>(this, 0x20) = nullptr;
    }
    field<ResourceNodeBase*>(this, 0x20) = nullptr;
    field<std::uint32_t>(this, 0x14) = 0;
    node = field<ResourceNodeBase*>(this, 0x0C);
    if (node != nullptr) {
        by_pointer.clear_pointer_nodes_00613370(node);
        field<ResourceNodeBase*>(this, 0x0C) = nullptr;
    }
    field<ResourceNodeBase*>(this, 0x0C) = nullptr;
    field<std::uint32_t>(this, 0) = 0;
}
}
