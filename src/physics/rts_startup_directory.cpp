#include "rts_startup_providers.h"

namespace nr::physics {

// rts.dll 10008040, 6 bytes. The enclosing directory-buffer extent remains unproven.
const char* __cdecl rts_memory_start_directory_10008040() {
    return rts_start_directory_1003c608;
}

// rts.dll 10007EE0, 101 bytes in two ranges. The callback owns the uninitialized result slot.
std::int32_t __cdecl rts_memory_change_directory_10007ee0(const char* path) {
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_direct_enabled_1002bb9c))() == 1)
        return rts_change_directory_direct_10007bb0(*reinterpret_cast<const char* volatile*>(&path));
    if ((*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_dispatch_enabled_1002bb98))() != 1) {
        (*reinterpret_cast<RtsMemoryPredicate volatile*>(&rts_memory_unavailable_1002bb94))();
        return 0;
    }
    std::uint32_t arguments[5];
    auto* words = reinterpret_cast<volatile std::uint32_t*>(arguments);
    words[0] = reinterpret_cast<std::uintptr_t>(&path);
    words[4] = 1;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
    void* result;
    (*reinterpret_cast<RtsMemoryDispatch volatile*>(&rts_memory_dispatch_1002bba0))(
        rts_directory_operation_10005290, &result, arguments);
    return static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(result));
}

}
