#include "sound_dispatch_source.h"

namespace nr2003::menus {

void __cdecl initialize_streaming_source_00452f80() {
    construct_buffered_stream_source_005cfdf8(sound_dispatch_state_008a2f60, nullptr, 0x281c, false, false);
}

void __cdecl dispose_streaming_source_00452fb0() {
    destroy_buffered_stream_source_005cfdfe(sound_dispatch_state_008a2f60);
}

std::int32_t __cdecl register_streaming_source_exit_00452fa0() {
    return nr2003::core::register_exit_006c4f40(dispose_streaming_source_00452fb0);
}

std::int32_t __cdecl start_streaming_source_00452f70() {
    initialize_streaming_source_00452f80();
    return register_streaming_source_exit_00452fa0();
}

}
