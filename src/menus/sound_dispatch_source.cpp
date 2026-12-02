#include "sound_dispatch_source.h"

extern "C" void* (__thiscall *main_stream_construct_006e962c)(void*, std::uint32_t, bool, bool);
extern "C" void (__thiscall *main_stream_destroy_006e9628)(void*);
#pragma comment(linker, "/alternatename:_main_stream_construct_006e962c=__imp_??0cBufferedMultiStreamingReadFromFile@@QAE@I_N0@Z")
#pragma comment(linker, "/alternatename:_main_stream_destroy_006e9628=__imp_??1cBufferedMultiStreamingReadFromFile@@UAE@XZ")

namespace nr2003::menus {

std::uint8_t* sound_dispatch_source_00732a3c = sound_dispatch_state_008a2f60;

// Main 00452F80 / 005CFDF8.
void __cdecl initialize_streaming_source_00452f80() {
    main_stream_construct_006e962c(sound_dispatch_state_008a2f60, 0x281c, false, false);
}

// Main 00452FB0 / 005CFDFE.
void __cdecl dispose_streaming_source_00452fb0() {
    main_stream_destroy_006e9628(sound_dispatch_state_008a2f60);
}

std::int32_t __cdecl register_streaming_source_exit_00452fa0() {
    return nr2003::core::register_exit_006c4f40(dispose_streaming_source_00452fb0);
}

std::int32_t __cdecl start_streaming_source_00452f70() {
    initialize_streaming_source_00452f80();
    return register_streaming_source_exit_00452fa0();
}

}
