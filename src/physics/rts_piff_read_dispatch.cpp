#include "rts_piff_read.h"
#include "rts_archive_manager.h"
#include "rts_directory_operation.h"

namespace nr::physics {

// RTS 10006780. Only status 1 means the full word was read.
std::uint32_t __cdecl rts_file_read_int32_10006780(void* file, void* output) {
    return rts_profile_read_file_10006680(file, output, 4) == 1;
}

// RTS 10006800. Operation 24 uses a pair of adjacent input words.
std::uint32_t __cdecl rts_file_seek_current_10006800(void* file, std::int32_t offset) {
    if (static_cast<RtsMemoryPredicate volatile&>(rts_memory_direct_enabled_1002bb9c)() == 1)
        return rts_directory_raw_10005ad0(reinterpret_cast<std::uintptr_t>(file), static_cast<std::uint32_t>(offset));
    if (static_cast<RtsMemoryPredicate volatile&>(rts_memory_dispatch_enabled_1002bb98)() != 1) {
        static_cast<RtsMemoryPredicate volatile&>(rts_memory_unavailable_1002bb94)();
        return 0;
    }

    std::uint32_t input[]{reinterpret_cast<std::uintptr_t>(file), static_cast<std::uint32_t>(offset)};
    struct {
        std::uint32_t result;
        std::uint32_t arguments[5];
    } packet;
    static_assert(sizeof(packet) == 24 && offsetof(decltype(packet), arguments) == 4);
    packet.arguments[0] = reinterpret_cast<std::uintptr_t>(&input[0]);
    packet.arguments[1] = reinterpret_cast<std::uintptr_t>(&input[1]);
    packet.arguments[2] = 0;
    packet.arguments[3] = 0;
    packet.arguments[4] = 24;
    static_cast<RtsMemoryDispatch volatile&>(rts_memory_dispatch_1002bba0)(
        rts_directory_operation_10005290, reinterpret_cast<void**>(&packet.result), packet.arguments);
    return static_cast<volatile std::uint32_t&>(packet.result);
}

}
