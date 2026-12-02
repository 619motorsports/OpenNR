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

namespace nr2003::network {

// rts.dll 1000C330, 66 bytes. The callback writes the initially undefined result word.
std::uint32_t __cdecl rts_runtime_memory_begin_dispatched_1000c330() {
    volatile std::uint32_t frame[8];
    frame[2] = 0;
    frame[3] = 0;
    frame[4] = 0;
    frame[5] = 0;
    frame[6] = 0;
    frame[7] = 0;
    frame[1] = 1;
    (*reinterpret_cast<nr::physics::RtsMemoryDispatch volatile*>(&nr::physics::rts_memory_dispatch_1002bba0))(
        nr::physics::rts_memory_operation_1000c110,
        reinterpret_cast<void**>(const_cast<std::uint32_t*>(&frame[0])),
        const_cast<std::uint32_t*>(&frame[1]));
    return frame[0];
}

// rts.dll 1000C380, 62 bytes.
void __cdecl rts_runtime_memory_end_dispatched_1000c380() {
    volatile std::uint32_t frame[8];
    frame[2] = 0;
    frame[3] = 0;
    frame[4] = 0;
    frame[5] = 0;
    frame[6] = 0;
    frame[7] = 0;
    frame[1] = 2;
    (*reinterpret_cast<nr::physics::RtsMemoryDispatch volatile*>(&nr::physics::rts_memory_dispatch_1002bba0))(
        nr::physics::rts_memory_operation_1000c110,
        reinterpret_cast<void**>(const_cast<std::uint32_t*>(&frame[0])),
        const_cast<std::uint32_t*>(&frame[1]));
}

// rts.dll 1000C3C0, 41 bytes. Read the complete argument slot after the direct predicate call.
std::uint32_t __cdecl rts_runtime_memory_begin_1000c3c0(std::uint32_t argument) {
    if ((*reinterpret_cast<nr::physics::RtsMemoryPredicate volatile*>(&nr::physics::rts_memory_direct_enabled_1002bb9c))() != 0)
        return static_cast<std::uint32_t>(nr::physics::rts_memory_initialize_direct_1000bf10(static_cast<volatile std::uint32_t&>(argument)));
    if ((*reinterpret_cast<nr::physics::RtsMemoryPredicate volatile*>(&nr::physics::rts_memory_dispatch_enabled_1002bb98))() != 0)
        return rts_runtime_memory_begin_dispatched_1000c330();
    return 0;
}

// rts.dll 1000C3F0, 31 bytes.
void __cdecl rts_runtime_memory_end_1000c3f0() {
    if ((*reinterpret_cast<nr::physics::RtsMemoryPredicate volatile*>(&nr::physics::rts_memory_direct_enabled_1002bb9c))() != 0) {
        nr::physics::rts_memory_shutdown_direct_1000bf40();
        return;
    }
    if ((*reinterpret_cast<nr::physics::RtsMemoryPredicate volatile*>(&nr::physics::rts_memory_dispatch_enabled_1002bb98))() != 0)
        rts_runtime_memory_end_dispatched_1000c380();
}

}

