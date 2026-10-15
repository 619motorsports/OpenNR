#include "rts_streaming_source.h"
#include "../physics/rts_startup_providers.h"

namespace nr2003::menus {

std::uint32_t __cdecl seek_stream_file_direct_10005af0(void* file, std::uint32_t offset) {
    return stream_method<std::uint32_t (__thiscall*)(void*, std::uint32_t)>(file, 5)(file, offset);
}

std::uint32_t __cdecl seek_stream_file_10006900(void* file, std::uint32_t offset) {
    using namespace nr::physics;
    if (rts_memory_direct_enabled_1002bb9c() == 1)
        return seek_stream_file_direct_10005af0(file, offset);
    if (rts_memory_dispatch_enabled_1002bb98() == 1) {
        std::uint32_t result;
        std::uint32_t arguments[5] = {
            reinterpret_cast<std::uintptr_t>(&file), reinterpret_cast<std::uintptr_t>(&offset), 0, 0, 0x1a
        };
        rts_memory_dispatch_1002bba0(rts_directory_operation_10005290,
            reinterpret_cast<void**>(&result), arguments);
        return result;
    }
    rts_memory_unavailable_1002bb94();
    return 0;
}

}
