#include "rts_ptr32_compat.h"
#include "rts_temporary_memory.h"
#include "rts_custom_memory.h"

namespace nr::physics {

// rts.dll 1000C640, 97 bytes in two ranges.
void __cdecl rts_memory_free_temp_1000c640(void* memory) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() != 0) {
        rts_memory_query_direct_1000c270(memory);
        return;
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() == 0) {
        return;
    }
    std::uint32_t operation[7] = {7u, nr::physics::rts_ptr_to_u32(memory), 0u, 0u, 0u, 0u, 0u};
    void* result_slot = memory;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_memory_operation_1000c110, &result_slot, operation);
}

// rts.dll 1000C6B0, 107 bytes in two ranges.
std::int32_t __cdecl rts_memory_allocate_temp_1000c6b0(void** target, std::uint32_t bytes) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() != 0) {
        return rts_memory_resize_direct_1000c290(target, bytes);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() == 0) {
        return 0;
    }
    std::uint32_t operation[7] = {6u, nr::physics::rts_ptr_to_u32(target), bytes, 0u, 0u, 0u, 0u};
    void* result_slot = target;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_memory_operation_1000c110, &result_slot, operation);
    return static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(result_slot));
}

}
