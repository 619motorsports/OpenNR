#include "resource_manager.h"
#include "core/crt_startup.h"

namespace nr2003 {
namespace menus {

std::int32_t __cdecl mem_allocate_005cfce4(void** result, std::uint32_t size);
using nr2003::core::register_exit_006c4f40;

ResourceNodeAllocatorStorage pointer_node_allocator_state_00fae760{};
ResourceNodeAllocatorStorage name_node_allocator_state_00fae740{};
std::uint8_t pointer_node_allocator_guard_00fae779 = 0;
std::uint8_t name_node_allocator_guard_00fae739 = 0;
const char node_allocation_name_0073473c[] = "Node";

// Both original cleanup bodies contain only RET.
void __cdecl cleanup_name_allocator_00613350() {}
void __cdecl cleanup_pointer_allocator_00613360() {}

void* __cdecl pointer_node_allocator_006132f0() {
    if ((pointer_node_allocator_guard_00fae779 & 1u) == 0) {
        pointer_node_allocator_guard_00fae779 |= 1u;
        register_exit_006c4f40(cleanup_pointer_allocator_00613360);
    }
    return &pointer_node_allocator_state_00fae760;
}

void* __cdecl name_node_allocator_00613320() {
    if ((name_node_allocator_guard_00fae739 & 1u) == 0) {
        name_node_allocator_guard_00fae739 |= 1u;
        register_exit_006c4f40(cleanup_name_allocator_00613350);
    }
    return &name_node_allocator_state_00fae740;
}

void* __thiscall ResourceNodeAllocator::allocate_0045baa0(std::uint32_t bytes, std::int32_t, const char*) {
    void* allocation = nullptr;
    if (mem_allocate_005cfce4(&allocation, bytes) == 0) return nullptr;
    return allocation;
}

}
}
