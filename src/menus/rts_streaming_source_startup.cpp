#include "rts_streaming_source.h"
#include "../physics/rts_profile.h"
#include "../platform/ptr32.h"

namespace nr2003::menus {
// RTS 10013B00..10013B44. The native end operand bounds all sixteen slots.
void __cdecl initialize_stream_pool_10013b00() {
    auto* pool = stream_source_pool_storage_1004ea58;
#ifdef _WIN32
    auto cursor = reinterpret_cast<std::uint32_t>(pool + 16);
    auto stride = 0x9d8u;
    stream_field<std::uint32_t>(pool, 4) = cursor;
    stream_field<std::uint32_t>(pool, 8) = 0x9d80;
    stream_field<std::uint32_t>(pool, 12) = stride;
    do {
        stream_field<std::uint32_t>(reinterpret_cast<void*>(cursor), 0) = cursor + stride;
        stride = stream_field<std::uint32_t>(pool, 12);
        cursor += stride;
    } while (cursor < reinterpret_cast<std::uint32_t>(pool + 0x9d90));
    cursor -= stride;
    stream_field<std::uint32_t>(reinterpret_cast<void*>(cursor), 0) = 0;
    stream_field<std::uint32_t>(pool, 0) = stream_field<std::uint32_t>(pool, 4);
#else
    auto* cursor = pool + 16;
    const std::size_t stride = 0x9d8u;
    stream_field<std::uint32_t>(pool, 4) = nr::platform::ptr_to_u32(cursor);
    stream_field<std::uint32_t>(pool, 8) = 0x9d80;
    stream_field<std::uint32_t>(pool, 12) = static_cast<std::uint32_t>(stride);
    while (cursor < pool + 0x9d90) {
        auto* next = cursor + stride;
        stream_field<std::uint32_t>(cursor, 0) = (next < pool + 0x9d90) ? nr::platform::ptr_to_u32(next) : 0u;
        cursor = next;
    }
    stream_field<std::uint32_t>(pool, 0) = stream_field<std::uint32_t>(pool, 4);
#endif
}
// RTS 10013B60 is a genuine one-byte return.
void __cdecl stream_pool_exit_10013b60() {}
// RTS 10013B50..10013B5B retains the registrar result.
std::int32_t __cdecl register_stream_pool_exit_10013b50() {
    return nr::physics::rts_register_exit_100167b9(stream_pool_exit_10013b60);
}
}
namespace nr::physics {
// RTS 10013AF0..10013AF9.
void __cdecl rts_initializer_10013af0() {
    nr2003::menus::initialize_stream_pool_10013b00();
    nr2003::menus::register_stream_pool_exit_10013b50();
}
}
