#include "rts_streaming_source.h"

namespace nr2003::menus {

void __cdecl bind_stream_source_pool_10013b80() {
    stream_source_pool_1004ea50 = reinterpret_cast<void**>(stream_source_pool_storage_1004ea58);
}

void* __cdecl allocate_stream_source_10013c40(std::uint32_t) {
    auto pool = stream_source_pool_1004ea50;
    auto first = *pool;
    if (first) *pool = stream_field<void*>(first, 0);
    return first;
}

void __cdecl free_stream_source_10013c60(void* object, std::uint32_t) {
    auto pool = stream_source_pool_1004ea50;
    auto previous = *pool;
    *pool = object;
    stream_field<void*>(object, 0) = previous;
}

}

namespace nr::physics {

void __cdecl rts_initializer_10013b70() {
    nr2003::menus::bind_stream_source_pool_10013b80();
}

}
