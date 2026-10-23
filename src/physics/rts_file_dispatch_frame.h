#pragma once
#include "rts_directory_state.h"

namespace nr::physics {
using RtsFileWord = std::uint32_t;

// The caller supplies the native child public words and its six local words.
inline std::uint32_t rts_file_dispatch_in_frame(volatile RtsFileWord* home,
    volatile RtsFileWord* local, std::uint32_t operation) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1) {
        if (operation == 1) return rts_change_directory_direct_10007bb0(reinterpret_cast<const char*>(home[0]));
        if (operation == 2) return rts_file_push_directory_direct_10007e60();
        if (operation == 3) return rts_file_pop_directory_direct_10007ea0();
        if (operation == 5) return rts_file_get_failed_callback_direct_10006340(reinterpret_cast<RtsFailedLoadCallback*>(home[0]));
        if (operation == 6) return rts_profile_close_direct_10005640(reinterpret_cast<void*>(home[0]));
        if (operation == 15) return rts_file_get_directory_direct_10005880(reinterpret_cast<char*>(home[0]));
        if (operation == 18) return rts_file_get_drive_direct_10005a40(reinterpret_cast<std::uint32_t*>(home[0]));
        if (operation == 20) {
            const auto name = home[1];
            return rts_file_open_direct_10005a70(reinterpret_cast<void**>(home[0]), reinterpret_cast<const char*>(name));
        }
        if (operation == 27) return rts_file_set_drive_direct_10005b00(home[0]);
    }
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    auto* arguments = local + 1;
    arguments[0] = operation == 2 || operation == 3 ? 0 : reinterpret_cast<std::uintptr_t>(home);
    if (operation == 2 || operation == 3) {
        arguments[1] = 0;
        arguments[2] = 0;
        arguments[3] = 0;
        arguments[4] = operation;
    } else if (operation == 20) {
        arguments[2] = 0;
        arguments[3] = 0;
        arguments[4] = operation;
        arguments[1] = reinterpret_cast<std::uintptr_t>(home + 1);
    } else {
        arguments[4] = operation;
        arguments[1] = 0;
        arguments[2] = 0;
        arguments[3] = 0;
    }
    local[-1] = reinterpret_cast<std::uintptr_t>(arguments);
    local[-2] = reinterpret_cast<std::uintptr_t>(local);
    local[-3] = reinterpret_cast<std::uintptr_t>(rts_directory_operation_10005290);
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, reinterpret_cast<void**>(const_cast<RtsFileWord*>(local)),
        const_cast<RtsFileWord*>(arguments));
    return local[0];
}
}
